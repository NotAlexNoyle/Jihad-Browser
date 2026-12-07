/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Jihad Browser — web compatibility shims (cavekit-modern-web.md R1/R6): the few web platform
 * pieces this engine lacks that modern pages assume, supplied from JavaScript before a page's own
 * scripts run, each only where the engine has no native one, each small enough to read.
 *
 * WHY: a page tests for a feature and then uses another it assumes comes with it — Etsy's
 * components (Lit) test `replace` on CSSStyleSheet and, finding it, hand adoptedStyleSheets the
 * sheets `replace` would have built; this engine has the constructor, replaceSync and
 * adoptedStyleSheets but not replace(), so Lit's test fails and Etsy's own code then assigns
 * undefined sheets: 47 TypeErrors per search page (2026-10-16, Mochi, daemon 12). DuckDuckGo's
 * results application reaches for Intl.ListFormat, reportError, the popover attribute and inert.
 *
 * HOW: at document-element-inserted (the root element exists, no script has run) a sandbox with the
 * page's principal and the page's window as its prototype evaluates the shims, which define the
 * missing members on the PAGE's own prototypes (CSSStyleSheet, HTMLElement, Intl …). The sandbox
 * has no chrome powers; the shims are plain page-level JavaScript. The two UA-level rules the
 * popover and inert attributes need (hidden until shown; no pointer events) are one agent sheet,
 * registered once. jihad.compat.enabled turns the shims off; jihad.compat.trace (off by default,
 * a diagnosis tool) also wraps the engine calls that can throw an XPCOM result to a page and logs
 * which one threw, with the page's own stack — the console bridge sees such a throw only as
 * "NS_ERROR_NOT_INITIALIZED: " at column 0. jihad.compat.consoleHosts (empty by default, a
 * diagnosis tool, T-721) writes the page console of the hosts it names into the daemon's log,
 * addresses cut to their host and every line bounded (PageLog below).
 */

"use strict";

const { classes: Cc, interfaces: Ci, utils: Cu } = Components;

Cu.import("resource://gre/modules/XPCOMUtils.jsm");
Cu.import("resource://gre/modules/Services.jsm");
Cu.import("resource://gre/modules/Timer.jsm");

const PREF_ENABLED = "jihad.compat.enabled";
const PREF_TRACE   = "jihad.compat.trace";
const PREF_PROBE   = "jihad.compat.probe";
const PREF_PROBE_MS = "jihad.compat.probeDelay";   // when the probe runs, ms after the root (25000)
// cavekit-device-headroom.md R4: on YouTube the player is offered only what this device decodes cheaply
const PREF_YT_LITE = "jihad.youtube.lite";
// cavekit-device-headroom.md R4: on YouTube a video plays only after a tap or a key of the person's (the next video and
// the feed's previews wait)
const PREF_YT_STOP = "jihad.youtube.stopAutoplay";
const PREF_YT_ROWS = "jihad.youtube.maxRows";       // the tallest format offered (480); 240 for a measurement or a slower device
// diagnosis only (cavekit-device-headroom.md R2/R3): what a top document's script does with the main thread, every 10 s
const PREF_ACTIVITY = "jihad.compat.activity";
// diagnosis only (T-721, cavekit-modern-web.md R2): the hosts, a comma list, whose pages' console reaches the daemon's log
const PREF_CONSOLE_HOSTS = "jihad.compat.consoleHosts";
const YT_HOSTS = ["youtube.com", "youtube-nocookie.com"];   // trace mode only: base64 of a script run in each top document 25 s after its root, its result logged

function log(s) { try { Services.console.logStringMessage("compat: " + s); } catch (e) {} }
function boolPref(n, d) { try { return Services.prefs.getBoolPref(n); } catch (e) { return d; } }
function charPref(n, d) { try { return Services.prefs.getCharPref(n); } catch (e) { return d; } }
// A top window kept by a weak reference, or null when it is gone or closed. Reading the reference of a window whose
// compartment was cut away throws (NS_ERROR_XPC_BAD_CONVERT_NATIVE, site-logins-switches 2026-11-29: about:logins
// loaded in the card between two pages), and an unguarded read made the next page's whole shim install fail, its probe
// with it.
function liveTop(ref) { try { let w = ref.get(); return w && !w.closed ? w : null; } catch (e) { return null; } }

// The agent sheet: what the UA stylesheet of a browser with popover and inert carries, for the
// shims below (the engine has neither attribute). Agent level, as in those browsers, so a page's
// own rules win over it exactly as they do there.
const AGENT_CSS =
  "[popover]{display:none;position:fixed;inset:0;width:-moz-fit-content;height:-moz-fit-content;margin:auto;" +
  "border:1px solid;padding:0.25em;overflow:auto;color:-moz-FieldText;background:-moz-Field;z-index:2147483646}" +
  "[popover].jihad-popover-open{display:block}" +
  "[inert],[inert] *{pointer-events:none!important;cursor:default!important;-moz-user-select:none!important}" +
  // A tap on a movie focuses its element, and the engine drew a dotted ring round it (found by the suite's reacted check,
  // 2026-11-06). A movie has its own focus; no other browser on this device draws one.
  "embed:focus,object:focus,embed:-moz-focusring,object:-moz-focusring{outline:none!important}";

// YouTube's player picks a format from what MediaSource.isTypeSupported and canPlayType accept (the h264ify
// technique, as its user scripts do it: nikisby's "YouTube h264ify", the "enhanced-h264ify" extension). Refused here:
// VP8, VP9 and AV1 (this browser decodes them on the CPU through ffvpx; H.264 goes through FFmpeg's NEON decoder,
// cavekit-modern-web.md R6), and any type that names more than 480 rows or 30 frames a second. Measured cost and
// effect: cavekit-device-headroom.md R4. Off with jihad.youtube.lite.
const YT_LITE = String.raw`
(function (W, maxH, maxFps) {
  function tooMuch(t) {
    t = String(t || "").toLowerCase();
    if (/\bvp0?8|\bvp0?9|\bvp09|\bav01|\bav1\b/.test(t)) return true;
    var m = /height=(\d+)/.exec(t); if (m && +m[1] > maxH) return true;
    m = /framerate=(\d+)/.exec(t); if (m && +m[1] > maxFps) return true;
    return false;
  }
  var done = [];
  if (W.MediaSource && typeof W.MediaSource.isTypeSupported === "function") {
    var ist = W.MediaSource.isTypeSupported;
    W.MediaSource.isTypeSupported = function (t) { return tooMuch(t) ? false : ist.call(W.MediaSource, t); };
    done.push("youtube: isTypeSupported");
  }
  if (W.HTMLMediaElement && W.HTMLMediaElement.prototype.canPlayType) {
    var cpt = W.HTMLMediaElement.prototype.canPlayType;
    W.HTMLMediaElement.prototype.canPlayType = function (t) { return tooMuch(t) ? "" : cpt.call(this, t); };
    done.push("youtube: canPlayType");
  }
  // The quality a video starts at (cavekit-youtube-acceleration.md R2: 480 rows by default): offered 480p in a box tall
  // enough for it, the player's own choice was 360p every time (t697 yt11: landscape full screen, "large" offered, "medium"
  // picked). Its quality menu keeps a person's pick in localStorage's yt-player-quality; with none kept, this browser's
  // default is written there, maxH rows, for 30 days. A pick the person makes replaces it and is never written over.
  try {
    var LS = W.localStorage;
    if (LS && LS.getItem("yt-player-quality") == null) {
      var now = Date.now();
      LS.setItem("yt-player-quality", JSON.stringify({ data: JSON.stringify({ quality: maxH, previousQuality: maxH }),
                                                       expiration: now + 30 * 864e5, creation: now }));
      done.push("youtube: " + maxH + " rows to start");
    }
  } catch (e) {}
  return done;
})`;

// YouTube starts videos by itself: the next one when a video ends (autonav) and the feed's previews. The engine's own
// gate (media.autoplay.enabled=false) would not stop them: it passes any element a tap has played once, and YouTube's
// player keeps one video element for every video. So on YouTube a play() is refused unless the person tapped or typed
// within WINDOW ms (30 s: a tap on a thumbnail leads to a watch page whose player calls play() 5-20 s later on this
// device); the refusal is the engine's own for a play without a gesture, a rejected promise with NotAllowedError, so
// the player shows its paused state and waits for a tap. What counts as a gesture: a mousedown, click or keydown that
// reached the window (the card's pans never come as those; a tap comes as mouse events through the adapter, measured
// 2026-11-08). Off with jihad.youtube.stopAutoplay=false. In trace mode every play() is logged with the time since
// the last gesture. The engine's trusted flag tells a person's click from the page's own element.click().
const YT_QUIET = String.raw`
(function (W, windowMs, trace) {
  var last = -1e9, kind = "none";
  function now() { return W.performance.now(); }
  function arm(e) { if (!e.isTrusted) return; last = now(); kind = e.type; }   // the page's own element.click() is not a gesture (the watch page started itself 8 s after one, 2026-11-08)
  ["mousedown", "click", "keydown"].forEach(function (t) { W.addEventListener(t, arm, true); });
  var P = W.HTMLMediaElement.prototype, play = P.play;
  if (typeof play !== "function") return [];
  // A start the person made, carried on by the player (T-697, 2026-12-07): on this device the watch page's player calls
  // play() 17-26 s after the tap, then plays a pre-roll ad (another video id, in the same element) and calls play()
  // again for the video itself when the ad ends, or again when the state machine ended before a picture: past the
  // window those calls were refused and the video stayed at 0:00 (yt4-yt6). So an element a gesture's play() started may
  // play again for twice the window after that start while the page's address is the one it had then (the same watch
  // page): autonav goes to the next video's address first (2026-12-07), and a feed preview was never started by a gesture.
  var starts = new W.WeakMap();
  function shown(el) {
    try { if (el.getVideoPlaybackQuality) return el.getVideoPlaybackQuality().totalVideoFrames; } catch (e) {}
    return -1;
  }
  function started(el) { starts.set(el, { at: now(), href: String(W.location && W.location.href) }); }
  P.play = function () {
    var since = now() - last, g = starts.get(this);
    if (since > windowMs) {
      var same = g && g.href === String(W.location && W.location.href);
      if (g && same && now() - g.at < 2 * windowMs) {
        if (trace) trace("play() allowed: the player carrying on a start " + Math.round((now() - g.at) / 1000) + " s ago on the same page (" + kind + " " + Math.round(since / 1000) + " s ago, " + shown(this) + " pictures shown)");
        return play.apply(this, arguments);
      }
      if (trace) trace("play() refused: " + Math.round(since / 1000) + " s since the last gesture (" + kind + ")" + (this.muted ? ", muted" : "") +
                       (g ? "; this element started " + Math.round((now() - g.at) / 1000) + " s ago" + (same ? "" : " on another address") : "; no start of this element"));
      var err; try { err = new W.DOMException("Only a tap starts a video (the browser's YouTube setting)", "NotAllowedError"); } catch (e) { err = new W.Error("NotAllowedError"); }
      return W.Promise.reject(err);
    }
    if (trace) trace("play() allowed: " + Math.round(since) + " ms after a " + kind);
    started(this);
    return play.apply(this, arguments);
  };
  return ["youtube: play by gesture only"];
})`;

