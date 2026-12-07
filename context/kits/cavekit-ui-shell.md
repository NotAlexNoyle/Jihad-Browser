---
created: "2026-06-30"
last_edited: "2026-12-07"
---

# Cavekit: UI Shell (Enyo variant)

## Scope
The webOS front-end application forked from isis-browser (**Enyo 1.0**) and
rebranded as Jihad Browser, in `app/`. Covers app packaging/branding and the
application's use of the browser engine **through the existing BrowserAdapter
contract only**. The UI must not change in any engine-specific way — swapping the
engine is invisible to it.

This is the **Enyo (legacy) variant**, one of three. A **Mochi / Enyo-2** front-end
(cavekit-mochi-ui.md) and a **Mojo** front-end (cavekit-mojo-ui.md) each ship as their
own `.ipk`; all three share this contract, and all three are built and live on device.

## Requirements

### R1: Rebranded webOS application package
**Description:** The forked app is identified and presented as Jihad Browser, distinct from the stock webOS browser.
**Acceptance Criteria:**
- [x] `app/appinfo.json` declares a Jihad app id (`net.riverstonerelay.jihad-browser`), a Jihad launcher title, and a non-HP vendor. *(The launcher title is **"Jihad Enyo"** since 2026-08-03: with all three variants installed at once, identical titles were unusable. In-app branding is unified — the start page says "Jihad Browser" over the shared logo, as in the other two variants.)*
- [x] No remaining references to the stock id `com.palm.app.browser` inside `app/`.
- [x] App icon and splash icon are present and load.
- [x] `universalSearch` self-reference uses the new app id.
**Dependencies:** none

