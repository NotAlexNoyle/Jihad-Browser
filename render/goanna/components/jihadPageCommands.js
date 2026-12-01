/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Jihad Browser — the page's half of the long-press menu: Select All, Copy, Cut.
 *
 * The card shows the menu; these act on the PAGE, so they are done here. Requests come from
 * the daemon as an observer notification. It gets them from the card over the frozen adapter
 * commands selectAll / copy / cut (no-op stubs until 2026-10-05), queues them, and raises
 * them from its guarded pump tick — never from the socket callback, because two of them can
 * run page script (an `input` event, a selection listener):
 *
 *     "jihad-page-command"   subject = the page's top content window,
 *                            data = {"cmd": …, "dir": …, …}
 *
 *         holdArm     a long-press is about to be given to the page as a contextmenu event.
 *         hold        it has been (viewport x,y; `editable`: on a text field; `readOnly`: one
 *                     that takes no edits — copyable, nothing else). If the page
 *                     claimed the event (preventDefault — it has a menu of its own) nothing
 *                     more happens. Otherwise: on text, the word under the finger is
 *                     selected — unless the press is inside what is already selected, which
 *                     is then kept, as a right-click keeps it; in a field, the caret goes to
 *                     the finger on the same rule. Answers with the notification
 *                     "page-hold", {"editable":…,"readOnly":…,"selected":…}; the card builds
 *                     its menu from that.
 *         selectAll   select everything in what the last press was on: the field, or the page
 *         copy        hand the text selected there to the card
 *         cut         delete the text the last copy handed over — the SECOND half of Cut,
 *                     which the card asks for only once that text is on the clipboard. It
 *                     is refused unless the selection is still exactly what was copied, in
 *                     full, in a field that accepts edits. Either way the card is told:
 *                     "page-cut", or "page-cut-refused" with the reason.
 *
 * HOW THE TEXT REACHES THE CARD. The system clipboard belongs to LunaSysMgr, and only a card
 * can write it. The text cannot ride the hit-test reply (the platform's HitTest.schema
 * forbids extra keys) nor the notification channel (any app may subscribe to that, and it is
 * cut at 200 characters). So it is written to a file in the card's own application
 * directory — the one place a card may load a local file from — as a one-call script, and
 * the card is told its NAME over the notification channel:
 *
 *     <appdir>/clip/copy-<24 random hex>.js    if(window.jihadClip){window.jihadClip("…");}
 *     notification                              category "page-copied", text = that name
 *
 * The name is random so that a page cannot find the file by guessing (a local file:// page
 * may load another local file as a script); the text inside is plain ASCII with everything
 * else escaped, so no character set or stray surrogate can break the script.
 *
 * The card loads it with a script tag and puts the text on the clipboard. The file is removed
 * fifteen seconds later, and anything left by a daemon that died first is removed when this
 * component starts; the clipboard itself is readable by every app on the device, so this
 * exposes nothing the copy was not already going to. A password field's contents are never
 * copied or cut at all, as in any desktop browser.
 *
 * STATE IS PER PAGE. One daemon serves every card of a variant, and this component is one
 * object for all of them: what was pressed and what was copied are remembered per top window,
 * so a command from one card can never act on another card's page.
 */

"use strict";

const { classes: Cc, interfaces: Ci, utils: Cu } = Components;

Cu.import("resource://gre/modules/XPCOMUtils.jsm");
Cu.import("resource://gre/modules/Services.jsm");

const MAX_COPY = 1024 * 1024;       // characters; a page is text, not a file transfer
// How long a copy is kept for the cut that may follow it (the card asks for the cut as soon
// as the text is on its clipboard — well under a second on the device).
const CUT_WINDOW_MS = 15000;

function forgetCopied(st) {
  st.copied = null; st.copiedField = null; st.copiedAt = 0; st.truncated = false;
  if (st.copyTimer) { try { st.copyTimer.cancel(); } catch (e) {} st.copyTimer = null; }
}
let gSeq = 0;
let gTimers = [];

function log(s) {
  try { Services.console.logStringMessage("page: " + s); } catch (e) {}
}

function notify(category, text) {
  try {
    let bag = Cc["@mozilla.org/hash-property-bag;1"].createInstance(Ci.nsIWritablePropertyBag2);
    bag.setPropertyAsAString("category", category);
    bag.setPropertyAsAString("text", String(text));
    Services.obs.notifyObservers(bag, "jihad-notify", null);
  } catch (e) { log("notify failed: " + e); }
}

// --- per-page state ---------------------------------------------------------------------
//* One entry per top window: {top, win, editable, copied, truncated, arm}. `top` and `win`
//* are weak references, so a closed page costs nothing and is dropped on the next look.
let gPages = [];

function pageState(top, create) {
  let found = null, live = [];
  for (let i = 0; i < gPages.length; i++) {
    let t = null;
    try { t = gPages[i].top.get(); } catch (e) { t = null; }
    if (!t) { continue; }
    live.push(gPages[i]);
    if (t === top) { found = gPages[i]; }
  }
  gPages = live;
  if (!found && create) {
    found = {top: Cu.getWeakReference(top), win: null, editable: false,
             copied: null, copiedField: null, copiedAt: 0, truncated: false, arm: null};
    gPages.push(found);
    if (gPages.length > 16) { gPages.shift(); }
  }
  return found;
}

//* The window that has the focus inside `win` (frames followed), and its focused element.
function focusOf(win) {
  let w = win, el = null;
  for (let depth = 0; depth < 8 && w && w.document; depth++) {
    el = w.document.activeElement;
    let inner = null;
    try { inner = el && el.contentWindow; } catch (e) { inner = null; }
    if (!inner) { break; }
    w = inner;
  }
  return {win: w, el: el};
}

function isTextField(el) {
  if (!el || !el.localName) { return false; }
  let n = el.localName.toLowerCase();
  return n === "textarea" || n === "input";
}

//* Something typing could go into: a text control, or an element inside an editing host.
function isEditingTarget(el) {
  if (isTextField(el)) { return true; }
  try { return !!el && !!el.isContentEditable; } catch (e) { return false; }
}

function isPassword(el) {
  try { return !!el && String(el.type).toLowerCase() === "password"; } catch (e) { return false; }
}