// The activity count (jihad.compat.activity, off by default): animation frames, timers, intervals and mutation
// observers, each callback timed; every 10 s their counts and milliseconds, and the three costliest callbacks named by
// the first frame of the stack that scheduled them (taken once per function). What it cannot see: promise jobs, event
// listeners, layout and paint; the sum here against the main thread's CPU says how much those are.
const ACTIVITY = String.raw`
(function (W, out) {
  "use strict";
  var now = function () { return W.performance.now(); }, kinds = {}, by = {}, seen = new W.WeakMap();
  function where(fn) {
    var k = seen.get(fn);
    if (k) return k;
    var st = ""; try { st = new W.Error().stack.split("\n")[3] || ""; } catch (e) {}   // past where, timed and the wrapper
    k = (fn.name || "anon") + " " + st.replace(/^[^@]*@/, "").replace(/\?[^:]*/, "").slice(-90);
    seen.set(fn, k); return k;
  }
  function timed(kind, fn) {
    if (typeof fn !== "function") return fn;
    var k = where(fn);
    return function () {
      var t = now();
      try { return fn.apply(this, arguments); }
      finally { var d = now() - t; var a = kinds[kind] || (kinds[kind] = [0, 0]); a[0]++; a[1] += d; var b = by[k] || (by[k] = [0, 0]); b[0]++; b[1] += d; }
    };
  }
  var raf = W.requestAnimationFrame, sto = W.setTimeout, siv = W.setInterval;
  W.requestAnimationFrame = function (fn) { return raf.call(W, timed("frame", fn)); };
  W.setTimeout = function (fn) { var a = W.Array.prototype.slice.call(arguments); a[0] = timed("timeout", fn); return sto.apply(W, a); };
  W.setInterval = function (fn) { var a = W.Array.prototype.slice.call(arguments); a[0] = timed("interval", fn); return siv.apply(W, a); };
  if (W.MutationObserver) { var MO = W.MutationObserver; W.MutationObserver = function (fn) { return new MO(timed("mutation", fn)); }; W.MutationObserver.prototype = MO.prototype; }
  // event listeners by type (a MessageChannel scheduler's "message" among them), promise callbacks, queued microtasks
  var listeners = new W.WeakMap(), ael = W.EventTarget.prototype.addEventListener, rel = W.EventTarget.prototype.removeEventListener;
  W.EventTarget.prototype.addEventListener = function (type, fn, o) {
    if (typeof fn !== "function") return ael.call(this, type, fn, o);
    var m = listeners.get(fn); if (!m) { m = {}; listeners.set(fn, m); }
    var w = m[type] || (m[type] = timed("event " + type, fn));
    return ael.call(this, type, w, o);
  };
  W.EventTarget.prototype.removeEventListener = function (type, fn, o) { var m = typeof fn === "function" && listeners.get(fn); return rel.call(this, type, (m && m[type]) || fn, o); };
  if (W.MessagePort) { var d = W.Object.getOwnPropertyDescriptor(W.MessagePort.prototype, "onmessage"); if (d && d.set) W.Object.defineProperty(W.MessagePort.prototype, "onmessage", {configurable: true, get: d.get, set: function (fn) { d.set.call(this, timed("event message", fn)); }}); }
  var then = W.Promise.prototype.then;
  W.Promise.prototype.then = function (a, b) { return then.call(this, timed("promise", a), timed("promise", b)); };
  if (W.queueMicrotask) { var qm = W.queueMicrotask; W.queueMicrotask = function (fn) { return qm.call(W, timed("microtask", fn)); }; }
  siv.call(W, function () {
    var parts = [], top = [];
    for (var k in kinds) parts.push(k + " " + kinds[k][0] + "/" + Math.round(kinds[k][1]) + "ms");
    for (var b in by) top.push([by[b][1], by[b][0], b]);
    top.sort(function (x, y) { return y[0] - x[0]; });
    out("10 s: " + (parts.join(", ") || "nothing") + " | " + top.slice(0, 4).map(function (x) { return Math.round(x[0]) + "ms/" + x[1] + " " + x[2]; }).join(" ; "));
    kinds = {}; by = {};
  }, 10000);
})`;

