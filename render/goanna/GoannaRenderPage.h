/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Jihad Browser — GoannaRenderPage: the reusable render/load core.
 *
 * Encapsulates the proven pipeline (embed_load, T-019/T-020/T-024) as a class:
 * one offscreen page = one nsIWebBrowser in an offscreen GTK widget, driven by
 * the frozen embedding API, painting via the in-process BasicLayerManager and
 * reading back into an ARGB32 buffer. This is what BrowserPageGoanna (the daemon
 * BrowserPage backend) drives per card; the daemon adds the YAP command/message
 * plumbing on top.
 *
 * Requires the engine patches (build/desktop/patches/0003 OMTC-off env, 0004
 * gfx init) and a display (Xvfb on desktop). See render/goanna/PORT-MAP.md.
 */
#ifndef JIHAD_GOANNARENDERPAGE_H
#define JIHAD_GOANNARENDERPAGE_H

#include <cstdint>
#include <string>
#include <functional>
#include <vector>

#include "JihadCertStore.h"   // jihad::certstore::Problem (R5 cert-error description)

typedef struct _GtkWidget GtkWidget;
class nsIWidget;              // opaque; the offscreen PuppetWidget handle (see GoannaRenderPage.cpp)
class nsIDOMHTMLFormElement;  // opaque; crash-safe implicit submission target (FireFormSubmit)
class nsIDOMHTMLSelectElement;// opaque; the dropdown <select> whose popup is on the card
class nsIWebBrowser;          // opaque; DebugWebBrowser() handle for the debug inject channel

namespace jihad {

class EngineHost;
class PageChrome;   // internal XPCOM chrome + progress listener (impl detail)

// T-517: how the shared frame segments are mapped (BrowserPageGoanna::attachShm): write-through
// (true) makes the frame rows' cache clean redundant, so it is skipped; one cached mapping keeps it
void SetShmWriteThrough(bool aWriteThrough);

// Process-global browser services (YAP: setUserAgent/clearCache/clearCookies).
void SetUserAgentOverride(const char* ua);
void ClearCache();
void ClearCookies();
void SetMinFontSize(int px);        // YAP: setMinFontSize
void JihadStallSamplerInit();       // $JIHAD_STALL_SAMPLER=<ms>: sample the pc of an event-loop event that runs longer (diagnosis; GoannaRenderPage.cpp)
void SetBlockPopups(bool block);    // YAP: setBlockPopups
void SetAcceptCookies(bool accept); // YAP: setAcceptCookies

// Chrome-owned settings, read by the CARD over this variant's Luna service.
//
// The settings page (about:preferences) lives in the ENGINE and writes these through
// Services.prefs; the home button and the start page live in the CARD and need to read
// them. The card cannot reach engine prefs and the page cannot reach the card's storage,
// so this is the bridge — deliberately over Luna (a channel the cards already use) and
// NOT over YAP, which is byte-frozen (cavekit-ipc-contract.md R1).
//
// One string pref carrying JSON, not a pref per setting: the set is owned end-to-end by
// this project, it is read and written whole, and one pref keeps the Luna surface to a
// single method. Returns false if the pref is unset, leaving *outJson untouched.
bool GetChromeSettings(std::string* outJson);

// The current lightweight theme ("persona") as components/jihadPersonas.js last recorded it
// (pref `jihad.theme.current`: the manager's JSON, with the persisted image files once the
// engine has them). False when there is no theme. The card asks at start over Luna (getTheme);
// changes reach it on the notification channel ("theme").
bool GetThemeJson(std::string* outJson);

// Flash on/off (cavekit-addons-extensions.md R7). ONE stored value — the user pref
// `plugin.state.flash` (2 = on, 0 = off; unset follows `plugin.default.state`) — which the
// settings page shows as a row and a card switch reads and writes through the variant's own
// Luna service. `available` says whether a libflashplayer.so is in a folder this daemon scans.
// Write `bgra` (w x h, `stride` bytes per row, 32-bit BGRA as the offscreen buffers hold it) to
// `path` as a PNG, using the engine's own encoder. Alpha is written as given. Mode 0644.
bool WritePngBgra(const char* path, const unsigned char* bgra, int w, int h, int stride);

// An observer notification for a bundled JS component, with no page as its subject.
bool NotifyChromeGlobal(const char* topic, const char* data);

void GetFlashState(bool* available, bool* enabled);
void SetFlashEnabled(bool enabled);

// DEBUG ONLY (self-drive inject channel, off by default — see JihadBrowserServer.cpp).
// Runs a javascript: URL against the LAST-CREATED page with the SYSTEM principal, so a
// probe can execute inside privileged chrome documents (about:addons/about:config) where
// a plain LoadURI's null triggering principal is rightly refused. Never call this from
// production paths: it executes arbitrary script with full chrome privileges.
bool DebugRunChromeJs(const char* jsUrl);
// DEBUG ONLY: current document title of the last-created page (probe result readback —
// jsurl probes report via document.title, which is otherwise only logged at load-done).
std::string DebugGetTitle();

// DEBUG ONLY: report an element's viewport rect by id, as "id x,y WxH" (empty if there
// is no such element). Exists because driving XUL chrome (about:addons) from a test
// needs the real coordinates of a control, and the alternatives are both dead ends here:
// a `javascript:` URL does not execute in a chrome document (measured — it returns
// success and does nothing), and guessing coordinates resolves to `<null>` and tells you
// nothing about why.
std::string DebugElementRect(const char* elementId);
// DEBUG ONLY: the page the Debug* readers act on from now on: the daemon's inject target, set before each batch of
// commands (site-logins-two-cards, 2026-11-29: after `inject target first` the readers still read the last-created
// page, the second card's text for the first's). A page made later takes it again; a page that goes gives it up.
class GoannaRenderPage;
void DebugTarget(GoannaRenderPage* page);

// DEBUG ONLY: write a pref from the inject channel. `type` is 'b', 'i' or 's'.
//
// This exists because there was NO WAY to write a pref from a test, and the absence was only
// noticed after a whole device run was wasted on it (2026-08-10, T-132). The obvious route —
// a `jsurl` javascript: URL calling Components.classes["@mozilla.org/preferences-service;1"] —
// runs with the system PRINCIPAL but in a CONTENT scope, where `Components` is not exposed at
// all, so the probe silently did nothing and the run looked like a negative result about the
// shutdown flush. The daemon is in-process with libxul and already holds nsIPrefBranch, so
// doing it here is both correct and trivial. Returns false if the pref service is unavailable
// or the type letter is unknown.
bool DebugSetPref(const char* name, char type, const char* value);
// DEBUG ONLY: read a pref back as text, so a test can assert on what it just wrote without
// depending on the page. Empty string when the pref does not exist.
std::string DebugGetPref(const char* name, char type);

// DEBUG ONLY: report an element's NATIVE ANONYMOUS CONTENT — the only honest way to ask
// "did this XBL binding actually attach". Returns "NAC:<n> <name>[<k>],…", where n is the
// element's native-anonymous child count and k is each child's own flattened-children count;
// k > 0 IS "an XBL binding attached to that child". "?" when there is no such element.
//
// READ THE .cpp BEFORE CHANGING THIS. Two earlier shapes of this probe reported a null as a
// negative RESULT when it was a limitation of the accessor, and the second of those was
// published as the finding "videocontrols does not attach" — later overturned by a screenshot.
// Nothing that bottoms out in nsIDOMDocumentXBL can see native anonymous content.
//
// Page JS cannot answer this either: `document.getAnonymousNodes` is not exposed to script here
// even with the system principal (measured on device 2026-08-10, T-125 — it throws
// "not a function"), and the `controls` DOM attribute reflects whether or not a binding bound,
// so it proves nothing.
std::string DebugAnonNodes(const char* selector);

// DEBUG ONLY: click an element by id at its own centre, in the viewport CSS space, so a
// test does not have to undo the daemon's zoom/scroll mapping to hit a known control.
bool DebugClickElement(const char* elementId, int clickCount = 1);
// Click at an OFFSET from an element's top-left, rather than its centre. Needed for XUL
// trees: their rows are not DOM nodes (a tree is view-backed), so no selector reaches a
// row and a centre click on a mostly-empty tree lands below every row.
bool DebugClickElementAt(const char* elementId, int dx, int dy, int clickCount);
// Read an element's text. The only way to assert on what a generated chrome page actually
// SAYS (about:plugins lists name/version/MIME types), since a rect proves existence only.
std::string DebugElementText(const char* selector, int maxChars);

// DEBUG ONLY: enable/disable an installed add-on by id (R4's "disabling stops the effect",
// which otherwise needs a chrome UI this embedding does not have).
bool DebugSetAddonEnabled(const char* addonId, bool enable);

// DEBUG ONLY: cookie persistence probe (browser-services R2) — write a year-long cookie,
// and count/list what the store currently holds, so a restart test needs no website.
bool DebugCookieSet(const char* host, const char* name, const char* value);
int DebugCookieCount();

class GoannaRenderPage
{
public:
  // The engine host must already be initialized (EngineHost::Init).
  explicit GoannaRenderPage(EngineHost& host);
  ~GoannaRenderPage();

