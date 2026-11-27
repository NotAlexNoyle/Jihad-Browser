/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Jihad Browser — logins saved and filled (cavekit-site-data.md R1, T-661).
 *
 * WHY THIS AND NOT THE TOOLKIT'S OWN: the password manager's content half (LoginManagerContent.jsm) reaches its parent
 * through the docshell's content frame message manager, which a page in an nsIWebBrowser embedding does not have, and
 * its parent half (LoginManagerParent.jsm) is started by a browser's glue that this embedding has no part of. So in this
 * browser no login was ever saved or filled, whatever Settings' "Remember logins for sites" said. This component does
 * the two jobs in-process, through the same storage (nsILoginManager: logins.json in the variant's profile, encrypted
 * by NSS), the same two prefs and the same never-save list:
 *   SAVE: the engine's "earlyformsubmit" notification (nsIFormSubmitObserver) gives the form before it leaves. The
 *     username and password are read there and the card is asked, then and there, whether to remember them (or to
 *     update a saved password), as a page's own confirm() in its submit handler would be; the submission goes on when
 *     the question is answered, whatever the answer. Asked a moment later, the question met the next page's load:
 *     Mochi's card never took it up, Mojo's answered Cancel at once, and a dialog shown late held every tap that came
 *     after it (finger round 2026-11-18).
 *   FILL: at each page's DOMContentLoaded (and again at its load, for forms a script adds late), every form with one
 *     password field whose fields are empty gets the saved login of the page's own origin (a frame: the frame's), when
 *     there is exactly one, or the one whose username the page already shows. The page's input and change events fire,
 *     so a script that watches the fields sees the values as if typed.
 * The card's dialog has OK and Cancel only (DialogService.cpp): OK remembers, Cancel does not. A site goes onto the
 * never-save list from about:logins (cavekit-site-data.md R2), and a site on it is never asked about.
 * A master password set and not entered: nothing is filled and nothing is asked (no prompt the card cannot answer);
 * about:logins asks for it in its own page.
 *
 * FORM DATA (cavekit-site-data.md R3 and R5): what is typed into a submitted form's text fields is kept in the engine's
 * form history (_keepFormData), and offered back under a field of the same name as a person types (Offer, below).
 */
"use strict";

const { classes: Cc, interfaces: Ci, utils: Cu } = Components;

Cu.import("resource://gre/modules/XPCOMUtils.jsm");
Cu.import("resource://gre/modules/Services.jsm");
Cu.import("resource://gre/modules/Timer.jsm");

function log(s) { try { Services.console.logStringMessage("logins: " + s); } catch (e) {} }
function boolPref(n, d) { try { return Services.prefs.getBoolPref(n); } catch (e) { return d; } }

const USER_TYPES = ["text", "email", "tel", "url", "number", ""];
const PREF_TEST_MASTER = "jihad.test.masterPassword";

function originOf(spec) {
  try { return Services.io.newURI(spec, null, null).prePath; } catch (e) { return ""; }
}

// the origin a document's logins belong to: its principal's, never its address's. A sandboxed frame keeps its site's
// address but has a null principal, chosen so its content is not the site's: no login is filled into it or asked about
// (the inspector's review, 2026-11-21, F-004). "" when the document has no logins of its own.
function loginOrigin(doc) {
  try {
    let p = doc && doc.nodePrincipal;
    if (!p || p.isSystemPrincipal || p.isNullPrincipal || !p.isCodebasePrincipal) return "";
    let o = p.originNoSuffix;
    return /^https?:\/\//.test(o) ? o : "";
  } catch (e) { return ""; }
}

// The NSS key store is locked behind a master password that was not entered: no login can be read without a prompt
function locked() {
  try {
    let token = Cc["@mozilla.org/security/pk11tokendb;1"].getService(Ci.nsIPK11TokenDB).getInternalKeyToken();
    return token.needsLogin() && !token.isLoggedIn();
  } catch (e) { return false; }
}

// A form's login fields: the one password field and the user field before it (the last text-like field), or null.
// A form with two or three password fields is a change of password: the new one is the last, the user field the same.
// A field that was a password field at any time it was seen (focused, typed in, or when the page was read): a page's
// "show password" turns its type to text, and its value must stay out of the form history all the same (Codex review
// 2026-11-19). Weak, so a document's fields go with it.
const gWasPassword = new WeakSet();
function notePassword(e) { try { if (e && e.localName === "input" && e.type === "password") gWasPassword.add(e); } catch (x) {} }
// what a field is for, by the page's own words: a credential, a one-time code or a card's security number
const SECRET_AUTOCOMPLETE = /\b(current-password|new-password|one-time-code|cc-csc|cc-number)\b/i;
const SECRET_NAME = /pass(word|wd|code)?|pwd|\bpin\b|otp|cvv|cvc|csc|secret|token|\bssn\b|social.?sec|answer|\bdob\b|birth/i;
function isSecretField(e) {
  if (gWasPassword.has(e)) return true;
  if (SECRET_AUTOCOMPLETE.test(String(e.getAttribute("autocomplete") || ""))) return true;
  return SECRET_NAME.test(String(e.name || "") + " " + String(e.id || ""));
}