function fieldSelection(el) {
  // A field keeps its own selection; types without one (checkbox, number in some builds)
  // throw on selectionStart, and those have nothing to copy.
  try {
    let a = el.selectionStart, b = el.selectionEnd;
    if (typeof a === "number" && typeof b === "number" && b > a) { return {a: a, b: b}; }
  } catch (e) {}
  return null;
}

//* Walk the text a selection covers: fn(node, from, to) for each run of characters, in
//* order, until fn returns false or `maxNodes` text nodes have been looked at. Returns false
//* if it was cut short. No string is built here (a plain-text page of many megabytes is ONE
//* node), and only the selection is walked: from where each range starts to where it ends,
//* not the whole subtree they share.
function walkSelection(w, sel, maxNodes, fn) {
  let visited = 0;
  for (let i = 0; i < sel.rangeCount; i++) {
    let r = sel.getRangeAt(i), root = r.commonAncestorContainer;
    if (root.nodeType === 3) {
      if (r.endOffset > r.startOffset && fn(root, r.startOffset, r.endOffset) === false) { return false; }
      continue;
    }
    let walker = w.document.createTreeWalker(root, 4 /* SHOW_TEXT */, null, false);
    // Begin AT the range's start: the text node itself, or the first one inside or after
    // the element the range starts in.
    let n = null;
    if (r.startContainer.nodeType === 3) {
      n = r.startContainer;
      walker.currentNode = n;
    } else {
      let at = r.startContainer.childNodes[r.startOffset] || null;
      if (at) {
        walker.currentNode = at;
        n = (at.nodeType === 3) ? at : walker.nextNode();
      } else {
        // The range starts after the last child: the next text node past this subtree.
        let last = r.startContainer;
        while (last.lastChild) { last = last.lastChild; }
        walker.currentNode = last;
        n = walker.nextNode();
      }
    }
    for (; n; n = walker.nextNode()) {
      // Past the range's end: this range is done (not cut short).
      let rel = 0;
      try { rel = r.comparePoint(n, 0); } catch (e) { rel = 1; }
      if (rel > 0) { break; }
      if (++visited > maxNodes) { return false; }
      // What a selection's text leaves out: the source of scripts and styles.
      let pn = n.parentNode ? String(n.parentNode.localName || "").toLowerCase() : "";
      let skip = pn === "script" || pn === "style" || pn === "noscript" || pn === "template";
      let a = (n === r.startContainer) ? r.startOffset : 0;
      let b = (n === r.endContainer) ? r.endOffset : n.length;
      if (!skip && b > a && fn(n, a, b) === false) { return false; }
      if (n === r.endContainer) { break; }
    }
  }
  return true;
}

//* The selected text of a page's own content, at most `max` characters, and whether that is
//* all of it. A selection is read whole, with the line breaks the layout gives it — unless
//* it is far more than could be copied anyway, where building that string would stop the
//* daemon for seconds (or exhaust it) only to throw most of it away. Its size is measured
//* first, without building anything; an oversized one is read by walking its text and
//* stopping at the bound.
function docSelection(w, max) {
  let sel = null;
  try { sel = w.getSelection(); } catch (e) { sel = null; }
  if (!sel || sel.isCollapsed) { return {text: "", whole: true}; }
  let size = 0;
  let measured = walkSelection(w, sel, 400000, function(n, a, b) { size += b - a; return size <= 2 * max; });
  if (measured) {
    let s = String(sel);
    return s.length > max ? {text: s.substr(0, max), whole: false} : {text: s, whole: true};
  }
  let out = "";
  let whole = walkSelection(w, sel, 400000, function(n, a, b) {
    out += n.data.substring(a, b > a + (max - out.length) ? a + (max - out.length) : b);
    return out.length < max;
  });
  return {text: out, whole: whole};
}

function hasDocSelection(w) {
  try {
    let sel = w.getSelection();
    return !!(sel && !sel.isCollapsed);
  } catch (e) { return false; }
}

//* True when one of the selection's boxes is under (or within a fingertip's slop of) x,y.
//* Only ever asked of a selection a press has just made — one word.
function selectionIsAt(sel, x, y) {
  const SLOP = 12;
  for (let i = 0; i < sel.rangeCount; i++) {
    let rects = sel.getRangeAt(i).getClientRects();
    for (let k = 0; k < rects.length && k < 64; k++) {
      let r = rects[k];
      if (x >= r.left - SLOP && x <= r.right + SLOP && y >= r.top - SLOP && y <= r.bottom + SLOP) {
        return true;
      }
    }
  }
  return false;
}

//* The innermost window under a point of `top` (frames followed), the element there and the
//* point in that window's own coordinates.
function deepPoint(top, x, y) {
  let w = top, el = null;
  for (let depth = 0; depth < 8; depth++) {
    let inner = null;
    try { el = w.document.elementFromPoint(x, y); } catch (e) { el = null; }
    try { inner = el && el.contentWindow; } catch (e) { inner = null; }
    if (!inner || !inner.document) { break; }
    // Into the frame's own coordinates: past its border AND its padding.
    let r = el.getBoundingClientRect(), cs = null;
    try { cs = w.getComputedStyle(el, null); } catch (e) { cs = null; }
    x -= r.left + el.clientLeft + (cs ? (parseFloat(cs.paddingLeft) || 0) : 0);
    y -= r.top + el.clientTop + (cs ? (parseFloat(cs.paddingTop) || 0) : 0);
    w = inner;
  }
  return {win: w, el: el, x: x, y: y};
}