  // Create the offscreen page at the given size. Returns false on failure.
  bool Create(int width, int height);

  // Resize the offscreen surface + content viewport (YAP: setWindowSize). The
  // page reflows to the new size; the next ReadPixels returns width*height*4.
  bool Resize(int width, int height);
  // The docshell's active state. A docshell starts INACTIVE: the document is hidden
  // (document.hidden, requestAnimationFrame throttled to a frame a second) and the window is
  // a background one (timers clamped to dom.min_background_timeout_value, a second). Until
  // 2026-10-17 only a touch activated it (ActivateContent on input), so an untouched page ran
  // its JavaScript at 1-2 Hz on both paths. Active from creation; a frozen card deactivates.
  void SetActive(bool active);
  // T-499: the engine's layout viewport set WIDER than the card (an offscreen window as wide as the
  // page's overflow), so innerWidth and position:fixed follow the page's own width while the card
  // fit-zooms the whole of it; Width()/Height() stay the card's. Resize() to a new card size and
  // ResetLayoutSize() put it back. DocumentKey: the shown document's identity (0 without one), so a
  // new document starts from the card's size.
  bool SetLayoutSize(int width, int height);
  void ResetLayoutSize();
  int LayoutWidth() const { return mLayoutW ? mLayoutW : mWidth; }
  int LayoutHeight() const { return mLayoutH ? mLayoutH : mHeight; }   // T-527
  uint64_t DocumentKey() const;
  bool DocumentParsed() const;

  // Scroll the content to an absolute CSS-pixel offset (YAP: setScrollPosition).
  void ScrollTo(int x, int y);
  // Read the current scroll offset (for scrolled-to events / tests). flushLayout=false
  // skips the synchronous reflow — the paint path uses it because the render that follows
  // flushes anyway (review 2026-08-02 F4: an extra forced reflow per paint).
  bool GetScrollXY(int* x, int* y, bool flushLayout = true);

  // Full-page zoom factor (YAP: setZoomAndScroll). 1.0 = 100%.
  void SetZoom(double zoom);
  // Visual-viewport pan (CSS px) applied in the offscreen render when zoomed (>1), so the
  // whole page is reachable in both axes without the engine's device-width scroll limits.
  void SetRenderPan(double x, double y) { mPanX = x; mPanY = y; }
  // The pan actually in effect (post-clamp) — the paint path stamps renderedX/Y from THIS,
  // not from the raw adapter scroll, so the header always describes the rendered pixels.
  void GetRenderPan(double* x, double* y) const { if (x) *x = mPanX; if (y) *y = mPanY; }

  // The bounding box of everything the engine invalidated since the last call, in viewport
  // device px, drained. False when nothing changed. Lets the caller repaint only those rows
  // instead of the whole viewport — the difference between ~20 fps and 30 fps for animated
  // content on this hardware.
  bool TakeDirtyRect(int* x, int* y, int* w, int* h);

  // Tell every running NPAPI plugin that the card has entered/left the plugin spotlight
  // (webOS fullscreen). Rect is in VIEWPORT CSS px, absolute edges. Returns how many
  // instances were told — 0 means no plugin is running, which the caller should log rather
  // than treat as success.
  int SetPluginSpotlight(bool on, int left, int top, int right, int bottom);

