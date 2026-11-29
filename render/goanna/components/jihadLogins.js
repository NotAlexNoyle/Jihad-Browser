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
 *     username and password are read there and nothing is asked: the submission leaves at once. The login is held in
 *     memory as its card's offer, and when the page the submission brought has loaded the card shows a key beside its
 *     padlock with Save, Never for this site and Not now (LoginOffer, below: cavekit-login-autofill.md R1, T-680; the
 *     owner, 2026-11-23). Until then the card was asked by a modal question before the submission left, and nobody
 *     knew yet whether the password was right.
 *   FILL: at each page's DOMContentLoaded, again at its load, and as a script adds a password field later
 *     (watchPasswordsAdded), every form with one
 *     password field whose fields are empty gets the saved login of the page's own origin (a frame: the frame's), when
 *     there is exactly one, or the one whose username the page already shows. The page's input and change events fire,
 *     so a script that watches the fields sees the values as if typed.
 * A site goes onto the never-save list from the offer's "Never for this site" or from about:logins
 * (cavekit-site-data.md R2), and a site on it is never offered.
 * A master password set and not entered: nothing is filled and nothing is offered (no prompt the card cannot answer);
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
const PREF_OFFER = "jihad.logins.offer";   // T-680: the offer by the padlock; on by default since 2026-11-28 (T-686: the site-data login scripts pass with it in the three shells), false asks as before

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