// A text field whose values are kept and offered back, by the name they are kept under; "" for any other: not a
// password or a secret, not marked autocomplete=off (itself or its form), with a name or an id. One rule for keeping
// (_keepFormData) and for offering (Offer).
const FORM_TYPES = ["text", "search", "email", "tel", "url", ""];
function formFieldName(e) {
  if (!e || e.localName !== "input" || FORM_TYPES.indexOf(e.type) < 0) return "";
  if (String(e.getAttribute("autocomplete") || "").toLowerCase() === "off") return "";
  if (e.form && String(e.form.getAttribute("autocomplete") || "").toLowerCase() === "off") return "";
  if (isSecretField(e)) return "";
  return String(e.name || e.id || "");
}
function isPrivate(win) {
  try { return Cu.import("resource://gre/modules/PrivateBrowsingUtils.jsm", {}).PrivateBrowsingUtils.isContentWindowPrivate(win); } catch (e) { return false; }
}
function outerId(win) {
  try { return String(win.QueryInterface(Ci.nsIInterfaceRequestor).getInterface(Ci.nsIDOMWindowUtils).outerWindowID); } catch (e) { return ""; }
}

// THE FORM HISTORY OFFERED BACK (cavekit-site-data.md R5, T-679; the owner, 2026-11-21: "Wire suggestions").
//
// As a person types in a text field, the values kept for the field's name that begin with what is typed are listed
// under the field, the most used and newest first. A tap on one puts it in the field with the page's input and change
// events; a tap on its × removes it from the history (about:data's Form data lists the same entries).
//
// WHY NOT THE TOOLKIT'S OWN: satchel's nsFormFillController shows its results in an autocomplete popup of the browser's
// chrome window (autocomplete.xml), and this embedding has no chrome window (cavekit-gre-widgets.md, out of scope).
// WHY NOT THE CARD'S LIST, as a <select> has: the values would cross to the card, in three shells' code, on channels
// this kit keeps them off. The list is drawn by the engine in the page's own top document as native anonymous content
// (Document.insertAnonymousContent, what a desktop browser's highlighters use): the page's script cannot find it, read
// it, style it or get an event from it, and its Content Security Policy does not apply to it.
// IT IS A PICTURE ONLY. It has no listener and takes no pointer event. The daemon asks, for every press, touch and tap
// a finger makes on the page, whether the point is on the list (GoannaRenderPage::FormFillTap, the observer topic
// "jihad-formfill-tap"), keeps such a press from the page and has the tap act here. So only a real finger chooses a
// value, and only once the list has stood for OFFER_SETTLE_MS (a list that comes up under a finger already on its way
// down takes nothing).
// ONLY TYPING RAISES IT: the daemon says which field a person's key just changed ("jihad-formfill-typed", after the
// page's input event). No event of the page's own does, and none the browser dispatches (a login filled in).
// NOTHING OF IT IS THE PAGE'S TO MEASURE (the inspector's review, 2026-11-21, F-001): the list is position: fixed, so
// it adds nothing to the document's scrollable size (drawn in the document's own coordinates it did, and a page could
// count the values kept for a name and a prefix of its choosing by reading scrollHeight). It is as wide as its field,
// its rows a fixed height, its text cut with an ellipsis: no size of it depends on a value. It stands inside the view,
// and for a field in a frame of another origin than the page's inside that frame's own box: a frame draws nothing of
// the browser's over the page around it.
// The list goes with a press anywhere else, Enter, the keyboard going down (the daemon's "jihad-formfill-close", and the
// window's resize), the field losing the focus, moving or leaving, any scroll, the page leaving, and a change of zoom.
// NEVER LOGGED: a count and the list's geometry at most. Never offered: with browser.formfill.enable off, in a private
// context (this browser has none yet; the engine's own flag is asked), in a document with no origin of its own
// (loginOrigin), for a field formFieldName refuses.
const OFFER_ROWS = 5;
const OFFER_SETTLE_MS = 400;
const XHTML_NS = "http://www.w3.org/1999/xhtml";
var Offer = {
  cur: null,          // the list on the screen (show() says what it holds)
  seq: 0,             // a search answered after a later one, or after the list was closed, is dropped
  zoom: new Map(),    // a page's render zoom by its top window's outer id (the daemon's "jihad-render-zoom")

  eligible: function (f) {
    if (!boolPref("browser.formfill.enable", true)) return "";
    let name = formFieldName(f);
    if (!name || f.readOnly || f.disabled) return "";
    let doc = f.ownerDocument;
    if (!loginOrigin(doc) || isPrivate(doc.defaultView)) return "";
    if (doc.activeElement !== f) return "";
    return name;
  },

  suggest: function (f) {
    let name = "";
    try { name = this.eligible(f); } catch (e) {}
    if (!name) { this.close(false, "typing where nothing is offered"); return; }
    let seq = ++this.seq, typed = String(f.value || ""), rows = [];
    if (typed.length > 200) { this.close(); return; }
    let FormHistory = Cu.import("resource://gre/modules/FormHistory.jsm", {}).FormHistory;
    FormHistory.search(["value", "timesUsed", "lastUsed"], { fieldname: name }, {
      handleResult: r => rows.push(r),
      handleError: x => log("form data offered: the search failed (" + x.result + ")"),
      handleCompletion: () => {
        if (seq !== this.seq) return;
        try { this.show(f, name, typed, rows); } catch (e) { log("form data offered: " + (e && e.name)); this.close(); }
      }
    });
  },

  // Where the field stands in its top window's client pixels, and where a list for it may stand: the view, and for a
  // field in a frame of another origin than the top document's, that frame's own box too. null when it cannot be
  // said (a frame with a transform: its rect is not its content's place).
  place: function (f) {
    let win = f.ownerDocument.defaultView, top = win.top, tdoc = top.document;
    let r = f.getBoundingClientRect(), x = r.left, y = r.top;
    let cx0 = -1e9, cy0 = -1e9, cx1 = 1e9, cy1 = 1e9;
    for (let w = win; w !== top; w = w.parent) {
      let fe = w.frameElement;
      if (!fe) return null;
      let cs = w.parent.getComputedStyle(fe);
      if (cs.transform && cs.transform !== "none") return null;
      let px = v => parseFloat(v) || 0, fr = fe.getBoundingClientRect();
      let ox = fr.left + px(cs.borderLeftWidth) + px(cs.paddingLeft), oy = fr.top + px(cs.borderTopWidth) + px(cs.paddingTop);
      let cw = fe.clientWidth - px(cs.paddingLeft) - px(cs.paddingRight), ch = fe.clientHeight - px(cs.paddingTop) - px(cs.paddingBottom);
      x += ox; y += oy;
      cx0 = Math.max(cx0 + ox, ox); cy0 = Math.max(cy0 + oy, oy); cx1 = Math.min(cx1 + ox, ox + cw); cy1 = Math.min(cy1 + oy, oy + ch);
    }
    let b = { x0: 0, y0: 0, x1: top.innerWidth, y1: top.innerHeight };
    // what the card shows of the page (T-679's limit): zoomed in, the engine's view runs past the screen, and a list
    // laid out by innerWidth and innerHeight alone could stand where no one sees it. The daemon answers in the
    // document's px; the top window's scroll takes it to client px. No answer (a daemon without the question): the
    // engine's view, as before.
    let v = this.cardView(top);
    if (v) b = { x0: Math.max(b.x0, v.x - top.scrollX), y0: Math.max(b.y0, v.y - top.scrollY),
                 x1: Math.min(b.x1, v.x + v.w - top.scrollX), y1: Math.min(b.y1, v.y + v.h - top.scrollY) };
    let foreign = false;
    try { foreign = !f.ownerDocument.nodePrincipal.equals(tdoc.nodePrincipal); } catch (e) { foreign = true; }
    if (foreign) b = { x0: Math.max(b.x0, cx0), y0: Math.max(b.y0, cy0), x1: Math.min(b.x1, cx1), y1: Math.min(b.y1, cy1) };
    return { top: top, tdoc: tdoc, x: x, y: y, w: r.width, h: r.height, b: b };
  },

  // The card's view of a top window's document ({x, y, w, h} in its CSS px), asked of the daemon in place
  // (BrowserPageGoanna's "jihad-formfill-view"), or null.
  cardView: function (top) {
    try {
      let q = Cc["@mozilla.org/supports-string;1"].createInstance(Ci.nsISupportsString);
      Services.obs.notifyObservers(q, "jihad-formfill-view", outerId(top));
      let n = String(q.data || "").split(" ").map(Number);
      if (n.length === 4 && n.every(isFinite) && n[2] > 0 && n[3] > 0) return { x: n[0], y: n[1], w: n[2], h: n[3] };
    } catch (e) {}
    return null;
  },

  show: function (f, name, typed, rows) {
    if (!this.eligible(f) || String(f.value || "") !== typed) { this.close(); return; }
    // begins with what is typed (whatever the case), and is not what is typed already; the most used and the newest
    // first: uses over the logarithm of the age in days (lastUsed is in microseconds)
    let low = typed.toLowerCase(), now = Date.now() * 1000;
    let score = r => (r.timesUsed || 1) / Math.log(Math.max(0, now - (r.lastUsed || 0)) / 86400e6 + 1.1);
    let values = rows.filter(r => { let v = String(r.value); return v.length <= 200 && v !== typed && v.toLowerCase().startsWith(low); })
      .sort((a, b) => score(b) - score(a) || (b.lastUsed || 0) - (a.lastUsed || 0))
      .slice(0, OFFER_ROWS).map(r => String(r.value));
    let p = values.length ? this.place(f) : null;
    // a row is a finger tall on the screen (44 px) whatever the page's zoom, which is a magnification of the picture
    // and not the layout's: so the row's CSS height is 44 over the zoom
    let topId = p ? outerId(p.top) : "", z = this.zoom.get(topId) || 1;
    let H = Math.round(Math.min(110, Math.max(22, 44 / z))), font = Math.round(Math.min(42, Math.max(9, 17 / z)));
    let pad = Math.round(H / 4), RM = H, n = 0, under = true, W = 0, left = 0, total = 0, topPx = 0;
    if (p && p.b.x1 - p.b.x0 - 8 >= 2 * H) {
      // as wide as the field (a finger's width at least), inside where it may stand; under the field, or over it where
      // more rows have room there: never on the field, and no row outside the view
      W = Math.round(Math.min(Math.max(p.w, 260 / z), p.b.x1 - p.b.x0 - 8));
      left = Math.round(Math.max(p.b.x0 + 4, Math.min(p.x, p.b.x1 - W - 4)));
      let roomUnder = Math.floor((p.b.y1 - (p.y + p.h + 2) - 2) / H), roomOver = Math.floor((p.y - 2 - p.b.y0 - 2) / H);
      under = roomUnder >= values.length || roomUnder >= roomOver;
      n = Math.max(0, Math.min(values.length, under ? roomUnder : roomOver));
      total = n * H + 2;
      topPx = Math.round(under ? p.y + p.h + 2 : p.y - total - 2);
    }
    this.close(n > 0, "nothing to offer");
    if (n < 1) return;
    values = values.slice(0, n);
    // the skeleton carries ids alone: a style attribute set before the insertion would be the page's content and its
    // Content Security Policy's to refuse; set through the anonymous content's own interface it is the browser's
    let tdoc = p.tdoc, box = tdoc.createElementNS(XHTML_NS, "div");
    box.setAttribute("id", "jff-box");
    for (let i = 0; i < n; i++) {
      let row = tdoc.createElementNS(XHTML_NS, "div"), t = tdoc.createElementNS(XHTML_NS, "span"), xm = tdoc.createElementNS(XHTML_NS, "span");
      row.setAttribute("id", "jff-r" + i); t.setAttribute("id", "jff-t" + i); xm.setAttribute("id", "jff-x" + i);
      row.appendChild(t); row.appendChild(xm); box.appendChild(row);
    }
    let anon = tdoc.insertAnonymousContent(box);
    let c = this.cur = { field: f, name: name, typed: typed, top: p.top, tdoc: tdoc, topId: topId, anon: anon, left: left, topPx: topPx, W: W, H: H, RM: RM,
                         values: values, fx: p.x, fy: p.y, shownAt: Date.now(),
                         gone: ev => this.close(false, ev && ev.type), watch: 0, stale: 0 };
    try {
      // every property of the page's that the list could inherit is put back first (`all`), so the picture is the one
      // the hit test in tap() assumes whatever the page's styles (a vertical writing mode, a transparent text fill);
      // pointer-events after it, or the list would take the finger's events from the page under it
      anon.setAttributeForElement("jff-box", "style", "all:initial;pointer-events:none;position:fixed;left:" + left + "px;top:" + topPx + "px;width:" + W +
        "px;height:" + total + "px;box-sizing:border-box;background:#fff;color:#111;border:1px solid #6b6b6b;border-radius:" + Math.round(H / 8) +
        "px;box-shadow:0 2px 10px rgba(0,0,0,.4);font:" + font + "px/" + H + "px sans-serif;overflow:hidden;text-align:left;direction:ltr;display:block;");
      for (let i = 0; i < n; i++) {
        anon.setAttributeForElement("jff-r" + i, "style", "all:unset;display:block;position:relative;height:" + H + "px;box-sizing:border-box;" +
          (i ? "border-top:1px solid #d5d5d5;" : ""));
        anon.setAttributeForElement("jff-t" + i, "style", "all:unset;display:block;margin:0 " + RM + "px 0 " + pad +
          "px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis;");
        anon.setAttributeForElement("jff-x" + i, "style", "all:unset;display:block;position:absolute;right:0;top:0;width:" + RM + "px;height:" + H +
          "px;text-align:center;color:#777;border-left:1px solid #d5d5d5;box-sizing:border-box;");
        anon.setTextContentForElement("jff-t" + i, values[i]);
        anon.setTextContentForElement("jff-x" + i, "\u00d7");
      }
    } catch (e) { this.close(); throw e; }
    // it stands by a field at rest: any scroll (the page's, a frame's, a box's) and any resize takes it away, in the
    // system group, where a page's listener cannot stop the event first; and four times a second the field is looked
    // at again (gone from its document with no blur, moved by a script, its value changed by one)
    try {
      Services.els.addSystemEventListener(c.top, "resize", c.gone, false);
      Services.els.addSystemEventListener(c.top, "scroll", c.gone, true);
      let fw = f.ownerDocument.defaultView;
      if (fw !== c.top) Services.els.addSystemEventListener(fw, "scroll", c.gone, true);
    } catch (e) {}
    c.watch = setInterval(() => {
      if (this.cur !== c) return;
      // (a value just typed is on its way here as a new list: only one that stays different for two looks closes this)
      let ok = false;
      try {
        let q = this.eligible(f) ? this.place(f) : null;
        ok = !!q && Math.abs(q.x - c.fx) < 1.5 && Math.abs(q.y - c.fy) < 1.5;
        if (ok && String(f.value || "") !== typed) ok = ++c.stale < 2; else c.stale = 0;
      } catch (e) { ok = false; }
      if (!ok) this.close(false, "its field moved, changed or left");
    }, 250);
    log("form data offered: " + n + " under a field" + (under ? "" : " (over it: more room there)"));
    if (boolPref("jihad.compat.trace", false))
      log("form data offered: geometry field " + Math.round(p.x) + "," + Math.round(p.y) + " " + Math.round(p.w) + "x" + Math.round(p.h) +
          " list " + left + "," + topPx + " " + W + "x" + total + " rows of " + H + " within " + [p.b.x0, p.b.y0, p.b.x1, p.b.y1].map(Math.round).join(",") + " zoom " + z);
  },

  // `redraw`: the list is about to be drawn again (said only when it goes for good). A search not yet answered is
  // dropped either way.
  close: function (redraw, why) {
    this.seq++;
    let c = this.cur;
    this.cur = null;
    if (!c) return;
    if (c.watch) clearInterval(c.watch);
    try {
      Services.els.removeSystemEventListener(c.top, "resize", c.gone, false);
      Services.els.removeSystemEventListener(c.top, "scroll", c.gone, true);
      let fw = c.field.ownerDocument.defaultView;
      if (fw && fw !== c.top) Services.els.removeSystemEventListener(fw, "scroll", c.gone, true);
    } catch (e) {}
    try { c.tdoc.removeAnonymousContent(c.anon); } catch (e) {}
    if (!redraw) log("form data offered: the list closed" + (why ? " (" + why + ")" : ""));
  },

  // a document going (its field's, or the one the list is drawn in), or its field losing the focus
  onPageHide: function (doc) { let c = this.cur; if (c && (c.tdoc === doc || c.field.ownerDocument === doc)) this.close(false, "pagehide"); },
  onBlur: function (ev) { let c = this.cur; if (c && ev.target === c.field) this.close(false, "blur"); },

  // The daemon's question (GoannaRenderPage::FormFillTap): "probe|tap <outer window id> <x> <y>", the point in the top
  // window's client pixels; answered in place: "0" not on the list, "1" on it, "2" a value was put in the field.
  // A point of this page anywhere else closes the list.
  tap: function (q) {
    let m = /^(probe|tap) (\d+) (-?\d+) (-?\d+)$/.exec(q.data);
    q.data = "0";
    let c = this.cur;
    if (!m || !c || c.topId !== m[2]) return;
    let dx = Number(m[3]) - c.left, dy = Number(m[4]) - c.topPx;
    if (!(dx >= 0 && dx < c.W && dy >= 0 && dy < c.H * c.values.length + 2)) { this.close(false, "a press elsewhere"); return; }
    q.data = "1";
    // a tap on a list that has only just come up was aimed at what stood there before it: it does nothing
    if (m[1] !== "tap" || Date.now() - c.shownAt < OFFER_SETTLE_MS) return;
    let i = Math.min(c.values.length - 1, Math.max(0, Math.floor((dy - 1) / c.H)));
    let v = c.values[i], f = c.field;
    if (!this.eligible(f)) { this.close(); return; }
    if (dx >= c.W - c.RM) {
      // its ×: out of the history, and the list drawn again without it
      let FormHistory = Cu.import("resource://gre/modules/FormHistory.jsm", {}).FormHistory, failed = false;
      FormHistory.update({ op: "remove", fieldname: c.name, value: v }, {
        handleError: x => { failed = true; log("form data offered: the removal failed (" + x.result + ")"); },
        handleCompletion: () => { if (!failed) log("form data offered: one removed"); if (this.cur === c) this.suggest(f); }
      });
      return;
    }
    this.close(false, "a value taken");
    try {
      let w = f.ownerDocument.defaultView;
      f.value = v;
      try { f.setSelectionRange(v.length, v.length); } catch (e) {}
      f.dispatchEvent(new w.Event("input", { bubbles: true }));
      f.dispatchEvent(new w.Event("change", { bubbles: true }));
      q.data = "2";
      log("form data offered: one taken");
    } catch (e) { log("form data offered: " + (e && e.name)); }
  },

  observe: function (subject, topic, data) {
    if (topic === "jihad-formfill-typed") {
      // the field a person's key just changed (GoannaRenderPage::FlushPendingInputEvent)
      try { this.suggest(subject); } catch (e) { this.close(); }
    } else if (topic === "jihad-formfill-tap") {
      try { this.tap(subject.QueryInterface(Ci.nsISupportsString)); } catch (e) {}
    } else if (topic === "jihad-formfill-close") {
      // also with no list up: a search not yet answered must not raise one after Enter or the keyboard's going
      if (!this.cur || this.cur.topId === outerId(subject)) this.close(false, data);
    } else if (topic === "jihad-render-zoom") {
      let id = outerId(subject), z = parseFloat(data);
      if (id && z > 0) this.zoom.set(id, z);
      if (this.cur && this.cur.topId === id) this.close(false, "zoom");
    } else if (topic === "outer-window-destroyed") {
      try { this.zoom.delete(String(subject.QueryInterface(Ci.nsISupportsPRUint64).data)); } catch (e) {}
    }
  }
};