  // One running NPAPI plugin's on-screen box, in VIEWPORT CSS px (getBoundingClientRect
  // space). Used to emit the frozen interactive-rect messages (YAP 0x2037/0x2038).
  struct PluginRect {
    void* key;                 // element identity across ticks; never dereferenced
    float left, top, width, height;
  };
  // Every <embed>/<object>/<applet> in the content document whose plugin is actually
  // RUNNING. Flushes layout (getBoundingClientRect does), so the caller rate-limits.
  // Returns false if there is no document to ask.
  bool CollectPluginRects(std::vector<PluginRect>* out);
  // T-598: the controls strip of every <video controls> in the content document (its bottom aStripCss CSS px, the whole
  // video when it is shorter than twice that), same space and same non-flushing read: a drag there must reach the
  // native controls' sliders (the scrubber, the volume), not pan the card
  bool CollectVideoControlRects(std::vector<PluginRect>* out, float aStripCss);
  // T-567 (b): the canvas background the presShell paints past the page (0xAARRGGBB as the frame's pixels; 0 when
  // there is none or it is not opaque)
  uint32_t CanvasBackgroundARGB();

  // Rendered content size in CSS px (for contents-size-changed events).
  bool GetContentSize(int* w, int* h);
  // Parsed viewport meta info (for meta-viewport events). Any out-ptr may be null.
  bool PaintingSuppressed();   // the engine is holding the document's first paint (see .cpp)
  bool GetViewport(double* initialScale, double* minScale, double* maxScale,
                   int* w, int* h, bool* userScalable);

  // Navigate. LoadUrlAndWait pumps the event loop until the load reaches
  // STATE_STOP or timeoutSec elapses; returns true if it completed.
  // referrer: the document the navigation came from, for a load the daemon re-drives on the
  // page's behalf (a content navigation it intercepted). Empty/null for a typed address.
  // fromPage: a load the page started (a daemon re-drive) — it carries the page's principal
  // (see the .cpp); false for a load the user started.
  bool LoadUrl(const char* url, const char* referrer = nullptr, uint32_t referrerPolicy = 0, bool fromPage = false);
  // The next LoadUrl replaces the current history entry, and the page it leaves is not kept in the back-forward cache
  // (a replacing load is never cached): the memory shedding's about:stopped (cavekit-device-headroom.md R1).
  void SetNextLoadReplaces() { mNextLoadReplaces = true; }
  bool LoadUrlAndWait(const char* url, int timeoutSec);
  bool SetHtml(const char* body);       // load inline HTML (YAP: setHtml)
  bool CanGoBack();
  bool CanGoForward();

  // Navigation controls (map to the YAP back/forward/reload/stop commands).
  void GoBack();
  void GoForward();
  // T-695 (cavekit-youtube-acceleration.md R1, "plays full screen"): whether the page's document has an element in DOM
  // full screen (a video's own button, a page's requestFullscreen), and leaving it (the card's back gesture).
  bool InDomFullscreen();
  void ExitDomFullscreen();
  void Reload();
  void Stop();
  void ClearHistory();   // YAP: clearHistory — purge session history
  // Raise an observer notification whose SUBJECT is this page's content window — how a bundled
  // JS component is asked to do something with THIS page (printing: components/jihadPrint.js).
  bool NotifyChrome(const char* topic, const char* data);
  // The form history offered back (cavekit-site-data.md R5, T-679): the list of kept values the logins component draws
  // under a field is a picture only (native anonymous content, no events of its own, nothing a page can read or
  // press), so every way a finger reaches the page asks here first whether its point is on that list. `act` false
  // only asks (a press, a touch: swallowed when it is); true is the tap itself: the component puts the value in the
  // field, or removes the entry, and a tap anywhere else closes the list. 0: not on the list (the tap is the page's);
  // 1: on the list, handled; 2: a value was put in the field, with the page's input and change events.
  int FindStepInField(const char* text, char mode);   // Find's step from a match inside a text field (jihadPageCommands.js)
  int FormFillTap(int x, int y, bool act);
  // The page's top window's outer id (0 when unknown): how a component's question names its page (T-679's view)
  uint64_t TopOuterWindowId();

  // Pump the event loop for up to msBudget milliseconds (paint/idle work).
  // SPENDS the budget: it keeps spinning even with an empty queue, which is what a caller
  // waiting on a load or a timer wants. Do NOT use it from the tick — see PumpReady.
  void PumpFor(int msBudget);

  // Drain what the engine already has ready, then return. Same work as PumpFor, opposite
  // contract about time: it never sleeps and stops as soon as the queue is empty.
  void PumpReady(int msBudget, bool stopAtPluginFrame = false);

  // Monotonic count of plugin frames delivered into this process. The embedder compares it
  // against the value it saw at its last publish to tell a NEW plugin frame from a repeat,
  // which the sticky dirty flag cannot express. 0 if the engine does not provide it.
  uint32_t PluginFrameSeq();

  // Pull: ask every live plugin for one frame. Called right after a card frame is published, so
  // the plugin's draw clock IS the daemon's publish clock instead of a second free-running one.
  // Returns the number of instances asked; 0 if the engine does not support the pull.
  int RequestPluginFrame();
  int PluginPageFocus(bool gain);   // the page's movies told they have (lost) the focus; how many