// The shims: page-level JavaScript, run in the page's sandbox. `window` is the page's window (the
// sandbox's prototype); every member is defined on the page's own objects. Returns the names
// installed, for the log.
const SHIMS = String.raw`
(function (W) {
  "use strict";   // a page's bare call (matchMedia()) must reach a shim with this === undefined, not the sandbox global
  var installed = [];
  function lacks(o, k) { return !!o && !(k in o); }

  // CSSStyleSheet.prototype.replace — the engine has replaceSync and adoptedStyleSheets, not the
  // promise form; Lit (Etsy) tests for replace and assumes the rest. Same semantics: replaceSync,
  // then a promise of the sheet.
  if (W.CSSStyleSheet && "replaceSync" in W.CSSStyleSheet.prototype && lacks(W.CSSStyleSheet.prototype, "replace")) {
    W.CSSStyleSheet.prototype.replace = function (text) {
      var sheet = this;
      return new W.Promise(function (resolve, reject) { try { sheet.replaceSync(text); resolve(sheet); } catch (e) { reject(e); } });
    };
    installed.push("CSSStyleSheet.replace");
  }

  // window.reportError — reports as an uncaught exception would: an error event, then the console.
  if (lacks(W, "reportError")) {
    W.reportError = function (e) {
      try { W.dispatchEvent(new W.ErrorEvent("error", {error: e, message: String(e && e.message || e)})); } catch (x) {}
      try { W.console.error(e); } catch (x) {}
    };
    installed.push("reportError");
  }

  // Intl.ListFormat — the English forms only (the engine's Intl has no list patterns); other
  // locales get the English words between the items, which reads, and is better than a throw.
  if (W.Intl && lacks(W.Intl, "ListFormat")) {
    function ListFormat(locales, options) {
      options = options || {};
      this._type = options.type === "disjunction" || options.type === "unit" ? options.type : "conjunction";
      this._style = options.style === "short" || options.style === "narrow" ? options.style : "long";
      this._locale = (Array.isArray(locales) ? locales[0] : locales) || "en";
    }
    ListFormat.prototype.format = function (list) {
      var a = W.Array.prototype.map.call(list, String), n = a.length;
      if (n === 0) return "";
      if (n === 1) return a[0];
      if (this._type === "unit") return a.join(this._style === "narrow" ? " " : ", ");
      var word = this._type === "disjunction" ? "or" : (this._style === "long" ? "and" : "&");
      if (n === 2) return a[0] + " " + word + " " + a[1];
      return a.slice(0, -1).join(", ") + ", " + word + " " + a[n - 1];
    };
    ListFormat.prototype.formatToParts = function (list) { return [{type: "literal", value: this.format(list)}]; };
    ListFormat.prototype.resolvedOptions = function () { return {locale: this._locale, type: this._type, style: this._style}; };
    ListFormat.supportedLocalesOf = function (l) { return W.Array.isArray(l) ? l.slice() : (l ? [l] : []); };
    W.Intl.ListFormat = ListFormat;
    installed.push("Intl.ListFormat");
  }

  // Element.prototype.checkVisibility — connected, rendered, and (on request) visible and opaque.
  if (W.Element && lacks(W.Element.prototype, "checkVisibility")) {
    W.Element.prototype.checkVisibility = function (options) {
      if (!this.isConnected) return false;
      var cs = W.getComputedStyle(this);
      if (!cs || cs.display === "none") return false;
      if (options && (options.visibilityProperty || options.checkVisibilityCSS) && cs.visibility !== "visible") return false;
      if (options && (options.opacityProperty || options.checkOpacity) && cs.opacity === "0") return false;
      return this.getClientRects().length > 0;
    };
    installed.push("Element.checkVisibility");
  }

  // AbortSignal.any — a signal that aborts with the first of the given.
  if (W.AbortSignal && W.AbortController && lacks(W.AbortSignal, "any")) {
    W.AbortSignal.any = function (signals) {
      var c = new W.AbortController();
      W.Array.prototype.forEach.call(signals, function (s) {
        if (s.aborted) { if (!c.signal.aborted) c.abort(s.reason); return; }
        s.addEventListener("abort", function () { if (!c.signal.aborted) c.abort(s.reason); }, {once: true});
      });
      return c.signal;
    };
    installed.push("AbortSignal.any");
  }

  // URLSearchParams.prototype.size
  if (W.URLSearchParams && lacks(W.URLSearchParams.prototype, "size")) {
    W.Object.defineProperty(W.URLSearchParams.prototype, "size", {configurable: true, get: function () { var n = 0; this.forEach(function () { n++; }); return n; }});
    installed.push("URLSearchParams.size");
  }

  // Array.fromAsync
  if (W.Array && lacks(W.Array, "fromAsync")) {
    W.Array.fromAsync = function (source, mapFn, thisArg) {
      return (async function () {
        var out = new W.Array(), i = 0;
        if (source != null && (source[W.Symbol.asyncIterator] || source[W.Symbol.iterator])) {
          for await (var v of source) { out.push(mapFn ? await mapFn.call(thisArg, v, i) : v); i++; }
        } else {
          var len = W.Number(source.length) >>> 0;
          for (; i < len; i++) { var x = await source[i]; out.push(mapFn ? await mapFn.call(thisArg, x, i) : x); }
        }
        return out;
      })();
    };
    installed.push("Array.fromAsync");
  }

  // The inert attribute as a property (the agent sheet takes the pointer events away; focus is
  // not refused — a smaller inert than the real one, and the dialogs that set it still work).
  if (W.HTMLElement && lacks(W.HTMLElement.prototype, "inert")) {
    W.Object.defineProperty(W.HTMLElement.prototype, "inert", {configurable: true,
      get: function () { return this.hasAttribute("inert"); },
      set: function (v) { if (v) this.setAttribute("inert", ""); else this.removeAttribute("inert"); }});
    installed.push("inert");
  }

  // The popover attribute and its methods: hidden until shown (the agent sheet), one "auto"
  // popover open at a time, light dismiss by a click outside or Escape, popovertarget buttons,
  // beforetoggle (cancelable) and toggle events with oldState/newState. No top layer: the sheet's
  // z-index stands in for it.
  if (W.HTMLElement && lacks(W.HTMLElement.prototype, "showPopover")) {
    var OPEN = "jihad-popover-open";
    function kind(el) { var v = el.getAttribute("popover"); return v === null ? null : (v === "" || v.toLowerCase() === "auto" ? "auto" : "manual"); }
    function isOpen(el) { return el.classList.contains(OPEN); }
    function toggleEvent(el, name, from, to, cancelable) {
      var ev = new W.CustomEvent(name, {bubbles: false, cancelable: !!cancelable});
      try { W.Object.defineProperty(ev, "oldState", {value: from}); W.Object.defineProperty(ev, "newState", {value: to}); } catch (e) {}
      return el.dispatchEvent(ev);
    }
    function hide(el) {
      if (!isOpen(el)) return;
      if (!toggleEvent(el, "beforetoggle", "open", "closed", true)) return;
      el.classList.remove(OPEN);
      toggleEvent(el, "toggle", "open", "closed", false);
    }
    function hideOthers(except) {
      var open = W.document.querySelectorAll("[popover]." + OPEN);
      for (var i = 0; i < open.length; i++) if (open[i] !== except && kind(open[i]) === "auto") hide(open[i]);
    }
    function show(el) {
      if (!el.isConnected || kind(el) === null || isOpen(el)) return;
      if (!toggleEvent(el, "beforetoggle", "closed", "open", true)) return;
      if (kind(el) === "auto") hideOthers(el);
      el.classList.add(OPEN);
      toggleEvent(el, "toggle", "closed", "open", false);
    }
    W.HTMLElement.prototype.showPopover = function () { show(this); };
    W.HTMLElement.prototype.hidePopover = function () { hide(this); };
    W.HTMLElement.prototype.togglePopover = function (force) {
      var want = force === undefined ? !isOpen(this) : !!force;
      if (want) show(this); else hide(this);
      return isOpen(this);
    };
    W.Object.defineProperty(W.HTMLElement.prototype, "popover", {configurable: true,
      get: function () { return kind(this); },
      set: function (v) { if (v === null || v === undefined) this.removeAttribute("popover"); else this.setAttribute("popover", String(v)); }});
    // NO PROPERTY IS LOOKED UP ON THE TARGET. A plugin's element has the plugin's own scriptable object first in its
    // prototype chain, so t.closest on a Flash movie asks the player, twice (has it such a property, such a
    // method), in calls that wait for the player's answer between two of its frames: four lookups here were some
    // 150 to 250 ms of the daemon's main thread at every tap on a movie, the player's frames of that time never
    // shown (T-576, 2026-11-23, docs/rounds/t576-count-2026-11-22: run9 to run14). Element.prototype's own closest,
    // called on the target, asks nobody; a target that is no element makes it throw.
    var closestOf = function (t, sel) { try { return W.Element.prototype.closest.call(t, sel); } catch (x) { return null; } };
    W.document.addEventListener("click", function (e) {
      var t = e.target, button = closestOf(t, "[popovertarget]");
      if (button) {
        var target = W.document.getElementById(button.getAttribute("popovertarget") || "");
        if (target && kind(target) !== null) {
          var action = (button.getAttribute("popovertargetaction") || "toggle").toLowerCase();
          if (action === "show") show(target); else if (action === "hide") hide(target); else if (isOpen(target)) hide(target); else show(target);
          return;
        }
      }
      hideOthers(closestOf(t, "[popover]." + OPEN));
    }, true);
    W.document.addEventListener("keydown", function (e) { if (e.key === "Escape") hideOthers(null); }, true);
    installed.push("popover");
  }

  // ── the second batch (the API probe's list, 2026-10-16): small members modern bundles use ──
  // Blob.prototype.text / arrayBuffer, through FileReader
  if (W.Blob && lacks(W.Blob.prototype, "text")) {
    function readAs(blob, method) { return new W.Promise(function (resolve, reject) { var r = new W.FileReader(); r.onload = function () { resolve(r.result); }; r.onerror = function () { reject(r.error); }; r[method](blob); }); }
    W.Blob.prototype.text = function () { return readAs(this, "readAsText"); };
    W.Blob.prototype.arrayBuffer = function () { return readAs(this, "readAsArrayBuffer"); };
    installed.push("Blob.text/arrayBuffer");
  }
  // Response.json (static)
  if (W.Response && lacks(W.Response, "json")) {
    W.Response.json = function (data, init) { init = init || {}; var h = new W.Headers(init.headers || {}); if (!h.has("content-type")) h.set("content-type", "application/json"); return new W.Response(W.JSON.stringify(data), {status: init.status, statusText: init.statusText, headers: h}); };
    installed.push("Response.json");
  }
  // Promise.try
  if (W.Promise && lacks(W.Promise, "try")) {
    W.Promise.try = function (fn) { var args = W.Array.prototype.slice.call(arguments, 1); return new W.Promise(function (resolve, reject) { try { resolve(fn.apply(undefined, args)); } catch (e) { reject(e); } }); };
    installed.push("Promise.try");
  }
  // the Set methods of ES2025
  if (W.Set && lacks(W.Set.prototype, "union")) {
    var SP = W.Set.prototype;
    function toSet(o) { return o instanceof W.Set ? o : new W.Set(typeof o.keys === "function" ? o.keys() : o); }
    SP.union = function (o) { var r = new W.Set(this); toSet(o).forEach(function (v) { r.add(v); }); return r; };
    SP.intersection = function (o) { var s = toSet(o), r = new W.Set(); this.forEach(function (v) { if (s.has(v)) r.add(v); }); return r; };
    SP.difference = function (o) { var s = toSet(o), r = new W.Set(); this.forEach(function (v) { if (!s.has(v)) r.add(v); }); return r; };
    SP.symmetricDifference = function (o) { var s = toSet(o), r = new W.Set(); this.forEach(function (v) { if (!s.has(v)) r.add(v); }); s.forEach(function (v) { if (!this.has(v)) r.add(v); }, this); return r; };
    SP.isSubsetOf = function (o) { var s = toSet(o), ok = true; this.forEach(function (v) { if (!s.has(v)) ok = false; }); return ok; };
    SP.isSupersetOf = function (o) { var self = this, ok = true; toSet(o).forEach(function (v) { if (!self.has(v)) ok = false; }); return ok; };
    SP.isDisjointFrom = function (o) { var s = toSet(o), ok = true; this.forEach(function (v) { if (s.has(v)) ok = false; }); return ok; };
    installed.push("Set methods");
  }
  // the iterator helpers (map, filter, take, drop, flatMap, forEach, some, every, find, reduce,
  // toArray) on the shared %IteratorPrototype% every built-in iterator inherits
  try {
    // the PAGE's %IteratorPrototype% (an array made in the page's realm — a literal here would be
    // the sandbox's own, and the helpers went there in the third trace round)
    var IP = W.Object.getPrototypeOf(W.Object.getPrototypeOf(W.Array.prototype[W.Symbol.iterator].call(new W.Array())));
    // (not gated on a global Iterator: this engine still has old SpiderMonkey's legacy one,
    // unrelated to %IteratorPrototype% — such a guard skipped the helpers on the device)
    if (IP && lacks(IP, "map")) {
      function wrapIt(next, ret) { var it = W.Object.create(IP); it.next = next; it.return = function () { if (ret) ret(); return {value: undefined, done: true}; }; return it; }
      IP.map = function (f) { var src = this, i = 0; return wrapIt(function () { var r = src.next(); return r.done ? r : {value: f(r.value, i++), done: false}; }, function () { if (src.return) src.return(); }); };
      IP.filter = function (f) { var src = this, i = 0; return wrapIt(function () { for (;;) { var r = src.next(); if (r.done || f(r.value, i++)) return r; } }, function () { if (src.return) src.return(); }); };
      IP.take = function (n) { var src = this, left = n; return wrapIt(function () { if (left-- <= 0) { if (src.return) src.return(); return {value: undefined, done: true}; } return src.next(); }, function () { if (src.return) src.return(); }); };
      IP.drop = function (n) { var src = this, left = n; return wrapIt(function () { while (left > 0) { left--; var r = src.next(); if (r.done) return r; } return src.next(); }, function () { if (src.return) src.return(); }); };
      IP.flatMap = function (f) { var src = this, inner = null, i = 0; return wrapIt(function () { for (;;) { if (inner) { var r = inner.next(); if (!r.done) return r; inner = null; } var o = src.next(); if (o.done) return o; inner = f(o.value, i++)[W.Symbol.iterator](); } }, function () { if (src.return) src.return(); }); };
      IP.forEach = function (f) { var i = 0; for (;;) { var r = this.next(); if (r.done) return; f(r.value, i++); } };
      IP.some = function (f) { var i = 0; for (;;) { var r = this.next(); if (r.done) return false; if (f(r.value, i++)) { if (this.return) this.return(); return true; } } };
      IP.every = function (f) { var i = 0; for (;;) { var r = this.next(); if (r.done) return true; if (!f(r.value, i++)) { if (this.return) this.return(); return false; } } };
      IP.find = function (f) { var i = 0; for (;;) { var r = this.next(); if (r.done) return undefined; if (f(r.value, i++)) { if (this.return) this.return(); return r.value; } } };
      IP.reduce = function (f, init) { var acc = init, i = 0, has = arguments.length > 1; for (;;) { var r = this.next(); if (r.done) { if (!has) throw new W.TypeError("reduce of an empty iterator with no initial value"); return acc; } if (!has) { acc = r.value; has = true; i++; } else acc = f(acc, r.value, i++); } };
      IP.toArray = function () { var a = []; for (;;) { var r = this.next(); if (r.done) return a; a.push(r.value); } };
      installed.push("iterator helpers");
    }
  } catch (e) {}
  // async iteration of a ReadableStream (for await … of response.body)
  if (W.ReadableStream && W.Symbol.asyncIterator && lacks(W.ReadableStream.prototype, W.Symbol.asyncIterator)) {
    W.ReadableStream.prototype[W.Symbol.asyncIterator] = function () { var reader = this.getReader(); return {next: function () { return reader.read(); }, return: function () { reader.releaseLock(); return W.Promise.resolve({value: undefined, done: true}); }}; };
    W.ReadableStream.prototype.values = W.ReadableStream.prototype[W.Symbol.asyncIterator];
    installed.push("ReadableStream iteration");
  }
  // crypto.randomUUID (version 4, from getRandomValues)
  if (W.crypto && typeof W.crypto.getRandomValues === "function" && lacks(W.crypto, "randomUUID")) {
    W.crypto.randomUUID = function () { var b = W.crypto.getRandomValues(new W.Uint8Array(16)); b[6] = (b[6] & 0x0f) | 0x40; b[8] = (b[8] & 0x3f) | 0x80; var h = W.Array.prototype.map.call(b, function (x) { return (x + 256).toString(16).slice(1); }).join(""); return h.slice(0, 8) + "-" + h.slice(8, 12) + "-" + h.slice(12, 16) + "-" + h.slice(16, 20) + "-" + h.slice(20); };
    installed.push("crypto.randomUUID");
  }
  // scheduler.postTask / yield, on timers (no priorities)
  if (lacks(W, "scheduler")) {
    W.scheduler = {postTask: function (cb, opts) { var delay = (opts && opts.delay) || 0; return new W.Promise(function (resolve, reject) { W.setTimeout(function () { if (opts && opts.signal && opts.signal.aborted) { reject(opts.signal.reason); return; } try { resolve(cb()); } catch (e) { reject(e); } }, delay); }); }, yield: function () { return new W.Promise(function (resolve) { W.setTimeout(resolve, 0); }); }};
    installed.push("scheduler.postTask");
  }
  // HTMLVideoElement.requestVideoFrameCallback, on animation frames
  if (W.HTMLVideoElement && lacks(W.HTMLVideoElement.prototype, "requestVideoFrameCallback")) {
    W.HTMLVideoElement.prototype.requestVideoFrameCallback = function (cb) { var v = this; return W.requestAnimationFrame(function (now) { cb(now, {presentationTime: now, expectedDisplayTime: now, width: v.videoWidth, height: v.videoHeight, mediaTime: v.currentTime, presentedFrames: 0, processingDuration: 0}); }); };
    W.HTMLVideoElement.prototype.cancelVideoFrameCallback = function (h) { W.cancelAnimationFrame(h); };
    installed.push("requestVideoFrameCallback");
  }
  // CanvasRenderingContext2D.roundRect
  if (W.CanvasRenderingContext2D && lacks(W.CanvasRenderingContext2D.prototype, "roundRect")) {
    W.CanvasRenderingContext2D.prototype.roundRect = function (x, y, w, h, radii) {
      var r = radii === undefined ? [0] : (typeof radii === "number" ? [radii] : W.Array.prototype.slice.call(radii));
      var tl = r[0], tr = r.length > 1 ? r[1] : r[0], br = r.length > 2 ? r[2] : r[0], bl = r.length > 3 ? r[3] : (r.length > 1 ? r[1] : r[0]);
      this.moveTo(x + tl, y); this.lineTo(x + w - tr, y); this.arcTo(x + w, y, x + w, y + tr, tr); this.lineTo(x + w, y + h - br); this.arcTo(x + w, y + h, x + w - br, y + h, br);
      this.lineTo(x + bl, y + h); this.arcTo(x, y + h, x, y + h - bl, bl); this.lineTo(x, y + tl); this.arcTo(x, y, x + tl, y, tl); this.closePath();
    };
    installed.push("canvas.roundRect");
  }

  return installed;
})
`;