//* The long-press on plain content. Returns true when something is selected afterwards.
function holdSelect(st, top, x, y) {
  let d = deepPoint(top, x, y), w = d.win;
  x = d.x; y = d.y;
  st.win = Cu.getWeakReference(w);
  st.editable = false;
  let pos = null, sel = null;
  try { pos = w.document.caretPositionFromPoint(x, y); } catch (e) { pos = null; }
  try {
    sel = w.getSelection();
    if (sel && !sel.isCollapsed && pos && pos.offsetNode) {
      for (let i = 0; i < sel.rangeCount; i++) {
        if (sel.getRangeAt(i).isPointInRange(pos.offsetNode, pos.offset)) { return true; }
      }
    }
    // Not inside it: this press replaces it. (The engine's own call ADDS a range, which
    // left every word ever pressed highlighted at once.)
    if (sel) { sel.removeAllRanges(); }
  } catch (e) {}
  try {
    let utils = w.QueryInterface(Ci.nsIInterfaceRequestor).getInterface(Ci.nsIDOMWindowUtils);
    utils.selectAtPoint(x, y, Ci.nsIDOMWindowUtils.SELECT_WORDNOSPACE);
  } catch (e) { log("hold: selectAtPoint threw: " + e); }
  try {
    sel = w.getSelection();
    if (sel && !sel.isCollapsed) {
      // What the engine has just selected is a word or two; reading it is cheap.
      let got = String(sel);
      // A press on the last half-letter of a word puts the caret at the word's END, and
      // the engine then takes that word and the next one ("bravo charlie", measured). One
      // press is one word: when two came back, keep the one the caret is in or at the end of.
      if (/\S\s+\S/.test(got) && pos && pos.offsetNode && pos.offsetNode.nodeType === 3) {
        let d = pos.offsetNode.data, a = pos.offset, b = pos.offset;
        while (a > 0 && /\S/.test(d.charAt(a - 1))) { a--; }
        while (b < d.length && /\S/.test(d.charAt(b))) { b++; }
        if (b > a) {
          let r = w.document.createRange();
          r.setStart(pos.offsetNode, a);
          r.setEnd(pos.offsetNode, b);
          sel.removeAllRanges();
          sel.addRange(r);
          got = d.substring(a, b);
        }
      }
      // A press on empty space selects the nearest word, wherever that is. Nothing was
      // pressed, so nothing is selected.
      if (!/\S/.test(got) || !selectionIsAt(sel, x, y)) { sel.removeAllRanges(); }
    }
  } catch (e) { log("hold: narrowing threw: " + e); }
  return hasDocSelection(w);
}

//* The long-press in a text field: the caret goes where the finger is, as a click puts it —
//* unless the press is inside what is selected there, which is then kept.
function holdInField(st, f, x, y) {
  st.win = Cu.getWeakReference(f.win);
  st.editable = true;
  if (isTextField(f.el)) {
    try {
      let pos = f.win.document.caretPositionFromPoint(x, y);
      if (pos && pos.offsetNode === f.el) {
        let s = fieldSelection(f.el);
        if (!s || pos.offset < s.a || pos.offset > s.b) { f.el.setSelectionRange(pos.offset, pos.offset); }
      }
    } catch (e) {}
    return !isPassword(f.el) && !!fieldSelection(f.el);   // nothing in a password is copyable
  }
  return hasDocSelection(f.win);          // a contentEditable region
}

//* What a command acts on: {field: focusOf() result} for a text field or editable region,
//* or {doc: window} for a page's own text.
function target(st, top) {
  let f = focusOf(top);
  if (st && st.win) {
    let hw = null;
    try { hw = st.win.get(); } catch (e) { hw = null; }
    try {
      if (hw && !hw.closed && hw.document && hw.top === top) {
        return st.editable ? {field: f} : {doc: hw};
      }
    } catch (e) {}
  }
  // No press to go by (a command from somewhere other than the long-press menu).
  return isTextField(f.el) ? {field: f} : {doc: f.win};
}

function selectedOf(t, max) {
  if (t.doc) { return docSelection(t.doc, max); }
  if (isTextField(t.field.el)) {
    let s = isPassword(t.field.el) ? null : fieldSelection(t.field.el);
    if (!s) { return {text: "", whole: true}; }
    let n = s.b - s.a;
    return {text: String(t.field.el.value).substr(s.a, n > max ? max : n), whole: n <= max};
  }
  return docSelection(t.field.win, max);
}

function selectAll(t) {
  if (t.doc) {
    let d = t.doc.document;
    t.doc.getSelection().selectAllChildren(d.body || d.documentElement);
    return;
  }
  if (isTextField(t.field.el)) {
    try { t.field.el.select(); return; } catch (e) {}
  }
  docShellOf(t.field.win).doCommand("cmd_selectAll");
}

function deleteSelection(f) {
  if (isTextField(f.el)) {
    if (f.el.readOnly || f.el.disabled) { return false; }
    let s = fieldSelection(f.el);
    if (!s) { return false; }
    f.el.setRangeText("", s.a, s.b, "end");
    // What typing would have told the page.
    let ev = f.el.ownerDocument.createEvent("Event");
    ev.initEvent("input", true, false);
    f.el.dispatchEvent(ev);
    return true;
  }
  // Only an editing host can lose its selection; the body of a page cannot, and saying
  // "Cut." over it would be a lie.
  if (!isEditingTarget(f.el)) { return false; }
  if (!hasDocSelection(f.win)) { return false; }
  docShellOf(f.win).doCommand("cmd_delete");
  return !hasDocSelection(f.win);
}

function docShellOf(win) {
  return win.QueryInterface(Ci.nsIInterfaceRequestor)
            .getInterface(Ci.nsIWebNavigation)
            .QueryInterface(Ci.nsIDocShell);
}

