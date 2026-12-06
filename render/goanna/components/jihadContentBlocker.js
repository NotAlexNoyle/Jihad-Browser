/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Jihad Browser — ads and trackers blocked in the engine (cavekit-content-blocking.md).
 *
 * WHAT IT DOES, for all three interfaces, with the engine's own machinery:
 *   1. Host blocking (R1): an nsIContentPolicy in the "content-policy" category refuses a load
 *      whose host, or a parent domain of it, is on the lists (REJECT_REQUEST), and an
 *      http-on-modify-request observer refuses the same on a REDIRECTED channel, which the policy
 *      never sees again. Never the top-level document (a listed site still opens when asked for).
 *      A load from the page's own host is refused only by a path rule (||host/path): host rules
 *      never apply to the page itself. $third-party rules refuse only when the request's base
 *      domain (eTLD+1) differs from the page's. Typed rules (||host^$script,third-party) refuse
 *      those types under that party rule. EXCEPTIONS WIN AND ARE NEVER DROPPED: @@||host^ and its
 *      optioned forms (a path, types, $domain=, party) are checked, at every level of the domain
 *      walk, before any block.
 *   2. Hiding (R3): EasyList's generic hiding rules that are a single id or class are one user
 *      stylesheet (nsIStyleSheetService USER_SHEET) of `sel{display:none!important}`, limited to
 *      http(s) documents with ONE @-moz-document regexp group (T-522: a group per selector cost
 *      the MDN page up to 4 s a load, every group's regexp evaluated per document);
 *      $generichide/$elemhide/$document exceptions take a whole site out of it. A generic
 *      selector that a site excepts (268 of them) is not in that sheet: it goes with the
 *      per-document sheet to every document whose host is not that site. Site-specific rules
 *      (a.com,b.com##sel) are kept per domain and loaded into a document of that domain only
 *      (nsIDOMWindowUtils.loadSheet), one CSS rule per selector, so no page pays for the 8,000
 *      rules it cannot match.
 *
 * THE LISTS (R2, R5): EasyList and EasyPrivacy, by The EasyList authors, GPLv3+ (NOTICE,
 * third_party/easylist/README.md). The package carries them raw in <GRE>/blocklists/. They are
 * compiled HERE, in JavaScript, in slices between timer ticks — one compiler for the bundled
 * snapshot and for updates — and the compiled form is cached in <profile>/jihad-blocklists/
 * (hosts.txt, tp.txt, exc.txt and their hash tables *.idx; the per-host rule tables paths.kv, excrules.kv, site.kv and
 * theirs *.kidx; cosmetic.css; meta.json), keyed by the lists' "! Version:" and
 * the compiler's version. Whichever of the
 * bundled snapshot and the profile's downloaded copy is NEWER is used. Updates come from
 * easylist.to at most every 4 days (plus jitter, so three daemons do not fetch together), newer
 * version only, complete only (a list that lost more than a quarter of its rules is a truncated
 * download), through an anonymous, uncached, background request; on any failure what is loaded
 * stays loaded and the next try waits a day.
 *
 * WHAT IS SKIPPED, by design (counted, logged): rules with other options ($redirect, $csp,
 * $popup, $removeparam, …), wildcard and regex rules, ~domain negations in blocks, generic
 * cosmetic rules that are not a single id or class, selectors with procedural pseudo-classes or
 * unbalanced brackets, ids/classes that start with a digit. Sized for a 1 GB tablet running
 * three daemons: the three host sets are HostSets (one string and two typed arrays each, so a
 * full GC marks a handful of things, not 100,000 strings), the small maps stay Maps, the raw
 * list text is not kept (everything is built from the cache's own files), and the lists are
 * held only while a card is connected (loaded on the first card, dropped after ten idle minutes).
 *
 * LOGGING: a refusal logs the LIST ENTRY that matched (never the page-chosen request host), and
 * only when jihad.blocking.log is on (off by default: hundreds of lines a page churn the capped
 * device log). Services.console lines reach the daemon log as "[jihad-bs] js-console (no
 * source):0 blocker: …"; the settings page reads state() through wrappedJSObject.
 */

"use strict";

const { classes: Cc, interfaces: Ci, utils: Cu, results: Cr } = Components;

Cu.import("resource://gre/modules/XPCOMUtils.jsm");
Cu.import("resource://gre/modules/Services.jsm");
Cu.import("resource://gre/modules/NetUtil.jsm");
Cu.import("resource://gre/modules/FileUtils.jsm");
Cu.import("resource://gre/modules/Timer.jsm");

const PREF_ENABLED  = "jihad.blocking.enabled";
const PREF_COSMETIC = "jihad.blocking.cosmetic";
const PREF_LOG      = "jihad.blocking.log";
// every load the policy is asked about, taken or refused, with its type: what a page does while it looks idle
// (a page that never stops asking is a page that never stops running script). Off: a busy page writes hundreds.
const PREF_TRACE    = "jihad.blocking.trace";
const PREF_LAST     = "jihad.blocking.lastUpdate";      // seconds: when the lists were last current
const PREF_ATTEMPT  = "jihad.blocking.lastAttempt";     // seconds: the last update attempt
const PREF_VERSIONS = "jihad.blocking.versions";
// cavekit-device-headroom.md R3 (2026-11-08): the browser's own path rules beside the lists, "host/path-prefix;…",
// refused on the page's own host too (a site's telemetry: YouTube's /youtubei/v1/log_event, /api/stats/). Empty by default.
const PREF_EXTRA    = "jihad.blocking.extra";
function parseExtra(s) {
  let out = [];
  for (let e of String(s || "").split(";")) { e = e.trim().toLowerCase(); let i = e.indexOf("/"); if (i > 0) out.push({h: e.slice(0, i), p: e.slice(i)}); }
  return out;
}

// cavekit-device-headroom.md R1 (2026-11-08): loads that never go to the disk cache, "host/path-prefix;…" — a video's
// segments (googlevideo.com/videoplayback) are appended to the player's buffer and read by no one again, and their
// writes onto the encrypted FUSE volume were part of the eMMC's saturation under the stress.
const PREF_NODISK   = "jihad.cache.noDiskPaths";

const COMPILER_VERSION = 11;                 // bump when the compiled form changes (11: T-522, the excepted generic selectors per document)
const UPDATE_EVERY_S   = 4 * 24 * 3600;     // the lists say "! Expires: 4 days"
const RETRY_AFTER_S    = 24 * 3600;         // after a failed attempt
const UPDATE_CHECK_MS  = 6 * 3600 * 1000;   // how often the timer looks at the clock
const QUIET_AFTER_DOC_MS = 20 * 1000;       // no update work within 20 s of a page starting
const UNLOAD_AFTER_IDLE_MS = 10 * 60 * 1000; // the lists are dropped ten minutes after the last card leaves
const LISTS = [
  { name: "easylist",    url: "https://easylist.to/easylist/easylist.txt" },
  { name: "easyprivacy", url: "https://easylist.to/easylist/easyprivacy.txt" }
];
// The lists' work on the main thread goes a slice at a time, each its own event: a slice of 8000 lines was 200 to 600 ms
// on the device, and what followed the last one (the cache written, read back, its indexes built, the sheet registered)
// was one event of 5.5 to 7 s. An update that fell into a playing Flash video stopped the movie for those seconds (its
// calls into the page wait on this thread; docs/rounds/t578-2026-11-23/, T-578).
const SLICE_MS = 12;                         // a slice of the compile or of an index's build: this long, then the next event
const SLICE_QUIET_MS = 250;                  // the same in a daemon with nothing else to do (sliceBudget)
const SLICE_FIRST_MS = 40;                   // the same for a first start's compile beside a page and no plugin
const PREF_FIRST_LOOK = "jihad.blocking.firstLookSeconds";   // a test's: the first look at the clock this long after the start

const HOST = "([a-z0-9][a-z0-9.-]*[a-z0-9])";
const R_HOST      = new RegExp("^\\|\\|" + HOST + "\\^$");
const R_HOST_OPT  = new RegExp("^\\|\\|" + HOST + "\\^\\$([a-z,~=|.-]+)$");          // ||host^$opts
const R_PATH      = new RegExp("^\\|\\|" + HOST + "(/[^$*^|]*)(?:\\$([a-z,~=|.-]+))?$"); // ||host/path[$opts]
const R_EXC_HOST  = new RegExp("^@@\\|\\|" + HOST + "\\^(?:\\$([a-z,~=|.-]+))?$");      // @@||host^[$opts]
const R_EXC_PATH  = new RegExp("^@@\\|\\|" + HOST + "(/[^$*^|]*)(?:\\$([a-z,~=|.-]+))?$");
const R_EXC_PFX   = /^@@:\/\/([0-9.]+)\$([a-z,~=|.-]+)$/;                              // @@://192.168.$generichide
const R_COS       = /^##([#.]-?[A-Za-z_][A-Za-z0-9_-]*)$/;
const R_COS_EXC   = /^#@#([#.]-?[A-Za-z_][A-Za-z0-9_-]*)$/;
const R_SITE_COS  = /^([a-z0-9.,-]+)##([^{}"'\\\n]+)$/;
const R_SITE_EXC  = /^([a-z0-9.,-]+)#@#([^{}"'\\\n]+)$/;
const R_PROCEDURAL = /:(?:-abp-|has\(|has-text|matches-css|style\(|xpath\(|if\(|if-not\(|contains\(|nth-ancestor|upward|remove\(|watch-attr|min-text-length|matches-path|matches-media|matches-prop|others|not\(:has)/;

// ABP's type options → a bit each; the engine's external content types → the bit they fall under
const TYPE_BITS = {other: 1 << 1, script: 1 << 2, image: 1 << 3, stylesheet: 1 << 4, object: 1 << 5,
                   subdocument: 1 << 7, ping: 1 << 10, xmlhttprequest: 1 << 11, font: 1 << 14,
                   media: 1 << 15, websocket: 1 << 16};
const TYPE_BIT_OF = {1: 1 << 1, 2: 1 << 2, 3: 1 << 3, 4: 1 << 4, 5: 1 << 5, 7: 1 << 7, 10: 1 << 10,
                     11: 1 << 11, 12: 1 << 5, 14: 1 << 14, 15: 1 << 15, 16: 1 << 16, 19: 1 << 10,
                     20: 1 << 11, 21: 1 << 3};
const TYPE_NAMES = {1: "other", 2: "script", 3: "image", 4: "stylesheet", 5: "object", 6: "document",
                    7: "subdocument", 9: "xbl", 10: "ping", 11: "xhr", 12: "object-subrequest", 13: "dtd",
                    14: "font", 15: "media", 16: "websocket", 17: "csp-report", 18: "xslt", 19: "beacon",
                    20: "fetch", 21: "imageset", 22: "web-manifest", 42: "saveas-download"};
const NEVER_TYPES = {6: true, 42: true};
// the schemes a page loads itself: any other a navigation names (mailto:, tel:, sms:, a store's, an app's) is asked about
const WEB_SCHEMES = {http: 1, https: 1, about: 1, data: 1, blob: 1, file: 1, javascript: 1, "view-source": 1, wyciwyg: 1,
                     resource: 1, chrome: 1, ftp: 1, "moz-extension": 1, "moz-icon": 1};
// a navigation to such a scheme asked of the daemon (BrowserPageGoanna's JihadHandoffWatch), by the outer window id of
// the card's top window: the top window itself is the context of a top-level load, a frame's element that of a frame's.
// HANDED (1): a handoff rule took it, the card opens the app. DROPPED (2): taken, and the daemon's gate dropped it (a
// page's launches without a tap: one in 3 s; a script's new windows: one a tap). REFUSED (3): asked from a sandboxed
// frame (T-711 review F2). TOOLONG (4): too long to hand off (T-712: the daemon's "3", nothing opened). Each stops the
// load; 0 lets it go on. kind: "popup" for a script's new window.
const HANDED = 1, DROPPED = 2, REFUSED = 3, TOOLONG = 4;
// T-711 review F2: a frame sandboxed with neither allow-popups nor allow-top-navigation (its docshell's sandbox flags
// SANDBOXED_AUXILIARY_NAVIGATION 0x2 and SANDBOXED_TOPLEVEL_NAVIGATION 0x4, nsSandboxFlags.h) opens no app: the
// docshell's own sandbox check for a new window comes after the content policy, and the stopped popup's event before it
function sandboxedFrame(win) {
  try {
    let f = win.QueryInterface(Ci.nsIInterfaceRequestor).getInterface(Ci.nsIWebNavigation).QueryInterface(Ci.nsIDocShell).sandboxFlags;
    return (f & 0x2) !== 0 && (f & 0x4) !== 0;
  } catch (e) { return false; }
}
function handedOff(location, context, kind) {
  let scheme = "";
  try { scheme = String(location.scheme || "").toLowerCase(); } catch (e) { return 0; }
  if (!scheme || WEB_SCHEMES[scheme]) return 0;
  let win = null, req = null;
  try {
    if (context instanceof Ci.nsIDOMWindow) win = req = context;
    else if (context instanceof Ci.nsIDOMNode) {
      win = (context.ownerDocument || context).defaultView;
      req = context.contentWindow || win;   // a frame's element: the frame's own window asks
    }
  } catch (e) {}
  if (req && sandboxedFrame(req)) {
    try { dump("[jihad-bs] navigation to a " + scheme.slice(0, 20) + ": address: refused (a sandboxed frame)\n"); } catch (e) {}
    return REFUSED;
  }
  let id = 0;
  try { id = win.top.QueryInterface(Ci.nsIInterfaceRequestor).getInterface(Ci.nsIDOMWindowUtils).outerWindowID; } catch (e) {}
  if (!id) return 0;
  try {
    let q = Cc["@mozilla.org/supports-string;1"].createInstance(Ci.nsISupportsString);
    q.data = id + " " + location.spec;
    Services.obs.notifyObservers(q, "jihad-handoff-ask", kind || null);
    return q.data === "1" ? HANDED : q.data === "2" ? DROPPED : q.data === "3" ? TOOLONG : 0;
  } catch (e) { return 0; }
}    // the document itself; a download the user asked for
const HANDOFF_WORDS = {1: "handed off", 2: "dropped (the daemon's gate)", 3: "refused (a sandboxed frame)", 4: "refused (too long)"};

// T-711, T-713 (cavekit-email-phone-links.md R4, R6, R7): the links that open the system's Email, Phone and Messaging
// apps, which two ways in here reach the card's handoff as a link to them does (handedOff). Any other scheme a page
// names keeps what it had. What is logged is the scheme and the way, never the address.
const PERSONAL_SCHEMES = {mailto: 1, tel: 1, sms: 1};
// A server's redirect of a document (the page or a frame) to a mailto:, tel: or sms: address. The engine has no channel
// for the scheme and would fail the load as an unknown protocol (the card's error panel over the page). Seen here, at
// the response, before the engine follows it: handed to the card's handoff, and the request ended as the engine's own
// external protocols end one (NS_ERROR_NO_CONTENT): no document, the page and the frame stay, and the daemon ends the
// card's load with the page's own address back (GoannaRenderPage.cpp, kNoContent). The statuses the engine follows
// (nsHttpChannel::IsRedirectStatus: 300, 301, 302, 303, 307, 308).
function redirectHandoff(subject) {
  let ch = null, status = 0;
  try { ch = subject.QueryInterface(Ci.nsIHttpChannel); status = ch.responseStatus; } catch (e) { return; }
  if (status !== 300 && status !== 301 && status !== 302 && status !== 303 && status !== 307 && status !== 308) return;
  try { if (!(ch.loadFlags & Ci.nsIChannel.LOAD_DOCUMENT_URI)) return; } catch (e) { return; }
  let uri = null, scheme = "";
  try {
    uri = Services.io.newURI(ch.getResponseHeader("Location"), null, ch.URI);
    scheme = String(uri.scheme || "").toLowerCase();
  } catch (e) { return; }   // no Location, or none the engine reads: the engine's own handling
  if (!PERSONAL_SCHEMES[scheme]) return;
  let win = null, frame = false;
  for (let cb of [ch.notificationCallbacks, ch.loadGroup && ch.loadGroup.notificationCallbacks]) {
    try { if (cb) win = cb.getInterface(Ci.nsILoadContext).associatedWindow; } catch (e) {}
    if (win) break;
  }
  try { frame = ch.loadInfo.externalContentPolicyType === Ci.nsIContentPolicy.TYPE_SUBDOCUMENT; } catch (e) {}
  let took = handedOff(uri, win);
  if (took) { try { ch.cancel(Cr.NS_ERROR_NO_CONTENT); } catch (e) { took = 0; } }
  try {
    dump("[jihad-bs] a server's redirect of " + (frame ? "a frame" : "the page") + " to a " + scheme + ": address: " +
         (took ? HANDOFF_WORDS[took] + ", its load ended with no document" : "not handed off (no page window), the engine follows it") + "\n");
  } catch (e) {}
}
// A script's window.open that the popup blocker stops (no tap, or the card's Block Popups) never reaches the daemon's
// window provider (GoannaRenderPage.cpp's ProvideWindow, which hands a mailto:, tel: or sms: address off): the owner's
// word for a script's mailto: with no tap is "Always open Email" (the kit, 2026-11-30). The engine's own event for the
// stopped window, heard in the system group, after the page's listeners: such an address is handed off, through the
// daemon's gate for a script's new windows (one a tap; with no tap one in 3 s); any other stays stopped. A page's own
// event of that name is not the engine's (isTrusted).
function popupHandoff(ev) {
  if (!ev || !ev.isTrusted) return;
  let uri = null, scheme = "";
  try { uri = ev.popupWindowURI; scheme = uri ? String(uri.scheme || "").toLowerCase() : ""; } catch (e) { return; }
  if (!PERSONAL_SCHEMES[scheme]) return;
  let win = null;
  try { win = ev.requestingWindow; } catch (e) {}
  if (!win) { try { win = ev.target.defaultView; } catch (e) {} }
  let took = handedOff(uri, win, "popup");
  try {
    dump("[jihad-bs] window.open of a " + scheme + ": address, stopped as a popup: " +
         (took ? HANDOFF_WORDS[took] + ", no card" : "not handed off (no page window)") + "\n");
  } catch (e) {}
}
// the engine fires it at the top document; heard on every document's window, as the Flash box's tap is
function popupWatch(doc) {
  try { let w = doc && doc.defaultView; if (w) Services.els.addSystemEventListener(w, "DOMPopupBlocked", popupHandoff, false); } catch (e) {}
}

// How long a slice may be. A slice is an event, and the daemon runs the engine's events from its tick: every 16 to 28 ms
// beside something that is going on (a page loading, a movie, a finger), every 100 ms when nothing is, and then one
// slice a tick. Slices of SLICE_MS in that quiet daemon made the compile at a first start 46 s (and the cache after it
// 27 s) where its work is some 6 s (docs/rounds/t578-2026-11-23/). The daemon says its pace ("jihad-daemon-pace",
// EngineHost.h): quiet, a slice takes SLICE_QUIET_MS; with a plugin's frames to carry, SLICE_MS; at other work
// SLICE_MS too, but SLICE_FIRST_MS while no lists are installed yet (a first start's compile, which the page beside
// it is waiting to be blocked by: 15.5 s in slices of 12 ms beside that page's load). (Told by the spacing of the
// slices themselves it went wrong beside a movie: the lane's ticks end at each of the player's frames, a slice waited
// 60 ms and more for its turn, and was taken for a quiet daemon's.)
var gDaemonPace = "work", gFirstCompile = false;
function sliceBudget() { return gDaemonPace === "quiet" ? SLICE_QUIET_MS : (gFirstCompile && gDaemonPace !== "plugin") ? SLICE_FIRST_MS : SLICE_MS; }
function log(s) { try { Services.console.logStringMessage("blocker: " + s); } catch (e) {} }

// The Flash guard (cavekit-flash.md R10: "a crash loop stops itself within its bound"). It lives here because this is
// the policy the engine already asks before it gives an element to a plugin (shouldProcess below); it has nothing to
// do with the lists and works with blocking off. The engine starts a new player for every element that asks, so a
// page that puts its movie back each time the player dies starts player after player. Three stops of the player
// inside a minute hold Flash for a minute from the third: an element that asks in that minute is refused by type,
// which the engine shows as :-moz-user-disabled, and flashOff.xml's third box says why. After the minute a reload
// (or the page's next try) starts the player as before.
const FLASH_STOPS = 3, FLASH_WINDOW_MS = 60000, FLASH_HOLD_MS = 60000;
// The hold is a state with a timer to end it, not a time to compare the clock with: the device's clock is set from
// the network, and a correction of an hour back would have held Flash for an hour under a box that says a minute
// (the review of 2026-11-24, F-008). While it holds, "jihad.flash.held" is true on the DEFAULT branch (never saved:
// a daemon started later begins free): the engine reads it where it starts an instance by any path, also the ones
// that ask no policy (engine patch 0134; F-003).
var gFlashStops = [], gFlashHeld = false, gFlashHoldTimer = null;
function flashHoldSet(on) {
  gFlashHeld = on;
  try { Services.prefs.getDefaultBranch("").setBoolPref("jihad.flash.held", on); } catch (e) {}
}
function flashStopped() {
  let now = Date.now();
  gFlashEverStopped = true;
  if (gFlashStops.length && now < gFlashStops[gFlashStops.length - 1]) gFlashStops = [];   // the clock went back: these say nothing now
  gFlashStops.push(now);
  while (gFlashStops.length > FLASH_STOPS) gFlashStops.shift();
  if (gFlashStops.length === FLASH_STOPS && now - gFlashStops[0] <= FLASH_WINDOW_MS) {
    gFlashStops = [];
    flashHoldSet(true);
    try { if (gFlashHoldTimer) gFlashHoldTimer.cancel(); } catch (e) {}
    gFlashHoldTimer = Cc["@mozilla.org/timer;1"].createInstance(Ci.nsITimer);
    gFlashHoldTimer.initWithCallback({ notify: function () {
      gFlashHoldTimer = null; flashHoldSet(false);
      try { dump("[jihad-flash] the hold is over\n"); } catch (e) {}
    } }, FLASH_HOLD_MS, Ci.nsITimer.TYPE_ONE_SHOT);
    try { dump("[jihad-flash] the player stopped " + FLASH_STOPS + " times in " + Math.round(FLASH_WINDOW_MS / 1000) + " s: no player is started for " + Math.round(FLASH_HOLD_MS / 1000) + " s\n"); } catch (e) {}
  } else {
    try { dump("[jihad-flash] the player stopped (" + gFlashStops.length + " of the " + FLASH_STOPS + " that hold it)\n"); } catch (e) {}
  }
}
// A tap on the box that stands in a stopped player's place starts that one movie again, the page not reloaded (the
// owner, 2026-11-24: "can the flash pane alone be reloaded with a tap"). One player serves every movie of a shell, so
// every movie shows the box when it stops; each starts again at its own tap (the first of them starts the new
// player), or all of them at a reload of the page. The listener is on every document's window from its start, in
// the system group (after the page's own listeners, and whatever they did); until a player has stopped once it
// returns at its first line. The element is seen through chrome's own view of it: nothing here asks the player.
var gFlashEverStopped = false;
function flashBoxTap(ev) {
  // a finger's tap only: a page's own el.click() on its stopped movie would start it again with nobody there (F-007)
  if (!gFlashEverStopped || ev.button !== 0 || !ev.isTrusted) return;
  try {
    let el = ev.target;
    if (!(el instanceof Ci.nsIObjectLoadingContent)) return;
    let why = el.pluginFallbackType;
    // the stopped box, or the held one (the guard's refusal by type; nothing else here refuses that way)
    if (why !== Ci.nsIObjectLoadingContent.PLUGIN_CRASHED && why !== Ci.nsIObjectLoadingContent.PLUGIN_USER_DISABLED) return;
    if (gFlashHeld) {
      if (why === Ci.nsIObjectLoadingContent.PLUGIN_USER_DISABLED) return;   // held, and its box says so already
      dump("[jihad-flash] a tap on a stopped movie's box while Flash is held: the box says so\n");
    } else {
      dump("[jihad-flash] a tap on a stopped movie's box: that movie is started again\n");
    }
    el.reload(true);
  } catch (e) { try { dump("[jihad-flash] the tap's restart failed: " + e + "\n"); } catch (x) {} }
}
function flashWatchTaps(doc) {
  try { let w = doc && doc.defaultView; if (w) Services.els.addSystemEventListener(w, "click", flashBoxTap, false); } catch (e) {}
}
function flashHeld(mime) {
  if (!gFlashHeld) return false;
  // the type as the page wrote it: the engine finds the plugin whatever its letters' case (F-002)
  mime = String(mime || "").toLowerCase();
  return mime === "application/x-shockwave-flash" || mime === "application/futuresplash";
}
function boolPref(name, dflt) { try { return Services.prefs.getBoolPref(name); } catch (e) { return dflt; } }
function intPref(name, dflt)  { try { return Services.prefs.getIntPref(name); } catch (e) { return dflt; } }
function setIntPref(name, v)  { try { Services.prefs.setIntPref(name, v); Services.prefs.savePrefFile(null); } catch (e) {} }
function now() { return Math.floor(Date.now() / 1000); }

function readFileText(file, max) {
  let fis = Cc["@mozilla.org/network/file-input-stream;1"].createInstance(Ci.nsIFileInputStream);
  fis.init(file, -1, -1, 0);
  try { return NetUtil.readInputStreamToString(fis, max ? Math.min(max, fis.available()) : fis.available(), {charset: "UTF-8"}); }
  finally { fis.close(); }
}
// The list's "! Version:" from its first 2 KB — never the whole file for that (inspector F-4).
function versionOfFile(file) { try { return versionOf(readFileText(file, 2048)); } catch (e) { return ""; } }
function versionOf(text) {
  let m = /^! Version:\s*(\S+)/m.exec(text.slice(0, 2048));
  return m ? m[1] : "";
}
// Atomic: a safe (temp-and-rename) stream, FLUSHED through the converter and FINISHED through
// FileUtils. Closing the converter instead of finishing the safe stream deletes the temp file —
// which IS the target when the target is new (nsFileStreams.cpp) — so the file never appeared
// (device 2026-10-15; the inspector named the mechanism).
function writeFileText(file, text) {
  let fos = FileUtils.openSafeFileOutputStream(file);
  let conv = Cc["@mozilla.org/intl/converter-output-stream;1"].createInstance(Ci.nsIConverterOutputStream);
  conv.init(fos, "UTF-8", 0, 0);
  conv.writeString(text);
  conv.flush();
  FileUtils.closeSafeFileOutputStream(fos);
}
// The same file written off the main thread: the text's bytes are made here; the copy and the safe stream's finish (its
// flush to the flash, 0.4 to 0.8 s of a wait on the device for each of the cache's files) run on the stream copier's
// thread, which finishes a safe stream itself (nsStreamUtils.cpp). done(ok, status) on the main thread.
function writeFileTextAsync(file, text, done) {
  let conv = Cc["@mozilla.org/intl/scriptableunicodeconverter"].createInstance(Ci.nsIScriptableUnicodeConverter);
  conv.charset = "UTF-8";
  let src = conv.convertToInputStream(text);
  NetUtil.asyncCopy(src, FileUtils.openSafeFileOutputStream(file), (status) => done(Components.isSuccessCode(status), status));
}
function versionToSeconds(v) {
  let m = /^(\d{4})(\d{2})(\d{2})(\d{2})(\d{2})$/.exec(v || "");
  return m ? Math.floor(Date.UTC(+m[1], +m[2] - 1, +m[3], +m[4], +m[5]) / 1000) : 0;
}
function profileDir() {
  let d = Services.dirsvc.get("ProfD", Ci.nsIFile);
  d.append("jihad-blocklists");
  if (!d.exists()) d.create(Ci.nsIFile.DIRECTORY_TYPE, 0o755);
  return d;
}
function profileFile(name) { let f = profileDir(); f.append(name); return f; }
function bundledFile(name) {
  let f = Services.dirsvc.get("GreD", Ci.nsIFile);
  f.append("blocklists"); f.append(name + ".txt");
  return f;
}
function escapeRe(s) { return s.replace(/[.*+?^${}()|[\]\\]/g, "\\$&"); }

// ── option parsing (shared by blocks and exceptions) ────────────────────────────────────────
// Returns {types, party, domains, notDomains, generichide, document} or null when an option is
// not one this version understands.
function parseOptions(opts, forException) {
  let o = {types: 0, party: 0, domains: null, notDomains: null, generichide: false, document: false};
  if (!opts) return o;
  for (let tok of opts.split(",")) {
    if (tok === "third-party") o.party = 1;
    else if (tok === "~third-party") o.party = -1;
    else if (tok.indexOf("domain=") === 0) {
      for (let d of tok.slice(7).split("|")) {
        if (!d) continue;
        if (d[0] === "~") { (o.notDomains = o.notDomains || []).push(d.slice(1)); }
        else { (o.domains = o.domains || []).push(d); }
      }
    }
    else if (TYPE_BITS[tok]) o.types |= TYPE_BITS[tok];
    else if (tok[0] === "~" && TYPE_BITS[tok.slice(1)]) { /* a negated type: treat as "all but": not this version */ return null; }
    else if (forException && (tok === "generichide" || tok === "elemhide")) o.generichide = true;
    else if (forException && tok === "document") { o.document = true; o.generichide = true; }
    else return null;
  }
  if (!forException && (o.notDomains)) return null;   // ~domain negations on blocks: not this version
  return o;
}
function domainMatches(list, pageHost) {
  if (!list) return true;
  if (!pageHost) return false;
  for (let d of list) { if (pageHost === d || (pageHost.length > d.length && pageHost.endsWith("." + d))) return true; }
  return false;
}

// ── the compiler ────────────────────────────────────────────────────────────────────────────
function validSelector(sel) {
  if (R_PROCEDURAL.test(sel) || sel.indexOf("/*") >= 0 || sel.indexOf("@") >= 0 || sel.indexOf(";") >= 0) return false;
  let depth = 0;
  for (let i = 0; i < sel.length; i++) {
    let c = sel[i];
    if (c === "(" || c === "[") depth++;
    else if (c === ")" || c === "]") { if (--depth < 0) return false; }
  }
  return depth === 0;
}
// A generator run SLICE_MS at a time, each slice its own event. The generator yields where it may be left (every few
// dozen turns of a long loop); done(value) gets what it returns, failed(error) what it throws. For the loops over the
// lists' tens of thousands of entries: as plain loops they were events of 0.5 to 1.8 s on the device (the compile's
// finish 1.8 s, the hosts joined into their file's text 0.6 s; docs/rounds/t578-2026-11-23/).
function drive(gen, done, failed) {
  function step() {
    let until = Date.now() + sliceBudget(), r;
    try { for (;;) { r = gen.next(); if (r.done) break; if (Date.now() >= until) { setTimeout(step, 0); return; } } }
    catch (e) { if (failed) failed(e); else log("a sliced loop failed: " + e); return; }
    done(r.value);
  }
  step();
}
// The texts the cache's files hold, each made in slices: a set's names joined by newlines (Array.from(set).join("\n")),
// and kvText()'s lines of [key, value] pairs.
function* joinedSliced(set) {
  let parts = [], cur = [];
  for (let h of set) { cur.push(h); if (cur.length === 1024) { parts.push(cur.join("\n")); cur = []; yield; } }
  if (cur.length) parts.push(cur.join("\n"));
  return parts.join("\n");
}
function* kvTextSliced(pairs) {
  let a = [], y = 0;
  for (let [k, v] of pairs) { a.push(k + "\t" + JSON.stringify(v)); if ((++y & 31) === 0) yield; }
  return a.join("\n");
}
function* pairsOf(o) { for (let k in o) yield [k, o[k]]; }
function compile(texts, onDone) {
  let hosts = new Set(), tp = new Set(), excHosts = new Set();
  let typed = new Map();            // host → [{types, party}]
  let paths = new Map();            // host → [{p, party}]
  let excRules = new Map();         // host → [{p, types, party, domains, notDomains}]
  let generichide = [];             // [host or prefix regexp source]
  let ghHosts = [], ghPrefixes = [];   // the same, raw, for the per-document check (T-522)
  let cos = new Set(), cosExc = new Set();
  let siteGroups = new Map();       // "a.com,b.com" → Set(selector)
  let siteExc = [];                 // [domains, selector] — against site groups AND generic rules
  let counts = {rules: 0, host: 0, host3p: 0, hostTyped: 0, path: 0, exc: 0, excTyped: 0, generichide: 0,
                cosmetic: 0, cosmeticExc: 0, siteCosmetic: 0, siteCosmeticExc: 0, badSelector: 0, skipped: 0};
  let li = 0, text = texts[0] || "", pos = 0, started = Date.now(), slices = 0, longest = 0;
  function addExc(host, p, o) {
    if (!p && o.types === 0 && o.party === 0 && !o.domains && !o.notDomains) { excHosts.add(host); counts.exc++; return; }
    let a = excRules.get(host); if (!a) { a = []; excRules.set(host, a); }
    a.push({p: p ? p.toLowerCase() : "", types: o.types, party: o.party, domains: o.domains, notDomains: o.notDomains});
    counts.excTyped++;
  }
  function one(line) {
    {
      if (!line || line[0] === "!" || line[0] === "[") return;
      counts.rules++;
      let m, o;
      if ((m = R_HOST.exec(line)))         { hosts.add(m[1]); counts.host++; }
      else if ((m = R_HOST_OPT.exec(line))) {
        o = parseOptions(m[2], false);
        if (!o) { counts.skipped++; return; }
        if (o.domains) { counts.skipped++; return; }      // $domain= on a block: not this version
        if (o.types === 0 && o.party === 1) { tp.add(m[1]); counts.host3p++; }
        else { let a = typed.get(m[1]); if (!a) { a = []; typed.set(m[1], a); } a.push({types: o.types, party: o.party}); counts.hostTyped++; }
      }
      else if ((m = R_PATH.exec(line))) {
        o = parseOptions(m[3], false);
        if (!o || o.domains || o.types) { counts.skipped++; return; }
        let a = paths.get(m[1]); if (!a) { a = []; paths.set(m[1], a); }
        a.push({p: m[2].toLowerCase(), party: o.party}); counts.path++;
      }
      else if ((m = R_EXC_HOST.exec(line))) {
        o = parseOptions(m[2], true);
        if (!o) { counts.skipped++; return; }
        if (o.generichide) { generichide.push(escapeRe(m[1])); ghHosts.push(m[1]); counts.generichide++; if (!o.document && o.types === 0 && !o.domains) return; }
        addExc(m[1], "", o);
      }
      else if ((m = R_EXC_PATH.exec(line))) {
        o = parseOptions(m[3], true);
        if (!o) { counts.skipped++; return; }
        addExc(m[1], m[2], o);
      }
      else if ((m = R_EXC_PFX.exec(line))) {
        o = parseOptions(m[2], true);
        if (o && o.generichide) { generichide.push(escapeRe(m[1]) + "[^/]*"); ghPrefixes.push(m[1]); counts.generichide++; } else counts.skipped++;
      }
      else if ((m = R_COS.exec(line)))     { cos.add(m[1]); counts.cosmetic++; }
      else if ((m = R_COS_EXC.exec(line))) { cosExc.add(m[1]); counts.cosmeticExc++; }
      else if ((m = R_SITE_COS.exec(line))) {
        let sel = m[2].trim();
        if (m[1].indexOf("~") >= 0) { counts.skipped++; }
        else if (!validSelector(sel)) { counts.badSelector++; }
        else { let set = siteGroups.get(m[1]); if (!set) { set = new Set(); siteGroups.set(m[1], set); } set.add(sel); counts.siteCosmetic++; }
      }
      else if ((m = R_SITE_EXC.exec(line))) { siteExc.push([m[1], m[2].trim()]); counts.siteCosmeticExc++; }
      else counts.skipped++;
    }
  }
  // the lines are found in the text as they are compiled (no array of every line first), SLICE_MS at a time
  function slice() {
    let t0 = Date.now(), until = t0 + sliceBudget(), k = 0;
    slices++;
    for (;;) {
      if (pos >= text.length) {
        if (++li < texts.length) { text = texts[li] || ""; pos = 0; continue; }
        texts = null; text = null; longest = Math.max(longest, Date.now() - t0);
        setTimeout(finish, 0); return;
      }
      let nl = text.indexOf("\n", pos); if (nl < 0) nl = text.length;
      one(text.slice(pos, nl).trim()); pos = nl + 1;
      if ((++k & 63) === 0 && Date.now() >= until) { longest = Math.max(longest, Date.now() - t0); setTimeout(slice, 0); return; }
    }
  }
  // in slices too (drive): its loops are over every site group and every generic selector
  function finish() { drive(finishing(), onDone); }
  function* finishing() {
    let f0 = Date.now(), y = 0;
    for (let s of cosExc) cos.delete(s);
    for (let h of excHosts) { hosts.delete(h); tp.delete(h); typed.delete(h); paths.delete(h); }
    // site exceptions: against the site groups naming one of their domains, and against the
    // generic rules (the generic selector is then scoped away from those domains, inspector F-2)
    let byDomain = new Map(), genericExcDomains = new Map();   // selector → [domains]
    for (let [k, set] of siteGroups) {
      for (let d of k.split(",")) { let a = byDomain.get(d); if (!a) { a = []; byDomain.set(d, a); } a.push(set); }
      if ((++y & 31) === 0) yield;
    }
    for (let [doms, sel] of siteExc) {
      for (let d of doms.split(",")) {
        let a = byDomain.get(d); if (a) for (let set of a) set.delete(sel);
        if (cos.has(sel)) { let g = genericExcDomains.get(sel); if (!g) { g = []; genericExcDomains.set(sel, g); } g.push(d); }
      }
      if ((++y & 31) === 0) yield;
    }
    // the generic sheet: scoped to http(s) and away from the generichide sites; a selector with
    // site exceptions gets its own block that excludes those sites
    let scope = "url-prefix(http://), url-prefix(https://)";
    if (generichide.length) scope = 'regexp("^https?://(?!([^/]*\\\\.)?(' + generichide.join("|") + ')[:/]).*")';
    let out = ["@-moz-document " + scope + " {"], plain = [];
    for (let sel of cos) { if (!genericExcDomains.has(sel)) plain.push(sel); if ((++y & 127) === 0) yield; }
    for (let j = 0; j < plain.length; j += 400) { out.push(plain.slice(j, j + 400).join(",") + "{display:none!important}"); yield; }
    out.push("}");
    // T-522 (2026-10-24): a generic selector a site excepts used to be a @-moz-document group of its
    // own, 268 of them, each with the generic-hide hosts' 2.4 KB regexp again; every group's regexp is
    // evaluated for every document, which cost the MDN page up to 4 s a load and 8-12 s on a daemon's
    // first (measured against the same sheet under url-prefix scopes: no cost). They are kept apart
    // (excSel) and go into the per-document sheet (_siteSheetFor) for every host the selector is not
    // excepted on; the global sheet keeps the one regexp group of the plain selectors.
    let excSel = {};
    for (let [sel, doms] of genericExcDomains) excSel[sel] = doms;
    let css = out.join("\n") + "\n";
    let siteByDomain = {};
    for (let [k, set] of siteGroups) {
      if (!set.size) continue;
      let sels = Array.from(set);
      for (let d of k.split(",")) { (siteByDomain[d] = siteByDomain[d] || []).push(...sels); }
      if ((++y & 31) === 0) yield;
    }
    counts.ms = Date.now() - started; counts.slices = slices; counts.longestSliceMs = longest; counts.finishMs = Date.now() - f0;
    return ({hosts: hosts, tp: tp, excHosts: excHosts, typed: typed, paths: paths, excRules: excRules,
            css: css, site: siteByDomain, excSel: excSel, gh: {hosts: ghHosts, prefixes: ghPrefixes}, counts: counts});
  }
  setTimeout(slice, 0);
}
// ── HostSet: ~100,000 hostnames as ONE string and two typed arrays ──────────────────────────
// A JS Set of 100,000 strings is 100,000 GC things: every full collection marks them all, and on
// the device that made the first full GC 3.9 s instead of 1.1 s (the GC log, 2026-10-15). Here
// the names live in one "\n"-joined string (one GC thing); a hash table of 32-bit FNV-1a hashes
// (Uint32Array) and start offsets (Int32Array) finds a name without allocating: the probe
// compares in place with startsWith and the terminator. Memory: the string plus 8 bytes per
// slot at a load factor under 0.5.
function fnv1a(str) {
  let h = 0x811c9dc5;
  for (let i = 0; i < str.length; i++) { h ^= str.charCodeAt(i); h = Math.imul(h, 0x01000193) >>> 0; }
  return h >>> 0;
}
// idx: the tables as readIndex() read them back for this very blob (T-646), so no name is hashed again
function HostSet(blob, idx) {
  this.blob = blob || "";
  this.size = 0;
  if (idx) { this.mask = idx.mask; this.size = idx.size; this.hashes = idx.hashes; this.offsets = idx.offsets; return; }
  let n = 0;
  for (let i = 0; i < this.blob.length; i++) if (this.blob.charCodeAt(i) === 10) n++;
  if (this.blob.length && this.blob[this.blob.length - 1] !== "\n") n++;
  let cap = 1; while (cap < n * 2 + 8) cap <<= 1;
  this.mask = cap - 1;
  this.hashes = new Uint32Array(cap);
  this.offsets = new Int32Array(cap).fill(-1);
  let start = 0, len = this.blob.length;
  for (let i = 0; i <= len; i++) {
    if (i === len || this.blob.charCodeAt(i) === 10) {
      if (i > start) {
        let name = this.blob.slice(start, i), h = fnv1a(name), slot = h & this.mask;
        while (this.offsets[slot] !== -1) slot = (slot + 1) & this.mask;
        this.hashes[slot] = h; this.offsets[slot] = start; this.size++;
      }
      start = i + 1;
    }
  }
}
HostSet.prototype.has = function (name) {
  if (!this.size) return false;
  let h = fnv1a(name), slot = h & this.mask, off;
  while ((off = this.offsets[slot]) !== -1) {
    if (this.hashes[slot] === h && this.blob.startsWith(name, off)) {
      let end = off + name.length;
      if (end === this.blob.length || this.blob.charCodeAt(end) === 10) return true;
    }
    slot = (slot + 1) & this.mask;
  }
  return false;
};

// The tables of a HostSet as a file beside its text (T-646): building them hashes every name, a second of the main
// thread on the device at each load; read back, they are one native copy. 16 bytes of header ("JHS1", the text's
// length, the count, the slots), then the hashes and the offsets, in the device's own byte order. A header that does
// not match the text read with it (another list, a torn write) is ignored and the tables are built and written again.
const IDX_MAGIC = 0x3153484a;   // "JHS1" little-endian
function writeIndex(file, set) {
  let cap = set.mask + 1, buf = new ArrayBuffer(16 + cap * 8);
  new Uint32Array(buf, 0, 4).set([IDX_MAGIC, set.blob.length, set.size, cap]);
  new Uint32Array(buf, 16, cap).set(set.hashes);
  new Int32Array(buf, 16 + cap * 4, cap).set(set.offsets);
  let fos = Cc["@mozilla.org/network/safe-file-output-stream;1"].createInstance(Ci.nsIFileOutputStream);
  fos.init(file, 0x02 | 0x08 | 0x20, 0o644, 0);
  let bos = Cc["@mozilla.org/binaryoutputstream;1"].createInstance(Ci.nsIBinaryOutputStream);
  bos.setOutputStream(fos);
  bos.writeByteArray(new Uint8Array(buf), buf.byteLength);
  fos.QueryInterface(Ci.nsISafeOutputStream).finish();
}
// writeIndex() off the main thread, as writeFileTextAsync(): done(ok, status)
function writeIndexAsync(file, set, done) {
  let cap = set.mask + 1, buf = new ArrayBuffer(16 + cap * 8);
  new Uint32Array(buf, 0, 4).set([IDX_MAGIC, set.blob.length, set.size, cap]);
  new Uint32Array(buf, 16, cap).set(set.hashes);
  new Int32Array(buf, 16 + cap * 4, cap).set(set.offsets);
  let src = Cc["@mozilla.org/io/arraybuffer-input-stream;1"].createInstance(Ci.nsIArrayBufferInputStream);
  src.setData(buf, 0, buf.byteLength);
  let fos = Cc["@mozilla.org/network/safe-file-output-stream;1"].createInstance(Ci.nsIFileOutputStream);
  fos.init(file, 0x02 | 0x08 | 0x20, 0o644, 0);
  NetUtil.asyncCopy(src, fos, (status) => done(Components.isSuccessCode(status), status));
}
function readIndex(file, blobLength) {
  if (!file.exists()) return null;
  let fis = Cc["@mozilla.org/network/file-input-stream;1"].createInstance(Ci.nsIFileInputStream);
  fis.init(file, -1, -1, 0);
  try {
    let bis = Cc["@mozilla.org/binaryinputstream;1"].createInstance(Ci.nsIBinaryInputStream);
    bis.setInputStream(fis);
    let total = fis.available();
    if (total < 16) return null;
    let head = new ArrayBuffer(16);
    if (bis.readArrayBuffer(16, head) !== 16) return null;
    let [magic, len, size, cap] = new Uint32Array(head);
    if (magic !== IDX_MAGIC || len !== blobLength || !cap || (cap & (cap - 1)) || size * 2 > cap || total !== 16 + cap * 8) return null;
    let body = new ArrayBuffer(cap * 8);
    if (bis.readArrayBuffer(cap * 8, body) !== cap * 8) return null;
    return {mask: cap - 1, size: size, hashes: new Uint32Array(body, 0, cap), offsets: new Int32Array(body, cap * 4, cap)};
  } finally { fis.close(); }
}
// A set from the cache's text, its tables read back when they were written for this text, else built and written
function cachedHostSet(name) {
  let blob = readFileText(profileFile(name)), idxFile = profileFile(name.replace(/\.txt$/, ".idx")), idx = null;
  try { idx = readIndex(idxFile, blob.length); } catch (e) { idx = null; }
  let set = new HostSet(blob, idx);
  if (!idx) { try { writeIndex(idxFile, set); } catch (e) { log("host index not written: " + e); } }
  return set;
}

// The per-host rule tables (paths, exceptions, site selectors: 750 KB of meta.json, a 300-420 ms parse on the device's
// first connect, T-646) as "host\tjson" lines, indexed like a HostSet by the part before the tab: get(host) finds the
// line in place and parses that host's rules alone, once (kept in a Map: a page asks the same few hosts many times).
function KeyedBlob(blob, idx) {
  this.blob = blob || ""; this.size = 0; this._parsed = new Map();
  if (idx) { this.mask = idx.mask; this.size = idx.size; this.hashes = idx.hashes; this.offsets = idx.offsets; return; }
  let n = 0;
  for (let i = 0; i < this.blob.length; i++) if (this.blob.charCodeAt(i) === 10) n++;
  if (this.blob.length && this.blob[this.blob.length - 1] !== "\n") n++;
  let cap = 1; while (cap < n * 2 + 8) cap <<= 1;
  this.mask = cap - 1;
  this.hashes = new Uint32Array(cap);
  this.offsets = new Int32Array(cap).fill(-1);
  let start = 0, len = this.blob.length;
  while (start < len) {
    let nl = this.blob.indexOf("\n", start); if (nl < 0) nl = len;
    let tab = this.blob.indexOf("\t", start);
    if (tab > start && tab < nl) {
      let h = fnv1a(this.blob.slice(start, tab)), slot = h & this.mask;
      while (this.offsets[slot] !== -1) slot = (slot + 1) & this.mask;
      this.hashes[slot] = h; this.offsets[slot] = start; this.size++;
    }
    start = nl + 1;
  }
}
KeyedBlob.prototype.get = function (key) {
  if (!this.size) return undefined;
  if (this._parsed.has(key)) return this._parsed.get(key);
  let h = fnv1a(key), slot = h & this.mask, off, v;
  while ((off = this.offsets[slot]) !== -1) {
    if (this.hashes[slot] === h && this.blob.startsWith(key, off) && this.blob.charCodeAt(off + key.length) === 9) {
      let s0 = off + key.length + 1, nl = this.blob.indexOf("\n", s0);
      try { v = JSON.parse(this.blob.slice(s0, nl < 0 ? this.blob.length : nl)); } catch (e) { v = undefined; }
      break;
    }
    slot = (slot + 1) & this.mask;
  }
  this._parsed.set(key, v);
  return v;
};
function kvText(o) { let a = []; for (let k in o) a.push(k + "\t" + JSON.stringify(o[k])); return a.join("\n"); }
// A table from the cache, its index read back when it was written for this text, else built and written
function cachedKeyed(name) {
  let blob = readFileText(profileFile(name)), idxFile = profileFile(name.replace(/\.kv$/, ".kidx")), idx = null;
  try { idx = readIndex(idxFile, blob.length); } catch (e) { idx = null; }
  let t = new KeyedBlob(blob, idx);
  if (!idx) { try { writeIndex(idxFile, t); } catch (e) { log("rule index not written: " + e); } }
  return t;
}
const KV_TABLES = [["paths", "paths.kv"], ["excRules", "excrules.kv"], ["site", "site.kv"]];

// The tables of a HostSet (keyed: of a KeyedBlob) built SLICE_MS at a time, each slice its own event, and handed to
// done() in the form readIndex() returns: the same slots as the constructors' own loops fill, so the index file written
// from them is the one a later load reads back. For the compile's end, which a page or a movie may be running beside.
function buildIndexSliced(blob, keyed, done) {
  let len = blob.length, n = 0, p = 0, counted = false, mask = 0, hashes = null, offsets = null, size = 0, start = 0;
  function slice() {
    try {
      let until = Date.now() + sliceBudget(), k = 0;
      if (!counted) {   // the lines first: the tables' size comes from their number
        for (;;) {
          let q = blob.indexOf("\n", p); if (q < 0) break;
          n++; p = q + 1;
          if ((++k & 255) === 0 && Date.now() >= until) { setTimeout(slice, 0); return; }
        }
        if (len && blob[len - 1] !== "\n") n++;
        let cap = 1; while (cap < n * 2 + 8) cap <<= 1;
        mask = cap - 1; hashes = new Uint32Array(cap); offsets = new Int32Array(cap).fill(-1); counted = true;
      }
      while (start < len) {
        let nl = blob.indexOf("\n", start); if (nl < 0) nl = len;
        let end = nl;
        if (keyed) { let tab = blob.indexOf("\t", start); end = (tab > start && tab < nl) ? tab : -1; }
        if (end > start) {
          let h = fnv1a(blob.slice(start, end)), slot = h & mask;
          while (offsets[slot] !== -1) slot = (slot + 1) & mask;
          hashes[slot] = h; offsets[slot] = start; size++;
        }
        start = nl + 1;
        if ((++k & 63) === 0 && Date.now() >= until) { setTimeout(slice, 0); return; }
      }
    } catch (e) { done(null); return; }   // no tables: the constructor builds them itself, and the run goes on
    done({mask: mask, size: size, hashes: hashes, offsets: offsets});
  }
  slice();
}
// Steps run one an event, in order: [name, fn(next, fail)], a step calling next() when it is done (at once, or from a
// later event of its own: a write that ends on another thread, an index built in slices) or fail(error). A step that
// throws or fails ends the run: failed(name, error), once. done(report): how long the whole took and each step whose
// own event held the main thread 60 ms or more, for the log.
function runSteps(steps, done, failed) {
  let i = 0, t0 = Date.now(), longOnes = [], dead = false;
  function fail(name, e) { if (dead) return; dead = true; failed(name, e); }
  function next() {
    if (dead) return;
    if (i >= steps.length) { done("in " + steps.length + " steps over " + (Date.now() - t0) + " ms; the steps of 60 ms and more: " + (longOnes.join(", ") || "none")); return; }
    let [name, fn] = steps[i++];
    setTimeout(() => {
      let s0 = Date.now();
      try { fn(next, (e) => fail(name, e)); } catch (e) { fail(name, e); }
      let ms = Date.now() - s0; if (ms >= 60) longOnes.push(name + " " + ms);
    }, 0);
  }
  next();
}

function mapToObj(m) { let o = {}; for (let [k, v] of m) o[k] = v; return o; }
function objToMap(o) { let m = new Map(); for (let k in o) m.set(k, o[k]); return m; }
// The cache: the three host blobs as their own files, read straight into the strings the HostSets
// keep (a 3 MB JSON of everything cost a 3 MB string, its parse and what the allocator kept of
// both: +13 MB resident on the device, 2026-10-15), and the small maps, the CSS and the counts in
// meta.json.
// null when there is no cache for these versions and this compiler
// The load's phases on the main thread (T-631's split: the first card's connect waited 1.7 s on this), logged once a load
var gLoadTimes = null;
function readCache(versions) {
  let t0 = Date.now();
  let mf = profileFile("meta.json");
  if (!mf.exists()) return null;
  let c = JSON.parse(readFileText(mf));
  if (c.compiler !== COMPILER_VERSION || c.versions.easylist !== versions.easylist || c.versions.easyprivacy !== versions.easyprivacy) return null;
  for (let n of ["hosts.txt", "tp.txt", "exc.txt", "cosmetic.css"]) if (!profileFile(n).exists()) return null;
  // a cache written before the tables moved out of meta.json (T-646): written out once from it, meta.json rewritten small
  if (!c.kv || KV_TABLES.some(([k, f]) => !profileFile(f).exists())) {
    if (c.kv) return null;   // a table file is missing: compile again
    for (let [k, f] of KV_TABLES) writeFileText(profileFile(f), kvText(c[k] || {}));
    for (let [k] of KV_TABLES) delete c[k];
    c.kv = true;
    writeFileText(mf, JSON.stringify(c));
    log("cache: the rule tables moved out of meta.json");
  }
  let t1 = Date.now();
  let hosts = cachedHostSet("hosts.txt"), tp = cachedHostSet("tp.txt"), excHosts = cachedHostSet("exc.txt");
  let t2 = Date.now();
  let r = {hosts: hosts, tp: tp, excHosts: excHosts,
          typed: objToMap(c.typed || {}), paths: cachedKeyed("paths.kv"), excRules: cachedKeyed("excrules.kv"),
          css: null, site: cachedKeyed("site.kv"), excSel: c.excSel || {}, gh: c.gh || {hosts: [], prefixes: []}, counts: c.counts};
  gLoadTimes = {meta: t1 - t0, sets: t2 - t1, maps: Date.now() - t2};
  return r;
}

function JihadContentBlocker() {
  this.wrappedJSObject = this;
  this._enabled = boolPref(PREF_ENABLED, true);
  this._cosmetic = boolPref(PREF_COSMETIC, true);
  this._log = boolPref(PREF_LOG, false);
  this._trace = boolPref(PREF_TRACE, false);
  this._extra = parseExtra((function () { try { return Services.prefs.getCharPref(PREF_EXTRA); } catch (e) { return ""; } })());
  this._noDisk = parseExtra((function () { try { return Services.prefs.getCharPref(PREF_NODISK); } catch (e) { return ""; } })());
  this._hosts = null; this._tp = null; this._excHosts = null;
  this._typed = new Map(); this._paths = new Map(); this._excRules = new Map(); this._site = new Map();
  this._excSel = {}; this._gh = {hosts: [], prefixes: []};   // T-522: the site-excepted generic selectors, the generic-hide hosts
  this._versions = {easylist: "", easyprivacy: ""};
  this._counts = null;
  this._count = 0;                     // refusals this session
  this._sheetURI = null;
  this._updating = false;
  this._lastError = "";
  this._lastDocAt = 0;
  this._soonTimer = null;
  this._noLists = false;
  try { Services.prefs.addObserver("jihad.blocking.", this, false); } catch (e) {}
  try { Services.obs.addObserver(this, "document-element-inserted", false); } catch (e) {}
  try { Services.obs.addObserver(this, "http-on-modify-request", false); } catch (e) {}
  // T-711, T-713: a document's redirect to a mailto:, tel: or sms: address (redirectHandoff), a fresh response or one
  // from the cache (a 301 is kept there), whatever the lists' state
  try { Services.obs.addObserver(this, "http-on-examine-response", false); } catch (e) {}
  try { Services.obs.addObserver(this, "http-on-examine-cached-response", false); } catch (e) {}
  try { Services.obs.addObserver(this, "http-on-examine-merged-response", false); } catch (e) {}
  // ON DEMAND (R6, 2026-10-15): every variant's daemon runs from boot, and three of them holding
  // the lists cost ~80 MB of a 1 GB device that then refused new cards. The daemon says when a
  // card connects and when the last one leaves (jihad-client-connected / -disconnected, the
  // data the count of clients); the lists load on the first card and are dropped after ten idle
  // minutes. The first page after a long idle gets its first seconds without blocking.
  try { Services.obs.addObserver(this, "jihad-client-connected", false); } catch (e) {}
  try { Services.obs.addObserver(this, "jihad-client-disconnected", false); } catch (e) {}
  try { Services.obs.addObserver(this, "jihad-memory-shed", false); } catch (e) {}
  try { Services.obs.addObserver(this, "jihad-daemon-pace", false); } catch (e) {}
  try { Services.obs.addObserver(this, "plugin-crashed", false); } catch (e) {}
  this._clients = 0; this._unloadTimer = null; this._loading = false;
  // The browser's identity lives in its own component (jihadUserAgent.js); started here as well
  // as by the daemon, so the two come up together whichever is created first.
  try { Cc["@riverstonerelay.net/jihad/user-agent;1"].getService(Ci.nsISupports); } catch (e) {}
  this._timer = setInterval(() => this._maybeUpdate(false), UPDATE_CHECK_MS);
  // the first look: 90 to 210 s after the start, or when a test's preference says
  let first = intPref(PREF_FIRST_LOOK, 0);
  // (a test's look is not put off by a page that started within 20 s of it)
  setTimeout(() => { if (first > 0) this._lastDocAt = 0; this._maybeUpdate(false); }, (first > 0 ? first : 90 + Math.floor(Math.random() * 120)) * 1000);
}

JihadContentBlocker.prototype = {
  classID: Components.ID("{3c7e1b9a-5d24-4f6e-8a0b-9e2d4c6f1a37}"),
  QueryInterface: XPCOMUtils.generateQI([Ci.nsIContentPolicy, Ci.nsIObserver, Ci.nsISupportsWeakReference]),

  // ── nsIObserver ──
  observe: function (subject, topic, data) {
    if (topic === "jihad-client-connected") {
      this._clients = parseInt(data, 10) || (this._clients + 1);
      if (this._unloadTimer) { clearTimeout(this._unloadTimer); this._unloadTimer = null; }
      // (an update under way installs the lists at its end, and its cache is half written until then)
      if (!this._hosts && !this._loading && !this._updating) { this._loading = true; this._load(); }
      return;
    }
    // cavekit-device-headroom.md R1: the daemon stopped a page or a player for memory. What it held is freed only by a
    // cycle collection, a GC and a cycle collection again (as after the last card, below); 2 s on, once the stopped
    // page's replacement has committed.
    // Twice: at 2 s the replacement had not always committed and the page was still held (2026-11-07: 666 MB, then 85).
    if (topic === "jihad-daemon-pace") { gDaemonPace = data; return; }
    if (topic === "plugin-crashed") { flashStopped(); return; }
    if (topic === "jihad-memory-shed") { setTimeout(() => this._collect("after a memory shed"), 2000); setTimeout(() => this._collect("after a memory shed, again"), 6000); return; }
    if (topic === "jihad-client-disconnected") {
      this._clients = parseInt(data, 10); if (isNaN(this._clients)) this._clients = Math.max(0, this._clients - 1);
      if (this._clients === 0) {
        if (!this._unloadTimer) this._unloadTimer = setTimeout(() => { this._unloadTimer = null; if (this._clients === 0) this._unload(); }, UNLOAD_AFTER_IDLE_MS);
        // The last card gone (R6, 2026-10-16): after three heavy pages the daemon kept ~190 MB with
        // nothing open, the daemon's purge notwithstanding. A closed window's compartment is freed
        // only after a cycle collection, a GC and a cycle collection again; done here from chrome
        // once the card's teardown has settled, with the compartment count logged so a zombie
        // window shows as "user compartments > 0" with no card.
        setTimeout(() => this._collectAfterLastCard(), 3000);
      }
      return;
    }
    if (topic === "document-element-inserted") {
      this._lastDocAt = Date.now(); this._siteSheetFor(subject); flashWatchTaps(subject); popupWatch(subject);
      return;
    }
    if (topic === "http-on-modify-request") { this._onRequest(subject); return; }
    if (topic === "http-on-examine-response" || topic === "http-on-examine-cached-response" ||
        topic === "http-on-examine-merged-response") { redirectHandoff(subject); return; }
    if (topic !== "nsPref:changed") return;
    if (data === PREF_ENABLED) { this._enabled = boolPref(PREF_ENABLED, true); log("blocking " + (this._enabled ? "on" : "off")); this._applySheet(); }
    else if (data === PREF_COSMETIC) { this._cosmetic = boolPref(PREF_COSMETIC, true); this._applySheet(); }
    else if (data === PREF_LOG) { this._log = boolPref(PREF_LOG, false); }
    else if (data === PREF_TRACE) { this._trace = boolPref(PREF_TRACE, false); }
    else if (data === PREF_NODISK) { this._noDisk = parseExtra((function () { try { return Services.prefs.getCharPref(PREF_NODISK); } catch (e) { return ""; } })()); }
    else if (data === PREF_EXTRA) { this._extra = parseExtra((function () { try { return Services.prefs.getCharPref(PREF_EXTRA); } catch (e) { return ""; } })()); log("extra path rules: " + this._extra.length); }
  },

  // ── nsIContentPolicy ──
  shouldLoad: function (type, location, origin, context, mime, extra, principal) {
    // THE SYSTEM'S HANDOFFS (2026-11-28, cavekit-navigation-events.md R6): a page's link or script going to a scheme the
    // web does not load (mailto:, tel:, sms:, ...) never reaches the daemon's openUrl, where the card's rules are
    // applied: Gecko hands it to its external protocols with no document load. Asked of the daemon first, whatever the
    // lists' state: "1" is a rule that took it (the card opens the app), and the load is refused.
    if ((type === Ci.nsIContentPolicy.TYPE_DOCUMENT || type === Ci.nsIContentPolicy.TYPE_SUBDOCUMENT) && handedOff(location, context))
      return Ci.nsIContentPolicy.REJECT_REQUEST;
    if (!this._enabled || !this._hosts || NEVER_TYPES[type]) return Ci.nsIContentPolicy.ACCEPT;
    let page = null, self = this;
    let pageHost = () => { if (page === null) page = self._pageHost(context, origin); return page; };
    let no = this._decide(type, location, pageHost);
    if (this._trace) { let u = ""; try { u = location.spec; } catch (e) {} log("trace " + (no ? "refused " : "taken ") + (TYPE_NAMES[type] || type) + " " + u.slice(0, u.indexOf("/videoplayback") > 0 ? 600 : 160)); }   // a video's itag and mime come late in its address
    return no ? Ci.nsIContentPolicy.REJECT_REQUEST : Ci.nsIContentPolicy.ACCEPT;
  },
  // asked once for each element about to be handed to a plugin (and for documents): the Flash guard's refusal
  shouldProcess: function (type, location, origin, context, mime) {
    return flashHeld(mime) ? Ci.nsIContentPolicy.REJECT_TYPE : Ci.nsIContentPolicy.ACCEPT;
  },

  // A redirected channel: the policy saw the first address only (inspector F-18).
  _onRequest: function (subject) {
    // the loads kept off the disk cache: before the lists' gate, with or without them
    if (this._noDisk.length) {
      try {
        let ch = subject.QueryInterface(Ci.nsIHttpChannel), host = ch.URI.asciiHost.toLowerCase(), path = null;
        for (let r of this._noDisk) {
          if (!(host === r.h || host.endsWith("." + r.h))) continue;
          if (path === null) path = ch.URI.path.toLowerCase();
          if (path.indexOf(r.p) === 0) { ch.loadFlags |= Ci.nsIRequest.INHIBIT_PERSISTENT_CACHING; break; }
        }
      } catch (e) {}
    }
    if (!this._enabled || !this._hosts) return;
    try {
      let ch = subject.QueryInterface(Ci.nsIHttpChannel);
      if (!(ch.loadFlags & Ci.nsIChannel.LOAD_REPLACE)) return;
      let li = ch.loadInfo;
      if (!li) return;
      let type = li.externalContentPolicyType;
      if (NEVER_TYPES[type]) return;
      let self = this, page = null;
      let pageHost = () => {
        if (page === null) {
          page = "";
          try { let d = li.loadingDocument; if (d && d.defaultView && d.defaultView.top) d = d.defaultView.top.document; if (d && d.documentURIObject) page = d.documentURIObject.asciiHost.toLowerCase(); } catch (e) {}
          if (!page) { try { page = li.loadingPrincipal.URI.asciiHost.toLowerCase(); } catch (e) {} }
        }
        return page;
      };
      if (this._decide(type, ch.URI, pageHost)) ch.cancel(Cr.NS_BINDING_ABORTED);
    } catch (e) {}
  },

  // true = refuse. pageHost is a function (computed only when a rule needs it, inspector F-17).
  _decide: function (type, location, pageHost) {
    let scheme;
    try { scheme = location.scheme; } catch (e) { return false; }
    if (scheme !== "http" && scheme !== "https" && scheme !== "ws" && scheme !== "wss") return false;
    let host;
    try { host = location.asciiHost.toLowerCase(); } catch (e) { return false; }
    if (!host) return false;
    if (host[host.length - 1] === ".") host = host.slice(0, -1);
    let bit = TYPE_BIT_OF[type] || 0, path = null, thirdParty = null, self = this;
    let getPath = () => { if (path === null) { try { path = location.path.toLowerCase(); } catch (e) { path = ""; } } return path; };
    let isTP = () => { if (thirdParty === null) thirdParty = self._isThirdParty(host, pageHost()); return thirdParty; };
    let partyOk = (p) => p === 0 || (p === 1 ? isTP() : !isTP());
    // 1. exceptions, at every level, first (inspector F-2, F-9)
    for (let h = host; ;) {
      if (this._excHosts.has(h)) return false;
      let ex = this._excRules.get(h);
      if (ex) for (let r of ex) {
        if (r.p && getPath().indexOf(r.p) !== 0) continue;
        if (r.types && !(r.types & bit)) continue;
        if (!partyOk(r.party)) continue;
        if (r.domains && !domainMatches(r.domains, pageHost())) continue;
        if (r.notDomains && domainMatches(r.notDomains, pageHost())) continue;
        return false;
      }
      let dot = h.indexOf("."); if (dot < 0) break; h = h.slice(dot + 1); if (h.indexOf(".") < 0) break;
    }
    // 2. path rules (they apply on the page's own host too: MDN's /pong/ is first-party); the browser's own first
    for (let r of this._extra) { if ((host === r.h || host.endsWith("." + r.h)) && getPath().indexOf(r.p) === 0) return this._refused("extra " + r.h + r.p, type); }
    for (let h = host; ;) {
      let ps = this._paths.get(h);
      if (ps) for (let r of ps) { if (getPath().indexOf(r.p) === 0 && partyOk(r.party)) return this._refused("path " + h + r.p, type); }
      let dot = h.indexOf("."); if (dot < 0) break; h = h.slice(dot + 1); if (h.indexOf(".") < 0) break;
    }
    // 3. host rules: never for the page's own host
    if (pageHost() === host) return false;
    for (let h = host; ;) {
      if (this._hosts.has(h)) return this._refused(h, type);
      if (this._tp.has(h) && isTP()) return this._refused(h + "$third-party", type);
      let ts = this._typed.get(h);
      if (ts) for (let r of ts) { if ((r.types === 0 || (r.types & bit)) && partyOk(r.party)) return this._refused(h + "$typed", type); }
      let dot = h.indexOf("."); if (dot < 0) break; h = h.slice(dot + 1); if (h.indexOf(".") < 0) break;
    }
    return false;
  },
  _refused: function (rule, type) {
    this._count++;
    if (this._log) log("blocked " + (TYPE_NAMES[type] || type) + " by " + rule);
    return true;
  },
  _baseDomain: function (host) { try { return Services.eTLD.getBaseDomainFromHost(host, 0); } catch (e) { return host; } },
  _isThirdParty: function (host, pageHost) { return !pageHost || this._baseDomain(host) !== this._baseDomain(pageHost); },
  _pageHost: function (context, origin) {
    let doc = null;
    try {
      if (context) {
        if (context instanceof Ci.nsIDOMDocument) doc = context;
        else if (context instanceof Ci.nsIDOMNode) doc = context.ownerDocument;
        else if (context instanceof Ci.nsIDOMWindow) doc = context.document;
      }
      if (doc && doc.defaultView && doc.defaultView.top && doc.defaultView.top.document) doc = doc.defaultView.top.document;
      if (doc && doc.documentURIObject) { let h = doc.documentURIObject.asciiHost; if (h) return h.toLowerCase(); }
    } catch (e) {}
    try { if (origin) { let h = origin.asciiHost; if (h) return h.toLowerCase(); } } catch (e) {}
    return "";
  },

  // ── loading: the cache, or a compile of the raw lists ──
  // Whichever copy is newer: the bundled snapshot (a package upgrade may carry a newer one) or
  // the profile's download (inspector F-14).
  _rawFile: function (name) {
    let b = bundledFile(name), p = profileFile(name + ".txt");
    let bv = b.exists() ? versionOfFile(b) : "", pv = (p.exists() && p.fileSize > 1000) ? versionOfFile(p) : "";
    if (pv && pv >= bv) return p;
    return b.exists() ? b : (p.exists() ? p : b);
  },
  _load: function () {
    try {
      let files = {}, versions = {};
      for (let l of LISTS) {
        let f = this._rawFile(l.name);
        if (!f.exists()) { log("no list file: " + f.path); continue; }
        files[l.name] = f; versions[l.name] = versionOfFile(f);
      }
      if (!files.easylist && !files.easyprivacy) { this._noLists = true; this._loading = false; log("no lists: nothing is blocked"); return; }
      try {
        let c = readCache(versions);
        if (c) {
          this._loading = false; let t0 = Date.now(); this._install(c, versions, "cache");
          if (gLoadTimes) log("load from the cache on the main thread: meta.json " + gLoadTimes.meta + " ms, host sets " + gLoadTimes.sets + " ms, maps " + gLoadTimes.maps + " ms, install " + (Date.now() - t0) + " ms");
          return;
        }
      } catch (e) { log("cache unreadable, recompiling: " + e); }
      let texts = [files.easylist ? readFileText(files.easylist) : "", files.easyprivacy ? readFileText(files.easyprivacy) : ""];
      gFirstCompile = true;   // until _install
      compile(texts, (r) => this._afterCompile(r, versions, "compiled", null));
    } catch (e) { this._loading = false; gFirstCompile = false; log("load failed: " + e); }
  },
  // The compile's result made into the cache's form, installed, and the cache written. The sets and
  // tables are built on the very texts their files get: new strings, so the raw list text can be
  // collected (SpiderMonkey keeps the pieces of a split text as dependent strings, inspector F-5),
  // and what a later load reads back from the files. Every loop in slices, a step an event
  // (runSteps, drive, buildIndexSliced), every file written off this thread and not waited for but
  // the sheet's, which the install registers by its file: as one event all of this was 5.5 to 7 s
  // of the main thread on the device. meta.json is taken away first and written last, when every
  // other file is whole: a run cut short leaves no cache that reads as one, and the next load
  // compiles again. after(): called once the lists are installed, whichever way.
  _afterCompile: function (r, versions, how, after) {
    let self = this, c = {}, steps = [], pending = 0, lost = "", idle = null;
    let lastResort = (why) => {   // keep working from the compile's own sets
      log(why);
      if (!r) { self._loading = false; if (after) after(); return; }   // the install itself failed: nothing more to try
      let k = {hosts: new HostSet(Array.from(r.hosts).join("\n")), tp: new HostSet(Array.from(r.tp).join("\n")), excHosts: new HostSet(Array.from(r.excHosts).join("\n")),
               typed: r.typed, paths: r.paths, excRules: r.excRules, css: null, site: objToMap(r.site || {}), excSel: r.excSel || {}, gh: r.gh || {hosts: [], prefixes: []}, counts: r.counts};
      r = null; self._loading = false; self._install(k, versions, how);
      if (after) after();
    };
    // a file begun and not waited for; the last step waits for them all
    let settled = (name) => (ok, st) => { if (!ok && !lost) lost = name + " (status " + st + ")"; if (--pending === 0 && idle) { let f = idle; idle = null; f(); } };
    let begin = (name, start) => { pending++; try { start(settled(name)); } catch (e) { settled(name)(false, e); } };
    steps.push(["the old cache's meta.json and indexes away", (next) => {
      for (let n of ["meta.json", "hosts.idx", "tp.idx", "exc.idx", "paths.kidx", "excrules.kidx", "site.kidx"]) { try { let f = profileFile(n); if (f.exists()) f.remove(false); } catch (e) {} }
      next();
    }]);
    steps.push(["cosmetic.css", (next, fail) => writeFileTextAsync(profileFile("cosmetic.css"), r.css, (ok, st) => ok ? next() : fail("not written, status " + st))]);
    // a table: its text made in slices and its file begun, its index built in slices on that text and its file begun
    let table = (k, file, keyed, text) => steps.push([file, (next, fail) => drive(text(), (t) => {
      begin(file, (done) => writeFileTextAsync(profileFile(file), t, done));
      buildIndexSliced(t, keyed, (idx) => {
        try {
          c[k] = keyed ? new KeyedBlob(t, idx) : new HostSet(t, idx);
          let idxName = file.replace(/\.(txt|kv)$/, keyed ? ".kidx" : ".idx");
          begin(idxName, (done) => writeIndexAsync(profileFile(idxName), c[k], done));
        } catch (e) { fail(e); return; }
        next();
      });
    }, fail)]);
    table("hosts", "hosts.txt", false, () => joinedSliced(r.hosts));
    table("tp", "tp.txt", false, () => joinedSliced(r.tp));
    table("excHosts", "exc.txt", false, () => joinedSliced(r.excHosts));
    table("paths", "paths.kv", true, () => kvTextSliced(r.paths));
    table("excRules", "excrules.kv", true, () => kvTextSliced(r.excRules));
    table("site", "site.kv", true, () => kvTextSliced(pairsOf(r.site || {})));
    let metaText = "";
    steps.push(["install", (next) => {
      metaText = JSON.stringify({compiler: COMPILER_VERSION, versions: versions, typed: mapToObj(r.typed), kv: true,
                                 excSel: r.excSel || {}, gh: r.gh || {hosts: [], prefixes: []}, counts: r.counts});
      let meta = JSON.parse(metaText);   // as a load reads it
      c.typed = objToMap(meta.typed || {}); c.css = null; c.excSel = meta.excSel || {}; c.gh = meta.gh || {hosts: [], prefixes: []}; c.counts = meta.counts;
      r = null; self._loading = false;
      self._install(c, versions, how);
      if (after) { let f = after; after = null; f(); }
      next();
    }]);
    steps.push(["the files' ends", (next) => { if (pending === 0) next(); else idle = next; }]);
    steps.push(["meta.json", (next) => {
      if (lost) { log("the cache is not whole (" + lost + " not written): no meta.json, the next load compiles again"); next(); return; }
      writeFileTextAsync(profileFile("meta.json"), metaText, (ok, st) => { if (!ok) log("meta.json not written, status " + st + ": the next load compiles again"); next(); });
    }]);
    runSteps(steps,
      (report) => log("after the compile: installed and the cache written " + report),
      (name, e) => lastResort("the cache's form not made (" + name + ": " + e + "): the compile's own sets installed"));
  },
  _collectAfterLastCard: function () {
    if (this._clients !== 0) return;
    this._collect("after the last card");
  },
  _collect: function (why) {
    try { Cu.forceCC(); Cu.forceShrinkingGC(); Cu.forceCC(); Cu.forceShrinkingGC(); } catch (e) { log("collect: " + e); }
    try { Services.obs.notifyObservers(null, "jihad-blocker-installed", null); } catch (e) {}   // the daemon trims again
    setTimeout(() => {
      try {
        let mr = Cc["@mozilla.org/memory-reporter-manager;1"].getService(Ci.nsIMemoryReporterManager);
        let fig = (name) => { try { return (mr[name] / 1048576).toFixed(1) + " MB"; } catch (e) { return "n/a"; } };
        let comps = "n/a"; try { comps = mr.JSMainRuntimeCompartmentsSystem + "+" + mr.JSMainRuntimeCompartmentsUser; } catch (e) {}
        let ghosts = "n/a"; try { ghosts = String(mr.ghostWindows); } catch (e) {}
        log(why + ": resident " + fig("residentFast") + ", JS GC heap " + fig("JSMainRuntimeGCHeap") + ", compartments " + comps + " (system+user; user > 0 with no card = a zombie window), ghost windows " + ghosts);
        // The full report, for the investigation of what holds a closed window (R6, 2026-10-16):
        // <profile>/jihad-blocklists/memory-last-card.json.gz, as about:memory would show it.
        if (boolPref("jihad.blocking.memoryDump", false)) {
          let f = profileFile("memory-last-card.json.gz");
          let dumper = Cc["@mozilla.org/memory-info-dumper;1"].getService(Ci.nsIMemoryInfoDumper);
          dumper.dumpMemoryReportsToNamedFile(f.path, () => log("memory report written: " + f.path), null, false);
        }
      } catch (e) { log("memory reporter: " + e); }
    }, 2000);
  },
  _unload: function () {
    if (!this._hosts) return;
    this._hosts = null; this._tp = null; this._excHosts = null;
    this._typed = new Map(); this._paths = new Map(); this._excRules = new Map(); this._site = new Map();
    this._excSel = {}; this._gh = {hosts: [], prefixes: []};
    this._applySheet();
    log("idle ten minutes with no card: the lists dropped (they load again with the next card)");
    try { Services.obs.notifyObservers(null, "jihad-blocker-installed", null); } catch (e) {}   // the daemon trims
    setTimeout(() => { try { Services.obs.notifyObservers(null, "memory-pressure", "heap-minimize"); } catch (e) {} }, 500);
  },
  _install: function (r, versions, how) {
    gFirstCompile = false;
    this._hosts = r.hosts; this._tp = r.tp; this._excHosts = r.excHosts; this._typed = r.typed; this._paths = r.paths;
    if (how !== "update") this._checkSoon();   // T-487: lists loaded after the timer's early look
    this._excRules = r.excRules; this._site = r.site; this._counts = r.counts;
    this._versions = versions;
    try { Services.prefs.setCharPref(PREF_VERSIONS, (versions.easylist || "-") + "/" + (versions.easyprivacy || "-")); } catch (e) {}
    if (intPref(PREF_LAST, 0) === 0) setIntPref(PREF_LAST, versionToSeconds(versions.easylist) || now());
    let c = r.counts;
    log(how + ": EasyList " + versions.easylist + ", EasyPrivacy " + versions.easyprivacy + " - hosts " + r.hosts.size +
        ", third-party " + r.tp.size + ", typed " + r.typed.size + ", path " + c.path + ", exceptions " + c.exc + "+" + c.excTyped +
        ", generichide " + c.generichide + ", selectors " + c.cosmetic + " (less " + c.cosmeticExc + "), site selectors " + c.siteCosmetic +
        " (less " + c.siteCosmeticExc + ", per document), bad selectors " + c.badSelector + ", skipped " + c.skipped +
        (c.ms !== undefined && how !== "cache" ? ", " + c.ms + " ms" : ""));   // nor the old compile's time here (the review 2026-11-27, H-013)
    // (not for a load from the cache: its counts carry the numbers of the compile that made it, and the line read as a
    // compile at every start of a daemon whose cache an update had written; Mojo's memory was chased down that way, 2026-11-25)
    if (c.slices !== undefined && how !== "cache") log("the compile: " + c.ms + " ms in " + c.slices + " slices, the longest " + c.longestSliceMs + " ms, its finish " + c.finishMs + " ms");
    // the generic sheet is the cache's cosmetic.css, registered as it is
    this._applySheet();
    // T-522: the generic selectors some site excepts travel with the per-document sheet (_siteSheetFor)
    this._excSel = r.excSel || {}; this._gh = r.gh || {hosts: [], prefixes: []};
    log("excepted generic selectors, per document: " + Object.keys(this._excSel).length + "; generic-hide sites " + this._gh.hosts.length + " and " + this._gh.prefixes.length + " address prefixes");
    // The parse of a 3 MB cache (or a compile) leaves the JS heap and the allocator holding what
    // it no longer needs; on a 1 GB tablet that showed as +36 MB of RSS at idle (device
    // 2026-10-15, the stylesheet itself cost nothing). Ask for a collection and a purge once the
    // sets are in place: at start nothing is cached yet, after an update (every 4 days) the
    // engine's caches refill as the user browses.
    // After an update with a card open the collection waits: it is one event of a second on the device (a full
    // collection, not a sliced one), and what the card shows stops for it (a playing movie, T-578). The card's own
    // collections take the compile's garbage as they come, and the last card's leaving collects and trims as ever
    // (_collectAfterLastCard).
    if (how === "update" && this._clients > 0) { log("an update beside a card: the full collection waits for the last card to leave"); return; }
    setTimeout(() => {
      try { Services.obs.notifyObservers(null, "memory-pressure", "heap-minimize"); } catch (e) {}
      try { Services.obs.notifyObservers(null, "jihad-blocker-installed", null); } catch (e) {}   // the daemon: malloc_trim
      // Where the memory sits (R6): the JS GC heap and the allocator's heap, in MB, after the purge.
      setTimeout(() => {
        try {
          let mr = Cc["@mozilla.org/memory-reporter-manager;1"].getService(Ci.nsIMemoryReporterManager);
          // each figure on its own: heapAllocated is jemalloc's and this build has none (NS_ERROR_NOT_AVAILABLE)
          let fig = (name) => { try { return (mr[name] / 1048576).toFixed(1) + " MB"; } catch (e) { return "n/a"; } };
          log("memory after install: resident " + fig("residentFast") + ", heap-allocated " + fig("heapAllocated") +
              ", JS GC heap " + fig("JSMainRuntimeGCHeap") + ", JS temporary peak " + fig("JSMainRuntimeTemporaryPeak") +
              ", JS compartments " + (function () { try { return mr.JSMainRuntimeCompartmentsSystem + "+" + mr.JSMainRuntimeCompartmentsUser; } catch (e) { return "n/a"; } })());
        } catch (e) { log("memory reporter: " + e); }
      }, 3000);
    }, 2000);
  },

  // ── hiding ──
  _applySheet: function () {
    try {
      let sss = Cc["@mozilla.org/content/style-sheet-service;1"].getService(Ci.nsIStyleSheetService);
      if (this._sheetURI && sss.sheetRegistered(this._sheetURI, sss.USER_SHEET)) sss.unregisterSheet(this._sheetURI, sss.USER_SHEET);
      this._sheetURI = null;
      if (!this._cosmetic || !this._enabled || !this._hosts) return;   // the master switch gates hiding too (F-15)
      let f = profileFile("cosmetic.css");
      if (!f.exists()) return;
      this._sheetURI = Services.io.newFileURI(f);
      let t0 = Date.now();
      sss.loadAndRegisterSheet(this._sheetURI, sss.USER_SHEET);
      log("hiding on (" + (this._counts ? this._counts.cosmetic : "?") + " generic selectors), the sheet registered in " + (Date.now() - t0) + " ms");
    } catch (e) { log("sheet failed: " + e); this._sheetURI = null; }
  },
  _siteSheetFor: function (doc) {
    try {
      if (!this._cosmetic || !this._enabled || !this._hosts) return;
      let uri = doc.documentURIObject;
      if (!uri || (uri.scheme !== "http" && uri.scheme !== "https")) return;
      let win = doc.defaultView;
      if (!win) return;
      let host = uri.asciiHost.toLowerCase(), h = host, sels = [];
      for (;;) {
        let a = this._site.get(h);
        if (a) sels.push(...a);
        let dot = h.indexOf("."); if (dot < 0) break; h = h.slice(dot + 1); if (h.indexOf(".") < 0) break;
      }
      // T-522: the generic selectors some site excepts, for every host that is not that site (the
      // global sheet carries no group for them); none on a $generichide site, as the global sheet has none
      if (!this._genericHidden(uri, host)) {
        for (let sel in this._excSel) {
          let doms = this._excSel[sel], hit = false;
          for (let d of doms) if (host === d || host.endsWith("." + d)) { hit = true; break; }
          if (!hit) sels.push(sel);
        }
      }
      if (!sels.length) return;
      let css = sels.map(sel => sel + "{display:none!important}").join("\n");
      let utils = win.QueryInterface(Ci.nsIInterfaceRequestor).getInterface(Ci.nsIDOMWindowUtils);
      utils.loadSheetUsingURIString("data:text/css;charset=utf-8," + encodeURIComponent(css), utils.USER_SHEET);
    } catch (e) { log("site sheet: " + e); }
  },
  // T-522: is this document on a site EasyList takes out of generic hiding (@@||host^$generichide, or
  // an address prefix such as @@://192.168.$generichide)? The global sheet's one regexp says the same.
  _genericHidden: function (uri, host) {
    for (let g of this._gh.hosts) if (host === g || host.endsWith("." + g)) return true;
    let spec = uri.spec;
    for (let p of this._gh.prefixes) if (spec.startsWith("http://" + p) || spec.startsWith("https://" + p)) return true;
    return false;
  },

  // ── updates ──
  _maybeUpdate: function (force) {
    if (this._updating || !this._hosts) return;
    let t = now(), last = intPref(PREF_LAST, 0), attempt = intPref(PREF_ATTEMPT, 0);
    if (last > t) { last = t; setIntPref(PREF_LAST, t); }                 // a clock corrected backwards
    if (!force) {
      if (t - last < UPDATE_EVERY_S) return;
      if (t - attempt < RETRY_AFTER_S) return;                             // a failed try: a day's rest
      if (Date.now() - this._lastDocAt < QUIET_AFTER_DOC_MS) {             // not while a page starts (R5)
        this._checkSoon();   // T-487: due, so again when it is quiet, not at the next 6-hour look
        return;
      }
    }
    this._updating = true; this._lastError = "";
    setIntPref(PREF_ATTEMPT, t);
    let got = {}, pending = LISTS.length, self = this;
    function done() {
      try {
        let newer = LISTS.filter(l => got[l.name] && versionOf(got[l.name]) > (self._versions[l.name] || ""));
        if (!newer.length) {
          if (!self._lastError) { log("update: nothing newer than " + self._versions.easylist + "/" + self._versions.easyprivacy); setIntPref(PREF_LAST, t); }
          self._updating = false; return;
        }
        let texts = {}, versions = {};
        for (let l of LISTS) {
          let t2 = (got[l.name] && versionOf(got[l.name]) > (self._versions[l.name] || "")) ? got[l.name] : readFileText(self._rawFile(l.name));
          texts[l.name] = t2; versions[l.name] = versionOf(t2);
        }
        compile([texts.easylist, texts.easyprivacy], (r) => {
          // the lists as they came kept in the profile, each written off this thread, then the cache
          let raws = newer.slice();
          (function nextRaw() {
            let l = raws.shift();
            if (!l) {
              try { self._afterCompile(r, versions, "update", () => { if (!self._lastError) setIntPref(PREF_LAST, t); self._updating = false; }); }
              catch (e) { log("update: " + e); self._updating = false; }
              return;
            }
            try { writeFileTextAsync(profileFile(l.name + ".txt"), got[l.name], (ok, st) => { if (!ok) log("update: " + l.name + " not kept, status " + st); nextRaw(); }); }
            catch (e) { log("update: " + l.name + " not kept: " + e); nextRaw(); }
          })();
        });
      } catch (e) { log("update: " + e); self._updating = false; }
    }
    for (let l of LISTS) {
      try {
        let xhr = Cc["@mozilla.org/xmlextras/xmlhttprequest;1"].createInstance(Ci.nsIXMLHttpRequest);
        xhr.mozBackgroundRequest = true;                                      // no auth or cert prompts
        xhr.open("GET", l.url, true);
        xhr.responseType = "text";
        xhr.timeout = 120000;
        xhr.channel.loadFlags |= Ci.nsIRequest.LOAD_BYPASS_CACHE | Ci.nsIRequest.LOAD_ANONYMOUS | Ci.nsIRequest.INHIBIT_CACHING;
        xhr.onload = () => {
          let o0 = Date.now();
          let txt = xhr.responseText || "";
          let ok = xhr.status === 200 && /^\[Adblock/.test(txt.slice(0, 20)) && versionOf(txt);
          // a truncated download has far fewer lines than the copy of the same list it would replace
          // (T-487: it was held against both lists' rules together, which EasyPrivacy alone never
          // reaches, so EasyPrivacy was refused as truncated on every update)
          // (by size since T-578: counting the lines of both texts read the kept copy whole, 0.1 to 0.2 s of this thread)
          if (ok) { let cur = 0; try { cur = self._rawFile(l.name).fileSize; } catch (e) {} if (cur && txt.length < cur * 0.5) { ok = false; self._lastError = l.name + ": truncated (" + txt.length + " characters against " + cur + " bytes)"; } }
          if (ok) got[l.name] = txt;
          else { if (!self._lastError) self._lastError = l.name + ": HTTP " + xhr.status; log("update: " + self._lastError); }
          log("update: " + l.name + " received, " + txt.length + " characters, looked at in " + (Date.now() - o0) + " ms");
          if (--pending === 0) { let d0 = Date.now(); done(); log("update: the compile begun in " + (Date.now() - d0) + " ms"); }
        };
        xhr.onerror = xhr.ontimeout = () => { self._lastError = l.name + ": no download"; log("update: " + self._lastError); if (--pending === 0) done(); };
        xhr.send(null);
      } catch (e) { self._lastError = l.name + ": " + e; log("update: " + self._lastError); if (--pending === 0) done(); }
    }
  },

  // ── for the settings page (wrappedJSObject) ──
  update: function () { this._maybeUpdate(true); },
  // T-487: one look at the clock in a minute or so (never two pending). The device run of 2026-10-19
  // found the timer's one early look skipped because a document had started within 20 s (any
  // document counts, the chrome's own too), and the next look six hours away; lists loaded after
  // the early look waited as long.
  _checkSoon: function () {
    if (this._soonTimer) return;
    this._soonTimer = setTimeout(() => { this._soonTimer = null; this._maybeUpdate(false); }, (60 + Math.floor(Math.random() * 30)) * 1000);
  },
  state: function () {
    return {enabled: this._enabled, cosmetic: this._cosmetic, loaded: !!this._hosts, noLists: this._noLists, versions: this._versions,
            lastUpdate: intPref(PREF_LAST, 0), count: this._count, counts: this._counts, updating: this._updating, error: this._lastError};
  }
};

this.NSGetFactory = XPCOMUtils.generateNSGetFactory([JihadContentBlocker]);