  // --- input synthesis (YAP: clickAt/keyDown/keyUp/mouseEvent) ---
  // Synthesize DOM events at content coordinates via nsIDOMWindowUtils.
  void ClickAt(int x, int y, int numClicks);                 // mousedown+mouseup
  // If the last ClickAt landed on a link, its href is returned here so the caller can
  // navigate via the normal load path — the click default-action does not fire in the
  // offscreen embedding, and calling LoadUrl inside the click handler stalls the load.
  // referrer/policy: what the link's own rules say to send (see jihadLinkReferrer).
  bool TakeClickNav(std::string* url, std::string* referrer = nullptr, uint32_t* policy = nullptr);
  // The address a script asked to open in a new window since the last call (window.open).
  bool TakeNewWindowUrl(std::string* url);
  // Top and bottom of the focused text field in viewport CSS px (false when none is focused).
  bool FocusedEditableBox(int* top, int* bottom);
  // If a tap changed editable-element focus, returns the new state so the caller can emit
  // msgEditorFocused (isis raises/hides the VKB). Drains the change; returns false if none.
  bool TakeEditorFocus(bool* focused, int* fieldType, int* fieldActions);
  // The page changed document.title since the last call (the engine's nsIEmbeddingSiteWindow
  // SetTitle, which fires for load-time and later changes alike). The daemon re-sends the title
  // outside a load; during one the load boundary sends it.
  bool TakeTitleChanged();
  // A lightweight-theme request the page made (InstallBrowserTheme / PreviewBrowserTheme /
  // ResetBrowserThemePreview): kind "install" | "preview" | "reset", json the element's
  // data-browsertheme (empty for reset). The daemon hands it to components/jihadPersonas.js.
  // origin/base: the dispatching document's URI and base URI, captured at the event.
  bool TakeThemeEvent(std::string* kind, std::string* json, std::string* origin = nullptr, std::string* base = nullptr);
  // Clear editor focus (a navigation happened); returns true if it WAS focused so the
  // caller can emit msgEditorFocused(false) to lower the VKB over the new page.
  bool ClearEditorFocus();
  // (Re)register the engine focus/blur listener on the current top document (Atlas IM-context
  // port). Call after each completed load, from the guarded pump; same-document calls no-op.
  void RegisterEngineFocusListener();
  // Merge engine-observed focus/blur into the VKB state (drained by TakeEditorFocus): script-
  // driven focus moves and blurs now drive msgEditorFocused without a tap. Change-only emission
  // + the Atlas autofocus gate (no VKB raise before the first tap on a page). Device T4.
  void PollEngineFocus();
  // True once per same-document location change (fragment edit, pushState/replaceState), which
  // produces no load lifecycle and so no completion boundary. Drains the flag.
  bool TakeSameDocumentLocation();
  void MouseEvent(const char* type, int x, int y, int button); // type = "mousedown"/"mouseup"/"mousemove"
  // `evenIfEditing` dispatches to the engine although a text field is the edit target — used only
  // by the JIHAD_GRE_KEYS experiment (BrowserPageGoanna::keyDown).
  bool KeyEvent(const char* type, int keyCode, int charCode, int modifiers, bool evenIfEditing = false); // "keydown"/"keyup"/"keypress"; true = the default action was taken
  // Both forms RETURN the preventDefault result of sendTouchEventToWindow, i.e. "the page
  // consumed this gesture". That is the only signal the double-activation suppressor in
  // BrowserPageGoanna has: on this platform the same finger also produces pen events, which
  // arrive as a SEPARATE YAP command that the engine cannot know is related.
  bool TouchEvent(const char* type, int x, int y);
  // Multi-point form. A pinch is two points that move relative to each other, so a
  // single-point touch API cannot express one at all.
  bool TouchEvent(const char* type, const int* xs, const int* ys, int count); // "touchstart"/"touchmove"/"touchend"
  void InsertText(const char* text);               // insert at caret (YAP: insertStringAtCursor)
  void DeleteBackward();                            // Backspace: delete the char before the caret
  void DeleteBackwardWord();                        // accelerated Backspace: delete a word before caret
  // Non-character editing keys, applied to the focused <input>/<textarea> using the ENGINE'S
  // selection as the caret (validated crash-free headless after UXP patch 0010). Enter inserts a
  // newline only in a <textarea>; Tab moves focus to the next field.
  enum EditKeyAction { EK_LEFT, EK_RIGHT, EK_UP, EK_DOWN, EK_HOME, EK_END, EK_DELETE };
  void EditKey(int action);
  // Enter: newline (textarea) or implicit form submission (single-line input). Returns true if it
  // ATTEMPTED a form submission (whether or not it actually navigated) so the caller can stop draining
  // queued Enters after one submit — preventing a double submission independent of when the nav commits.
  bool HandleEnter();
  void HandleTab(bool backward);                   // Tab: tab char (textarea) or focus next field (input)
  // Dispatch a bubbling DOM 'input' event on the focused editable if a value edit is pending. Runs
  // page JS (framework onChange) so it MUST be called only from the guarded pump loop, never from
  // the keyDown YAP callback (F-219) — controlled/React inputs otherwise discard the programmatic
  // SetValue edit and restore the old value (Codex F-238).
  void FlushPendingInputEvent();
  // Dispatch `change` on a field this daemon edited, once it has lost focus (or now, with force).
  // Guarded pump only — it runs page script.
  void FlushPendingChangeEvent(bool force = false);
  bool HasFocusedEditable() const;                 // true when a tapped editable is the type target
  bool FocusedIsPlugin() const;                    // true when the focused element is a running plugin (a movie holds the keys)
  void BlurFocusedEditable();                      // the field typed into gives up the focus
  bool Find(const char* text, bool forward);       // find in page (YAP: findString)
  void ForgetFind();                               // the find bar's Done: the next search is a new word
  // Resolve what sits at CONTENT (x,y) into the isis HitTest.schema JSON (isNull/isLink/
  // isImage/linkUrl/linkText/imageUrl/altText/editable). The adapter GATES the long-press
  // gesture on this round-trip (asyncCmdHitTest -> msgHitTestResponse -> card eventFired ->
  // asyncCmdHoldAt), so this must always produce a valid document — on any miss it emits
  // {"isNull":true,...}.
  // `withheld` (T-690, cavekit-image-menu.md R1 "a page that handles the hold itself gets no second menu"): when the
  // link or image stands where the page listens for contextmenu, the answer says isLink and isImage false (so the card
  // passes the hold on and the page gets its event first) while keeping the addresses, which the card remembers; true
  // goes here, and the page-hold notice then says only that the card's own menu is due (no address in a notice: they
  // go out on the public bus).
  void HitTestAt(int x, int y, std::string* json, bool* withheld = nullptr);
  // T-687 (cavekit-image-menu.md R1-R5): the image under VIEWPORT (x,y), through frames: an <img> (the source it shows,
  // srcset and <picture> chosen), an <input type=image>, an SVG <image>. What isis's getImageInfoAtPoint answered: the
  // document's base address, the image's absolute address, its title and alt, its size in image pixels and its type.
  struct ImageInfo { std::string baseUri, src, title, alt, mime; int width = 0, height = 0; };
  bool ImageAt(int x, int y, ImageInfo* out);
  // ... and that image saved from what the engine loaded (its cache first, with the page's cookies and referrer; a data:
  // and a blob: address too) into DIR under a name made from it that leaves nothing of DIR's overwritten. `done` runs
  // on the main thread once the file is whole (true, its path) or has failed (false, nothing left). False at once when
  // there is no image there or it could not be begun.
  // A failure's string is why, in words for the person; `why` says the same when it could not be begun.
  // `forWallpaper` (T-689): a name no earlier file of the folder or of the system's wallpaper folder has (the system's
  // import names its copy by the file's name and removes an older wallpaper of that name first), and a picture that
  // is neither JPEG nor PNG (the two the system's import reads on every system) written as a PNG of the frame shown.
  bool SaveImageAt(int x, int y, const std::string& dir, std::function<void(bool, const std::string&)> done, std::string* why = nullptr,
                   bool forWallpaper = false);
  // T-688 (cavekit-image-menu.md R2): the image under VIEWPORT (x,y) held as the frame shown, in PNG, for the paste of
  // its address into a rich editor (put on EngineHost's JihadClipboard for that paste only), its address into `src`
  // (the card puts it on the system's clipboard as text).
  // False with `why` for no image or one too large to hold a second time.
  bool CopyImageAt(int x, int y, std::string* src, std::string* why);
  // Double-tap zoom: the text block under viewport point (x,y) in CSS px — the nearest
  // paragraph, list item, cell, heading, image… at least 60 px wide — as a viewport rect.
  // False when there is nothing to zoom to.
  bool SmartZoomBlockAt(int x, int y, int* left, int* top, int* right, int* bottom);
  // Long-press: is the element at VIEWPORT (x,y) a text control or contentEditable region,
  // and if so is it already the one typing goes to? (A hold on a field that is not focused
  // focuses it first, as a right-click does on a desktop, so Paste has somewhere to go.)
  bool EditableAt(int x, int y, bool* isFocused, bool* readOnly);
  // T-691: the field EditableAt just answered for is kept as the one a hold was on (InsertText gives it its focus back)
  void KeepHeldEditable();
  void DropHeldEditable();
  bool HeldEditableWaits();   // text may be queued for it: no field focused, a hold on one within the last minute
  void FocusHeldEditable();   // from the pump only: runs the page's focus handlers

