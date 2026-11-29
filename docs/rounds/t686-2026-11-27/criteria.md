# cavekit-login-autofill.md R1-R4 against the device (2026-11-29)

Second reading (2026-11-29, 8 AM): the sweep's 24 scripts and the 19 written for its gaps (`suite6/`, `suite7/`), each
with a passing run in Enyo, Mochi and Mojo (the latest: suite6, suite6b, fix3, suite7, suite7b). A verifier read every
script, transcript and kept picture against each criterion (ran nothing). Script ids without `site-logins-`; lines are
the script's own; "frame" is a kept picture read in the three shells. **Proven: 21. Partly: 11. Not proven: 0.** R4.5
set aside. (First reading, 2026-11-28, the sweep alone: 9 proven with R4.3, 18 partly, 6 not proven.)

**The closing sweep (2026-11-29, `close.sh`, `close2.sh`, `rerun3.sh`): the 39 login scripts pass in the three shells,
117 of 117** (Enyo's and Mochi's on the 8:24 AM build, Mojo's and three re-runs on the 11:39 AM one: the compat fix,
the cpu0-only clock hold, the reviewed shim), every daemon log searched after each run: no test login in a browser
line. Found and fixed on the way: a dead weak reference failed a page's web-compat shims (5401b230); the device's
kernel deadlocked on cpu1's cpufreq files (6f491f2e); inject commands overwrote each other (9cfc8e06). **Then 28
proven, 4 partly; keyboard.sh (2:30 PM, site-logins-offer-keyboard in the three shells) closed R4.2 and R4.4: now 30
proven, 2 partly (R3.5 a bookmark, R4.1 the owner's question), 0 not proven. The owner (3:20 PM): the sheet is themed
per interface, not per Persona: R4.1 proven, 31 of 32. bookmark.sh (3:11-3:22 PM): site-logins-script-bookmark passes in the three shells (Mojo's lists
given palm-header's spacer first, d6fc71e9): R3.5 proven. **All 32 of R1-R4 proven; R4.5 ticked by its contract check.**

| # | Verdict | Scripts | Missing |
|---|---|---|---|
| R1.1 asks nothing | proven | offer-save 15-17, the nine site-data scripts; refuse-update 16, 25, 36 | |
| R1.2 key and sheet, once, names the site, three answers | proven | offer-save 17-19; offer-open 18-20, frame `sheet`. Once: offer-open 27-31, frame `key-after-link`; two-cards 26-32, frame `first-again` | |
| R1.3 page works under the sheet; a tap closes it | proven (closing sweep) | offer-open (changed: the link first with the sheet open; the drag under the sheet the key opened again; a tap at 600,400), the three shells; Mojo's six frames read: the sheet, page 3 with the key alone, the sheet by the key with no edit or keyboard, the page scrolled, the sheet again, the key alone after the tap | |
| R1.4 Save saves, listed, filled, key goes | proven | offer-save 20-27; action-origin 18-27 (Save by finger; hostname :8077, formSubmitURL :8079 at 26-27; listed 25; filled 23); several frame `offered-settled` | |
| R1.5 Never | proven | offer-never | |
| R1.6 Not now, key reopens | proven | offer-later; page-blind 22-28 (Mojo on fix3's card) | |
| R1.7 key stays on the site, goes elsewhere, card closed, daemon end, replaced | proven | offer-later 19-24, 27-28; offer-open frame `key-after-link`, 39-40; offer-ends 36-42 frame `after-card`, 23-27 frame `after-daemon`; refuse-update 19-31, 48-49 | |
| R1.8 Update; a new username offered as new | proven | refuse-update 38-46, frame `update-sheet`; several 25-31, 47-51; sent-as-saved 28-34, 45 | ("adds none" read at 48, not asserted) |
| R1.9 sent as saved offers nothing | proven | sent-as-saved 37-43 | (41 waits quiet for "save" only; "the card is told" would catch an update too) |
| R1.10 refused password | proven | offer-refused | |
| R1.11 the card's own offer, other card, background card | proven | two-cards (fix3) 21-25, frame `second-card`; 26-32, frame `first-again` | |
| R1.12 no page: offered within 5 s | proven | offer-nopage 13-19 (204); offer-download 13-20 (attachment) | (the 5 s is the wait's, begun 2-5 s after the tap; the code's timer is 4 s; the "no page came" line could say its ms) |
| R1.13 no key: switch off, never list, master locked, private, no origin | proven (closing sweep) | switches 13-17, 38-43; offer-never 20-26; offer-locked 17-23 (master locked), 26-36 (sandboxed frame) | (the private context worded as cavekit-site-data.md R5 does: no private mode yet, the engine's flag asked) |
| R2.1 one filled; several, the last used | proven | save 19-27; several 32-33, 42-46; sent-as-saved 35-43; script-filled 24-27 | |
| R2.2 tap lists, last used first, empty or filled, letters narrow | proven | several 34-39 and frame; list-more 43-49 frame `listed`, 55-58 frame `narrowed`; autocomplete-off 33-36 | |
| R2.3 pick fills, events, last used | proven | several | |
| R2.4 usernames only, marked, form history after, no username twice | proven | frames: several `offered-settled`, list-more `listed`, autocomplete-off `listed-ac-on`; autocomplete-off 47-52 | |
| R2.5 password-only: tap lists, pick fills | proven (closing sweep) | pwonly 19-30, the three shells on one build: Enyo's and Mochi's frame `offered` show the emptied field and the list ("pass=(empty)"), the pick by the row's place fills it (30); the fill's one line came at the load | (Mojo's frame was kept at the keyboard's resize, before the list was drawn, as several's once was: the list's line and the pick by its place stand; pwonly now pictures again once settled) |
| R2.6 fill switch off: nothing filled, list offered | proven | list-more 42-49, 59-61; switches 28-30 | |
| R2.7 form added after the load filled and listed | proven | late 20-29, frame `listed` | |
| R2.8 fill rules | proven (closing sweep) | frame, sandbox; autocomplete-off 31-32, 34-41 against 45-52, both frames | (the private context worded as R1.13) |
| R2.9 the list unseen by a page | proven (closing sweep) | list-more (changed: the body's height before the tap and with the list up; the page's own mousedown, mouseup, click, touchstart and touchend at a row's place take nothing), the three shells | (the events of the tap itself, the focus and the press, are the page's own) |
| R3.1 typed, the page goes on: offered | proven (closing sweep) | script-nav; script-enter 13-20; script-filled (changed: the filled login sent by a tap and again by Enter in the password field, its use noted both times), the three shells | |
| R3.2 history API, field removed | proven | script-history, script-remove | |
| R3.3 the username's field | proven | script-nav, save | |
| R3.4 refused: field there at 5 s | proven | script-refused, script-again | |
| R3.5 deleted; left by bar, back, bookmark | proven (bookmark.sh) | script-deleted; script-left2 16-24 (Back), 27-38 (address typed, Enter); script-bookmark (2026-11-29: page 3 bookmarked from the share menu, a login typed and nothing pressed, the list's first row tapped: page 3 loads, nothing told in 8 s), the three shells; the lists pictured | |
| R3.6 nothing offered twice | proven (closing sweep) | sent-as-saved (changed: the first offer answered Not now, then no telling at all for 8 s; Save by the key after), the three shells | |
| R4.1 each shell's look; the key where the padlock would be | proven (the owner, 2026-11-29) | look 22-48, four frames a shell (the key and sheet under a Persona; https: the padlock, the key beside it); offer-open's and offer-save's http frames | (the owner: the sheet is themed per interface, not per Persona; under a Persona the bar changes and the sheet keeps the interface's look, as the frames show) |
| R4.2 answers by finger, keyboard up, portrait and landscape; the address text not covered | proven (keyboard.sh) | offer-save 20, offer-never 17, offer-later 17; reach 22-25 frame `sheet-address`, 30-36, the landscape sheet answered by finger; offer-keyboard (2026-11-29): a login sent by Enter, the sheet opening by itself over the focused field, the screen pictured in the three shells: the keyboard is down whenever the sheet stands | (the keyboard-up clause cannot arise: the keyboard is down while the sheet stands, the key's tap leaves it down, a tap in a field is a tap on the page and closes the sheet: reach, offer-open, offer-keyboard) |
| R4.3 in no log or Luna message | **proven** (logs2, 7:45 PM, 11-28; closing sweep) | logs2.sh; the closing sweep searched every daemon log after each of its 117 runs and printed each file's count: 0 browser lines with a test login in the three shells' logs (Mojo's printed) | |
| R4.4 no page raises, reads or answers | proven (keyboard.sh) | offer-refused 18-23; page-blind (the page's presses at the sheet's places answer nothing); offer-keyboard: the page's events watched from the Enter on, before the sheet's first opening by itself: none as it opened and closed, no element or height changed, the three shells | |
| R4.5 the IPC contract | aside | | `build/webos-oe/check-yap-contract.sh` |

## Gaps, each with the smallest change (the verifier's)

1. R1.3: offer-open taps `far` straight after `shoot sheet`; the drag after a `chrome login-key`; `dismiss` at a place no
   keyboard covers (600 400); Mojo again on fix3's card.
2. R2.5: the refill is gone on the current build (`refill.sh`); the closing sweep's pwonly in Mochi and Mojo closes it.
3. R2.9: list-more keeps line 44's height apart from line 50's; a probe sends mousedown, mouseup and click at a row's place,
   then `wait quiet '...taken' 4`.
4. R3.1: script-filled sends a second time by `chrome kb-enter` (the page's formnav mode needs nav's keydown listener).
5. R3.5: script-left2 leaves a third time by a bookmark (a fixture bookmark, tapped), then a quiet wait.
6. R3.6: sent-as-saved answers the first offer Not now, then `wait quiet 'login offer: the card is told' 8`.
7. R4.2: reach answers in landscape by finger (`chrome login-later`, fingerlib given the landscape places); a sheet that
   opens by itself over a focused field, pictured with the keyboard, answered by finger.
8. R4.4: page-blind sends click and touch events at the sheet's place, then a quiet wait; offer-nopage watches events
   from `tap go` on.
9. R1.13, R2.8: the kit worded as cavekit-site-data.md does for the private mode (none yet; the engine's flag is asked).
10. R4.1: the owner's question.

No one build holds all the passes (eight scripts passed before the 12:53 AM push, reach and look before fix3's): a
closing sweep of every login script on the final build, every log's count printed.

## Earlier notes (2026-11-28)

Pictures kept (sweep/kept/): offer-save's sheet, offer-later's sheet again, pwonly's list in the three shells; several's
list in Enyo only. Mochi's and Mojo's several frames show the filled form and no list, although the daemon laid the
list out (the same geometry in the three shells) and the pick by its place worked a second later: the frame was kept
at the keyboard's resize (the view 946 to 655 px tall).

Nine scripts answer the sheet through the inject channel (`popupsel jihad-login-offer N`); offer-save, offer-never,
offer-later and the nine site-data scripts answer by finger.