// --- find on page: how many, which one, and whether it went round (cavekit-find-on-page.md R3, R4; T-674) ---------------
// The engine's finder (nsWebBrowserFind, GoannaRenderPage::Find) has just selected a match, or found none. Every match of
// the text in the page and its frames is counted in document order with the engine's range finder, case-insensitive as
// the finder is, and the one that starts where a document's selection starts is the current one. A match the finder
// selected inside a text field (its own selection, not the document's) is placed by the field's position among the
// document's matches and its offset in the field's value. Capped at 1000 matches and 300 ms: past either the count says
// "more". The time is read after every search of the range finder and every frame, matched or not (Codex review
// 2026-11-19: it was read only after a match); one search over a very long text with no match is still one search.
const FIND_MAX = 1000, FIND_MS = 300, FIND_FIELDS = 400;
// Whether any document of the page has a selection (the finder's match, when it is not inside a text field).
function anyDocSelection(win) {
  try { const sel = win.getSelection(); if (sel && sel.rangeCount && !sel.isCollapsed) { return true; } } catch (e) {}
  try { for (let i = 0; i < win.frames.length; i++) { if (anyDocSelection(win.frames[i])) { return true; } } } catch (e) {}
  return false;
}
// A match inside a text field is the field's own selection, in its editor (cavekit-find-on-page.md R2-R4). The field
// does not have the focus here (the find bar has the keyboard, and the daemon lets no field keep a focus the keyboard
// does not serve), and a script's selectionStart says nothing of an email field and cannot tell a match the finder
// made across a run of spaces or a soft hyphen: the editor's selection range is read, and compared with the range
// finder's own matches (the review 2026-11-21b, F-001).
function fieldOfNode(node) {
  // the field's text is its anonymous content: up from the match's node, a few parents at most, is the field
  try {
    for (let n = node, k = 0; n && k < 6; n = n.parentNode, k++) {
      if (n.nodeType === 1 && (n.localName === "input" || n.localName === "textarea")) { return n; }
    }
  } catch (e) {}
  return null;
}
function fieldSelection(el) {
  try {
    const ed = el.QueryInterface(Ci.nsIDOMNSEditableElement).editor;
    const sel = ed ? ed.selection : null;
    return (sel && sel.rangeCount && !sel.isCollapsed) ? { ed: ed, sel: sel, range: sel.getRangeAt(0) } : null;
  } catch (e) { return null; }
}
// A step of the search from a match inside a text field (GoannaRenderPage::Find asks before it asks the engine's
// finder, which goes on from a field's selection only while the field has the focus: from an unfocused one it started
// again at the top of the page, and nothing after the field was ever reached; found 2026-11-21 by find-field-then-frame).
// mode "f" and "b": Next and Prev. "n": another word (a letter more), which looks from where the match starts.
// "1": the field has a match that way; it is selected, shown and scrolled to as the finder does it. "2": it has none:
// its selection is dropped and the document's put just past the field (before it, going back or for another word), where the finder goes
// on. "0": no match stands in a field. The field is the one the last count named (pageState's findField).
function findStepInField(top, text, mode) {
  const st = pageState(top, false);
  let el = null;
  try { el = st && st.findField ? st.findField.get() : null; } catch (e) { el = null; }
  if (!text || !el || anyDocSelection(top)) { return "0"; }
  let fs = fieldSelection(el);
  let doc = null, win = null;
  try { doc = el.ownerDocument; win = doc.defaultView; } catch (e) { return "0"; }
  if (!win) { return "0"; }
  // Another word after one nothing held (a letter too many, taken back): the word is looked for from where the
  // field's match began, so the match comes back where it was and not at the field's first (a field with the word
  // twice: found 2026-11-23 by find-field-word). That place is kept by the step that missed (findMiss, below): the
  // field's own selection and the one parked before the field cannot be counted on after the engine's finder has
  // gone round every frame and found nothing. The field is still the one the last count named: no count is taken
  // for a word that was not found.
  if (!fs && mode === "n" && st.findMiss) {
    try {
      const ed = el.QueryInterface(Ci.nsIDOMNSEditableElement).editor;
      if (ed && ed.selection && ed.rootElement.contains(st.findMiss.startContainer)) { fs = { ed: ed, sel: ed.selection, range: st.findMiss }; }
    } catch (e) { fs = null; }
  }
  st.findMiss = null;
  if (!fs) { return "0"; }
  const back = mode === "b";
  try {
    const finder = Cc["@mozilla.org/embedcomp/rangefind;1"].createInstance(Ci.nsIFind);
    finder.caseSensitive = false;
    finder.findBackwards = back;
    const all = doc.createRange(); all.selectNodeContents(fs.ed.rootElement);
    const from = fs.range.cloneRange(); from.collapse(mode !== "f");            // Next: after the match; Prev and a new word: from its start
    const to = all.cloneRange(); to.collapse(back);
    const hit = finder.Find(text, all, from, to);
    if (hit) {
      fs.sel.removeAllRanges(); fs.sel.addRange(hit);
      const C = Ci.nsISelectionController, sc = fs.ed.selectionController;
      sc.setDisplaySelection(C.SELECTION_ON);
      // the page too, not the field's own scroller alone (setSelectionRange's: the review's F-003)
      sc.scrollSelectionIntoView(C.SELECTION_NORMAL, C.SELECTION_WHOLE_SELECTION, C.SCROLL_CENTER_VERTICALLY | C.SCROLL_SYNCHRONOUS);
      return "1";
    }
    // Another word that the field does not hold from the match on (a letter too many): the finder looks from just
    // before the field, so the word with the letter taken back is found where it was and not after the field
    // (the review of 2026-11-22)
    const before = back || mode === "n";
    if (mode === "n") { try { st.findMiss = fs.range.cloneRange(); st.findMiss.collapse(true); } catch (e) { st.findMiss = null; } }
    if (before) { fs.sel.collapseToStart(); } else { fs.sel.collapseToEnd(); }
    const r = doc.createRange();
    if (before) { r.setStartBefore(el); } else { r.setStartAfter(el); }
    r.collapse(true);
    const sel = win.getSelection();
    sel.removeAllRanges(); sel.addRange(r);
  } catch (e) { return "0"; }
  return "2";
}
function findCount(top, text, forward, lastIndex) {
  let total = 0, index = 0, more = false;
  const t0 = Date.now();
  const late = function () { return total >= FIND_MAX || Date.now() - t0 > FIND_MS; };
  // The finder's match is a document's selection or, inside a text field, that field's own. A field keeps its
  // selection when the finder goes on to a match in another document, so a field's selection counts only while no
  // document of the page has one (the inspector's review 2026-11-21, F-013).
  const inDocument = anyDocSelection(top);
  const fieldSel = new Map();    // a field with matches: its own selection, read once
  const cands = [];              // the matches that are a field's selection: { el, fs, at }
  const walk = function (win) {
    if (more) { return; }
    if (late()) { more = true; return; }
    let doc = null;
    try { doc = win.document; } catch (e) { return; }
    const body = doc && (doc.body || doc.documentElement);
    if (body) {
      let selStart = null;
      try {
        const sel = win.getSelection();
        if (sel && sel.rangeCount && !sel.isCollapsed) { selStart = sel.getRangeAt(0); }
      } catch (e) {}
      const finder = Cc["@mozilla.org/embedcomp/rangefind;1"].createInstance(Ci.nsIFind);
      finder.caseSensitive = false;
      const all = doc.createRange(); all.selectNodeContents(body);
      let start = doc.createRange(); start.selectNodeContents(body); start.collapse(true);
      const end = doc.createRange(); end.selectNodeContents(body); end.collapse(false);
      let r;
      while ((r = finder.Find(text, all, start, end))) {
        total++;
        if (!index && selStart) {
          try { if (r.compareBoundaryPoints(r.START_TO_START, selStart) === 0) { index = total; } } catch (e) {}
        } else if (!inDocument) {
          const el = fieldOfNode(r.startContainer);
          if (el) {
            if (!fieldSel.has(el)) { fieldSel.set(el, fieldSelection(el)); }
            const fs = fieldSel.get(el);
            let same = false;
            try { same = !!fs && r.compareBoundaryPoints(r.START_TO_START, fs.range) === 0 && r.compareBoundaryPoints(r.END_TO_END, fs.range) === 0; } catch (e) {}
            if (same) { cands.push({ el: el, fs: fs, at: total }); }
          }
        }
        if (late()) { more = true; return; }
        start = r.cloneRange(); start.collapse(false);
      }
      // a document searched to its end is counted whole, however long that took ("6+" for six, find round 2026-11-19);
      // the frames after it are judged when they come (the walk's own check)
    }
    for (let i = 0; i < win.frames.length; i++) { walk(win.frames[i]); }
  };
  walk(top);
  // The field's match. Several fields may hold a selection that is a match (one a person made, one a search left):
  // the finder's is the next one from the last match the way the step went, and the others are dropped, as the
  // finder drops a document's (the review 2026-11-21b, F-002).
  // The focused field, where there is one, is the finder's whatever the last index says (nsWebBrowserFind's
  // SetSelectionAndScroll asks the focus for the field it selects in; the review of 2026-11-22). It is seldom
  // there: with the find bar holding the keyboard the page has no focused element at all (read on the device
  // 2026-11-23, the match standing selected in a field), so the focus only settles a choice among fields.
  let focusField = null;
  if (!index && !inDocument) {
    try {
      const fm = Cc["@mozilla.org/focus-manager;1"].getService(Ci.nsIFocusManager);
      const fe = fm.getFocusedElementForWindow(top, true, {});
      focusField = fe ? fieldOfNode(fe) : null;
    } catch (e) { focusField = null; }
  }
  // When the count stopped at its time or its thousand before it came to the match, there is no index to give, but
  // the field must still be known: the next step goes on from it and Done drops its selection (without it a step
  // from such a field began again at the top of the page; find-field-many). No document has a selection, so the
  // match is some field's own: the fields are read (a bounded number of them, and no longer than a count may take)
  // and the one whose selected text is the word is the finder's. Of several, the field the last count named, then
  // the focused one, then the first the way the step went.
  let nowField = null;
  if (!index && !cands.length && more && !inDocument) {
    const norm = function (t) { return String(t).replace(/\u00AD/g, "").replace(/\s+/g, " ").toLowerCase(); };
    const want = norm(text), held = [], t1 = Date.now();
    let seen = 0;
    const fields = function (win, depth) {
      let list = null;
      try { list = win.document.querySelectorAll("input, textarea"); } catch (e) { return; }
      for (let i = 0; i < list.length && seen < FIND_FIELDS && Date.now() - t1 <= FIND_MS; i++, seen++) {
        const fs = fieldSelection(list[i]);
        let same = false;
        try { same = !!fs && norm(fs.range.toString()) === want; } catch (e) {}
        if (same) { held.push(list[i]); }
      }
      try { for (let i = 0; depth < 8 && i < win.frames.length; i++) { fields(win.frames[i], depth + 1); } } catch (e) {}
    };
    fields(top, 0);
    let was = null;
    try { const st = pageState(top, false); was = st && st.findField ? st.findField.get() : null; } catch (e) { was = null; }
    if (held.indexOf(was) >= 0) { nowField = was; }
    else if (held.indexOf(focusField) >= 0) { nowField = focusField; }
    else if (held.length) { nowField = forward ? held[0] : held[held.length - 1]; }
  }
  if (!index && cands.length) {
    let pick = null;
    for (let i = 0; i < cands.length && !pick; i++) { if (cands[i].el === focusField) { pick = cands[i]; } }
    if (pick) { /* the focused field's */ }
    else if (forward) { for (let i = 0; i < cands.length && !pick; i++) { if (cands[i].at > lastIndex) { pick = cands[i]; } } pick = pick || cands[0]; }
    else { for (let i = cands.length - 1; i >= 0 && !pick; i--) { if (lastIndex && cands[i].at < lastIndex) { pick = cands[i]; } } pick = pick || cands[cands.length - 1]; }
    index = pick.at; nowField = pick.el;
    for (let i = 0; i < cands.length; i++) { if (cands[i] !== pick && cands[i].el !== pick.el) { try { cands[i].fs.sel.collapseToEnd(); } catch (e) {} } }
  }
  const st0 = pageState(top, false);
  if (st0) { st0.findField = nowField ? Cu.getWeakReference(nowField) : null; }
  return { index: index, total: total, more: more };
}