  // <select> dropdown -> card-native popup (Atlas msgPopupMenuShow/selectPopupMenuItem model,
  // impl-menupopup-2026-08-02.md). BuildSelectPopup (called from ClickAt when a dropdown
  // <select> is tapped) serializes the options + holds the element; the daemon drains
  // TakeSelectPopup and emits msgPopupMenuShow; the card's choice returns via ApplySelectPopup.
  bool BuildSelectPopup(nsIDOMHTMLSelectElement* aSelect);
  bool TakeSelectPopup(std::string* json, std::string* id);
  void ApplySelectPopup(const char* id, int idx);

  // --- settings (YAP: setEnableJavaScript) — per-page via the docShell ---
  void SetJavaScriptEnabled(bool enabled);
  void SyncScriptGate();   // docShell allowJavascript := effective javascript.enabled

  // Read the current painted content into dst as ARGB32 (native LE B,G,R,A),
  // width*height*4 bytes. dst must be at least that large. Returns the number
  // of non-near-white pixels (a cheap "did it render" signal), or -1 on error.
  long ReadPixels(unsigned char* dst, size_t dstBytes);
  // T-502: the compositor frame in two halves (EngineCompat.h). ComposeAsync says the engine
  // has them. ComposeStart posts the compose + read of rows [rowLo, rowHi) (0,0 = none asked
  // for) joined with what the composite changed, and returns the token (0 = failed).
  // ComposePoll returns the nonblank sample (>= 0) once the frame is in dst, -2 while it is
  // pending, -3 composed and being read (the next may start), -1 failed; invLo/invHi get the
  // rows the composite changed.
  bool ComposeAsync() const;
  // shift: rows the compositor thread moves the buffer by (memmove) before the read
  // src: the frame the kept rows are copied from (the newest slot), or null for dst itself
  // colX0..colX1 (T-511): the columns the bands are stale in (colX1 < 0: whole rows; 0,0: no band
  // asked for); the engine reads the bands as one column when it and the change are narrow
  // windowMoved (T-517): the shift is the daemon's move of the frame's window (the rows in place)
  uint32_t ComposeStart(unsigned char* dst, size_t dstBytes, long rowLo, long rowHi, long row2Lo = 0, long row2Hi = 0, long shift = 0,
                        const unsigned char* src = nullptr, long srcY = 0, bool engineShift = false, bool verify = false,
                        long colX0 = 0, long colX1 = -1, bool windowMoved = false,
                        bool contentOnly = false,    // T-505: the frame without its parts (PartsReady)
                        unsigned char* partsDest = nullptr, int partsCap = 0, uint32_t partsHave = 0,   // (E2)
                        const uint32_t* partsHaveList = nullptr, int nPartsHave = -1);   // (per part) the signatures held
  void CleanRows(unsigned char* dst, long lo, long hi);   // the cache clean of rows another thread wrote
  // T-515: ComposeStart's halves. PaintLayers (the main thread) paints the layers; ComposePost (any
  // thread, the frame lock held) composes the tree as it stands into a frameH-row frame, at aView
  // (scale, offset x, offset y, scroll x, scroll y: CSS px, the scroll valid) or, null, the view and
  // scroll last set. ExpressReady: both exports are in the engine.
  bool PaintLayers();
  uint32_t ComposePost(unsigned char* dst, size_t dstBytes, int frameH, long rowLo, long rowHi, long row2Lo, long row2Hi,
                       long shift, const unsigned char* src, long srcY, bool engineShift, const double* aView,
                       long colX0 = 0, long colX1 = -1, bool windowMoved = false, bool verify = false,
                       bool bandsOnly = false,    // T-516: read the bands alone, not the tree's change
                       bool overview = false,     // T-504: an overview window (OverviewReady)
                       bool overviewParts = false,    // T-504: the overview's fixed and stuck parts alone
                       bool contentOnly = false,      // T-505: the frame without its parts (PartsReady)
                       unsigned char* partsDest = nullptr, int partsCap = 0, uint32_t partsHave = 0,   // (E2)
                       const uint32_t* partsHaveList = nullptr, int nPartsHave = -1);   // (per part) the signatures held
  bool ExpressReady() const;
  bool OverviewReady() const;   // T-504: ExpressReady and the engine composes overview windows
  bool PartsReady() const;      // T-505: and frames without their parts (flag 128) with their parts pass, per part (level 4)
  int ComposePeek(uint32_t token);   // 1 done, 2 composed (being read), 0 pending, -1 unknown
  // askLo/askHi: the band that job was started with (what was read is it joined with the change)
  // out (may be null): the rows the tree changed (inv), the rows fixed layers cover (fixed),
  // the two bands read (read, read2), and whether the composite's only change was the scroll
  // invX0..invX1 (T-511): the columns the composite changed, when invXKnown (an engine from
  // before reports rows only)
  struct ComposeResult { long invLo = 0, invHi = 0, fixedLo = 0, fixedHi = 0, readLo = 0, readHi = 0, read2Lo = 0, read2Hi = 0; bool scrollOnly = false;
                         long frameY = 0; bool frameYValid = false; long invX0 = 0, invX1 = 0; bool invXKnown = false;
                         int nStuck = 0; int stuck[4][4] = {};      // T-544: the fixed and stuck rects (x0, y0, x1, y1)
                         uint32_t partsGen = 0; bool partsGenKnown = false;   // T-505: the parts' signature
                         // T-505 (E2): the bytes the job's parts pass wrote into its parts buffer (0: none), its flags (1 a
                         // content layer above a part, 2 the parts too big), the card's hold set (fixed and stuck layers)
                         int partsBytes = 0, partsFlags = 0; bool holdKnown = false; int nHold = 0; int hold[4][4] = {};
                         // T-505 (per part): each stuck rect's own signature, and the rects the pass read (bit k; the
                         // buffer holds those, packed in rect order)
                         uint32_t partsSig[4] = {}; int partsRead = 0; bool partsSigKnown = false;
                         // T-605: the content's layer transactions applied when the job composed (an engine without it: unknown)
                         uint32_t treeSeq = 0; bool treeSeqKnown = false; };
  int ComposePoll(uint32_t token, unsigned char* dst, ComposeResult* out);
  void ComposeForget(uint32_t token);
  // Identifies the document now in the window (its inner window id; 0 if unknown). Two
  // frames with the same id are of the same document, so rows of one can stand in the other.
  uint64_t CurrentDocId();

