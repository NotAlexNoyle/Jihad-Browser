# cavekit-login-autofill.md R1-R4 against the device (2026-11-29)

Second reading (2026-11-29, 8 AM): the sweep's 24 scripts and the 19 written for its gaps (`suite6/`, `suite7/`), each
with a passing run in Enyo, Mochi and Mojo (the latest: suite6, suite6b, fix3, suite7, suite7b). A verifier read every
script, transcript and kept picture against each criterion (ran nothing). Script ids without `site-logins-`; lines are
the script's own; "frame" is a kept picture read in the three shells. **Proven: 21. Partly: 11. Not proven: 0.** R4.5
set aside. (First reading, 2026-11-28, the sweep alone: 9 proven with R4.3, 18 partly, 6 not proven.)

| # | Verdict | Scripts | Missing |
|---|---|---|---|
| R1.1 asks nothing | proven | offer-save 15-17, the nine site-data scripts; refuse-update 16, 25, 36 | |
| R1.2 key and sheet, once, names the site, three answers | proven | offer-save 17-19; offer-open 18-20, frame `sheet`. Once: offer-open 27-31, frame `key-after-link`; two-cards 26-32, frame `first-again` | |
| R1.3 page works under the sheet; a tap closes it | partly | offer-open 21-23 (scrolled), 27-28, 32-38, five frames | (a) a link followed with the sheet open: Mochi only (in Enyo and Mojo the drag at 21 closed the sheet first); (b) Mojo: frame `key-after-tap` shows the sheet open and "o" typed in the address: 35's tap fell on the keyboard the key's tap raised. That run predates fix3's card and was not repeated |
| R1.4 Save saves, listed, filled, key goes | proven | offer-save 20-27; action-origin 18-27 (Save by finger; hostname :8077, formSubmitURL :8079 at 26-27; listed 25; filled 23); several frame `offered-settled` | |
| R1.5 Never | proven | offer-never | |
| R1.6 Not now, key reopens | proven | offer-later; page-blind 22-28 (Mojo on fix3's card) | |
| R1.7 key stays on the site, goes elsewhere, card closed, daemon end, replaced | proven | offer-later 19-24, 27-28; offer-open frame `key-after-link`, 39-40; offer-ends 36-42 frame `after-card`, 23-27 frame `after-daemon`; refuse-update 19-31, 48-49 | |
| R1.8 Update; a new username offered as new | proven | refuse-update 38-46, frame `update-sheet`; several 25-31, 47-51; sent-as-saved 28-34, 45 | ("adds none" read at 48, not asserted) |
| R1.9 sent as saved offers nothing | proven | sent-as-saved 37-43 | (41 waits quiet for "save" only; "the card is told" would catch an update too) |
| R1.10 refused password | proven | offer-refused | |
| R1.11 the card's own offer, other card, background card | proven | two-cards (fix3) 21-25, frame `second-card`; 26-32, frame `first-again` | |
| R1.12 no page: offered within 5 s | proven | offer-nopage 13-19 (204); offer-download 13-20 (attachment) | (the 5 s is the wait's, begun 2-5 s after the tap; the code's timer is 4 s; the "no page came" line could say its ms) |
| R1.13 no key: switch off, never list, master locked, private, no origin | partly | switches 13-17, 38-43; offer-never 20-26; offer-locked 17-23 (master locked), 26-36 (sandboxed frame) | a private context: the browser has none (jihadLogins.js guards it); the kit now words it as cavekit-site-data.md R5 does (2026-11-29) |
| R2.1 one filled; several, the last used | proven | save 19-27; several 32-33, 42-46; sent-as-saved 35-43; script-filled 24-27 | |
| R2.2 tap lists, last used first, empty or filled, letters narrow | proven | several 34-39 and frame; list-more 43-49 frame `listed`, 55-58 frame `narrowed`; autocomplete-off 33-36 | |
| R2.3 pick fills, events, last used | proven | several | |
| R2.4 usernames only, marked, form history after, no username twice | proven | frames: several `offered-settled`, list-more `listed`, autocomplete-off `listed-ac-on`; autocomplete-off 47-52 | |
| R2.5 password-only: tap lists, pick fills | partly | pwonly 19-30; Enyo on the current build (`refill.sh`, 8:16 AM): frame `offered` shows the emptied field and the list ("pass=(empty)"), the pick fills it (30); the fill's one line came at the load | Mochi and Mojo on the current build (the sweep's frames, 11-28, show the tap filling the emptied field again: gone since) |
| R2.6 fill switch off: nothing filled, list offered | proven | list-more 42-49, 59-61; switches 28-30 | |
| R2.7 form added after the load filled and listed | proven | late 20-29, frame `listed` | |
| R2.8 fill rules | partly | frame, sandbox (sweep); autocomplete-off 31-32, 34-41 against 45-52, both frames | a private context (as R1.13; the kit worded alike) |
| R2.9 the list unseen by a page | partly | list-more 44-54, 59-61 | growth: 50 reads the height again with the list up, so 54 compares the list with itself; a page's click or touch at a row's place not tried |
| R3.1 typed, the page goes on: offered | partly | script-nav; script-enter 13-20; script-filled 22-28 | filled and sent by Enter |
| R3.2 history API, field removed | proven | script-history, script-remove | |
| R3.3 the username's field | proven | script-nav, save | |
| R3.4 refused: field there at 5 s | proven | script-refused, script-again | |
| R3.5 deleted; left by bar, back, bookmark | partly | script-deleted; script-left2 16-24 (Back), 27-38 (address typed, Enter) | a bookmark |
| R3.6 nothing offered twice | partly | sent-as-saved 14-25 | the 8 s quiet follows Save, when a second look tells nothing anyway (R1.9's rule) |
| R4.1 each shell's look; the key where the padlock would be | partly | look 22-48, four frames a shell; offer-open's http frames | under a Persona the bar changes, the sheet does not: whether the sheet takes the Persona's colours is the owner's to say |
| R4.2 answers by finger, keyboard up, portrait and landscape; the address text not covered | partly | offer-save 20, offer-never 17, offer-later 17; reach 22-25 frame `sheet-address`, 30-36, 39-46 frame `sheet-landscape` | landscape answered by inject (47); keyboard up: in Enyo and Mochi the key's tap puts the keyboard down (frame `sheet-keyboard`), Mojo's frame predates fix3 |
| R4.3 in no log or Luna message | **proven** (logs2, 7:45 PM, 11-28) | logs2.sh | a leak found after logs2 (the download handoff's line) was mended in suite6b and searched clean; the round scripts printed only non-zero counts, so Mojo's clean searches show no line: the closing sweep prints every file's count |
| R4.4 no page raises, reads or answers | partly | offer-refused 18-23; page-blind 31-41, 21-30 | no step has a page send events at the sheet's place; the sheet's first opening is not watched |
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