// --- the clip directory -------------------------------------------------------------------
function randomName() {
  let hex = "";
  try {
    let bytes = Cc["@mozilla.org/security/random-generator;1"]
                  .createInstance(Ci.nsIRandomGenerator).generateRandomBytes(12);
    for (let i = 0; i < bytes.length; i++) { hex += ("0" + (bytes[i] & 0xff).toString(16)).slice(-2); }
  } catch (e) { hex = ""; }
  if (hex.length !== 24) {
    hex = "";
    while (hex.length < 24) { hex += Math.floor(Math.random() * 16).toString(16); }
  }
  return "copy-" + hex + ".js";
}

//* `text` as a JavaScript string literal in plain ASCII: JSON's own escapes, and \uXXXX for
//* every other character — the two line separators a script cannot hold bare, anything a
//* character set could mangle, and half surrogate pairs a page is free to put in its text.
function asciiLiteral(text) {
  return JSON.stringify(text).replace(/[\u0080-\uffff]/g, function(c) {
    return "\\u" + ("0000" + c.charCodeAt(0).toString(16)).slice(-4);
  });
}

function writeClip(dir, text) {
  let d = Cc["@mozilla.org/file/local;1"].createInstance(Ci.nsIFile);
  d.initWithPath(dir);
  if (!d.exists()) { d.create(Ci.nsIFile.DIRECTORY_TYPE, 0o755); }
  let name = randomName();
  let f = d.clone();
  f.append(name);
  let body = "if(window.jihadClip){window.jihadClip(" + asciiLiteral(text) + ");}\n";
  let out = Cc["@mozilla.org/network/file-output-stream;1"].createInstance(Ci.nsIFileOutputStream);
  out.init(f, 0x02 | 0x08 | 0x20, 0o644, 0);            // write | create | truncate
  let ok = false;
  try {
    // ASCII by construction, so the bytes are the characters.
    let left = body;
    while (left.length) {
      let n = out.write(left, left.length);
      if (n <= 0) { throw new Error("short write"); }
      left = left.substr(n);
    }
    ok = true;
  } finally {
    try { out.close(); } catch (e) {}
    if (!ok) { try { f.remove(false); } catch (e) {} }   // never leave half a script
  }
  // Not kept: the card reads it within a second.
  let timer = Cc["@mozilla.org/timer;1"].createInstance(Ci.nsITimer);
  timer.initWithCallback({notify: function() {
    try { if (f.exists()) { f.remove(false); } } catch (e) {}
    let i = gTimers.indexOf(timer);
    if (i >= 0) { gTimers.splice(i, 1); }
  }}, 15000, Ci.nsITimer.TYPE_ONE_SHOT);
  gTimers.push(timer);
  return name;
}