  // Render an ABSOLUTE document region (document-relative, engine scroll ignored)
  // directly into dst: w x h DEVICE px at zoom Z, covering the CSS rect
  // (docX, docY, w/Z, h/Z). Used by the overscan paint path to fill a region
  // TALLER than the viewport (scroll pan headroom); position:fixed content is not
  // placed at the scroll here — the caller overlays a viewport-relative band via
  // ReadPixels for the visible rows at z~1. Offscreen path only.
  bool RenderRegion(unsigned char* dst, int stride, int w, int h,
                    double docX, double docY, double zoom);

  // Composite any OPEN XUL popup (menupopup: the about:addons tools menu, context
  // menus) over a buffer already painted by RenderRegion/ReadPixels. A popup is a
  // SEPARATE display root, so no amount of document rendering will contain it —
  // it has to be drawn as an overlay. docX/docY/zoom describe the buffer so the
  // popup is placed with the same transform as the content beneath it. Returns the
  // number of popups drawn; 0 (nothing open) is the normal case and costs one query.
  int CompositePopups(unsigned char* dst, int stride, int w, int h,
                      double docX, double docY, double zoom);

  // --- pointer interaction with an open popup -------------------------------------
  // A popup is a separate display root: the content document cannot hit-test it, so the
  // daemon has to steer the pointer into it explicitly.
  // PopupHover: highlight the row under the finger (XUL sets _moz-menuactive on a
  // mousemove) — the rollover feedback AND the "what am I about to pick" indicator.
  // PopupActivate: commit the row under the finger (a lift after a drag picks it, the way
  // a desktop menu drag-select does). Both return false if the point is outside every
  // popup, which is the caller's signal to treat the event normally.
  bool PopupHover(int x, int y);
  bool PopupActivate(int x, int y);
  bool PopupsOpen() const;

  int Width() const { return mWidth; }
  int Height() const { return mHeight; }
  bool LoadDone() const;
  // Aggregate load progress 0..99 during a load (100 is signalled separately by LoadDone). Drives the
  // isis address-bar progress bar so a slow load looks alive instead of frozen.
  int GetLoadProgress() const;
  // True (draining) if engine content invalidated since the last call — incremental render, JS/SPA DOM
  // updates, async image decode, CSS animation (UXP patch 0012 sticky PuppetWidget flag). The daemon
  // repaints on dirty: the engine-driven frame delivery the stock QtWebKit server got from Qt paint
  // events. Always false on the non-offscreen (desktop GTK) path and on a pre-0012 libxul (weak symbol).
  bool TakeDirty();
  // Adopt an in-flight ENGINE-initiated content navigation (a POST form submit) as the tracked load:
  // reset the per-load done/failure state and mark it programmatic so its own subframe/redirect
  // STATE_STARTs aren't misread as fresh link clicks, and so its eventual STATE_STOP is reported as a
  // real completion (msgLocationChanged + repaint). Used for POSTs, which must NOT be re-driven via
  // openUrl (that would replay the body and double-submit — Codex F-262/F-289).
  void AdoptContentLoad();
  // Reset the command-load flag so a content nav on a watchdog-dismissed partial page is still detected
  // (Codex F-333). Called by the daemon's stall watchdog.
  void ClearProgrammaticLoad();
  // T-711, T-713: whether the load that just ended ended in a handoff (a server's redirect to a mailto:, tel: or sms:
  // address: no document, the page stays), and clear it. Its completion adds nothing to the history.
  bool TakeEndedInHandoff();
  // Whether the last load ended in a network error (R3 failed-load). Fills the
  // failing nsresult code + URL when *failed is true.
  bool GetLoadError(bool* failed, int* code, std::string* url);
  // T-601: a media key (play, pause, playpause, stop, next, prev) on the page's media: the playing element, or
  // the one that played last, or the first with a source. True when an element took it.
  bool MediaKey(const std::string& key);
  // T-602: whether a <video> of the page is playing (not paused, not ended) — the card's screen lock shows for video
  // alone, and a silent video holds the screen on too (T-599's audio poll hears only sound)
  bool VideoPlaying();
  bool VideoPlayingInFrames();   // T-697: the same, in every frame of the page (the overlap's gate)
  // Whether the main document was redirected during the last load (R4).
  bool DidRedirect() const;
  // If a content-initiated (link) navigation was seen, return its URL and clear
  // the flag (R6 link-clicked). Returns false if none pending.
  // referrer/policy: exactly what the engine's own request carried (empty = none).
  bool TakeLinkClicked(std::string* url, bool* isPost = nullptr, std::string* referrer = nullptr, uint32_t* policy = nullptr);
  // Whether the last load hit an overridable certificate error (R5). On accept,
  // AcceptCurrentCert adds a validity override so a reload of the host proceeds.
  bool GetCertError(std::string* host, int* code);
  // aPermanent mirrors the card's answer: "1" (Trust Always) writes a PERMANENT
  // override, which is the only form that survives a daemon restart in Goanna's
  // own store; "2" (Trust Once) keeps the temporary one. Defaulted so callers
  // that only ever meant "once" (the TLS harness) read the same as before.
  bool AcceptCurrentCert(bool aPermanent = false);
  // Raw DER of the certificate the failing handshake presented, for armouring
  // into the PEM that both the card's View Certificate button and the platform
  // store want. False when no certificate was captured.
  bool GetCertDer(std::string* der);
  // The untrusted server certificate as a small JSON object for a card to show: who it was
  // issued to and by, its validity window, serial number and SHA-256 fingerprint. Same field
  // names as the platform certificate manager's reply (subject / issuer / startdate /
  // expiredate / serialNumber), because that is what the Enyo certificate view reads.
  bool GetCertInfoJson(std::string* json);
  // The certificate of the page now loaded, plus the connection it came over, in the same
  // shape. False when the page did not come over TLS (or there is no page).
  bool GetPageCertInfoJson(std::string* json);
  // What is actually wrong with that certificate, for choosing the card's
  // message. False when the last load had no cert error.
  bool GetCertProblem(jihad::certstore::Problem* out);
  // Identity of this page's root content docShell, as an opaque token (F-1). The
  // process-wide download service reports the same token as a download's origin
  // (jihad::DownloadOrigin), so the daemon can route msgDownload* back to the
  // card that started the download instead of guessing at the newest one. Pure
  // identity — compare it, never dereference it; it is null before Create().
  const void* DocShellKey() const;