function fieldsOf(form) {
  let els = [];
  try { els = Array.prototype.slice.call(form.elements); } catch (e) { return null; }
  let pws = els.filter(e => e.localName === "input" && e.type === "password" && !e.disabled);
  if (!pws.length || pws.length > 3) return null;
  let first = els.indexOf(pws[0]), user = null;
  for (let i = first - 1; i >= 0; i--) {
    let e = els[i];
    if (e.localName === "input" && USER_TYPES.indexOf(e.type) >= 0 && !e.disabled && e.type !== "hidden") { user = e; break; }
  }
  return { user: user, pw: pws[pws.length - 1], all: pws };
}

function JihadLogins() {
  this.wrappedJSObject = this;
  try { Services.obs.addObserver(this, "earlyformsubmit", false); } catch (e) { log("no earlyformsubmit: " + e); }
  try { Services.obs.addObserver(this, "document-element-inserted", false); } catch (e) {}
  try { Services.prefs.addObserver(PREF_TEST_MASTER, this, true); } catch (e) {}
  ["jihad-formfill-typed", "jihad-formfill-tap", "jihad-formfill-close", "jihad-render-zoom", "outer-window-destroyed"].forEach(t => {
    try { Services.obs.addObserver(Offer, t, false); } catch (e) {}
  });
  // said a moment later: the component is made before the console's bridge to the daemon's log is on
  setTimeout(() => log("ready: remember " + boolPref("signon.rememberSignons", true) + ", fill " + boolPref("signon.autofillForms", true)), 5000);
  // the form data's age limit (browser.formfill.expire_days, the preferences page's "Keep form entries for"): the engine
  // applies it on "idle-daily", which nothing sends in this embedding, so it is applied here, a minute after the start
  // and once a day after that (the inspector's review, 2026-11-21, F-008)
  setTimeout(expireFormData, 60000);
  setInterval(expireFormData, 86400000);
}