// The NSS key store is locked behind a master password that was not entered: no login can be read without a prompt.
// A store never given a password (a new profile's, before the login manager's first use: crypto-SDR.js gives it an
// empty one then) is not locked, though NSS reads it as needing a login that is not made: asked first, before
// anything had touched Services.logins, it said "locked" and a new profile was never offered a login (the master
// password script's submission, all three shells, docs/rounds/t679-2026-11-27; the order before T-680 asked the
// never-save list first, which made the store).
function locked() {
  try {
    let token = Cc["@mozilla.org/security/pk11tokendb;1"].getService(Ci.nsIPK11TokenDB).getInternalKeyToken();
    if (token.needsUserInit) return false;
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
  redrawing: false,   // a list taken away by a resize, to be drawn again by its field (resized)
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

  // `byTap`: raised by a person's tap that put the focus in the field (onFocus), not by typing: only a login form's
  // saved usernames are offered then (cavekit-login-autofill.md R2, T-681), all of them, the field empty or filled.
  suggest: function (f, byTap) {
    let name = "", lg = null;
    try { name = this.eligible(f); } catch (e) {}
    try { lg = this.loginsFor(f, byTap); } catch (e) {}
    if (byTap) name = "";
    if (!name && !lg) { if (!byTap) this.close(false, "typing where nothing is offered"); return; }
    let seq = ++this.seq, typed = String(f.value || ""), rows = [];
    if (typed.length > 200) { this.close(); return; }
    let go = () => {
      if (seq !== this.seq) return;
      try { this.show(f, name, typed, rows, lg, byTap); } catch (e) { log("form data offered: " + (e && e.name)); this.close(); }
    };
    if (!name) { go(); return; }
    let FormHistory = Cu.import("resource://gre/modules/FormHistory.jsm", {}).FormHistory;
    FormHistory.search(["value", "timesUsed", "lastUsed"], { fieldname: name }, {
      handleResult: r => rows.push(r),
      handleError: x => log("form data offered: the search failed (" + x.result + ")"),
      handleCompletion: go
    });
  },

  // A login form's field (its username field, or the password field of a form with none) and the site's saved logins
  // for it with a username, the one used last first, no username twice (cavekit-login-autofill.md R2, T-681): offered
  // above the form history's values, with "Fill in logins automatically" off too, and for a field marked
  // autocomplete=off (its form history is not offered). Not in a private context, not for a document with no origin of
  // its own, not with the key store locked, and for a frame only its own origin's logins (loginOrigin of its document).
  loginsFor: function (f, byTap) {
    if (!f || !f.form || !boolPref("signon.rememberSignons", true)) return null;
    let doc = f.ownerDocument, host = loginOrigin(doc);
    if (!host || isPrivate(doc.defaultView) || doc.activeElement !== f || locked()) return null;
    let ff = fieldsOf(f.form);
    if (!ff || ff.all.length !== 1) return null;
    let kind = f === ff.user ? "user" : (f === ff.pw && !ff.user ? "pw" : "");
    // typing in a password field narrows nothing: its logins are offered on a tap alone
    if (!kind || (kind === "pw" && !byTap)) return null;
    let action = originOf(f.form.action || doc.documentURI), saved = [];
    try { saved = Services.logins.findLogins({}, host, "", null); } catch (e) { return null; }
    let fit = saved.filter(l => l.username && (!l.formSubmitURL || l.formSubmitURL === action));
    fit.sort((a, b) => lastUsedOf(b) - lastUsedOf(a));
    let seen = new Set();
    fit = fit.filter(l => { if (seen.has(l.username)) return false; seen.add(l.username); return true; });
    return fit.length ? { kind: kind, form: ff, logins: fit } : null;
  },

  // A person's tap put the focus in a field (the press the daemon asked about came just before): a login form's
  // saved usernames under it, and a login form added after the load filled now (cavekit-login-autofill.md R2).
  onFocus: function (ev) {
    let f = ev.target;
    if (!f || f.localName !== "input" || !f.form) return;
    let top = null;
    try { top = f.ownerDocument.defaultView.top; } catch (e) {}
    let t = top ? LoginOffer.acted.get(outerId(top)) : 0;
    if (!t || Date.now() - t > 1500) return;
    // only a form the fill never looked at (one the engine did not tell of): a password a person took out of a form that
    // was filled is not put back by their tap in it (they are about to type another, or pick one from the list)
    if (!gFillSeen.has(f.form)) { try { fillForm(f.ownerDocument, f.form, "a tap"); } catch (e) {} }
    this.suggest(f, true);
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
    // The card's view alone, not cut by innerWidth and innerHeight (the review 2026-11-27, J-012): zoomed on the
    // software path the card shows a part of the document the engine's own viewport (its scroll unmoved) may not hold
    // at all, and the list, fixed to that viewport, is drawn there at the same document place all the same.
    let v = this.cardView(top);
    if (v) b = { x0: v.x - top.scrollX, y0: v.y - top.scrollY, x1: v.x + v.w - top.scrollX, y1: v.y + v.h - top.scrollY };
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

  show: function (f, name, typed, rows, lg, byTap) {
    if (String(f.value || "") !== typed || (name && !this.eligible(f)) || (!name && !lg)) { this.close(); return; }
    // begins with what is typed (whatever the case), and is not what is typed already; the most used and the newest
    // first: uses over the logarithm of the age in days (lastUsed is in microseconds)
    let low = typed.toLowerCase(), now = Date.now() * 1000;
    let score = r => (r.timesUsed || 1) / Math.log(Math.max(0, now - (r.lastUsed || 0)) / 86400e6 + 1.1);
    // the site's saved logins first (T-681), the last used first: all of them on a tap, those beginning with what is
    // typed as letters are typed; then the form history's values, none that is a listed username
    let logins = !lg ? [] : (byTap || lg.kind === "pw") ? lg.logins : lg.logins.filter(l => String(l.username).toLowerCase().startsWith(low));
    let users = new Set(logins.map(l => String(l.username)));
    let values = logins.map(l => String(l.username)).concat(rows.filter(r => { let v = String(r.value); return v.length <= 200 && v !== typed && !users.has(v) && v.toLowerCase().startsWith(low); })
      .sort((a, b) => score(b) - score(a) || (b.lastUsed || 0) - (a.lastUsed || 0)).map(r => String(r.value)))
      .slice(0, OFFER_ROWS);
    let picks = values.map((v, i) => i < logins.length ? logins[i] : null);
    let p = values.length ? this.place(f) : null;
    // a row is a finger tall on the screen (44 px) whatever the page's zoom, which is a magnification of the picture
    // and not the layout's: so the row's CSS height is 44 over the zoom
    let topId = p ? outerId(p.top) : "", z = this.zoom.get(topId) || 1;
    let H = Math.round(Math.min(110, Math.max(22, 44 / z))), font = Math.round(Math.min(42, Math.max(9, 17 / z)));
    let pad = Math.round(H / 4), RM = H, n = 0, under = true, W = 0, left = 0, total = 0, topPx = 0;
    // no list where it would not stand whole beside its field: a bound with no room for two rows, or a field outside
    // what may be seen (J-012: a bound turned inside out laid rows by one edge)
    if (p && (p.b.y1 - p.b.y0 < 2 * H + 8 || p.y + p.h <= p.b.y0 || p.y >= p.b.y1 || p.x + p.w <= p.b.x0 || p.x >= p.b.x1)) p = null;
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
    values = values.slice(0, n); picks = picks.slice(0, n);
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
                         values: values, picks: picks, lg: lg, byTap: !!byTap, fx: p.x, fy: p.y, shownAt: Date.now(),
                         vw: p.top.innerWidth, vh: p.top.innerHeight,
                         gone: ev => { if (ev && ev.type === "resize") this.resized(c); else this.close(false, ev && ev.type); },
                         watch: 0, stale: 0 };
    try {
      // every property of the page's that the list could inherit is put back first (`all`), so the picture is the one
      // the hit test in tap() assumes whatever the page's styles (a vertical writing mode, a transparent text fill);
      // pointer-events after it, or the list would take the finger's events from the page under it
      anon.setAttributeForElement("jff-box", "style", "all:initial;pointer-events:none;position:fixed;left:" + left + "px;top:" + topPx + "px;width:" + W +
        "px;height:" + total + "px;box-sizing:border-box;background:#fff;color:#111;border:1px solid #6b6b6b;border-radius:" + Math.round(H / 8) +
        "px;box-shadow:0 2px 10px rgba(0,0,0,.4);font:" + font + "px/" + H + "px sans-serif;overflow:hidden;text-align:left;direction:ltr;display:block;");
      for (let i = 0; i < n; i++) {
        // a saved login's row (T-681) stands apart: tinted, its username in bold, and no × (a saved login is removed in
        // about:logins); a form history value's row as before
        let saved = !!picks[i];
        anon.setAttributeForElement("jff-r" + i, "style", "all:unset;display:block;position:relative;height:" + H + "px;box-sizing:border-box;" +
          (i ? "border-top:1px solid #d5d5d5;" : "") + (saved ? "background:#e6eefb;" : ""));
        anon.setAttributeForElement("jff-t" + i, "style", "all:unset;display:block;margin:0 " + RM + "px 0 " + pad +
          "px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis;" + (saved ? "font-weight:bold;" : ""));
        anon.setAttributeForElement("jff-x" + i, "style", "all:unset;display:block;position:absolute;right:0;top:0;width:" + RM + "px;height:" + H +
          "px;text-align:center;color:#777;box-sizing:border-box;" + (saved ? "" : "border-left:1px solid #d5d5d5;"));
        anon.setTextContentForElement("jff-t" + i, values[i]);
        anon.setTextContentForElement("jff-x" + i, saved ? "" : "\u00d7");
      }
    } catch (e) { this.close(); throw e; }
    // it stands by a field at rest: any scroll (the page's, a frame's, a box's) takes it away, in the system group,
    // where a page's listener cannot stop the event first, and a resize has it go or drawn again (resized); and four
    // times a second the field is looked at again (gone from its document with no blur, moved by a script, its value
    // changed by one). A login form's field (lg) is offered whatever its form history: a password field never has one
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
        let q = (c.lg ? f.ownerDocument.activeElement === f : this.eligible(f)) ? this.place(f) : null;
        ok = !!q && Math.abs(q.x - c.fx) < 1.5 && Math.abs(q.y - c.fy) < 1.5;
        if (ok && String(f.value || "") !== typed) ok = ++c.stale < 2; else c.stale = 0;
      } catch (e) { ok = false; }
      if (!ok) this.close(false, "its field moved, changed or left");
    }, 250);
    let ns = picks.filter(Boolean).length;
    log("form data offered: " + n + " under a field" + (under ? "" : " (over it: more room there)") + (ns ? ", " + ns + " of them saved logins" : ""));
    if (boolPref("jihad.compat.trace", false))
      log("form data offered: geometry field " + Math.round(p.x) + "," + Math.round(p.y) + " " + Math.round(p.w) + "x" + Math.round(p.h) +
          " list " + left + "," + topPx + " " + W + "x" + total + " rows of " + H + " within " + [p.b.x0, p.b.y0, p.b.x1, p.b.y1].map(Math.round).join(",") + " zoom " + z);
  },

  // The view's size changed under a list. Taller alone is the keyboard going down: the list goes with it (R5). Shorter
  // is the keyboard rising (a tap's focus brings it up just after a login form's list is drawn), and another width a
  // turn: the field may stand elsewhere now, so the list goes and is drawn again by it once the size has held for a
  // quarter second (2.5 s at most), the field still focused and nothing else asked since. A close meanwhile (the
  // daemon's word that the keyboard went down, a press elsewhere) is logged as the list's (close).
  resized: function (c) {
    if (this.cur !== c) return;
    let w = -1, h = -1;
    try { w = c.top.innerWidth; h = c.top.innerHeight; } catch (e) {}
    if (w === c.vw && h > c.vh) { this.close(false, "resize"); return; }
    this.close(true);
    this.redrawing = true;
    let seq = this.seq, f = c.field, top = c.top, byTap = c.byTap, looks = 0, last = "";
    let look = () => {
      if (seq !== this.seq || this.cur) { if (seq !== this.seq) this.redrawing = false; return; }
      let size = "";
      try { size = f.ownerDocument.activeElement === f ? top.innerWidth + "x" + top.innerHeight : ""; } catch (e) {}
      if (!size) { this.redrawing = false; log("form data offered: the list closed (resize)"); return; }
      if (size !== last && ++looks < 10) { last = size; setTimeout(look, 250); return; }
      this.redrawing = false;
      log("form data offered: the view resized (" + size + "): the list drawn again");
      try { this.suggest(f, byTap); } catch (e) { this.close(); }
    };
    setTimeout(look, 250);
  },

  // `redraw`: the list is about to be drawn again (said only when it goes for good). A search not yet answered is
  // dropped either way.
  close: function (redraw, why) {
    this.seq++;
    let c = this.cur;
    this.cur = null;
    if (!c) {
      // a list taken away to be drawn again after a resize (resized) goes for good now
      if (this.redrawing && !redraw) { this.redrawing = false; log("form data offered: the list closed" + (why ? " (" + why + ")" : "")); }
      return;
    }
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
    let v = c.values[i], f = c.field, l = c.picks && c.picks[i];
    if (l) {
      // a saved login picked (T-681): its username and password into the form, the page's own events fired as for a
      // typed value; that login is then the one used last
      this.close(false, "a saved login taken");
      try {
        let w = f.ownerDocument.defaultView, ff = c.lg.form;
        let put = (el, x) => { el.value = x; el.dispatchEvent(new w.Event("input", { bubbles: true })); el.dispatchEvent(new w.Event("change", { bubbles: true })); };
        if (ff.user) put(ff.user, l.username);
        put(ff.pw, l.password);
        gPersonPassword.add(f.ownerDocument);
        gLastPw.set(f.ownerDocument, ff.pw);
        noteUsed(l);
        q.data = "2";
        log("form data offered: a saved login taken");
      } catch (e) { log("form data offered: " + (e && e.name)); }
      return;
    }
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
      notePersonTyped(subject);
      try { this.suggest(subject); } catch (e) { this.close(); }
    } else if (topic === "jihad-formfill-tap") {
      // every press and tap of a finger on a page passes here, list or no list: LoginOffer keeps when (personSent).
      // One on the list is a pick, not a press on the page (the 2026-11-28 round: a pick of one saved login started
      // ScriptLogins' watch, which read the other login the pick replaced and noted its use after the pick's)
      try {
        let q = subject.QueryInterface(Ci.nsISupportsString), m = /^(?:probe|tap) (\d+) /.exec(q.data);
        this.tap(q);
        if (m && q.data === "0") { LoginOffer.acted.set(m[1], Date.now()); ScriptLogins.onAct(m[1]); }
      } catch (e) {}
    } else if (topic === "jihad-formfill-close") {
      if (data === "enter") { let id = outerId(subject); if (id) { LoginOffer.acted.set(id, Date.now()); ScriptLogins.onAct(id); } }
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

// THE OFFER TO SAVE, BY THE PADLOCK (cavekit-login-autofill.md R1 and R4, T-680; the owner, 2026-11-23: the offer
// replaces the modal question, and stays until it is answered or the site is left).
//
// A submitted login that is not saved as it was sent is held here, in memory only, as the offer of the card whose page
// sent it (by the page's top outer window). When the page the submission brought has loaded the card is told that an
// offer stands and of which kind, and shows a key beside its padlock (T-682 to T-684). The username and the password
// never leave this object: the card's answer comes back as a number and the saving is done here.
//
// THE WIRE, all of it (what the three shells receive and send; no username, password or address is in it):
//
//   daemon -> card   the adapter's actionData(dataType, data), called by name on the plugin's event listener as its
//                    other callbacks are (YAP msgActionData, 0x200F: a message of the frozen contract this browser had
//                    no use for). It goes to the page's own card and to no other, on the card's own socket, not on the
//                    variant's Luna channel.
//                      dataType   "jihad-login-offer"
//                      data       "save"     an offer stands: a login that is not saved
//                                 "update"   an offer stands: a saved username sent with another password
//                                 "none"     no offer stands (answered, withdrawn, the site left, a newer login sent)
//                    The word is the card's state, not an event: the same word again is the same offer (the sheet does
//                    not open by itself a second time), and a new offer always comes after a "none". A card that sends
//                    pageFocused(true) is told a standing offer again. A card that was never told anything has none.
//
//   card -> daemon   the adapter's selectPopupMenuItem(identifier, index) (YAP PopupMenuSelect, 0x1108, the answer to a
//                    <select>'s list, whose identifiers are "sel<number>"):
//                      identifier "jihad-login-offer"
//                      index      0   Save (of an "update": change the saved password)
//                                 1   Never for this site
//                                 2   Not now
//                    After 0 and 1 the card is told "none". After 2 it is told nothing: the offer stands, the card
//                    closes its sheet and keeps its key (R1). An answer with no offer standing does nothing.
//
// The site the sheet names is the one in the card's own address bar: an offer stands only while the card's page is on
// the login's site (siteOf), and a login sent from a frame of another site than its page's is not offered.
//
// Between this component and the daemon (BrowserPageGoanna.cpp): the observer topic "jihad-login-offer" (no subject; the
// data "<word> <the page's top outer window id>") out, and "jihad-login-offer-answer" (the page's top window; "save",
// "never" or "later") in. The id, not the window: a window passed from script reaches C++ as its inner window, which
// the daemon could not take for the page's (every offer untold, docs/rounds/t686-2026-11-27/probe).
//
// WHEN THE CARD IS TOLD: at the load of the first document that follows the submission in the submitting window or in
// the page's top window. That document holding the same login form again (its action, and its two fields' names) is a
// refused login: nothing is offered. A submission that brings no page (an empty answer, a download) is offered within
// five seconds all the same: with no document begun four seconds after it (OFFER_PAGE_MS; the fifth is the daemon's
// pump and the card's drawing). With one begun and not loaded, as long again is given, then it is judged as it
// stands. An offer made before its page had loaded is taken back if that page then shows the form again.
// WHEN IT GOES: answered Save or Never; the card's top window showing a document of another site (a new one, or one
// brought back by Back); the window destroyed; a newer login held for the same card; the daemon ending.
// NOT HELD AT ALL: what _onSubmit refuses (the switch off, the never-save list, the key store locked, a private
// context, a document with no origin of its own), and a form that no person sent holding a password that no person
// typed or had filled in (R4: a page's script cannot raise an offer by itself).
// IN THE LOG: the site's origin, the kind and the reason, and nothing a person typed. The daemon's own two lines
// ("login offer: the card is told ...", "... the card answered ...") carry the words above and no more.
// WITHOUT A CARD'S SHEET (a round before T-682, a script): the daemon's inject channel answers as a card does,
// "popupsel jihad-login-offer <index>" (JihadBrowserServer.cpp, off unless $JIHAD_INJECT is set).
const OFFER_PAGE_MS = 4000;   // how long a submission's page may fail to begin before the offer is made without it
// a submission this soon after a finger's press or Enter on the page is a person's (the press comes first, the page's
// click handler and the form's submission follow in the same turn or after a check of its own)
const PERSON_SENT_MS = 2000;

// The documents in which a person's key changed a password field, or this component filled one (R4, above). Weak: a
// document's entry goes with it.
const gPersonPassword = new WeakSet();
function notePersonTyped(e) {
  try { if (e && e.localName === "input" && (e.type === "password" || gWasPassword.has(e))) { gPersonPassword.add(e.ownerDocument); gLastPw.set(e.ownerDocument, e); } } catch (x) {}
}
// R3 (T-685): the password field of a document a person typed in last, or this component filled; and when a form of a
// document was last submitted (that login is R1's, never R3's as well)
const gLastPw = new WeakMap();
const gSubmitted = new WeakMap();

// The site an origin belongs to: its registrable domain (a login at accounts.example.com and the page it lands on at
// www.example.com are one site), or its host where there is none (an address in numbers, a one-word host). "" for
// what is no site (about: pages, an error page, a document with no origin of its own).
function siteOf(origin) {
  if (!origin) return "";
  try {
    let uri = Services.io.newURI(origin, null, null);
    try { return Services.eTLD.getBaseDomain(uri); } catch (e) { return uri.host; }
  } catch (e) { return ""; }
}

// what makes a form "the same login form again": its action without what follows a ? or #, and its two fields' names
function formSign(form, f) {
  let action = "";
  try { action = String(form.action || form.ownerDocument.documentURI).replace(/[?#].*$/, ""); } catch (e) {}
  return [action, f.user ? String(f.user.name || f.user.id || "") : "", String(f.pw.name || f.pw.id || "")].join("\n");
}

// A saved login was used: its last use and its count, as the toolkit's own login manager notes them
// (nsLoginManagerPrompter.js _updateLogin). With several saved logins the one used last is the one filled (R2, T-681).
function noteUsed(login) {
  try {
    let bag = Cc["@mozilla.org/hash-property-bag;1"].createInstance(Ci.nsIWritablePropertyBag);
    bag.setProperty("timeLastUsed", Date.now());
    bag.setProperty("timesUsedIncrement", 1);
    Services.logins.modifyLogin(login, bag);
  } catch (e) { log("a login's last use was not noted (" + (e && e.name) + ")"); }
}

var LoginOffer = {
  byTop: new Map(),   // a card's offer, by its page's top outer window id (one card, one offer)
  acted: new Map(),   // when a finger or Enter last acted on the document a top window shows now, by that id

  // was this submission a person's: a press, a tap or Enter on the page it was sent from, a moment ago
  personSent: function (win) {
    let t = 0;
    try { t = this.acted.get(outerId(win.top)) || 0; } catch (e) {}
    return t > 0 && Date.now() - t <= PERSON_SENT_MS;
  },

  // A login just submitted (_onSubmit): l = { hostname, action, username, password, usernameField, passwordField,
  // update }. It replaces what the card had, told or not.
  hold: function (form, f, l, opts) {
    // `opts` (R3, ScriptLogins): the top window and the window when the sending document has gone, and the marks of a
    // login no form carried (its password field's name, for the refused rule on a page with no form)
    let win = (opts && opts.win) || form.ownerDocument.defaultView, top = (opts && opts.top) || win.top, id = outerId(top);
    if (!id) return;
    let site = siteOf(l.hostname);
    if (!site || siteOf(loginOrigin(top.document)) !== site) { log("a login in a frame of another site than its page's: not offered"); return; }
    this.drop(id, "a newer login");
    let o = { id: id, top: Cu.getWeakReference(top), win: outerId(win), site: site, kind: l.update ? "update" : "save", login: l,
              form: formSign(form, f), told: false, seen: false, waited: false, page: null, timer: 0,
              scripted: !!(opts && opts.scripted), pwName: opts && opts.pwName || "" };
    this.byTop.set(id, o);
    o.timer = setTimeout(() => this.late(o), OFFER_PAGE_MS);
    log("a login held for the card's offer on " + l.hostname + " (" + o.kind + ")");
  },

  // every document as it begins (_onDocument), and a top document brought back whole by Back or Forward
  onDocument: function (doc, shownAgain) {
    let win = doc.defaultView, top = null;
    try { top = win.top; } catch (e) {}
    if (!top) return;
    let id = outerId(top), isTop = win === top;
    if (isTop) this.acted.delete(id);   // a press on the page before is not a press on this one
    let o = this.byTop.get(id);
    if (!o) return;
    if (isTop && siteOf(loginOrigin(doc)) !== o.site) { this.drop(id, "the card left the site"); return; }
    // the page that follows the submission: the next document of the submitting window, or of the top window
    if (shownAgain || o.seen || (!isTop && outerId(win) !== o.win)) return;
    o.page = Cu.getWeakReference(doc);
    win.addEventListener("load", () => this.followed(o, doc), { once: true });
  },

  // the page that followed has loaded
  followed: function (o, doc) {
    if (this.byTop.get(o.id) !== o || o.seen) return;
    o.seen = true;
    o.page = null;
    if (o.timer) { clearTimeout(o.timer); o.timer = 0; }
    if (this.formAgain(o, doc)) { this.drop(o.id, "the same form again: a refused login"); return; }
    this.stand(o, "its page loaded");
  },

  // OFFER_PAGE_MS after the submission; and as long again, once, for a page that has begun and not loaded
  late: function (o) {
    o.timer = 0;
    if (this.byTop.get(o.id) !== o || o.told || o.seen) return;
    let doc = o.page ? o.page.get() : null;
    if (doc && !o.waited) { o.waited = true; o.timer = setTimeout(() => this.late(o), OFFER_PAGE_MS); return; }
    if (doc && this.formAgain(o, doc)) { this.drop(o.id, "the same form again: a refused login"); return; }
    // o.seen stays false: the page's load, when it comes, judges the form once more (followed)
    this.stand(o, doc ? "its page still loading" : "no page came");
  },

  formAgain: function (o, doc) {
    try {
      if (Array.prototype.some.call(doc.forms, form => { let f = fieldsOf(form); return !!f && formSign(form, f) === o.form; })) return true;
      // a login no form carried (R3): its password field there again, by its name, form or none
      return o.scripted && passwordThere(doc, o.pwName);
    } catch (e) { return false; }
  },

  stand: function (o, why) {
    if (o.told) return;
    let top = o.top.get(), here = false;
    try { here = !!top && siteOf(loginOrigin(top.document)) === o.site; } catch (e) {}
    if (!here) { this.drop(o.id, "the card left the site"); return; }
    o.told = true;
    log("the card's offer stands: " + o.kind + " (" + why + ")");
    this.tell(o, o.kind);
  },

  // the one thing a card learns: the word, for its own page (BrowserPageGoanna.cpp's JihadLoginOfferWatch)
  tell: function (o, word) {
    try { Services.obs.notifyObservers(null, "jihad-login-offer", word + " " + o.id); } catch (e) {}
  },

  // The offer goes, and the login with it. A card that was told of it is told "none"; `quiet` when the card is gone.
  drop: function (id, why, quiet) {
    let o = this.byTop.get(id);
    if (!o) return;
    this.byTop.delete(id);
    if (o.timer) { clearTimeout(o.timer); o.timer = 0; }
    o.login = null;
    o.page = null;
    log("the card's offer dropped (" + why + ")");
    if (o.told && !quiet) this.tell(o, "none");
  },

  // The card's answer for the offer it was told of: "save", "never" or "later".
  answer: function (top, word) {
    let id = outerId(top), o = this.byTop.get(id);
    if (!o || !o.told) { log("an answer with no offer standing: nothing done"); return; }
    let l = o.login;
    if (word === "later") { log("the card's offer: not now (it stands)"); return; }
    if (word === "never") {
      try { Services.logins.setLoginSavingEnabled(l.hostname, false); log("never-save list: " + l.hostname + " added"); }
      catch (e) { log("never: " + e); }
      // the site's offers in every card: a site on the list is offered nothing
      Array.from(this.byTop.values()).forEach(x => { if (x.login && x.login.hostname === l.hostname) this.drop(x.id, "answered: never for this site"); });
      return;
    }
    if (word !== "save") return;
    // no prompt the card cannot answer: the offer stands until the key store is open (about:logins asks for it)
    if (locked()) { log("the master password was not entered: not saved, the offer stands"); return; }
    try { log(this.store(l) + " for " + l.hostname); } catch (e) { log("store: " + e); }
    this.drop(id, "answered: save");
  },

  // Saved as the modal question's Yes saved it, judged against what is saved now (another card may have saved the
  // same login since the offer was made): a new login, or the saved username's password changed.
  store: function (l) {
    let same = Services.logins.findLogins({}, l.hostname, "", null)
      .filter(s => (s.formSubmitURL === l.action || !s.formSubmitURL) && s.username === l.username)
      .sort((a, b) => (b.formSubmitURL === l.action) - (a.formSubmitURL === l.action));
    if (!same.length) {
      let li = Cc["@mozilla.org/login-manager/loginInfo;1"].createInstance(Ci.nsILoginInfo);
      li.init(l.hostname, l.action, null, l.username, l.password, l.usernameField, l.passwordField);
      Services.logins.addLogin(li);   // its times are set by the storage: created and last used now
      return "remembered";
    }
    if (same[0].password === l.password) { noteUsed(same[0]); return "saved already, its use noted"; }
    let bag = Cc["@mozilla.org/hash-property-bag;1"].createInstance(Ci.nsIWritablePropertyBag), now = Date.now();
    bag.setProperty("formSubmitURL", l.action);
    bag.setProperty("password", l.password);
    bag.setProperty("usernameField", l.usernameField);
    bag.setProperty("passwordField", l.passwordField);
    bag.setProperty("timePasswordChanged", now);
    bag.setProperty("timeLastUsed", now);
    bag.setProperty("timesUsedIncrement", 1);
    Services.logins.modifyLogin(same[0], bag);
    return "updated";
  },

  observe: function (subject, topic, data) {
    if (topic === "jihad-login-offer-answer") {
      try { this.answer(subject, data); } catch (e) { log("the card's answer: " + (e && e.name)); }
    } else if (topic === "outer-window-destroyed") {
      // the card's window: its offer goes with it, and there is no card to tell
      let id = "";
      try { id = String(subject.QueryInterface(Ci.nsISupportsPRUint64).data); } catch (e) {}
      this.acted.delete(id);
      this.drop(id, "its window closed", true);
    }
  }
};

function JihadLogins() {
  this.wrappedJSObject = this;
  try { Services.obs.addObserver(this, "earlyformsubmit", false); } catch (e) { log("no earlyformsubmit: " + e); }
  try { Services.obs.addObserver(this, "document-element-inserted", false); } catch (e) {}
  try { Services.prefs.addObserver(PREF_TEST_MASTER, this, true); } catch (e) {}
  ["jihad-formfill-typed", "jihad-formfill-tap", "jihad-formfill-close", "jihad-render-zoom", "outer-window-destroyed"].forEach(t => {
    try { Services.obs.addObserver(Offer, t, false); } catch (e) {}
  });
  ["jihad-login-offer-answer", "outer-window-destroyed"].forEach(t => {
    try { Services.obs.addObserver(LoginOffer, t, false); } catch (e) {}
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
        // the store may be locked (set and never entered: site-logins-offer-locked, 2026-11-28): the token is logged in
        // with the password first, or the change fails and the store stays locked for the rest of the run
        try { if (t.needsLogin() && !t.isLoggedIn()) t.checkPassword(m[2]); } catch (e) {}
        t.changePassword(m[2], "");
        log("test: master password taken off: " + !t.needsLogin());
      }
    } catch (e) { log("test: master password: " + e); }
  },

  // nsIFormSubmitObserver: the form about to be submitted. Read now, offer later (LoginOffer); never cancel the
  // submission, and never keep it waiting.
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
    try { gSubmitted.set(form.ownerDocument, Date.now()); ScriptLogins.formSent(form.ownerDocument); } catch (e) {}
    if (!boolPref("signon.rememberSignons", true)) return;
    let f = fieldsOf(form);
    if (!f || !f.pw.value) { log("no login in the form (" + (f ? "an empty password" : "no password field") + ")"); return; }
    let doc = form.ownerDocument;
    let hostname = loginOrigin(doc);
    if (!hostname || isPrivate(doc.defaultView)) return;
    let action = actionURI ? actionURI.prePath : hostname;
    if (locked()) { log("the master password was not entered: nothing offered for " + hostname); return; }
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
      if (named.length !== 1) { log("a password with no username, " + named.length + " saved logins for " + hostname + ": not offered"); return; }
      same = named;
      username = named[0].username;
      usernameField = named[0].usernameField || "";
    }
    same.sort((a, b) => (b.formSubmitURL === action) - (a.formSubmitURL === action));
    // sent exactly as it is saved: nothing to offer, and its use is noted, on the never-save list too (a site put
    // there keeps the logins it had, and they are filled)
    // with the offer off, the order of before T-680: a site on the never-save list is left alone first, its saved login's
    // use not noted (the review 2026-11-27, J-014)
    if (!boolPref(PREF_OFFER, true) && !Services.logins.getLoginSavingEnabled(hostname)) { log("never-save list: " + hostname); return; }
    if (same.length && same[0].password === password) { noteUsed(same[0]); log("a saved login sent as saved on " + hostname + ": its use noted"); return; }
    if (!Services.logins.getLoginSavingEnabled(hostname)) { log("never-save list: " + hostname); return; }
    // the offer off (below): asked as before, R4's rule with the offer
    if (!boolPref(PREF_OFFER, true)) { this._askNow(win, hostname, action, username, password, usernameField, passwordField, same); return; }
    // a page's script cannot raise an offer by itself (cavekit-login-autofill.md R4): the form was sent by a person,
    // or its password was typed by one or filled in by this component
    if (!gPersonPassword.has(doc) && !LoginOffer.personSent(doc.defaultView)) {
      log("a form no person sent, its password typed by none: not offered for " + hostname);
      return;
    }
    // nothing is asked now: the login is the card's offer once the page that follows has loaded (LoginOffer). Until
    // the three shells have their key and sheet (T-682 to T-684) the offer is behind jihad.logins.offer, off: with it
    // off the card is asked as before, at the submission, by its own dialog (a build with the offer on and no sheet in
    // the shell could save no login at all): see the line before R4's rule above.
    LoginOffer.hold(form, f, { hostname: hostname, action: action, username: username, password: password,
                               usernameField: usernameField, passwordField: passwordField, update: same.length > 0 });
  },

  // The question as it was before T-680, kept while jihad.logins.offer is off: asked now, before the submission leaves
  // (asked a moment later it met the next page's load: Mochi's card never took it up, Mojo's answered Cancel at once,
  // and a dialog shown late held every tap after it, finger round 2026-11-18). The card's own dialog (DialogService's
  // prompter), never Services.prompt: nsPrompter.js would open a chrome window this embedding cannot show.
  _askNow: function (win, hostname, action, username, password, usernameField, passwordField, same) {
    let host = hostname.replace(/^https?:\/\//, "");
    let who = username ? "\u201c" + username + "\u201d" : "the login";
    let update = same.length > 0;
    let ok = 1;
    try {
      let prompt = Cc["@mozilla.org/prompter;1"].getService(Ci.nsIPromptFactory).getPrompt(win && win.top || null, Ci.nsIPrompt);
      log("asking about " + hostname + (update ? " (an update)" : ""));
      ok = prompt.confirmEx(update ? "Update password" : "Remember login",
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
    if (!win) return;
    // the card's offer to save a login (LoginOffer) follows its page: every document, with an origin of its own or
    // not (an error page or about:blank in the card's top window is the site left), and a top document that Back or
    // Forward brings back whole, which begins nothing
    try {
      ScriptLogins.onDocument(doc);   // first: a login a script sent becomes the offer this document then judges
      LoginOffer.onDocument(doc, false);
      if (win === win.top) win.addEventListener("pageshow", ev => { if (ev.persisted) { try { LoginOffer.onDocument(doc, true); } catch (e) {} } }, false);
    } catch (e) { log("offer: " + (e && e.name)); }
    if (!loginOrigin(doc)) return;
    watchPasswordsAdded(win);
    let fill = () => { try { this._fill(doc); } catch (e) { log("fill: " + e); } };
    // every password field seen (isSecretField): at the page's load, and at each focus or typing, in the system group
    let seen = ev => notePassword(ev.target);
    try {
      Services.els.addSystemEventListener(doc, "focus", seen, true);
      Services.els.addSystemEventListener(doc, "input", seen, true);
      // the offered form values (Offer) go when their field loses the focus
      Services.els.addSystemEventListener(doc, "blur", ev => { try { Offer.onBlur(ev); } catch (e) {} }, true);
      // a person's tap in a login form's field: its saved usernames listed under it (T-681)
      Services.els.addSystemEventListener(doc, "focus", ev => { try { Offer.onFocus(ev); } catch (e) {} }, true);
    } catch (e) {}
    win.addEventListener("pagehide", () => { try { Offer.onPageHide(doc); } catch (e) {} }, false);
    win.addEventListener("DOMContentLoaded", () => { try { Array.prototype.forEach.call(doc.querySelectorAll("input[type=password]"), notePassword); } catch (e) {} }, { once: true });
    win.addEventListener("DOMContentLoaded", fill, { once: true });
    win.addEventListener("load", fill, { once: true });
  },

  _fill: function (doc) {
    let forms = doc.forms;
    for (let i = 0; forms && i < forms.length; i++) fillForm(doc, forms[i], "the load");
  }
};

// A LOGIN SENT WITHOUT A FORM'S SUBMISSION (cavekit-login-autofill.md R3, T-685; with jihad.logins.offer on). Many
// sites send the login from a script. A person's press or Enter on a page whose document holds a password a person
// typed (or this component filled) starts a watch of five seconds, the values read at that moment: the username is
// the text-like field before the password field, in its form or in the document. Then:
//   the card's top window shows a new document of the same site within the five seconds: the login is held as a
//     submission's is, and that document judges it (the password field there again by its name: refused);
//   the document stays but its address changes (the history API) or its password field leaves it: at the five
//     seconds, with no password field of that name there again, the login is offered at once;
//   the password field still there and the address the same at five seconds, or the field emptied: nothing.
// A form submitted in that document within the watch makes it R1's, and the watch ends. Nothing is held for a page left
// with nothing pressed on it (the address bar, the back gesture, a bookmark: the card's, not the page's).
const SCRIPT_LOGIN_MS = 5000;
var ScriptLogins = {
  pending: new Map(),   // by the top outer window's id

  onAct: function (id) {
    if (!boolPref(PREF_OFFER, true) || !boolPref("signon.rememberSignons", true)) return;
    let top = null;
    try { top = Services.wm.getOuterWindowWithId(Number(id)); } catch (e) {}
    if (!top || !top.document) return;
    let docs = [];
    collectDocs(top, docs, 0);
    for (let doc of docs) {
      let pw = gLastPw.get(doc);
      if (!pw || !pw.isConnected || !pw.value || !gPersonPassword.has(doc) || !loginOrigin(doc)) continue;
      let t = gSubmitted.get(doc);
      if (t && Date.now() - t < PERSON_SENT_MS) return;
      this.start(id, top, doc, pw, userBefore(pw));
      return;
    }
  },

  start: function (id, top, doc, pw, user) {
    this.stop(id);
    let p = { id: id, top: Cu.getWeakReference(top), doc: Cu.getWeakReference(doc), pw: Cu.getWeakReference(pw), url: String(doc.documentURI),
              at: Date.now(), hostname: loginOrigin(doc), password: String(pw.value), username: user ? String(user.value) : "",
              usernameField: user ? String(user.name || user.id || "") : "", passwordField: String(pw.name || pw.id || ""), timer: 0 };
    this.pending.set(id, p);
    p.timer = setInterval(() => this.look(p), 250);
  },

  stop: function (id) {
    let p = this.pending.get(id);
    if (!p) return;
    clearInterval(p.timer);
    this.pending.delete(id);
  },

  formSent: function (doc) {
    for (let p of Array.from(this.pending.values())) if (p.doc.get() === doc) this.stop(p.id);
  },

  // the card's top window shows a new document: within the watch and on the same site, the login is held, and this
  // document judges it (LoginOffer.onDocument, called next, waits for its load)
  onDocument: function (doc) {
    let win = doc.defaultView, top = null;
    try { top = win.top; } catch (e) {}
    if (!top || win !== top) return;
    let p = this.pending.get(outerId(top));
    if (!p || p.doc.get() === doc) return;
    this.stop(p.id);
    if (Date.now() - p.at > SCRIPT_LOGIN_MS || siteOf(loginOrigin(doc)) !== siteOf(p.hostname)) return;
    this.hold(p, top, false);
  },

  look: function (p) {
    if (this.pending.get(p.id) !== p) return;
    let doc = p.doc.get(), pw = p.pw.get();
    if (!doc || !doc.defaultView) { this.stop(p.id); return; }   // gone: a new document of the top window says what
    if (Date.now() - p.at < SCRIPT_LOGIN_MS) return;
    this.stop(p.id);
    let moved = String(doc.documentURI) !== p.url || !pw || !pw.isConnected;
    if (!moved) { log("a password still in its field " + SCRIPT_LOGIN_MS / 1000 + " s after the press: nothing offered"); return; }
    if (passwordThere(doc, p.passwordField)) { log("a password field there again: a refused login, nothing offered"); return; }
    let top = p.top.get();
    if (top) this.hold(p, top, true);
  },

  // the checks of a submission's (_onSubmit), then the offer: held for the page to judge, or (no page came) at once
  hold: function (p, top, now) {
    let host = p.hostname;
    if (!host || isPrivate(top) || locked()) return;
    let action = host, saved = [];
    try { saved = Services.logins.findLogins({}, host, "", null); } catch (e) { return; }
    let same = saved.filter(l => (l.formSubmitURL === action || !l.formSubmitURL) && l.username === p.username);
    if (same.length && same[0].password === p.password) { noteUsed(same[0]); log("a saved login sent by a script as saved on " + host + ": its use noted"); return; }
    if (!Services.logins.getLoginSavingEnabled(host)) { log("never-save list: " + host); return; }
    let form = { action: p.url }, f = { user: { name: p.usernameField }, pw: { name: p.passwordField } };
    LoginOffer.hold(form, f, { hostname: host, action: action, username: p.username, password: p.password, usernameField: p.usernameField,
                               passwordField: p.passwordField, update: same.length > 0 }, { top: top, win: top, scripted: true, pwName: p.passwordField });
    p.password = ""; p.username = "";
    let o = LoginOffer.byTop.get(p.id);
    if (now && o) {
      if (o.timer) { clearTimeout(o.timer); o.timer = 0; }
      o.seen = true;
      LoginOffer.stand(o, "sent by a script, no page came");
    }
  }
};

function collectDocs(win, out, depth) {
  try { if (win.document) out.push(win.document); } catch (e) { return; }
  if (depth >= 2) return;
  try { for (let i = 0; i < win.frames.length; i++) collectDocs(win.frames[i], out, depth + 1); } catch (e) {}
}

// the text-like field before a password field, in its form or in its document, with something in it
function userBefore(pw) {
  let list = [];
  try { list = Array.prototype.slice.call(pw.form ? pw.form.elements : pw.ownerDocument.querySelectorAll("input")); } catch (e) { return null; }
  for (let k = list.indexOf(pw) - 1; k >= 0; k--) {
    let e = list[k];
    if (e && e.localName === "input" && USER_TYPES.indexOf(e.type) >= 0 && e.type !== "hidden" && !e.disabled && e.value) return e;
  }
  return null;
}

// a password field in the document by that name (any password field when the name is empty)
function passwordThere(doc, name) {
  try {
    return Array.prototype.some.call(doc.querySelectorAll("input[type=password]"), e => !name || (e.name || e.id || "") === name);
  } catch (e) { return false; }
}

// A login form filled with the site's saved login (cavekit-site-data.md R1); with several saved, the one used last
// (cavekit-login-autofill.md R2, T-681: the last one filled into a form that was then sent, picked from the list, or
// saved). A username already typed narrows them to its own. At the document's load, and for a form a page's script
// adds later, when a person's tap puts the focus in it (Offer.onFocus).
// the forms the fill has looked at, filled or not (onFocus fills only a form not among them)
const gFillSeen = new WeakSet();
// `why`: which pass filled, said in the log line (the sweep's pwonly frame: a password emptied came back at a tap)
function fillForm(doc, form, why) {
  if (form) gFillSeen.add(form);
  if (!boolPref("signon.autofillForms", true) || !boolPref("signon.rememberSignons", true)) return;
  let hostname = loginOrigin(doc);
  if (!hostname || locked()) return;
  let f = fieldsOf(form);
  if (!f || f.all.length !== 1 || f.pw.value) return;
  let saved = [];
  try { saved = Services.logins.findLogins({}, hostname, "", null); } catch (e) { return; }
  if (!saved.length) return;
  let action = originOf(form.action || doc.documentURI);
  let fit = saved.filter(l => !l.formSubmitURL || l.formSubmitURL === action);
  if (f.user && f.user.value) fit = fit.filter(l => l.username === f.user.value);
  if (fit.length > 1) { let named = fit.filter(l => l.username); if (named.length) fit = named; }
  if (!fit.length) return;
  fit.sort((a, b) => lastUsedOf(b) - lastUsedOf(a));
  let l = fit[0];
  let put = (el, v) => {
    el.value = v;
    el.dispatchEvent(new doc.defaultView.Event("input", { bubbles: true }));
    el.dispatchEvent(new doc.defaultView.Event("change", { bubbles: true }));
  };
  if (f.user && !f.user.value && l.username) put(f.user, l.username);
  put(f.pw, l.password);
  gPersonPassword.add(doc);   // a password filled in here is a person's as a typed one is (LoginOffer, R4)
  gLastPw.set(doc, f.pw);
  log("filled for " + hostname + " by " + (why || "?") + (fit.length > 1 ? " (the one used last of " + fit.length + ")" : ""));
}

// A LOGIN FORM A PAGE'S SCRIPT ADDS AFTER THE LOAD (a sign-in sheet a button opens: cavekit-login-autofill.md R2) is
// filled like one there from the start. The engine tells a password field's arrival (DOMFormHasPassword on its form,
// DOMInputPasswordAdded on the field) to the chrome alone: the card's window root, which every frame of the card
// shares (this embedding's docshell has no chrome event handler: each top window makes its own root). One listener
// per root. During the parse the DOMContentLoaded and load passes fill (the page's script may yet set the fields).
const gRoots = new WeakSet();
function watchPasswordsAdded(win) {
  let root = null;
  try { root = win.top.windowRoot; } catch (e) {}
  if (!root || gRoots.has(root)) return;
  gRoots.add(root);
  let on = ev => { try { passwordAdded(ev.target); } catch (e) { log("fill: " + e); } };
  try {
    Services.els.addSystemEventListener(root, "DOMFormHasPassword", on, false);
    Services.els.addSystemEventListener(root, "DOMInputPasswordAdded", on, false);
  } catch (e) { log("fill: no watch of the fields a script adds (" + (e && e.name) + ")"); }
}

function passwordAdded(t) {
  if (!t) return;
  let form = t.localName === "form" ? t : t.form, doc = t.ownerDocument;
  if (t.localName === "input") notePassword(t);
  else if (form) Array.prototype.forEach.call(form.querySelectorAll("input[type=password]"), notePassword);
  if (!form || !doc || doc.readyState === "loading" || !loginOrigin(doc)) return;
  fillForm(doc, form, "a password field added");
}

function lastUsedOf(l) {
  try { return l.QueryInterface(Ci.nsILoginMetaInfo).timeLastUsed || 0; } catch (e) { return 0; }
}

this.NSGetFactory = XPCOMUtils.generateNSGetFactory([JihadLogins]);