  // DEBUG ONLY: raw browser handle for DebugRunChromeJs (below). Not for production use.
  nsIWebBrowser* DebugWebBrowser() const;
  std::string CurrentUri();
  std::string GetTitle();   // current document title (for the address-bar title+url msg)

private:
  void BeginLoad();   // reset per-load state (done + failure) before a navigation
  void ActivateEditorCaret();              // activate the offscreen window so nsCaret paints (solid)
  void FocusNextField(bool backward);      // Tab in an <input>: focus the next/prev text field
  // Crash-safe implicit form submission: validate (honoring novalidate), fire a cancelable 'submit'
  // event (onsubmit can preventDefault), then form->Submit() if not cancelled. Replaces DOMClick(),
  // which MOZ_CRASHes from native code (no JSContext -> no subject principal), and a synthesized click,
  // which fires onclick but not the submit default action in this embedding. Returns true iff submitted.
  bool FireFormSubmit(nsIDOMHTMLFormElement* form);

  EngineHost& mHost;
  PageChrome* mChrome;   // holds the nsIWebBrowser + listener (opaque here)
  std::string mLastFind;      // the word of the last Find: another word starts where its match starts
  std::string mClickNavUrl;   // href from the last link tap, drained by TakeClickNav
  std::string mClickNavReferrer;   // and the referrer/policy its link's rules give it
  uint32_t mClickNavPolicy = 0;
  // <select> card-native popup state (see BuildSelectPopup):
  std::string mSelectPopupJson;               // options serialized for the card
  std::string mSelectPopupId;                 // id echoed back by popupMenuSelect
  bool mSelectPopupPending = false;           // a popup is queued for the daemon to emit
  int64_t mSelectPopupMs = 0;                     // last-build time (dedup the raw+gesture double tap)
  // Raw ptr, not nsCOMPtr: this header keeps XPCOM types opaque (forward-decl only). AddRef'd
  // in BuildSelectPopup, Release'd in SetSelectPopupEl/ApplySelectPopup/BeginLoad/dtor.
  nsIDOMHTMLSelectElement* mSelectPopupEl = nullptr;  // held until the choice returns / nav
  void SetSelectPopupEl(nsIDOMHTMLSelectElement* el);  // ref-swap helper (defined in .cpp)
  bool mEditorFocused;        // is an editable element currently focused (VKB up)?
  bool mEditorFocusDirty;     // the focus state changed and needs emitting
  int  mEditorFieldType;      // PalmIME field-type hint for the focused editable
  GtkWidget* mWindow;      // legacy desktop path (GTK offscreen window)
  nsIWidget* mWidget;      // JIHAD_OFFSCREEN path (memory-backed PuppetWidget)
  bool mOffscreen;         // true when rendering via the offscreen widget
  bool mGpu = false;       // T-502: JIHAD_GPU_COMPOSITOR set and the compose export present
public:
  // T-576: the plugin lane (see BrowserPageGoanna::pluginLaneFrame)
  int PluginLaneProof(int* x, int* y, int* w, int* h);
  bool PaintRectsOn() const;                                    // T-584: where the page painted (JIHAD_PAINT_RECTS)
  int PaintedOutside(int l, int t, int r, int b, bool say);    // 0 nothing painted, 1 inside the rect only, 2 outside it
  void PaintWatchOff();                                         // T-584: the component's listener off (no movie on the page)
  bool PopupsOpen();
  void PluginLaneSet(int mode, const unsigned char* rows, int stride);
  bool CompositorAnimating();
  bool PluginLaneInfo(int* w, int* h);
  int PluginLaneCopy(unsigned char* dst, int stride, int x, int y, int w, int h);
  bool GpuPath() const { return mGpu; }   // T-502
  uint32_t mDrag565Seen = 0;              // T-637: the engine's 565 reads this page's slots were last cleared of (BrowserPageGoanna::maybePaint)
  // T-509: the GPU path given up for this daemon's life (an EGL failure, a frame the compositor did
  // not compose in time): this page and every page made after it render in software
  void DisableGpu(const char* why);
  void ResetGpuResolution();   // the pres shell's resolution back to 1 (the software path's zoom is its own)
  long GpuFrameDone(unsigned char* dst, int w, int h, long lo, long hi);   // T-502: after a read
  uint32_t CompositorSeq() const;         // T-502: moves when the compositor wants a frame
  // T-502: the compositor's view of zoom and scroll. The card's zoom becomes the pres shell's
  // resolution (the compositor scales the layer tree), the visual viewport the card's size over
  // the zoom, and a displayport one viewport up and down so a scroll inside it is an empty
  // transaction plus a composite. No render pan on this path: the engine scrolls at every zoom.
  bool SetGpuViewport(double zoom);
  // T-524: where what the card shows sits from the engine's scroll (CSS px), for the displayport
  void SetGpuShift(double x, double y) { mGpuShiftX = x; mGpuShiftY = y; }
  // T-541: extra displayport ahead of a fling, in heights above and below what is shown (0 at rest).
  void SetGpuLead(float up, float down) { mGpuLeadUp = up; mGpuLeadDown = down; }
  float GpuLeadUp() const { return mGpuLeadUp; }
  float GpuLeadDown() const { return mGpuLeadDown; }
  // T-527: right after a zoom that changes the resolution, the displayport is what the card shows
  // (no margins) until a frame painted at the new resolution is out; the margins are painted after
  void SetGpuDpCritical(bool on) { mGpuDpCritical = on; }
  bool GpuDpCritical() const { return mGpuDpCritical; }
  bool GpuResolutionChanges(double zoom);   // T-527: SetGpuViewport(zoom) would set another resolution
  float GpuResolutionNow();                  // T-527: the pres shell's resolution (1 when unknown)
  static float GpuResolutionFor(double zoom);   // T-527: the resolution SetGpuViewport sets at a zoom
  // T-502: the engine's scroll position (CSS px) after a ScrollTo, and the compositor's view:
  // the zoom and the residual visual offset the engine scroll could not reach (pinch-in pans).
  bool GetEngineScroll(int* x, int* y);
  void SetGpuView(double zoom, double offX, double offY);
  // T-502: the card's scroll for the compositor (CSS px); false when the engine export is absent
  bool SetGpuScroll(double x, double y, bool valid);
  bool GpuDisplayPortOk() const { return mGpuDpOk; }   // T-502: the displayport is set on the current document
  // T-527: the shown document has no root scroll frame (a XUL page: about:addons): neither the engine's
  // scroll nor the compositor's async scroll can move it
  bool GpuRootless();
  // T-527: a XUL page's own length (its root's jihad-content-height, CSS px; 0: the window's own; -1:
  // not a XUL page or nothing said)
  int XulContentHeight();
  // T-505: the GPU path's frame height (the card's plus the overscan rows; 0 = the card's) and the
  // overscan the root scroll frame's clip is widened by (card rows each side, at a zoom)
  void SetGpuFrameHeight(int h) { mGpuFrameH = h; }
  int GpuFrameHeight() const { return mGpuFrameH > 0 ? mGpuFrameH : mHeight; }
  void SetGpuOverscan(int rows, double zoom);
  int mGpuFrameH = 0;
  bool mGpuDpOk = false;
  // T-502 round 110: the displayport only for a page that scrolls (a still or animated page paid
  // for painting 1.25 heights above and below every frame); per document
  bool mGpuDpWanted = false;
  bool GpuDisplayPortWanted() const { return mGpuDpWanted; }
  void WantGpuDisplayPort(double zoom) { mGpuDpWanted = true; SetGpuViewport(zoom); }
  void ResetGpuDisplayPort() { mGpuDpWanted = false; mGpuDpOk = false; }
private:
  int mWidth;
  int mHeight;
  double mGpuShiftX = 0.0, mGpuShiftY = 0.0;   // T-524: the compositor's shift the displayport is set for
  float mGpuLeadUp = 0.0f, mGpuLeadDown = 0.0f;   // T-541: the fling lead, in heights
  bool mGpuDpCritical = false;                    // T-527: no margins while a zoom's first paint is made
  int mLayoutW = 0, mLayoutH = 0;   // T-499: the layout viewport when it differs from the card (0 = the card)
  double mRenderZoom = 1.0;  // pinch/fit zoom applied as a gfxContext scale in the offscreen capture
  double mPanX = 0.0;        // visual-viewport pan (CSS px) used by the render when zoomed (>1)
  double mPanY = 0.0;