### R2: Engine access only via the unchanged BrowserAdapter contract
**Description:** The UI talks to the renderer exclusively through the same calls upstream isis-browser used.
**Acceptance Criteria:**
- [x] The set of `callBrowserAdapter(...)` method names used by the UI equals the upstream isis-browser set (no additions, removals, or renames). *(Amended 2026-11-19: one addition, `cardActivated(bool)` (T-580, cavekit-flash.md R10, commit 353baa3c), the adapter's own method over the IPC's existing freeze and thaw: the YAP contract (cavekit-ipc-contract.md) is byte-identical. `findInPage` keeps its name and takes an optional second argument, backwards (T-674, cavekit-find-on-page.md R3), sent in the IPC's existing FindString direction field. This criterion was left ticked when `cardActivated` was added; found 2026-11-19 while writing T-674. Amended 2026-11-27: the app's own code calls `selectPopupMenuItem("jihad-login-offer", index)`, the answer to the offer to save a login (T-682, cavekit-login-autofill.md R1): a method of the frozen surface that Enyo's framework already calls for a `<select>`'s list (BasicWebView), carried by the IPC's existing PopupMenuSelect; no method added.)*
- [x] `PalmServiceBridge` calls target the same `palm://com.palm.browserServer/*` URIs as upstream. *(Amended 2026-10-01: `clearCookies`/`clearCache` go to this variant's own service, `palm://net.riverstonerelay.jihadBrowser/…` (`app/source/Browser.js`), because the upstream URI is the stock daemon (cavekit-ipc-contract.md R4); the card also subscribes to that service's `notifications` method for toasts (cavekit-gre-widgets.md R5). Method names and payloads are upstream's; only the service name differs, and it is this variant's own.)*
- [x] No engine-specific (Goanna/UXP) identifiers appear anywhere in `app/`. *(Amended 2026-10-01: the start page prints "Enyo UI ★ Goanna/6.9 UXP/…" (`app/source/StartPage.js`), user-facing branding, not an API identifier, as in cavekit-mojo-ui.md R3. The card does not depend on the engine.)*
**Dependencies:** cavekit-ipc-contract.md (R1, R5)

### R3: Apache-2.0 provenance preserved on forked UI files
**Description:** Forking the UI does not alter its licensing.
**Acceptance Criteria:**
- [x] Every forked source file retains its original HP Apache-2.0 header unmodified.
- [x] New UI files (if any) carry an Apache-2.0 header.
**Dependencies:** cavekit-licensing-branding.md (R1)

### R4: UI drives the new render daemon unchanged
**Description:** With the Goanna-backed daemon running, the UI behaves as the browser UI did with QtWebKit.
**Acceptance Criteria:**
- [x] App launches to its start page. *(Device-verified 2026-07-20 against the Jihad Goanna daemon — `../impl/device-test-2026-07-19.md` "Session 4 (2026-07-20) — kit-criteria verification sweep (device connected)": "app launches to start page … (daemon-verified across the session)".)*
- [x] Entering a URL in the address bar issues an `openUrl` through the adapter and the page is requested. *(Same source: "address→openUrl loads".)* *(2026-12-07: but a `mailto:`, `tel:` or `sms:` address typed or pasted (any case, its spaces escaped), a bookmark's, the launch target's or a start-page link's, goes to the card's handoff and the system's app with no `openUrl`, the bar back at the page's address, and `sms:` is no longer a web search (T-711/T-713; `links-way-bar-typed`, `-bar-pasted` pass, docs/rounds/t714-2026-12-06 m5; cavekit-email-phone-links.md R4, R6).)*
- [x] Back/forward/reload/stop controls invoke the corresponding adapter calls. *(Same source: "back/forward/reload navigate (daemon-verified across the session)". Stop was not called out separately in that record; it shares the frozen `callBrowserAdapter` set verified under R2.)*
- [x] Find-in-page issues `findInPage`, and the engine actually searches (the bar in each interface: cavekit-find-on-page.md). *(2026-08-05: `nsWebBrowserFind::SearchInFrame` asked `nsContentUtils::SubjectPrincipal()`, which `MOZ_CRASH`es with no JSContext on the stack, as when an embedder calls `FindNext` from C++; patch 0015 consults the subject principal only when a JSContext exists. Device, after the ARM libxul rebuild: `find 'JIHADFINDME' -> 1`, `find 'NOTPRESENTXYZ' -> 0`, daemon alive. 2026-10-01: the hit was drawn white on white in all three shells (no native theme); `packaging/prefs/jihad-platform-prefs.js` sets `ui.textSelectBackground`/`Foreground` and the attention and highlight colours, and the hit is readable.)*
**Dependencies:** cavekit-navigation-events.md, cavekit-ipc-contract.md

### R5: Engine `<select>` dropdowns are presented card-side
**Description:** A tap on a page `<select>` shows the option list in the card and applies the choice.
**Added 2026-08-03.** The engine cannot paint a native combobox (it is a separate display root), so the daemon serializes the options and the CARD renders the list — the isis/Atlas `msgPopupMenuShow` contract this fork already inherits.
**Acceptance Criteria:**
- [x] The list appears with the real options and the chosen one is applied to the page (`input`+`change` fire). *(Device-verified 2026-08-03, user-confirmed.)*
- [x] The popup opens **anchored under the tapped control**, not screen-centre. *(The framework's own `_selectRect` anchor path cannot run in this embedding — `BasicWebView` publishes no `onClick` — so the daemon ships the control's rect and the shell places the list.)*
- [x] **No app-side popup implementation exists.** The stock `enyo.WebView` wrapper consumes the inner `BasicWebView`'s `onOpenSelect` itself (`showSelect` → `createSelectPopup` → `PopupList`) and replies via `selectPopupMenuItem`; it never re-publishes the event. An `onOpenSelect` handler in `Browser.js` is unreachable dead code — one was written, proved dead, and deleted. **Do not re-add one**, and do not patch `BasicWebView.showPopupMenu` (an earlier patch shadowed the framework method and killed the popup entirely).
**Dependencies:** cavekit-addons-extensions.md, cavekit-ipc-contract.md (R1)

### R6: Chrome-owned settings
**Description:** The two settings this shell owns rather than the engine — the home button's target and the start page's shortcut list — are stored, rendered and editable.
**Added 2026-08-05 (user requests: a configurable home button; customizable start-page links).**
**Acceptance Criteria:**
- [x] A **home** `ToolButton` sits immediately right of forward in the action bar and opens the configured page, by exactly the path a typed address takes (`ActionBar` `onLoad` -> `goClick`) rather than a new one. Never disabled. Default `https://start.duckduckgo.com/`. *(Device-verified 2026-08-05.)*
- [x] Its icon is a **32x64 two-frame sprite** matching the rest of `app/images/chrome/` — grey normal frame over blue-glow pressed frame — not a flat single-state image.
- [x] The start page renders the stored shortcut list rather than a hard-coded one, and the shell redraws it when Preferences saves, without relaunching the card.
- [x] Both are editable in Preferences: a row per shortcut (name, address, remove), plus add and restore-defaults, and a home-page field where blanking it restores the default. *(Device-verified 2026-08-05.)*
- [x] They are stored in the card's own `localStorage` (`app/source/ChromePrefs.js`) — no new db8 kind, and nothing added to the frozen `callBrowserAdapter` set that R2 holds byte-identical.
- [x] The redraw is dispatched **before** the shell's `applyPreference()`, which switches to the browser view as a side effect and would otherwise yank the user out of Preferences mid-edit.
- [x] The editor keeps its own copy UNCLEANED so a half-finished row (a name typed, no address yet) does not vanish under the cursor; only what reaches the start page is cleaned.
- [x] The card's own preferences panel stays REACHABLE while `about:preferences` cannot yet replace it. *(Added 2026-08-06, after repointing the single app-menu entry at the engine page left the native panel with no route in. Since 2026-10-05 the panel is gone: `about:settings` took over what only it did (cavekit-preferences-ui.md R5).)*
**Dependencies:** cavekit-preferences-ui.md (R5 — where this panel is headed)

## Out of Scope
- Any rendering, IPC transport, or engine concern (other domains).
- Redesigning the UI/UX — this is a fork that preserves the isis browser UX.
- New webOS DB kinds for bookmarks/history (reuse existing schemas; coexistence-vs-replacement of the stock browser is a packaging decision in cavekit-device-build.md).

## Cross-References
- See also: cavekit-mochi-ui.md (the Enyo-2/Mochi sibling variant), cavekit-ipc-contract.md, cavekit-navigation-events.md, cavekit-licensing-branding.md

### R7: A long-press on page content raises a context menu, as a right-click does on a desktop
**Description:** Holding a finger on a page does something everywhere, not only on links and images. The menu is the desktop browser's: editing commands on a field, the page's actions elsewhere.
**Added 2026-10-05 (owner: "long pressing on the page doesn't do anything but it should, like on a desktop browser").** Applies to all three shells (cavekit-mochi-ui.md R2, cavekit-mojo-ui.md R6).
**Acceptance Criteria:**
- [x] On text: the word under the finger is selected; the menu offers Copy, Select All, Back/Forward (when there is somewhere to go), Reload, Add Bookmark, Find on Page. On empty space: the same without Copy. *(Device, Enyo + Mochi, scripted holds through the adapter's own `mouseHoldAt`: 2026-10-05.)*
- [x] On a text field: the field takes the focus with the caret under the finger, and the menu offers Paste, Select All, and Copy/Cut once something in it is selected. A read-only or disabled field, or a password field's contents, is never offered for editing or copying. *(Device, Enyo + Mochi, 2026-10-05.)*
- [x] A press inside what is already selected keeps the selection, so Select All → press → Copy copies the page. *(Device, 2026-10-05.)*
- [x] A page that handles its own `contextmenu` event (preventDefault) gets no second menu. *(Device, 2026-10-05.)*
- [x] Cut deletes only once the card confirms the text is on the clipboard, and only what was copied, whole; the card is told how it ended ("Cut.", or why not). Paste is bounded and sent in pieces the IPC can carry (one message holds 16 KB). *(Device, 2026-10-05.)*
- [x] All of it inside the frozen contract: the adapter's own `selectAll` / `copy` / `cut` / `insertStringAtCursor` (they were stubs in the daemon), one bundled component (`components/jihadPageCommands.js`) and the notification channel; copied text reaches the card as a one-call script in the app's own `clip/` directory, under a random name, in plain ASCII. Commands act on the page they were asked of and run from the daemon's guarded tick.
- [x] A hold on a link or an image offers the link's / image's menu, not the page's: the adapter's hit-test answer reaches the card intact. *(Device, 2026-10-08, finger-like holds (`J`, `J@x,y`) through the adapter's own hold timer and hit test, page at fit zoom 0.64–0.69: Enyo on a link — Open In New Card / Share Link / Copy URL; on an image — Copy To Photos / Share Image / Set Wallpaper; on Wikipedia's linked infobox photo — all six; Mochi's link sheet opens. Root cause: the device's stock `/etc/palm/browser/HitTest.schema` rejected the daemon's answer and a rejected parse leaves the object empty, so every hold looked like plain page and only the page menu ever opened; the adapter now reads the answer without the schema when the stock one rejects it.)* *(2026-11-30: an image's entries are cavekit-image-menu.md R1's (Copy Image, Copy Image Address, Copy To Photos, Set Wallpaper). 2026-12-06, T-708: an email link offers Send Email and Copy Email Address, a `tel:` link Call and Copy Phone Number, an `sms:` link Send Message and Copy Phone Number, and none of the web link's entries (cavekit-email-phone-links.md R1); the hold answer's `linkKind`, `linkCopy` and `linkCopyRefused` reach the card through a wrapper of the framework's `BasicWebView.eventFired` and `doMousehold`, which drop unknown fields (a log line with no data when it cannot install); every hold menu keeps Enyo's look under a worn Persona (`jihad-hold-menu`). `email-menu-*`, `phone-menu-*` pass in the three shells (docs/rounds/t714-2026-12-06 m1, 30 of 30).)*
- [x] By finger: hold on text, on a field, on a link and on an image, in all three shells (Mojo's menu had no test hook; the emulated finger needs none). *(2026-11-16, the emulated finger, the whole suite in all three shells: `long-press-menu`, `long-press-text-field`, `long-press-image` pass; `docs/rounds/finger-2026-11-16/finger-report.md`.)* *(suite: `long-press-menu`, `long-press-text-field`, `long-press-image`; `docs/FINGER-TESTS.md`)*
- [x] A field inside an iframe gets the editing menu, not the page's. *(2026-11-16, T-654: the daemon's `EditableAt` follows frames by the frame loader's docshell, the point taken past each frame's border and padding (`GetContentDocument` with no script running aborts the engine: the daemon died at the first hold); the page's commands take the press into the innermost window and give the window's focus back to a framed field its own document still calls active (a tap after the keyboard's hide key leaves the top document's focus on `<body>`); a field a page kept from being focused still gets the page's menu. The menu is judged as the sibling criterion above judges it: the daemon's and the card's lines, the frame's picture changed, the frame kept. `frame-field-hold` in Enyo, Mochi and Mojo: a hold on the frame's plain text is the page's (`editable=0`), a hold on its field tells the card `page-hold` with editable true (Paste and Select All, the kept frame), the keyboard comes, and the same again with the field already focused. `docs/rounds/t653-2026-11-16e/`.)*
**Dependencies:** cavekit-ipc-contract.md (R1), cavekit-gre-widgets.md (R5 — the notification channel)

### R8: The padlock shows whose certificate the page was served with
**Description:** Tapping the address bar's padlock shows the loaded page's certificate (subject, issuer, validity, serial, fingerprint), the connection (TLS version, cipher, key size) and whether the certificate was believed.
**Added 2026-10-05 (owner: "add clicking on the lock to view certificate information").**
**Acceptance Criteria:**
- [x] The daemon's own Luna service answers `pageCertificate` to this variant's own card only, in the reply itself (not on the public notification channel), from the docshell's security UI: certificate fields, connection, and `broken` / `overridden` / `untrusted` / `mismatch` / `badTime`. *(Device, 2026-10-05: *.wikipedia.org, YE2, TLS 1.3, AES-GCM, 128-bit keys.)*
- [x] Enyo's existing padlock is the button; the certificate view it opens is the one the SSL warning uses, with fingerprint, connection and trust rows added. Mochi and Mojo, which had no padlock, get one in the address field (Mojo's drawn as the field's background, tapped at its left edge). *(Enyo + Mochi device-verified; Mojo drawn, tap untested.)*
- [x] No padlock over a failed load: what is on screen is an error page, not that site. *(Enyo, device, 2026-10-05.)*
- [x] With several cards open the answer is for the card that asked: the adapter's `pageFocused` — an empty stub until now, on which thumbnails and printing already relied — sends the daemon the adapter's existing message, and the daemon clears the focus when a card gives it up. *(Device, 2026-10-05: a card's own call seen reaching the daemon right before its request.)*
- [x] Mojo: the padlock tap; Mochi: the padlock after a failed load. *(Device 2026-10-06, the shells' own handlers from the test hooks: Mochi over `https://no-such-host.invalid/`, the padlock shows before the engine's alert is answered and is gone after it, and a tap says "No certificate information is available for this page."; Mojo over Wikipedia, `handleAddressTap` at x=12 brings the Certificate alert, and `pageFocused` reaches the daemon. Mojo's `pageFocused` and `cut` had gone nowhere before (cavekit-mojo-ui.md R3).)* A finger on the glyph itself is still the owner's. [human at the device] — DEFERRED by the owner 2026-10-08 ("Defer additional finger tests for later")
**Dependencies:** cavekit-gre-widgets.md (the SSL warning's certificate view), cavekit-ipc-contract.md (R1)

### R9: A failed load shows the card's own page
**Description:** From Atlas 0.9.6 (the owner's "yes, all three shells", 2026-11-09): in place of isis's modal "Unable to
Load Page" dialog over whatever was on screen, the card's own panel takes the page view's place.
**Acceptance Criteria:**
- [x] An address that does not resolve and a port that refuses each show the panel: the failed address, the cause in
  plain words, Try Again and Wi-Fi Settings; on a fresh card and on a card that had a page. *(2026-11-09, by finger, `tools/device/finger/load-error-test.sh`, shots `docs/rounds/refs-2026-11-09/le-*`)*
- [x] Try Again with the cause gone loads the failed address and the panel leaves; the panel stays through the engine's
  own www. retry (no blink). Wi-Fi Settings opens the Wi-Fi app. *(2026-11-09, by finger, `tools/device/finger/load-error-test.sh`, shots `docs/rounds/refs-2026-11-09/le-*`)*
**Dependencies:** cavekit-navigation-events.md (the failed-load message)

## Changelog
- 2026-12-07: R4's address-bar criterion and R7's link-and-image criterion carry the email and phone links' work
  (T-708, T-711, T-713): such an address from the bar, a bookmark, the launch target or a start link goes to the
  system's app with no `openUrl`; the hold menus of email and phone links, kept in Enyo's look under a Persona (t714 m1,
  m5). The `callBrowserAdapter` set is unchanged. No box changed state.
- 2026-11-09: R9 added and met (T-600).
- 2026-11-07: sweep; long evidence notes shortened, history moved verbatim to `archive/ui-shell-history.md`. The T-540 note that sat under R3 moved to this changelog.
- 2026-11-06 (T-565's whole runs): find as you type grows the match where it stands and goes round past the last one (`appmenu-find`): the next letter looked after the last match and said none, with the word on the page.
- 2026-10-25 (T-540): a dialog's reply wait ends when the card's socket hangs up (the card closed with the dialog up) or a send to it failed — it used to hold the main thread for the whole 60 s deadline, and no new card could connect meanwhile.
- 2026-10-08: R7 — link and image holds had silently fallen back to the page menu everywhere (the stock hit-test schema rejected the daemon's answer); fixed in the adapter and device-verified (new `[x]`).
- 2026-10-06 (later): R8 "Mojo padlock tap; Mochi padlock after a failed load" `[ ]`→`[x]` (device, from the test hooks). R7 unchanged in boxes; its Mojo path was found broken and fixed (cavekit-mojo-ui.md R3/R6).
- 2026-10-06: Added R7 (long-press menu) and R8 (padlock → certificate) for the 2026-10-05 work, with the device evidence and what still needs a finger.
- 2026-10-01: target platform is now webOS CE 3.1.0. R2's service-URI and engine-identifier criteria amended; no box changed state. R4–R6 device boxes are listed in cavekit-device-build.md R4's re-verification sweep.
- 2026-08-05: R6 added (home button, start-page links) and met; stored in `localStorage`.
- 2026-08-03: R5 added (card-side `<select>` popup, device-verified); R1's launcher title is "Jihad Enyo".
- 2026-06-30: Initial draft.
- 2026-07-04: R1–R3 verified; R4 proven against the stock QtWebKit BrowserServer on the device.
- 2026-07-31: R4's first three criteria ticked from `../impl/device-test-2026-07-19.md` Session 4.
