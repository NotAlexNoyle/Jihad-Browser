# T-695: the adversarial review of a page's full screen (2026-12-06, 9:20 AM)

One review, by the first reviewer with credit (Codex out until 2026-12-10, Fable until 2026-12-12: ck:inspector on
Opus), read only, of the engine's change (nsGlobalWindow::SetFullscreenInternal: in this embedding, whose root
docshell is not chrome, a page's DOM full screen is finished in the window as it stands, the window's own flag left
alone), the pref (`full-screen-api.enabled` true), the daemon (`page-fullscreen` 1/0 to the card, the back leaves the
full screen) and the three shells (their bars hidden, the system's full screen, the back routed to the daemon).

**Verdict: no blocker; two majors, five minors and nits.** Fixed the same hour where code could fix them.

| # | sev | finding | what was done |
|---|---|---|---|
| F1 | major | Nothing resets the page's zoom or pan at full screen: the element is sized to the layout viewport and drawn at the card's zoom and pan; a desktop page or a pinched one could show it in a corner or cropped | measured first: suite7's page stands at zoom 0.78 and a pinched variant is added (`*-fullscreen-pinched`); if either shows it wrong, the daemon draws at the zoom that fits the viewport, pan 0, while in full screen |
| F2 | major | No device run of the fixed build; rotation, the iframe embed and two cards untested | suite7 in the three shells with a turn to a landscape and back while in full screen (hw11); the iframe and two cards to come with YouTube (T-697) |
| F3 | minor | `page-fullscreen` names no card: another card's "0" restores this card's bars over a page still in full screen | the daemon tells "1" again when a card comes back to the front (`thaw`: `mFullscreenTold = -1`) |
| F4 | minor | A back crossing the page's own leaving of full screen navigated (with no history: a load shown until the watchdog) | the daemon does nothing for a back within 1.5 s of the page leaving its full screen |
| F5 | minor | Mochi's capturing Escape listener took the back from the card's own dialogs and menus open over a full-screen page | it returns while a menu, sheet or dialog of the card is shown |
| F6 | minor | Ctrl+F opened a find field the full screen hides | "find-open" is ignored while the page is in full screen, three shells |
| F7 | nit | Every SetFullscreenInternal(false) (a `window.open` asks each time) ran the exit and dropped a pointer lock | nothing is done when no element is in full screen |
| F8 | nit | `window.fullScreen` and `(display-mode: fullscreen)` stay false; the engine's wake lock is not taken (a paused full-screen video may let the screen sleep) | recorded; the shells' hold covers a playing video |
| F9 | nit | Unused "system full screen before" tracking; the patch to be exported alone | kept (harmless); 0149 is exported with nsGlobalWindow.cpp alone |

**Checked and found sound** (the review's own list, in short): every request goes through the pending list and is
handled in the same call (never left, never drained twice); a repeat or outside request refused before queueing; a
nested request works; the page's exit, Escape (which the card keeps from the daemon) and nsDOMWindowUtils'
exit all leave by the document; an `<iframe allowfullscreen>` works; navigation leaves full screen and clears pending
requests; fullscreenchange fires in order; the daemon's state is per page on the main thread, its first "0" never
false; the shells do nothing when the feature is unused; load start, a daemon disconnect and the page view leaving all
restore the bars; Enyo's lock button is placed again; Mojo's hidden command row takes no taps.