  // F-1: raw pen-path click dedup. The adapter forwards mousedown/mouseup for a tap whenever
  // shouldPassInputEvents() is true AND sends clickAt from the single-tap gesture, so one tap
  // arrives as BOTH. Since T-067 both actually reach the DOM, so both activate. MouseEvent()
  // records the down/up pair; ClickAt() suppresses its own duplicate activation when the pair
  // it matches already delivered a real click. See the block comment in ClickAt().
  int  mRawDownX = 0, mRawDownY = 0;
  int64_t mRawDownMs = 0;              // >0 while a raw mousedown is unmatched by an up
  int  mRawClickX = 0, mRawClickY = 0;
  // A XUL popup opened at this time/point (jihad_offscreen_composite_popups draws it).
  // One physical tap is delivered TWICE, so without this the duplicate re-hits the anchor
  // and shuts the menu the first delivery just opened — see ClickAt.
  int64_t mPopupOpenMs = 0;
  int mPopupOpenX = 0, mPopupOpenY = 0;
  int64_t mRawClickMs = 0;             // >0 when a raw down+up pair completed and no clickAt consumed it
  bool mFormFillPress = false;         // a raw press that began on the offered form values: swallowed to its release
  int64_t mFormFillPressMs = 0;        // when a press or a touch was last swallowed there, and where: the tap gesture of
  int mFormFillPressX = 0, mFormFillPressY = 0;   // that same finger is not the page's either, list or no list by then
  bool mFormFillTouch = false;         // a touch that began there: swallowed to its end
  double mFormFillZoom = 0.0;          // the render zoom the logins component was last told
  // Focused element at the raw mousedown, for the F-7 "focus actually CHANGED" test on the raw
  // path. COMPARED ONLY, never dereferenced (same rule as DocShellKey) — it may be dead by then.
  const void* mRawFocusBefore = nullptr;

  GoannaRenderPage(const GoannaRenderPage&) = delete;
  GoannaRenderPage& operator=(const GoannaRenderPage&) = delete;
  bool mNextLoadReplaces = false;
};

// Drain the engine main thread's READY events, up to msBudget ms, without a page: the same
// work as GoannaRenderPage::PumpReady, for the daemon's idle tick. The main-thread queue is
// drained only from here and from the page pumps — with no page nothing drained it, and every
// nsITimer the chrome side armed (the bundled add-on installer's 4 s timer, pref flushes,
// anything on a timer) waited for the first card to connect (device 2026-10-06: 41 s).
// Returns how many events it ran: the idle tick uses that to tell "the engine has work in
// flight" (a chain hopping through worker-thread replies) from "nothing at all".
int PumpReadyMainThread(int msBudget, bool stopAtPluginFrame = false);
// The stall sampler ($JIHAD_STALL_SAMPLER) over a stretch of the caller's own: begin, then end.
void JihadStallBracket(bool begin);

} // namespace jihad

#endif // JIHAD_GOANNARENDERPAGE_H