function expireFormData() {
  try {
    let days = 180;
    try { days = Services.prefs.getIntPref("browser.formfill.expire_days"); } catch (e) {}
    if (!(days > 0)) return;
    let FormHistory = Cu.import("resource://gre/modules/FormHistory.jsm", {}).FormHistory;
    // FormHistory's times are in microseconds
    FormHistory.update({ op: "remove", lastUsedEnd: (Date.now() - days * 86400000) * 1000 }, {
      handleError: function (x) { log("form data expiry: " + x.message); },
      handleCompletion: function () { log("form data older than " + days + " days removed"); }
    });
  } catch (e) { log("form data expiry: " + e); }
}

JihadLogins.prototype = {
  classID: Components.ID("{8e3b1f6a-2c47-4d9e-a51b-7c0d93e4f2a8}"),
  QueryInterface: XPCOMUtils.generateQI([Ci.nsIObserver, Ci.nsIFormSubmitObserver, Ci.nsISupportsWeakReference]),

  observe: function (subject, topic, data) {
    if (topic === "document-element-inserted") this._onDocument(subject);
    else if (topic === "nsPref:changed" && data === PREF_TEST_MASTER) this._testMaster();
  },

  // FOR THE FINGER SUITE ONLY (site-logins-master.test), and only in trace mode (jihad.compat.trace, which a round
  // turns on and nothing else does): a master password set and the key store locked, or taken off again. This browser
  // has no page that sets one (cavekit-site-data.md: out of scope), and about:logins' locked state cannot be reached
  // by a script otherwise. "set:<pw>" sets it over an empty one and locks the store; "clear:<pw>" puts the empty one back.
  _testMaster: function () {
    let v = "";
    try { v = Services.prefs.getCharPref(PREF_TEST_MASTER); } catch (e) {}
    if (!v) return;
    // read once and cleared at once: the password is never kept in prefs.js, nor written to the log (Codex review
    // 2026-11-19)
    try { Services.prefs.clearUserPref(PREF_TEST_MASTER); } catch (e) {}
    if (!boolPref("jihad.compat.trace", false)) return;
    try {
      let t = Cc["@mozilla.org/security/pk11tokendb;1"].getService(Ci.nsIPK11TokenDB).getInternalKeyToken();
      let m = /^(set|clear):(.+)$/.exec(v);
      if (!m) { log("test: master password: the command is neither set:<pw> nor clear:<pw>"); return; }
      if (m[1] === "set") {
        if (t.needsUserInit) t.initPassword(m[2]); else t.changePassword("", m[2]);
        t.logoutSimple();
        log("test: master password set, the store locked: " + locked());
      } else {
        t.changePassword(m[2], "");
        log("test: master password taken off: " + !t.needsLogin());
      }
    } catch (e) { log("test: master password: " + e); }
  },

  // nsIFormSubmitObserver: the form about to be submitted. Read now, ask later; never cancel the submission.
  notify: function (form, win, actionURI, cancelSubmit) {
    if (cancelSubmit && typeof cancelSubmit === "object") cancelSubmit.value = false;
    log("a form submitted on " + (form && form.ownerDocument ? String(form.ownerDocument.documentURI).replace(/[?#].*$/, "") : "?"));
    try { this._keepFormData(form); } catch (e) { log("form data: " + e); }
    try { this._onSubmit(form, win, actionURI); } catch (e) { log("submit: " + e); }
    return false;
  },
  notifyInvalidSubmit: function () {},

  // FORM DATA (cavekit-site-data.md R3, about:data's Form data): what was typed into a submitted form's text fields goes
  // into the engine's form history (satchel), as the browser's own form-submit listener does where there is one, and
  // only when browser.formfill.enable is on: not a password, not a field marked autocomplete=off, not a long text, not
  // a number shaped like a card's.
  _keepFormData: function (form) {
    if (!boolPref("browser.formfill.enable", true)) return;
    let doc = form.ownerDocument;
    if (!loginOrigin(doc)) return;   // as logins: not a sandboxed frame's, not the system's
    if (isPrivate(doc.defaultView)) return;
    if (String(form.getAttribute("autocomplete") || "").toLowerCase() === "off") return;
    Offer.close();   // the form leaves: what was offered under one of its fields goes
    let changes = [];
    Array.prototype.forEach.call(form.elements, function (e) {
      let name = formFieldName(e), v = String(e.value || "").trim();
      if (!name || !v || v.length > 200 || /^[\d\s-]{13,19}$/.test(v)) return;
      // what a person typed, not what the page put there: a field that cannot be typed in, or one still holding the
      // value its page gave it (as satchel's own listener), is not kept (the inspector's review, 2026-11-21, F-003:
      // a settings page's read-only key would have been offered under every field of that name)
      if (e.readOnly || e.disabled || v === String(e.defaultValue || "").trim()) return;
      changes.push({ op: "bump", fieldname: name, value: v });
    });
    if (!changes.length) return;
    // One write at a time: two bumps of the same new value, each searching before either wrote, added it twice, and
    // FormHistory then refuses every later bump of that pair ("multiple entries with the same fieldname/value pair").
    // A pair found twice is put back as one entry.
    let FormHistory = Cu.import("resource://gre/modules/FormHistory.jsm", {}).FormHistory;
    let write = (list, then) => {
      let twice = false;
      FormHistory.update(list, {
        handleError: function (x) { if (/multiple entries/.test(x.message)) twice = true; else log("form data: " + x.message); },
        handleCompletion: function () { then(twice); }
      });
    };
    this._formQueue = (this._formQueue || Promise.resolve()).then(() => new Promise(done => {
      write(changes, twice => {
        if (!twice) { done(); return; }
        let again = changes.map(c => ({ op: "remove", fieldname: c.fieldname, value: c.value }))
          .concat(changes.map(c => ({ op: "add", fieldname: c.fieldname, value: c.value })));
        write(again, still => { if (still) log("form data: a pair kept twice could not be put back as one"); done(); });
      });
    }));
  },

  _onSubmit: function (form, win, actionURI) {
    if (!boolPref("signon.rememberSignons", true)) return;
    let f = fieldsOf(form);
    if (!f || !f.pw.value) { log("no login in the form (" + (f ? "an empty password" : "no password field") + ")"); return; }
    let doc = form.ownerDocument;
    let hostname = loginOrigin(doc);
    if (!hostname) return;
    let action = actionURI ? actionURI.prePath : hostname;
    if (!Services.logins.getLoginSavingEnabled(hostname)) { log("never-save list: " + hostname); return; }
    if (locked()) { log("the master password was not entered: not asking for " + hostname); return; }
    let username = f.user ? f.user.value : "", password = f.pw.value;
    let usernameField = f.user ? (f.user.name || f.user.id || "") : "", passwordField = f.pw.name || f.pw.id || "";
    let saved = [];
    try { saved = Services.logins.findLogins({}, hostname, "", null); } catch (e) { return; }
    // the login of this form's action (or one saved with no action) is the one this submission can update: the same
    // username on another action origin of the page is another account and is left alone (Codex review 2026-11-19)
    let forThis = saved.filter(l => l.formSubmitURL === action || !l.formSubmitURL);
    let same = forThis.filter(l => l.username === username);
    // a form with no username field (a password change: old, new, again) is about the site's one saved login; with
    // several, it cannot say which, and a login with no username beside them would stop every later fill (the
    // inspector's review, 2026-11-21, F-003)
    if (!f.user && !same.length && forThis.length) {
      let named = forThis.filter(l => l.username);
      if (named.length !== 1) { log("a password with no username, " + named.length + " saved logins for " + hostname + ": not asked"); return; }
      same = named;
      username = named[0].username;
      usernameField = named[0].usernameField || "";
    }
    same.sort((a, b) => (b.formSubmitURL === action) - (a.formSubmitURL === action));
    if (same.length && same[0].password === password) {
      try {
        let bag = Cc["@mozilla.org/hash-property-bag;1"].createInstance(Ci.nsIWritablePropertyBag);
        bag.setProperty("timeLastUsed", Date.now());
        bag.setProperty("timesUsedIncrement", 1);
        Services.logins.modifyLogin(same[0], bag);
      } catch (e) {}
      return;
    }
    let host = hostname.replace(/^https?:\/\//, "");
    let who = username ? "“" + username + "”" : "the login";
    let update = same.length > 0;
    // now, before the submission leaves (the file's head says why not later)
    let ok = 1;
    try {
      // the card's own dialog (DialogService.cpp's prompter), never Services.prompt: nsPrompter.js would open a chrome
      // window this embedding cannot show and wait on it for ever
      // the submitting window's own prompt, so the card that asks is the page's (DialogService routes by window)
      let prompt = Cc["@mozilla.org/prompter;1"].getService(Ci.nsIPromptFactory).getPrompt(win && win.top || null, Ci.nsIPrompt);
      log("asking about " + hostname + (update ? " (an update)" : ""));
      ok = prompt.confirmEx( update ? "Update password" : "Remember login",
        update ? "Update the saved password for " + who + " on " + host + "?" : "Remember " + who + " for " + host + "?",
        Ci.nsIPrompt.STD_YES_NO_BUTTONS, update ? "Update" : "Remember", "Not now", null, null, {});
    } catch (e) { log("ask: " + e); return; }
    if (ok !== 0) { log("not remembered for " + hostname); return; }
    try {
      let li = Cc["@mozilla.org/login-manager/loginInfo;1"].createInstance(Ci.nsILoginInfo);
      li.init(hostname, action, null, username, password, usernameField, passwordField);
      if (update) Services.logins.modifyLogin(same[0], li);
      else Services.logins.addLogin(li);
      log((update ? "updated" : "remembered") + " for " + hostname);
    } catch (e) { log("store: " + e); }
  },

  _onDocument: function (doc) {
    let win = doc && doc.defaultView;
    if (!win || !loginOrigin(doc)) return;
    let fill = () => { try { this._fill(doc); } catch (e) { log("fill: " + e); } };
    // every password field seen (isSecretField): at the page's load, and at each focus or typing, in the system group
    let seen = ev => notePassword(ev.target);
    try {
      Services.els.addSystemEventListener(doc, "focus", seen, true);
      Services.els.addSystemEventListener(doc, "input", seen, true);
      // the offered form values (Offer) go when their field loses the focus
      Services.els.addSystemEventListener(doc, "blur", ev => { try { Offer.onBlur(ev); } catch (e) {} }, true);
    } catch (e) {}
    win.addEventListener("pagehide", () => { try { Offer.onPageHide(doc); } catch (e) {} }, false);
    win.addEventListener("DOMContentLoaded", () => { try { Array.prototype.forEach.call(doc.querySelectorAll("input[type=password]"), notePassword); } catch (e) {} }, { once: true });
    win.addEventListener("DOMContentLoaded", fill, { once: true });
    win.addEventListener("load", fill, { once: true });
  },

  _fill: function (doc) {
    if (!boolPref("signon.autofillForms", true) || !boolPref("signon.rememberSignons", true)) return;
    let forms = doc.forms;
    if (!forms || !forms.length) return;
    let hostname = loginOrigin(doc);
    if (!hostname || locked()) return;
    let saved = null;
    for (let i = 0; i < forms.length; i++) {
      let f = fieldsOf(forms[i]);
      if (!f || f.all.length !== 1 || f.pw.value) continue;
      if (saved === null) {
        try { saved = Services.logins.findLogins({}, hostname, "", null); } catch (e) { saved = []; }
        if (!saved.length) return;
      }
      let action = originOf(forms[i].action || doc.documentURI);
      let fit = saved.filter(l => !l.formSubmitURL || l.formSubmitURL === action);
      if (f.user && f.user.value) fit = fit.filter(l => l.username === f.user.value);
      if (fit.length > 1) { let named = fit.filter(l => l.username); if (named.length === 1) fit = named; }
      if (fit.length !== 1) continue;
      let l = fit[0];
      let put = (el, v) => {
        el.value = v;
        el.dispatchEvent(new doc.defaultView.Event("input", { bubbles: true }));
        el.dispatchEvent(new doc.defaultView.Event("change", { bubbles: true }));
      };
      if (f.user && !f.user.value && l.username) put(f.user, l.username);
      put(f.pw, l.password);
      log("filled for " + hostname);
    }
  }
};

this.NSGetFactory = XPCOMUtils.generateNSGetFactory([JihadLogins]);