//* Empty the clip directory: whatever is in it was written by a daemon that is gone (its
//* fifteen-second timers went with it). The directory sits beside the profile, in the app's
//* own directory; done once, when this component is created at daemon start.
function sweepClipDir() {
  try {
    let d = Services.dirsvc.get("ProfD", Ci.nsIFile).parent;
    d.append("clip");
    if (!d.exists() || !d.isDirectory()) { return; }
    let it = d.directoryEntries;
    while (it.hasMoreElements()) {
      let f = it.getNext().QueryInterface(Ci.nsIFile);
      if (/^copy-[0-9a-f-]+\.js$/.test(f.leafName)) { try { f.remove(false); } catch (e) {} }
    }
  } catch (e) { log("clip sweep: " + e); }
}

// --- the page's own contextmenu handling ---------------------------------------------------
//* Before the daemon dispatches contextmenu: listen for it in the system group, which runs
//* after the page's own listeners, and note whether the page claimed it.
function arm(st, top) {
  disarm(st);
  let a = {prevented: false, targets: [], handler: null};
  a.handler = function(ev) { if (ev.defaultPrevented) { a.prevented = true; } };
  let add = function(t) {
    if (!t) { return; }
    try { Services.els.addSystemEventListener(t, "contextmenu", a.handler, true); a.targets.push(t); } catch (e) {}
  };
  add(top);
  // Events in a frame do not pass through the top window; they do pass the docshell's
  // chrome event handler, where this embedding has one.
  try { add(docShellOf(top).chromeEventHandler); } catch (e) {}
  st.arm = a;
}

function disarm(st) {
  let a = st && st.arm;
  if (!a) { return false; }
  st.arm = null;
  for (let i = 0; i < a.targets.length; i++) {
    try { Services.els.removeSystemEventListener(a.targets[i], "contextmenu", a.handler, true); } catch (e) {}
  }
  return a.prevented;
}

// T-584: WHERE THE PAGE PAINTED (GoannaRenderPage::PaintedOutside). The engine's MozAfterPaint events go to the
// window's root alone; this component listens there for a page's top window from the daemon's first asking and
// keeps each event's rects (the viewport's CSS pixels) until the next asking. The answer: "0" nothing painted, "1"
// every rect inside l,t,r,b (a pixel's slack), "2" one outside it, a paint of a frame's document (its rects are its
// own viewport's: not counted, see below), or more than is kept; then the events and rects counted and the one outside. The first asking of a
// window answers "" (the watch has just begun: nothing is known of the time before). Each answer begins with "P", which
// tells it from the question (the daemon reads the question back when no component answered).
// A frame's own MozAfterPaint (the engine fires one on every shown subdocument as well) is not counted: the top
// window's event already holds the frame's damage in the top viewport's pixels (the review, F-4).
let gPaintWatch = new WeakMap();   // the window's root -> {rects: [l,t,r,b,...], events, over, fn}
function paintOff(top) {
  let root = top.windowRoot, st = root ? gPaintWatch.get(root) : null;
  if (!st) { return; }
  try { root.removeEventListener("MozAfterPaint", st.fn, true); } catch (e) {}
  gPaintWatch.delete(root);
}
function paintAsk(top, l, t, r, b) {
  let root = top.windowRoot;
  if (!root) { return ""; }
  let st = gPaintWatch.get(root);
  if (!st) {
    st = {rects: [], events: 0, over: false, fn: null};
    gPaintWatch.set(root, st);
    st.fn = function(ev) {
      try {
        if (ev.target !== top) { return; }
        st.events++;
        let rs = ev.clientRects;
        if (rs.length > 32 || st.rects.length > 256) { st.over = true; return; }
        for (let i = 0; i < rs.length; i++) { st.rects.push(rs[i].left, rs[i].top, rs[i].right, rs[i].bottom); }
      } catch (e) { st.over = true; }
    };
    root.addEventListener("MozAfterPaint", st.fn, true);
    return "";
  }
  let ans = st.over ? 2 : (st.rects.length ? 1 : 0), out = "-";
  for (let i = 0; ans === 1 && i + 3 < st.rects.length; i += 4) {
    let q = st.rects;
    if (q[i + 2] <= q[i] || q[i + 3] <= q[i + 1]) { continue; }
    if (q[i] < l - 1 || q[i + 1] < t - 1 || q[i + 2] > r + 1 || q[i + 3] > b + 1) {
      ans = 2; out = Math.round(q[i]) + "," + Math.round(q[i + 1]) + "-" + Math.round(q[i + 2]) + "," + Math.round(q[i + 3]);
    }
  }
  if (st.over) { out = "too many rects"; }
  let s = "P" + ans + " " + st.events + " events, " + (st.rects.length / 4) + " rects, one outside: " + out;
  st.rects = []; st.events = 0; st.over = false;
  return s;
}