// Trace mode: the engine calls that can throw an XPCOM result to a page, wrapped so the throw is
// logged with its name and the page's own stack, then thrown on unchanged. __jihadTrace is the
// component's logger, exported into the sandbox only (the page never sees it).
const TRACE = String.raw`
(function (W) {
  "use strict";   // same reason: third trace round, 2026-10-16 — without it this was the sandbox global and the binding refused it
  function report(name, e) {
    var code = (e && typeof e.result === "number") ? " (0x" + (e.result >>> 0).toString(16) + ")" : "";
    var stack = ""; try { stack = new W.Error("trace").stack || ""; } catch (x) {}
    try { __jihadTrace(name + " threw " + String(e) + code + "\n" + stack); } catch (x) {}
  }
  // A function the page calls without a receiver (matchMedia(), structuredClone()) arrives with
  // this === undefined; the engine's method then wants its object back (first trace round,
  // 2026-10-16: the wrapper itself threw "called on an object that does not implement Window").
  function wrapMethod(obj, name, label) {
    if (!obj || typeof obj[name] !== "function") return;
    var orig = obj[name];
    obj[name] = function () { var self = (this === undefined || this === null) ? obj : this; try { return orig.apply(self, arguments); } catch (e) { report(label || name, e); throw e; } };
  }
  function wrapCtor(name) {
    var orig = W[name]; if (typeof orig !== "function") return;
    var wrapped = function () { try { return W.Reflect.construct(orig, arguments, new.target || orig); } catch (e) { report("new " + name, e); throw e; } };
    wrapped.prototype = orig.prototype;
    try { W.Object.getOwnPropertyNames(orig).forEach(function (k) { if (!(k in wrapped)) try { wrapped[k] = orig[k]; } catch (x) {} }); } catch (x) {}
    W[name] = wrapped;
  }
  function wrapGetter(obj, name, label) {
    var d = null, o = obj;
    while (o && !d) { d = W.Object.getOwnPropertyDescriptor(o, name); if (!d) o = W.Object.getPrototypeOf(o); }
    if (!d || !d.get) return;
    var get = d.get;
    W.Object.defineProperty(obj, name, {configurable: true, enumerable: d.enumerable, get: function () { try { return get.call(this); } catch (e) { report(label || name, e); throw e; } }, set: d.set});
  }
  // A promise-returning call: a rejection with an XPCOM result is logged too (the page's chain is
  // untouched — the original promise is returned; its own rejection handler, if any, still runs).
  function wrapAsync(obj, name, label) {
    if (!obj || typeof obj[name] !== "function") return;
    var orig = obj[name];
    obj[name] = function () {
      var self = (this === undefined || this === null) ? obj : this, stack = "";
      try { stack = new W.Error("trace").stack || ""; } catch (x) {}
      var r;
      try { r = orig.apply(self, arguments); } catch (e) { report(label || name, e); throw e; }
      if (r && typeof r.then === "function") {
        try { r.then(null, function (e) { if (e && (typeof e.result === "number" || /NS_ERROR/.test(String(e)))) { try { __jihadTrace((label || name) + " REJECTED with " + String(e) + "\n" + stack); } catch (x) {} } }); } catch (x) {}
      }
      return r;
    };
  }
  var X = W.XMLHttpRequest && W.XMLHttpRequest.prototype;
  wrapMethod(X, "open", "XMLHttpRequest.open"); wrapMethod(X, "send", "XMLHttpRequest.send"); wrapMethod(X, "setRequestHeader", "XMLHttpRequest.setRequestHeader");
  wrapMethod(X, "getAllResponseHeaders", "XMLHttpRequest.getAllResponseHeaders"); wrapMethod(X, "overrideMimeType", "XMLHttpRequest.overrideMimeType");
  wrapGetter(X, "responseText", "XMLHttpRequest.responseText"); wrapGetter(X, "response", "XMLHttpRequest.response");
  wrapCtor("WebSocket"); wrapCtor("BroadcastChannel"); wrapCtor("Notification"); wrapCtor("Worker"); wrapCtor("SharedWorker");
  wrapCtor("EventSource"); wrapCtor("MediaSource"); wrapCtor("AudioContext"); wrapCtor("PerformanceObserver"); wrapCtor("FileReader");
  wrapMethod(W.navigator, "sendBeacon", "navigator.sendBeacon");
  wrapGetter(W, "localStorage", "window.localStorage"); wrapGetter(W, "sessionStorage", "window.sessionStorage"); wrapGetter(W, "indexedDB", "window.indexedDB");
  if (W.Storage) { wrapMethod(W.Storage.prototype, "getItem", "Storage.getItem"); wrapMethod(W.Storage.prototype, "setItem", "Storage.setItem"); wrapMethod(W.Storage.prototype, "removeItem", "Storage.removeItem"); }
  if (W.IDBFactory) { wrapMethod(W.IDBFactory.prototype, "open", "indexedDB.open"); wrapMethod(W.IDBFactory.prototype, "deleteDatabase", "indexedDB.deleteDatabase"); }
  if (W.crypto && W.crypto.subtle) { ["digest", "importKey", "sign", "verify", "encrypt", "decrypt", "generateKey", "deriveBits"].forEach(function (m) { wrapMethod(W.crypto.subtle, m, "crypto.subtle." + m); }); }
  wrapMethod(W.crypto, "getRandomValues", "crypto.getRandomValues");
  wrapGetter(W.Document.prototype, "cookie", "document.cookie");
  wrapMethod(W, "matchMedia", "matchMedia"); wrapMethod(W, "structuredClone", "structuredClone"); wrapMethod(W, "requestIdleCallback", "requestIdleCallback");
  wrapMethod(W.history, "pushState", "history.pushState"); wrapMethod(W.history, "replaceState", "history.replaceState");
  wrapMethod(W.performance, "getEntriesByType", "performance.getEntriesByType"); wrapMethod(W.performance, "mark", "performance.mark"); wrapMethod(W.performance, "measure", "performance.measure");
  if (W.PerformanceObserver) wrapMethod(W.PerformanceObserver.prototype, "observe", "PerformanceObserver.observe");
  if (W.Notification) { try { wrapGetter(W.Notification, "permission", "Notification.permission"); } catch (e) {} wrapMethod(W.Notification, "requestPermission", "Notification.requestPermission"); }
  if (W.navigator.serviceWorker) wrapMethod(W.navigator.serviceWorker, "register", "serviceWorker.register");
  wrapMethod(W.URL, "createObjectURL", "URL.createObjectURL"); wrapMethod(W, "open", "window.open"); wrapMethod(W, "postMessage", "window.postMessage");
  if (W.Element) { wrapMethod(W.Element.prototype, "attachShadow", "Element.attachShadow"); wrapMethod(W.Element.prototype, "requestFullscreen", "Element.requestFullscreen"); }
  if (W.HTMLMediaElement) { wrapMethod(W.HTMLMediaElement.prototype, "play", "HTMLMediaElement.play"); wrapMethod(W.HTMLMediaElement.prototype, "canPlayType", "HTMLMediaElement.canPlayType"); }
  if (W.customElements) wrapMethod(W.customElements, "define", "customElements.define");
  wrapMethod(W.document, "execCommand", "document.execCommand");
  // promise-returning calls (second trace pass, 2026-10-16: Vimeo's five throws had no trace line)
  wrapAsync(W, "fetch", "fetch"); wrapAsync(W, "createImageBitmap", "createImageBitmap");
  if (W.crypto && W.crypto.subtle) { ["digest", "importKey", "exportKey", "sign", "verify", "encrypt", "decrypt", "generateKey", "deriveBits", "deriveKey", "wrapKey", "unwrapKey"].forEach(function (m) { wrapAsync(W.crypto.subtle, m, "crypto.subtle." + m); }); }
  if (W.caches) { ["open", "match", "has", "keys", "delete"].forEach(function (m) { wrapAsync(W.caches, m, "caches." + m); }); }
  if (W.navigator.storage) { ["estimate", "persist", "persisted", "getDirectory"].forEach(function (m) { wrapAsync(W.navigator.storage, m, "navigator.storage." + m); }); }
  if (W.navigator.permissions) wrapAsync(W.navigator.permissions, "query", "navigator.permissions.query");
  if (W.navigator.mediaDevices) { ["enumerateDevices", "getUserMedia"].forEach(function (m) { wrapAsync(W.navigator.mediaDevices, m, "mediaDevices." + m); }); }
  if (W.navigator.locks) wrapAsync(W.navigator.locks, "request", "navigator.locks.request");
  if (W.navigator.clipboard) { ["readText", "writeText", "read", "write"].forEach(function (m) { wrapAsync(W.navigator.clipboard, m, "clipboard." + m); }); }
  wrapAsync(W.navigator, "getBattery", "navigator.getBattery"); wrapAsync(W.navigator, "share", "navigator.share"); wrapAsync(W.navigator, "requestMediaKeySystemAccess", "requestMediaKeySystemAccess");
  if (W.document.fonts) { wrapAsync(W.document.fonts, "load", "document.fonts.load"); }
  wrapAsync(W.document, "requestStorageAccess", "document.requestStorageAccess"); wrapAsync(W.document, "hasStorageAccess", "document.hasStorageAccess");
  if (W.HTMLMediaElement) wrapAsync(W.HTMLMediaElement.prototype, "play", "HTMLMediaElement.play (promise)");
  if (W.Response) { ["json", "text", "arrayBuffer", "blob", "formData"].forEach(function (m) { wrapAsync(W.Response.prototype, m, "Response." + m); }); }
  if (W.Blob) { ["text", "arrayBuffer"].forEach(function (m) { wrapAsync(W.Blob.prototype, m, "Blob." + m); }); }
  if (W.AudioContext) wrapAsync(W.AudioContext.prototype, "decodeAudioData", "decodeAudioData");
  if (W.Notification) wrapAsync(W.Notification, "requestPermission", "Notification.requestPermission (promise)");
  if (W.ServiceWorkerContainer) wrapAsync(W.ServiceWorkerContainer.prototype, "register", "serviceWorker.register (promise)");
  if (W.IDBFactory) wrapMethod(W.IDBFactory.prototype, "databases", "indexedDB.databases");
  // getters on the navigator, window and document that an engine may refuse
  ["connection", "mediaDevices", "permissions", "storage", "credentials", "locks", "geolocation", "wakeLock", "userAgentData", "serviceWorker", "mediaSession", "presentation", "bluetooth", "usb", "hid", "xr", "gpu", "ink", "virtualKeyboard", "windowControlsOverlay", "scheduling", "login", "keyboard", "contacts", "share", "plugins", "mimeTypes", "doNotTrack", "globalPrivacyControl", "deviceMemory", "hardwareConcurrency", "maxTouchPoints", "onLine", "language", "languages", "cookieEnabled", "webdriver", "pdfViewerEnabled"].forEach(function (g) { try { wrapGetter(W.Navigator.prototype, g, "navigator." + g); } catch (e) {} });
  ["caches", "speechSynthesis", "visualViewport", "navigation", "scheduler", "crypto", "indexedDB", "localStorage", "sessionStorage", "screen", "devicePixelRatio", "performance", "customElements", "trustedTypes", "launchQueue", "cookieStore", "documentPictureInPicture", "external", "applicationCache"].forEach(function (g) { try { wrapGetter(W.Window.prototype, g, "window." + g); } catch (e) {} });
  ["fonts", "featurePolicy", "permissionsPolicy", "visibilityState", "hidden", "referrer", "domain", "timeline", "pictureInPictureEnabled", "fullscreenEnabled", "adoptedStyleSheets"].forEach(function (g) { try { wrapGetter(W.Document.prototype, g, "document." + g); } catch (e) {} });
  if (W.Screen) { ["orientation", "colorDepth", "pixelDepth", "availWidth", "availHeight", "isExtended"].forEach(function (g) { try { wrapGetter(W.Screen.prototype, g, "screen." + g); } catch (e) {} }); }
})
`;

// ── The page's console, for the hosts named in jihad.compat.consoleHosts (T-721, cavekit-modern-web.md R2) ──
//
// WHY: the daemon's console bridge (EngineHost.cpp, JihadConsoleListener) prints our chrome's lines only. A page's errors
// are the site's business and could echo page data into the persistent log (F-163), so when YouTube's player said
// "Something went wrong" on its live streams (t697 yt14, yt15) the reason it wrote to its console was thrown away.
// This bridge is opt-in by host (a comma list, empty by default: never on unless named; a name takes its subdomains
// too) and writes, for a page whose TOP document is on a named host: its console.error, console.warn and failed
// console.assert calls (the console API's "console-api-log-event"), the engine's errors and warnings for the page and
// its uncaught exceptions (an nsIScriptError with the page's inner window; the style sheets' parse warnings left out:
// hundreds a page, they would take the whole bound), and its media pipeline (_watchMedia). Emptied at run time, it
// stops at once, the pages already loaded included.
//
// PRIVACY (render/goanna/JihadLogUri.h, cavekit-email-phone-links.md R7's log rule, tighter), the page's words only
// (the engine's own numbers and states are written as they are): every address is cut to its scheme and host, what
// follows the host written as its length ("https://host/<57 bytes>"), a user:password@ as its length, an escaped
// "https:\/\/" the same; a mailto:, tel:, sms:, data: or javascript: address is its scheme and its length; a query
// (?a=b) anywhere, and a run of a=b&c=d pairs without one, is its length; an ip= or ip/ value, an IPv4 or IPv6
// address, an email address (also with its @ written %40 or %2540, also with letters past ASCII) and a run of seven
// digits or more (spaces, dots, dashes, + and parentheses between: a phone number) are their lengths. A script's
// source is its scheme and host and its path's length, its last segment kept only when it is a .js file's name that
// holds nothing like a person's (no @, no run of seven digits): an inline script's source is the page's own address
// (a channel's /@name). Control characters become spaces (a page's newline must not write a line of its own into the
// log a finger script reads). A line is at most 300 bytes with its "compat: " (cut with "..."); at most 50 console
// lines and, a budget of their own, 30 media lines are written in 10 s, then one line each says how many were not.
// (No lookbehind, named group or \p in these expressions: the engine's SpiderMonkey is ES2017's.)
const PAGE_LINE_BYTES = 300, PAGE_WINDOW_MS = 10000;
const PAGE_BUDGET = {console: 50, media: 30};
const PAGE_OPAQUE_RE = /\b(mailto|tel|sms|data|javascript):([^\s"'<>`]+)/gi;
const PAGE_ADDR_RE = /([a-z][a-z0-9+.-]*:)?(\/\/|\\\/\\\/)([^\s\/\\?#"'<>`]*)([^\s"'<>`]*)/gi;
const PAGE_QUERY_RE = /\?[^\s"'<>`]*=[^\s"'<>`]*/g;
const PAGE_PAIRS_RE = /[a-z0-9_.-]+=[^\s&\\"'<>`]*(?:(?:&amp;|&|\\u0026)[a-z0-9_.-]+=[^\s&\\"'<>`]*)+/gi;
const PAGE_IP_PARAM_RE = /(^|[^a-z0-9])(ip[=\/])([^\s&\/\\"'<>`]+)/gi;
const PAGE_EMAIL_RE = /[a-z0-9._%+\u00a0-\uffff-]+(?:@|%40|%2540)[a-z0-9\u00a0-\uffff-]+(?:\.[a-z0-9\u00a0-\uffff-]+)+/gi;
const PAGE_IPV4_RE = /\b(?:\d{1,3}\.){3}\d{1,3}\b/g;
const PAGE_IPV6_RE = /(^|[^0-9a-z:.%])((?:[0-9a-f]{0,4}:){2,7}[0-9a-f]{0,4}(?:%[0-9a-z]+)?)(?![0-9a-z:])/gi;
const PAGE_DIGITS_RE = /\+?\(?\d(?:[ \t.()+-]{0,2}\d){6,}\)?/g;

// UTF-8 bytes of a string (a lone surrogate is written as U+FFFD, three bytes)
function utf8Len(s) {
  let n = 0;
  for (let i = 0; i < s.length; i++) {
    let c = s.charCodeAt(i);
    if (c < 0x80) n += 1;
    else if (c < 0x800) n += 2;
    else if (c >= 0xd800 && c < 0xdc00 && i + 1 < s.length && (s.charCodeAt(i + 1) & 0xfc00) === 0xdc00) { n += 4; i++; }
    else n += 3;
  }
  return n;
}
// at most MAX bytes: cut on a character's edge and "..." put after
function cutBytes(s, max) {
  if (utf8Len(s) <= max) return s;
  let n = 0, i = 0;
  while (i < s.length) {
    let c = s.charCodeAt(i), b = 3, w = 1;
    if (c < 0x80) b = 1;
    else if (c < 0x800) b = 2;
    else if (c >= 0xd800 && c < 0xdc00 && i + 1 < s.length && (s.charCodeAt(i + 1) & 0xfc00) === 0xdc00) { b = 4; w = 2; }
    if (n + b > max - 3) break;
    n += b; i += w;
  }
  return s.slice(0, i) + "...";
}
// at most N characters, cut at a space so that no address is cut in two and half of it kept (the scrub reads whole
// addresses); a text with no space in its first N characters is dropped
function cutAtSpace(s, n) {
  if (s.length <= n) return s;
  s = s.slice(0, n);
  let sp = s.search(/\s\S*$/);
  return (sp > 0 ? s.slice(0, sp) : "") + " ...";
}
function oneLine(s) { return String(s).replace(/[\u0000-\u001f\u007f-\u009f\u2028\u2029]+/g, " "); }
function lenOf(s) { return "<" + utf8Len(s) + " bytes>"; }
// IPv4 and IPv6 addresses to their lengths (an IPv6 candidate is one with "::" and a hex digit, or of six groups or
// more: a time's 12:34:56 and a C++ name's a::B are not)
function ipScrub(s) {
  return s.replace(PAGE_IPV4_RE, a => lenOf(a))
    .replace(PAGE_IPV6_RE, (a, pre, c) => ((/::/.test(c) && /[0-9a-f]/i.test(c)) || c.split(":").length >= 6) ? pre + lenOf(c) : a);
}
// a page's words as the log may hold them (the rules above)
function scrubText(s) {
  return ipScrub(String(s)
    .replace(PAGE_OPAQUE_RE, (a, k, v) => k.toLowerCase() + ":" + lenOf(v))
    .replace(PAGE_ADDR_RE, (a, scheme, sep, auth, rest) => {
      if (!scheme && !auth) return a;
      let at = auth.lastIndexOf("@");
      if (at >= 0) auth = lenOf(auth.slice(0, at)) + "@" + auth.slice(at + 1);
      let lead = rest.slice(0, rest.charAt(0) === "\\" ? 2 : 1);
      return (scheme || "") + sep + auth + (rest ? lead + (rest.length > lead.length ? lenOf(rest.slice(lead.length)) : "") : "");
    })
    .replace(PAGE_QUERY_RE, a => "?" + lenOf(a.slice(1)))
    .replace(PAGE_PAIRS_RE, a => lenOf(a))
    .replace(PAGE_IP_PARAM_RE, (a, pre, k, v) => pre + k + lenOf(v))
    .replace(PAGE_EMAIL_RE, a => lenOf(a)))
    .replace(PAGE_DIGITS_RE, a => lenOf(a));
}
// something of a person's in a name: an @ (or %40), or a run of seven digits
function personLike(s) { return /@|%40/i.test(s) || /\d(?:[ .()+-]{0,2}\d){6,}/.test(s); }
// a script's source as the log may hold it: its scheme and host, its path's length, and the last segment when it is a
// .js file's name with nothing of a person's in it; our own sandboxes' names (jihad-web-compat.js) as they are
function srcName(s) {
  s = oneLine(s || "").trim();
  if (!s) return "";
  let k = /^(mailto|tel|sms|data|javascript):/i.exec(s);
  if (k) return k[1].toLowerCase() + ":" + lenOf(s.slice(k[0].length));
  let m = /^((?:blob:)?[a-z][a-z0-9+.-]*:\/\/)([^\/?#\s]*)(\S*)/i.exec(s);
  if (!m) return /^[a-z0-9_.-]{1,60}\.js$/i.test(s) && !personLike(s) ? s : lenOf(s);
  let host = ipScrub(m[2].slice(m[2].lastIndexOf("@") + 1)), path = m[3].replace(/[?#].*$/, "");
  if (path === "" || path === "/") return m[1] + host + path;
  let cut = path.lastIndexOf("/"), last = path.slice(cut + 1);
  if (/^[^\/]{1,80}\.js$/i.test(last) && !personLike(last))
    return m[1] + host + (cut > 0 ? "/" + lenOf(path.slice(1, cut)) : "") + "/" + last;
  return m[1] + host + "/" + lenOf(path.slice(1));
}
function srcWhere(src, line, col) { let s = srcName(src); return s ? s + ":" + (line >>> 0) + ":" + (col >>> 0) : "-"; }
// an error as text, read through the Xray only (the binding's getters or an Error's own data, never the page's code)
function errText(e) {
  try {
    if (e === null || e === undefined) return "";
    if (typeof e !== "object" && typeof e !== "function") return String(e);
    let n = e.name, m = e.message;
    return (typeof n === "string" && n ? n : "Error") + (typeof m === "string" ? ": " + m : "");
  } catch (x) { return "?"; }
}
// a console call's argument as text, never running the page's own code: a string as it is, an error's name and message
// through the Xray, any other object as its class
function argText(a) {
  try {
    if (a === null) return "null";
    let t = typeof a;
    if (t === "string") return cutAtSpace(a, 1500);
    if (t !== "object" && t !== "function") return String(a);
    if (typeof a.message === "string") return errText(a);
    return Object.prototype.toString.call(a);
  } catch (e) { return "[?]"; }
}
function secs(x) { return typeof x === "number" && isFinite(x) ? x.toFixed(1) : String(x); }
function rangesOf(tr) {
  try { let a = []; for (let i = 0; i < tr.length && i < 4; i++) a.push(tr.start(i).toFixed(1) + "-" + tr.end(i).toFixed(1)); return a.join(" ") || "none"; }
  catch (e) { return "?"; }
}
function bufferedOf(sb) { try { return rangesOf(sb.buffered); } catch (e) { return "?"; } }
// an object's class as the engine made it (a DOM object's interface: "SourceBuffer"), read from the object itself and not
// from anything a page can redefine (its toString, its Symbol.toStringTag)
function classOf(o) { try { return Cu.getClassName(o, true); } catch (e) { return "?"; } }

const PageLog = {
  used: {console: 0, media: 0}, dropped: {console: 0, media: 0}, timer: null, queue: [], pending: false,
  // one line for a page of a named host. BUCKET: "console" or "media", each with its budget (a burst of the player's
  // console must not take the element's error and its decoder lines). KIND: exception, error, warning, console.error,
  // media … WHERE: the script's source, line and column, or "". PARTS: the page's words as a string, or [text, page]
  // pairs, PAGE false for the engine's own (numbers, states, the decoder's dump: as they are; the digit rule would take
  // the buffered ranges) and true for the page's (scrubbed)
  line: function (bucket, host, kind, where, parts) {
    if (!this.timer) this.timer = setTimeout(() => this.windowEnd(), PAGE_WINDOW_MS);
    if (this.used[bucket] >= PAGE_BUDGET[bucket]) { this.dropped[bucket]++; return; }
    this.used[bucket]++;
    if (!Array.isArray(parts)) parts = [[parts, true]];
    // a long text cut before the scrub (its cost) at a space, so that no address is cut in two and half of it kept
    let text = parts.map(p => p[1] ? scrubText(cutAtSpace(String(p[0]), 1500)) : String(p[0])).join("");
    this.emit(cutBytes(oneLine("page [" + host + "] " + kind + (where ? " " + where : "") + " " + text), PAGE_LINE_BYTES - 8));
  },
  windowEnd: function () {
    this.timer = null;
    for (let b of ["console", "media"]) {
      if (this.dropped[b]) this.emit("page: " + this.dropped[b] + " more " + b + " line(s) in the last 10 s not written (the bound: " + PAGE_BUDGET[b] + " a 10 s)");
      this.used[b] = 0; this.dropped[b] = 0;
    }
  },
  // written after the call that made the line: the console service refuses a line logged by a listener while it
  // delivers a message (nsConsoleService's reentrancy check drops it), and the console listener is where most come from
  emit: function (s) {
    this.queue.push(s);
    if (this.pending) return;
    this.pending = true;
    setTimeout(() => { this.pending = false; let q = this.queue; this.queue = []; for (let x of q) log(x); }, 0);
  }
};

// The media pipeline's throws that only the page's own caller sees (T-721): an append the engine refused
// (QuotaExceededError: the buffer full and nothing evictable; InvalidStateError: after an error), a type addSourceBuffer
// refused, and the player's own endOfStream (its "decode" or "network" is a player giving up); each new SourceBuffer is
// named with its type. The page sees what it saw before: the original is called first with the page's own `this` and
// arguments, its result or its throw handed back unchanged; then `out(kind, this, result or error, first argument)`,
// the component's, inside a try (a cross-origin `this` makes it throw), builds the text from the objects through its
// Xrays (no page getter, no page toString). Each wrapper is a method (no prototype, not a constructor) with the
// original's name and length.
const MEDIA_WATCH = String.raw`
(function (W, out) {
  "use strict";
  var SB = W.SourceBuffer && W.SourceBuffer.prototype, MS = W.MediaSource && W.MediaSource.prototype, done = [];
  function like(fn, orig) {
    try { Object.defineProperty(fn, "name", {value: orig.name, configurable: true}); } catch (x) {}
    try { Object.defineProperty(fn, "length", {value: orig.length, configurable: true}); } catch (x) {}
    return fn;
  }
  if (SB && typeof SB.appendBuffer === "function") {
    var append = SB.appendBuffer;
    SB.appendBuffer = like({ appendBuffer() {
      try { return append.apply(this, arguments); }
      catch (e) { try { out("append-threw", this, e, arguments[0]); } catch (x) {} throw e; }
    } }.appendBuffer, append);
    done.push("appendBuffer");
  }
  if (MS && typeof MS.addSourceBuffer === "function") {
    var add = MS.addSourceBuffer;
    MS.addSourceBuffer = like({ addSourceBuffer() {
      var sb;
      try { sb = add.apply(this, arguments); }
      catch (e) { try { out("add-threw", this, e, arguments[0]); } catch (x) {} throw e; }
      try { out("add", this, sb, arguments[0]); } catch (x) {}
      return sb;
    } }.addSourceBuffer, add);
    done.push("addSourceBuffer");
  }
  if (MS && typeof MS.endOfStream === "function") {
    var eos = MS.endOfStream;
    MS.endOfStream = like({ endOfStream() {
      var r;
      try { r = eos.apply(this, arguments); }
      catch (e) { try { out("end-threw", this, e, arguments[0]); } catch (x) {} throw e; }
      try { out("end", this, null, arguments[0]); } catch (x) {}
      return r;
    } }.endOfStream, eos);
    done.push("endOfStream");
  }
  return done;
})`;

function JihadWebCompat() {
  this.wrappedJSObject = this;
  this._enabled = boolPref(PREF_ENABLED, true);
  this._trace = boolPref(PREF_TRACE, false);
  this._probe = charPref(PREF_PROBE, "");
  this._ytLite = boolPref(PREF_YT_LITE, true);
  this._ytStop = boolPref(PREF_YT_STOP, true);
  this._activity = boolPref(PREF_ACTIVITY, false);
  this._hosts = hostList(charPref(PREF_CONSOLE_HOSTS, ""));   // T-721: the page console's hosts (none: off)
  this._pageConsole = null;             // the console listener while a host is named
  this._mediaSources = 0;               // the media watch's MediaSource numbers, in the order first seen
  this._msNumbers = new WeakMap();      // a MediaSource → its number
  this._sbNames = new WeakMap();        // a SourceBuffer → "MediaSource N SourceBuffer K"
  this._documents = 0;
  this._installed = new Map();          // shim name → documents it was installed in
  this._tops = [];                      // the live top documents' windows (weak) and hosts, for a probe on demand
  this._sheet = null;
  try { Services.prefs.addObserver("jihad.compat.", this, false); } catch (e) {}
  try { Services.prefs.addObserver("jihad.youtube.", this, false); } catch (e) {}
  try { Services.obs.addObserver(this, "document-element-inserted", false); } catch (e) {}
  this._registerSheet();
  this._consoleSync(false);
  let self = this;
  // (the daemon's console bridge is installed after this component is made: a line logged now would reach no one)
  setTimeout(function () {
    log("ready: shims " + (self._enabled ? "on" : "off") + (self._trace ? ", trace on" : ""));
    if (self._pageConsole) self._consoleSync(true);
  }, 4000);
}

// "a.com, B.org." → ["a.com", "b.org"]: a host name's letters, digits, dots and hyphens, nothing else
function hostList(s) {
  return String(s || "").split(",").map(h => h.trim().toLowerCase().replace(/^\.+|\.+$/g, "")).filter(h => /^[a-z0-9.-]+$/.test(h));
}
function isMedia(t) {
  try { return !!t && (t.localName === "video" || t.localName === "audio") && t.namespaceURI === "http://www.w3.org/1999/xhtml"; }
  catch (e) { return false; }
}

JihadWebCompat.prototype = {
  classID: Components.ID("{5a1c7e2d-9b3f-4c6e-8d21-7f0a4b9c2e13}"),
  QueryInterface: XPCOMUtils.generateQI([Ci.nsIObserver, Ci.nsISupportsWeakReference]),

  _registerSheet: function () {
    try {
      let sss = Cc["@mozilla.org/content/style-sheet-service;1"].getService(Ci.nsIStyleSheetService);
      let uri = Services.io.newURI("data:text/css;charset=utf-8," + encodeURIComponent(AGENT_CSS), null, null);
      if (!sss.sheetRegistered(uri, sss.AGENT_SHEET)) sss.loadAndRegisterSheet(uri, sss.AGENT_SHEET);
      this._sheet = uri;
    } catch (e) { log("agent sheet not registered: " + e); }
  },

  observe: function (subject, topic, data) {
    if (topic === "nsPref:changed") {
      if (data === PREF_ENABLED) this._enabled = boolPref(PREF_ENABLED, true);
      else if (data === PREF_TRACE) this._trace = boolPref(PREF_TRACE, false);
      else if (data === PREF_PROBE) {
        this._probe = charPref(PREF_PROBE, "");
        // on demand: a new probe runs at once in every live top document — the device's set-prefs or the inject
        // channel's `setpref s jihad.compat.probe <base64>`. The inject channel's javascript: URL is refused without a
        // word by a page's Content-Security-Policy (YouTube's, 2026-11-08); this sandbox is not. In trace mode in every
        // top document; with trace off in those on a host jihad.compat.consoleHosts names (T-721: the page console's
        // own diagnosis, its answer scrubbed and bounded as the page console's lines are)
        if (this._probe) {
          this._tops = this._tops.filter(t => liveTop(t.ref));
          for (let t of this._tops) { let w = liveTop(t.ref); if (w && (this._trace || this._named(t.host))) this._runProbe(w, t.host); }
        }
      }
      else if (data === PREF_YT_LITE) this._ytLite = boolPref(PREF_YT_LITE, true);
      else if (data === PREF_YT_STOP) this._ytStop = boolPref(PREF_YT_STOP, true);
      else if (data === PREF_ACTIVITY) this._activity = boolPref(PREF_ACTIVITY, false);
      else if (data === PREF_CONSOLE_HOSTS) {
        let was = this._hosts.join(",");
        this._hosts = hostList(charPref(PREF_CONSOLE_HOSTS, ""));
        if (this._hosts.join(",") !== was) this._consoleSync(true);
      }
      return;
    }
    if (topic === "document-element-inserted") this._onDocument(subject);
    else if (topic === "console-api-log-event") { try { this._onConsoleApi(subject); } catch (e) {} }
  },

  // ── the page console (T-721; PageLog above has the rules) ──
  // On while jihad.compat.consoleHosts names a host: the console service's listener (the engine's errors, warnings and
  // uncaught exceptions) and the console API's observer (console.error and the like). SAY: write that it is on or off.
  _consoleSync: function (say) {
    let want = this._hosts.length > 0, self = this;
    if (want && !this._pageConsole) {
      this._pageConsole = {
        observe: function (m) { try { self._onConsoleMessage(m); } catch (e) {} },
        QueryInterface: XPCOMUtils.generateQI([Ci.nsIConsoleListener])
      };
      try { Services.console.registerListener(this._pageConsole); } catch (e) { log("page console: no console service: " + e); }
      try { Services.obs.addObserver(this, "console-api-log-event", false); } catch (e) { log("page console: no console API events: " + e); }
    } else if (!want && this._pageConsole) {
      try { Services.console.unregisterListener(this._pageConsole); } catch (e) {}
      try { Services.obs.removeObserver(this, "console-api-log-event"); } catch (e) {}
      this._pageConsole = null;
    }
    if (say) log(want ? "page console on for " + this._hosts.join(", ") + " (a line at most " + PAGE_LINE_BYTES + " bytes, at most " +
                        PAGE_BUDGET.console + " console and " + PAGE_BUDGET.media + " media lines a 10 s, an address cut to its host)"
                      : "page console off");
  },

  // whether host H is one jihad.compat.consoleHosts names now (itself or a subdomain)
  _named: function (h) {
    h = String(h || "").toLowerCase();
    return !!h && this._hosts.some(d => h === d || h.endsWith("." + d));
  },
  // the named host of the top document of window W, or null (not a named host, not http or https, or gone)
  _listedHostOf: function (w) {
    try {
      let uri = w.top.document.documentURIObject;
      if (!uri || (uri.scheme !== "http" && uri.scheme !== "https")) return null;
      let h = uri.asciiHost.toLowerCase();
      return this._named(h) ? h : null;
    } catch (e) { return null; }
  },
  _listedHostOfInner: function (id) {
    if (!(id > 0) || !this._hosts.length) return null;
    let w = null;
    try { w = Services.wm.getCurrentInnerWindowWithId(id); } catch (e) { return null; }
    return w ? this._listedHostOf(w) : null;
  },

  // the console service's message: an engine error or warning, or an uncaught exception, of a named host's page
  _onConsoleMessage: function (m) {
    if (!(m instanceof Ci.nsIScriptError)) return;          // a plain message is the browser's own (these lines among them)
    let flags = m.flags, cat = m.category || "";
    if (flags & Ci.nsIScriptError.infoFlag) return;
    if (/^CSS/.test(cat)) return;                            // the style sheets' parse warnings (see above)
    let host = this._listedHostOfInner(m.innerWindowID);
    if (!host) return;
    let kind = (flags & Ci.nsIScriptError.exceptionFlag) ? "exception" : (flags & Ci.nsIScriptError.warningFlag) ? "warning" : "error";
    if (cat && cat !== "content javascript") kind += " (" + oneLine(cat).slice(0, 40) + ")";
    PageLog.line("console", host, kind, srcWhere(m.sourceName, m.lineNumber, m.columnNumber), m.errorMessage);
  },

  // the console API's call: console.error, console.warn, a failed console.assert, console.exception
  _onConsoleApi: function (subject) {
    let ev = subject && (subject.wrappedJSObject || subject);
    if (!ev) return;
    let level = String(ev.level || "");
    if (level !== "error" && level !== "warn" && level !== "assert" && level !== "exception") return;
    let host = this._listedHostOfInner(Number(ev.innerID));
    if (!host) return;
    let args = ev.arguments || [], parts = [];
    for (let i = 0; i < args.length && i < 8; i++) parts.push(argText(args[i]));
    PageLog.line("console", host, "console." + level, srcWhere(ev.filename, ev.lineNumber, ev.columnNumber), parts.join(" "));
  },

  // ── the media pipeline of a named host's page (T-721) ──
  // What the engine gives chrome: the element's error (MediaError's code and message) and, ChromeOnly, the MediaSource
  // behind an element (mozMediaSourceObject) and the decoder's state (mozDebugReaderData: the decoders, frames decoded,
  // the demuxer's buffers). From the MediaSource: its sourceopen, sourceended and sourceclose with its readyState, and
  // each SourceBuffer's "error" (an append the engine could not parse or decode). What only the page's caller sees (an
  // append or addSourceBuffer that threw, the player's endOfStream) comes from MEDIA_WATCH in the page. Every line asks
  // first whether the host is still named: the pref emptied stops the pages already loaded too.
  _watchMedia: function (win, host, sandbox, raw) {
    let self = this;
    let say = parts => { if (self._named(host)) PageLog.line("media", host, "media", "", parts); };
    let out = Cu.exportFunction(function (kind, target, extra, arg) {
      if (!self._named(host)) return;
      try {
        // the first argument: a string is the page's (scrubbed); anything else is named by its type only
        let a = typeof arg === "string" ? [arg, true] : [arg === undefined ? "" : "[" + typeof arg + "]", false];
        let msName = () => classOf(target) === "MediaSource" ? "MediaSource " + self._hookMediaSource(target, say, "") : "(not a MediaSource)";
        if (kind === "append-threw") {
          let name = classOf(target) === "SourceBuffer" ? self._sbName(target, null, say) : "(not a SourceBuffer)";
          let n = "?"; try { let b = arg && arg.byteLength; if (typeof b === "number") n = String(b); } catch (x) {}
          say([[name + " appendBuffer threw ", false], [errText(extra), true], [" (" + n + " bytes; buffered " + bufferedOf(target) + ")", false]]);
        } else if (kind === "add") {
          let name = classOf(extra) === "SourceBuffer" && classOf(target) === "MediaSource" ? self._sbName(extra, target, say) : "(not a SourceBuffer)";
          say([[name + " made by addSourceBuffer(", false], a, [")", false]]);
        } else if (kind === "add-threw") {
          say([[msName() + " addSourceBuffer(", false], a, [") threw ", false], [errText(extra), true]]);
        } else if (kind === "end") {
          say([[msName() + " endOfStream(", false], a, [") called: readyState now " + target.readyState, false]]);
        } else if (kind === "end-threw") {
          say([[msName() + " endOfStream(", false], a, [") threw ", false], [errText(extra), true]]);
        }
      } catch (e) {}
    }, sandbox);
    Cu.evalInSandbox(MEDIA_WATCH, sandbox, "latest", "jihad-web-compat-media.js", 1)(raw, out);
    // capture on the window: a media element's events do not bubble; the window's capture sees them first
    win.addEventListener("loadstart", function (ev) {
      try { let t = ev.target; if (self._named(host) && isMedia(t) && t.mozMediaSourceObject) self._hookMediaSource(t.mozMediaSourceObject, say, t.localName); } catch (e) {}
    }, true);
    win.addEventListener("error", function (ev) { try { if (self._named(host)) self._mediaError(ev.target, say); } catch (e) {} }, true);
  },

  // MS's number; the first time, its state changes and its SourceBuffers' errors watched (ON: the element's name)
  _hookMediaSource: function (ms, say, on) {
    let n = this._msNumbers.get(ms);
    if (n) return n;
    n = ++this._mediaSources;
    this._msNumbers.set(ms, n);
    let self = this, state = type => function () {
      try { say([["MediaSource " + n + " " + type + ": readyState " + ms.readyState + ", duration " + secs(ms.duration) + ", " + ms.sourceBuffers.length + " SourceBuffer(s)", false]]); } catch (e) {}
    };
    for (let type of ["sourceopen", "sourceended", "sourceclose"]) ms.addEventListener(type, state(type), false);
    let list = ms.sourceBuffers;
    let all = function () { try { for (let i = 0; i < list.length; i++) self._sbName(list[i], ms, say); } catch (e) {} };
    list.addEventListener("addsourcebuffer", all, false);
    all();
    if (on) say([["MediaSource " + n + " on a <" + on + ">: readyState " + ms.readyState, false]]);
    return n;
  },

  // "MediaSource N SourceBuffer K" for SB (K its place in MS's list); the first time, its "error" watched
  _sbName: function (sb, ms, say) {
    let name = this._sbNames.get(sb);
    if (name) return name;
    let n = ms ? this._hookMediaSource(ms, say, "") : "?", k = "?";
    try { let list = ms.sourceBuffers; for (let i = 0; i < list.length; i++) if (list[i] === sb) { k = i; break; } } catch (e) {}
    name = "MediaSource " + n + " SourceBuffer " + k;
    this._sbNames.set(sb, name);
    sb.addEventListener("error", function () {
      try { say([[name + " error: an append the engine could not use (buffered " + bufferedOf(sb) + (ms ? ", readyState " + ms.readyState : "") + ")", false]]); } catch (e) {}
    }, false);
    return name;
  },

  // a media element's error: its code and message, where it stood, and the decoder's state as the engine dumps it
  _mediaError: function (t, say) {
    if (!isMedia(t)) return;
    let e = t.error;
    if (!e) return;                       // an error event with no error: a <source> child's (the element tries the next)
    const NAMES = {1: "MEDIA_ERR_ABORTED", 2: "MEDIA_ERR_NETWORK", 3: "MEDIA_ERR_DECODE", 4: "MEDIA_ERR_SRC_NOT_SUPPORTED"};
    let ms = null; try { ms = t.mozMediaSourceObject; } catch (x) {}
    let msn = ms ? ", MediaSource " + this._hookMediaSource(ms, say, "") + " " + ms.readyState : "";
    // (a space after each address: a character next to it, a parenthesis or a comma, would be counted into its length)
    say([["<" + t.localName + "> error " + e.code + " " + (NAMES[e.code] || "?") + ", readyState " + t.readyState + ", networkState " +
          t.networkState + ", at " + secs(t.currentTime) + " s" + msn + " | message ", false], [e.message || "none", true],
         [" | src ", false], [t.currentSrc, true]]);
    let d = ""; try { d = String(t.mozDebugReaderData || ""); } catch (x) {}
    let lines = d.split("\n").map(s => s.trim()).filter(Boolean);
    if (!lines.length) say([["reader: none (the element has no decoder now)", false]]);
    for (let l of lines.slice(0, 16)) say([["reader: " + l, false]]);
  },

  _onDocument: function (doc) {
    if (!this._enabled && !this._trace && !this._activity && !this._hosts.length) return;
    let uri = null, win = null;
    try { uri = doc.documentURIObject; win = doc.defaultView; } catch (e) { return; }
    if (!uri || !win || (uri.scheme !== "http" && uri.scheme !== "https")) return;
    try {
      // The page's own window object, handed to the shims as W: the sandbox has the page's
      // principal, so W is the page's window itself, its members the page's own (no prototype
      // proxy in between — with sandboxPrototype, a method taken from `window` came bound to the
      // proxy and refused the page's window as its receiver, first trace round 2026-10-16).
      let raw = ("wrappedJSObject" in win) ? win.wrappedJSObject : win;
      let sandbox = Cu.Sandbox(win, {wantXrays: false, sameZoneAs: win, sandboxName: "jihad-web-compat"});
      // the page console's host (T-721): the top document's, when jihad.compat.consoleHosts names it
      let named = this._hosts.length ? this._listedHostOf(win) : null;
      if (this._trace) {
        let host = uri.asciiHost;
        Cu.exportFunction(function (s) { log("trace [" + host + "] " + s); }, sandbox, {defineAs: "__jihadTrace"});
        Cu.evalInSandbox(TRACE, sandbox, "latest", "jihad-web-compat-trace.js", 1)(raw);
      }
      // the probe: a diagnosis script from the pref, in the top document (trace mode, or a named host's page: then on
      // demand only); what it returns is logged. Its sandbox has the window as prototype so the script's bare names
      // (document, getComputedStyle) resolve as in a page.
      if (win === win.top && (this._trace || named)) {
        let host = uri.asciiHost;
        // one entry per window: a tab's window is the same object from one page to the next, and listed once per
        // page it ran the next probe once per page — three form submissions for one (site-logins-switches, 2026-11-18)
        this._tops = this._tops.filter(t => { let w = liveTop(t.ref); return w && w !== win; });
        this._tops.push({ref: Cu.getWeakReference(win), host: host});
        if (this._tops.length > 16) this._tops = this._tops.filter(t => liveTop(t.ref));
        // trace mode only: the probe set before the page runs in it once the page has had 25 s
        if (this._trace && this._probe) {
          let self = this;
          setTimeout(function () { self._runProbe(win, host); }, (function () { try { return Services.prefs.getIntPref(PREF_PROBE_MS); } catch (e) { return 25000; } })());
        }
      }
      if (this._activity && win === win.top) {
        let host = uri.asciiHost, asb = Cu.Sandbox(win, {wantXrays: false, sameZoneAs: win, sandboxName: "jihad-web-compat-activity"});
        try { Cu.evalInSandbox(ACTIVITY, asb, "latest", "jihad-web-compat-activity.js", 1)(raw, Cu.exportFunction(function (s) { log("activity [" + host + "] " + s); }, asb)); }
        catch (e) { log("activity failed on " + host + ": " + e); }
      }
      if (this._enabled) {
        let installed = Cu.evalInSandbox(SHIMS, sandbox, "latest", "jihad-web-compat.js", 1)(raw);
        this._documents++;
        let names = [];
        try { names = Array.from(installed || []); } catch (e) {}
        let h = uri.asciiHost.toLowerCase();
        if ((this._ytLite || this._ytStop) && YT_HOSTS.some(d => h === d || h.endsWith("." + d))) {
          if (this._ytLite) {
            let rows = 480; try { rows = Services.prefs.getIntPref(PREF_YT_ROWS); } catch (e) {}
            if (!(rows >= 144 && rows <= 2160)) rows = 480;
            try { names = names.concat(Array.from(Cu.evalInSandbox(YT_LITE, sandbox, "latest", "jihad-web-compat-youtube.js", 1)(raw, rows, 30) || [])); }
            catch (e) { log("youtube lite failed on " + h + ": " + e); }
          }
          if (this._ytStop) {
            let tracer = this._trace ? Cu.exportFunction(function (s) { log("youtube [" + h + "] " + s); }, sandbox) : null;
            try { names = names.concat(Array.from(Cu.evalInSandbox(YT_QUIET, sandbox, "latest", "jihad-web-compat-youtube-quiet.js", 1)(raw, 30000, tracer) || [])); }
            catch (e) { log("youtube quiet failed on " + h + ": " + e); }
          }
        }
        for (let n of names) this._installed.set(n, (this._installed.get(n) || 0) + 1);
        if (this._documents <= 3 || this._trace) log(uri.asciiHost + ": " + (names.length ? names.join(", ") : "nothing needed"));
      }
      // the page console's media watch (T-721), every document of a page whose top document is on a named host: after
      // the shims and in its own try, so that a failure of its own takes nothing else from the page
      if (named) {
        try { this._watchMedia(win, named, sandbox, raw); }
        catch (e) { log("page media watch failed on " + named + ": " + oneLine(String(e)).slice(0, 200)); }
      }
    } catch (e) { log("shims failed on " + String(uri.spec).replace(/[?#].*$/, "").replace(/^([a-z][a-z0-9+.-]*:\/\/)[^\/@]*@/i, "$1").slice(0, 100) + ": " + e); }
  },

  // the probe: a diagnosis script from the pref (base64), in a top document; what it returns is logged (page-controlled
  // text: trace mode, or a named host's page, where it is scrubbed and bounded as a page console line is). Its sandbox
  // has the window as prototype so the script's bare names (document, getComputedStyle) resolve as in a page.
  _runProbe: function (win, host) {
    let src = "";
    try { src = atob(this._probe); } catch (e) { log("probe: the pref is not base64"); return; }
    if (!src) return;
    let said = s => this._named(host) ? cutBytes(oneLine("probe [" + host + "] " + scrubText(cutAtSpace(s, 1500))), PAGE_LINE_BYTES - 8)
                                       : "probe [" + host + "] " + s.slice(0, 6000);
    try {
      if (!win || win.closed) return;
      let psb = Cu.Sandbox(win, {sandboxPrototype: win, wantXrays: false, sameZoneAs: win, sandboxName: "jihad-web-compat-probe"});
      let r = Cu.evalInSandbox(src, psb, "latest", "jihad-web-compat-probe.js", 1);
      log(said(String(r)));
    } catch (e) { log(said("threw " + e)); }
  },

  // for the settings page (wrappedJSObject)
  state: function () {
    let counts = {}; for (let [k, v] of this._installed) counts[k] = v;
    return {enabled: this._enabled, trace: this._trace, documents: this._documents, installed: counts};
  }
};

this.NSGetFactory = XPCOMUtils.generateNSGetFactory([JihadWebCompat]);