function JihadPageCommands() {
  Services.obs.addObserver(this, "jihad-page-command", false);
  Services.obs.addObserver(this, "jihad-find-step", false);
  Services.obs.addObserver(this, "jihad-paint-ask", false);
  sweepClipDir();
}

JihadPageCommands.prototype = {
  classID: Components.ID("{4e0c1b7a-6a53-4a5e-9d0f-0f6a3d1b8c27}"),
  QueryInterface: XPCOMUtils.generateQI([Ci.nsIObserver]),

  observe: function(aSubject, aTopic, aData) {
    if (aTopic === "jihad-paint-ask") {
      // "<outer window id> l t r b" in a string the daemon reads the answer back from (paintAsk, above)
      let pq = null, pans = "";
      try {
        pq = aSubject.QueryInterface(Ci.nsISupportsString);
        const poff = /^off (\d+)$/.exec(pq.data);
        const pm = poff ? null : /^(\d+) (-?\d+) (-?\d+) (-?\d+) (-?\d+)$/.exec(pq.data);
        const ptop = poff ? Services.wm.getOuterWindowWithId(Number(poff[1])) : pm ? Services.wm.getOuterWindowWithId(Number(pm[1])) : null;
        if (ptop && poff) { paintOff(ptop); pans = "off"; }
        else if (ptop) { pans = paintAsk(ptop, Number(pm[2]), Number(pm[3]), Number(pm[4]), Number(pm[5])); }
      } catch (e) { pans = ""; }
      try { if (pq) { pq.data = pans; } } catch (e) {}
      return;
    }
    if (aTopic === "jihad-find-step") {
      // "f|b|n <outer window id> <the text>" in a string the daemon reads the answer back from
      let q = null, ans = "0";
      try {
        q = aSubject.QueryInterface(Ci.nsISupportsString);
        const m = /^([fbn]) (\d+) ([\s\S]*)$/.exec(q.data);
        const top = m ? Services.wm.getOuterWindowWithId(Number(m[2])) : null;
        if (top) { ans = findStepInField(top, m[3], m[1]); }
      } catch (e) { ans = "0"; }
      try { if (q) { q.data = ans; } } catch (e) {}
      return;
    }
    if (aTopic !== "jihad-page-command") { return; }
    let req = null;
    try { req = JSON.parse(aData || "{}"); } catch (e) { req = {}; }
    let win = aSubject;
    if (!win || !win.document) { return; }
    try {
      if (req.cmd === "focusPlugin") {
        let el = win.document.elementFromPoint(req.x, req.y);
        if (el && (el.localName === "embed" || el.localName === "object")) {
          el.focus();
          // The keyboard is on its way and takes the lower half of the card: the movie stays in what is left
          // (asked for on a timer: this embedding's window takes its new size with no resize event)
          let h0 = win.innerHeight, tries = 0, settled = 0;
          let timer = Components.classes["@mozilla.org/timer;1"].createInstance(Components.interfaces.nsITimer);
          timer.initWithCallback({ notify() {
            if (win.closed) { timer.cancel(); return; }
            if (win.innerHeight >= h0 && ++tries < 15) { return; }
            // and the card has sent its position for the new size back: a scroll before that is undone, and
            // one within 1.5 s of the card's last position is taken for its echo and never reaches the card
            // (BrowserPageGoanna::emitScrollIfChanged)
            if (++settled < 9) { return; }
            timer.cancel();
            let r = el.getBoundingClientRect();
            const by = (r.top < 0 || r.height > win.innerHeight) ? r.top : (r.bottom > win.innerHeight ? r.bottom - win.innerHeight + 60 : 0);
            if (by) { win.scrollBy(0, by); log("the movie moved " + by + " px up for the keyboard, the page at " + win.scrollY); }
          } }, 200, Components.interfaces.nsITimer.TYPE_REPEATING_SLACK);
        }
      } else if (req.cmd === "holdArm") {
        arm(pageState(win, true), win);
      } else if (req.cmd === "hold") {
        let st = pageState(win, true);
        if (disarm(st)) {
          // The page has a context menu of its own; a second one over it helps nobody.
          log("hold: the page handled the contextmenu event itself, no menu");
          return;
        }
        // T-690: a link or image the hit test withheld because the page listens for contextmenu there. The page left
        // the event alone: the card's own menu for it (no word selected under the finger, no editing commands).
        // The notice carries a flag and no address (notices go out on the public bus): the card kept the hit test's.
        if (req.hit) {
          notify("page-hold", JSON.stringify({editable: false, readOnly: false, selected: false, hit: true}));
          log("hold: the page left its contextmenu event alone, the card's menu for the link or image");
          return;
        }
        let x = Number(req.x) || 0, y = Number(req.y) || 0;
        // The editing commands act on the FOCUSED field. If the page kept the press from
        // focusing the field it landed on (a custom editor that cancels mousedown), that is
        // some other field — or nothing at all, with <body> as the active element, which
        // contains everything and is not a field: offer the page's menu rather than edit
        // the wrong thing.
        let f = req.editable ? focusOf(win) : null, editable = false;
        // The focused field may stand in a frame's document (T-654): the press is taken into
        // the innermost window under it, and the field must be that window's.
        let fx = x, fy = y;
        if (req.editable) {
          let d = deepPoint(win, x, y);
          if (!(f && f.el && isEditingTarget(f.el) && f.win === d.win) && d.win !== win) {
            // The daemon found a field under the press, in a frame, and the documents' focus does
            // not lead to it: seen with a framed field whose keyboard was hidden and brought back
            // by a tap (the frame's document keeps the field active, the top document says
            // <body>; device 2026-11-16). ONLY that case is mended: the field the frame's own
            // document already calls active is given the focus again, without scrolling. A field
            // the page kept from being focused (a custom editor that cancels mousedown) is left
            // alone, in a frame as in the top document: the page's menu, as before.
            let cand = d.el, act = null;
            while (cand && !isTextField(cand)) { cand = cand.parentElement; }
            try { act = d.win.document.activeElement; } catch (e) { act = null; }
            if (cand && cand === act) {
              try { Services.focus.setFocus(cand, Ci.nsIFocusManager.FLAG_NOSCROLL); } catch (e) {}
              f = focusOf(win);
              log("hold: the frame's active " + cand.localName + " had lost the window's focus; focused again");
            }
          }
          if (f && f.el && isEditingTarget(f.el)) {
            editable = d.win === f.win && !!d.el && (d.el === f.el || f.el.contains(d.el));
            fx = d.x; fy = d.y;
          }
        }
        let selected = editable ? holdInField(st, f, fx, fy) : holdSelect(st, win, x, y);
        let readOnly = editable && !!req.readOnly;
        notify("page-hold", JSON.stringify({editable: editable, readOnly: readOnly, selected: selected}));
        log("hold: editable=" + editable + " readOnly=" + readOnly + " selected=" + selected);
      } else if (req.cmd === "findCount") {
        const st = pageState(win, true), text = String(req.text || "");
        const before = st.findLast && st.findLast.text === text ? st.findLast.index : 0;
        const c = req.found ? findCount(win, text, !!req.forward, before) : { index: 0, total: 0, more: false };
        // A word nothing held: no field has the match. But when the search left a field's match for it (a letter too
        // many: findStepInField's findMiss), that field is still where the word with the letter taken back is looked
        // for first (find-field-word, 2026-11-23: forgetting the field here sent that word to the field's first match)
        if (!req.found && !st.findMiss) { st.findField = null; }
        // the same text again in the same direction, and the match no further on: it went round (one match: back to it)
        const last = st.findLast;
        const wrapped = !!(last && last.text === text && c.index && last.index &&
          (req.forward ? c.index <= last.index : c.index >= last.index));
        st.findLast = { text: text, index: c.index };
        // No text in the answer: the notification channel is a public bus, and the daemon's log keeps it (Codex review
        // 2026-11-19). A card takes the answer while it is in front with a search out; the daemon answers in order.
        notify("find-result", JSON.stringify({ index: c.index, total: c.total, more: c.more, wrapped: wrapped }));
        log("find: " + c.index + " of " + c.total + (c.more ? "+" : "") + (wrapped ? ", went round" : ""));
      } else if (req.cmd === "findClear") {
        // the find bar's Done: no match left selected in the page, its frames or a text field of theirs (a match the
        // finder selected in a field is the field's own selection), and the next search counts afresh
        const clear = function (w) {
          try { const sel = w.getSelection(); if (sel) { sel.removeAllRanges(); } } catch (e) {}
          try {
            const el = w.document.activeElement;
            if (el && (el.localName === "textarea" || el.localName === "input") && el.selectionEnd > el.selectionStart) {
              el.setSelectionRange(el.selectionEnd, el.selectionEnd);
            }
          } catch (e) {}
          for (let i = 0; i < w.frames.length; i++) { clear(w.frames[i]); }
        };
        clear(win);
        // and the field the last match stood in: it has no focus to be found by (the review 2026-11-21b, F-002)
        const stc = pageState(win, true);
        try {
          const fel = stc.findField ? stc.findField.get() : null, ffs = fel ? fieldSelection(fel) : null;
          if (ffs) { ffs.sel.collapseToEnd(); }
        } catch (e) {}
        stc.findField = null;
        stc.findMiss = null;
        stc.findLast = null;
        log("find: cleared");
      } else if (req.cmd === "selectAll") {
        selectAll(target(pageState(win, false), win));
      } else if (req.cmd === "copy") {
        let st = pageState(win, true);
        let t = target(st, win);
        let got = selectedOf(t, MAX_COPY);
        forgetCopied(st);
        if (!got.text) { notify("page-copy-empty", "Nothing is selected."); return; }
        if (!req.dir) { notify("page-copy-empty", "Copying is not available."); return; }
        let name = writeClip(req.dir, got.text);
        // Kept for the cut that may follow — which must come from the card within a few
        // seconds, so the text is let go after CUT_WINDOW_MS: a page is otherwise holding
        // up to MAX_COPY characters per copy for as long as it lives. The field it came
        // from is kept too (weakly): a cut deletes from that field or from nothing.
        st.copied = got.text; st.truncated = !got.whole; st.copiedAt = Date.now();
        st.copiedField = t.field && t.field.el ? Cu.getWeakReference(t.field.el) : null;
        st.copyTimer = Cc["@mozilla.org/timer;1"].createInstance(Ci.nsITimer);
        st.copyTimer.initWithCallback({notify: function() { forgetCopied(st); }}, CUT_WINDOW_MS, Ci.nsITimer.TYPE_ONE_SHOT);
        notify("page-copied", name);
        log("copy: " + got.text.length + " characters handed to the card" + (got.whole ? "" : " (the selection is longer)"));
      } else if (req.cmd === "cut") {
        // Delete what the card has just put on the clipboard — and only that.
        let st = pageState(win, false);
        let t = target(st, win);
        let was = st ? st.copied : null, cut = st ? st.truncated : false;
        let fromEl = null;
        if (st && st.copiedField) { try { fromEl = st.copiedField.get(); } catch (e) { fromEl = null; } }
        let stale = st ? (Date.now() - st.copiedAt > CUT_WINDOW_MS) : true;
        if (st) { forgetCopied(st); }
        if (!t.field || was === null || !fromEl) {      // a page's own text: Cut is a copy
          notify("page-cut-refused", "Copied. This text cannot be removed from the page.");
          return;
        }
        if (cut) { notify("page-cut-refused", "Too much text to cut at once. It was copied in part and left in place."); return; }
        // The same text in another field is not what was copied: the field must be the one
        // the copy came from, and the copy recent.
        if (stale || t.field.el !== fromEl || selectedOf(t, MAX_COPY + 1).text !== was) {
          notify("page-cut-refused", "Copied. The selection changed, so nothing was removed.");
          return;
        }
        if (deleteSelection(t.field)) { notify("page-cut", "Cut."); }
        else { notify("page-cut-refused", "Copied. This field does not accept changes."); }
      }
    } catch (e) {
      log(String(req.cmd) + " threw: " + e);
      if (req.cmd === "copy") { notify("page-copy-empty", "The text could not be copied."); }
      if (req.cmd === "cut") { notify("page-cut-refused", "Copied. The text could not be removed."); }
    }
  }
};

this.NSGetFactory = XPCOMUtils.generateNSGetFactory([JihadPageCommands]);
