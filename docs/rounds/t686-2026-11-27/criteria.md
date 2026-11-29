# cavekit-login-autofill.md R1-R4 against the sweep (2026-11-28)

The sweep: 24 login scripts in Enyo, Mochi and Mojo, 72 runs, 0 failed (3:17-5:02 PM, `sweep.log`). A verifier read
each script and transcript against each criterion (ran nothing). Script ids without `site-logins-`; lines are the
script's own. Proven: 8. Partly: 18. Not proven: 6. Pending: 1 (R4.3, `logs2.sh`). R4.3 proven by logs2 (7:45 PM): 26 runs passed, every log searched after each, no login in the browser's lines or the system log.

| # | Verdict | Scripts | Missing |
|---|---|---|---|
| R1.1 asks nothing | proven | offer-save 15-17, the nine site-data scripts | |
| R1.2 key and sheet, once, names the site, three answers | partly | offer-save 17-19, pictures in the three shells | "once": no later page checked for the sheet staying shut |
| R1.3 page works under the sheet; a tap closes it | not proven | | no scroll, link or page tap with the sheet open |
| R1.4 Save saves, listed, filled, key goes | partly | offer-save 20-27, save 19-27 | the form's action origin never read |
| R1.5 Never | proven | offer-never | |
| R1.6 Not now, key reopens | proven | offer-later | |
| R1.7 key stays on the site, goes elsewhere, card closed, daemon end, replaced | partly | offer-later, refuse-update | card closed; daemon ends |
| R1.8 Update; a new username offered as new | partly | refuse-update, change, page, several | the update sheet unpictured; "adds none" not a check step |
| R1.9 sent as saved offers nothing | not proven | | no script sends a saved login unchanged |
| R1.10 refused password | proven | offer-refused | |
| R1.11 the card's own offer, other card, background card | not proven | | no second card, no card sent behind |
| R1.12 no page: offered within 5 s | partly | offer-nopage (204) | a download; the bound used is 6 s |
| R1.13 no key: switch off, never list, master locked, private, no origin | partly | switches, offer-never | master locked; private; no origin |
| R2.1 one filled; several, the last used | partly | save, several | last used by a form filled and then sent |
| R2.2 tap lists, last used first, empty or filled, letters narrow | partly | several | the empty field; letters narrowing |
| R2.3 pick fills, events, last used | proven | several | |
| R2.4 usernames only, marked, form history after, no username twice | partly | several, pwonly | form history in the same list; no password or length (picture only) |
| R2.5 password-only: tap lists, pick fills | partly | pwonly | the field is filled before the pick (the load fills the one login) |
| R2.6 fill switch off: nothing filled, list offered | partly | switches 28-30 | the list offered |
| R2.7 form added after the load filled and listed | partly | late | listed |
| R2.8 fill rules | partly | frame, sandbox | private context; autocomplete=off's history not offered |
| R2.9 the list unseen by a page | not proven | | no event, growth or scripted take probed |
| R3.1 typed, the page goes on: offered | partly | script-nav (typed, tap) | R2-filled then sent; Enter |
| R3.2 history API, field removed | proven | script-history, script-remove | |
| R3.3 the username's field | proven | script-nav, save | |
| R3.4 refused: field there at 5 s | proven | script-refused, script-again | |
| R3.5 deleted; left by bar, back, bookmark | partly | script-deleted, script-left | back gesture; bookmark; the bar by finger (inject used) |
| R3.6 nothing offered twice | not proven | | no quiet wait for a second offer |
| R4.1 each shell's look; the key where the padlock would be | partly | offer-save, offer-later pictures (http, default look) | https with a padlock; a Persona |
| R4.2 answers by finger, keyboard up, portrait and landscape; the address text not covered | partly | offer-save, offer-never, offer-later | keyboard up; landscape; the address field being edited |
| R4.3 in no log or Luna message | **proven** (logs2, 7:45 PM) | logs2.sh: 24 scripts in Enyo, switches in the three | (the daemon tells the card a word only: BrowserPageGoanna.cpp, msgActionData over YAP) |
| R4.4 no page raises, reads or answers | partly | offer-refused 18-23 | a page sees no event; cannot read or answer; a script's submission where a person typed is offered |
| R4.5 the IPC contract | not proven here | | `build/webos-oe/check-yap-contract.sh` not run in this round |

Pictures kept (sweep/kept/): offer-save's sheet, offer-later's sheet again, pwonly's list in the three shells; several's
list in Enyo only. Mochi's and Mojo's several frames show the filled form and no list, although the daemon laid the
list out (the same geometry in the three shells) and the pick by its place worked a second later: the frame was kept
at the keyboard's resize (the view 946 to 655 px tall). Whether the list is painted after the resize is open: the
script is to settle and picture again.

Nine scripts answer the sheet through the inject channel (`popupsel jihad-login-offer N`); offer-save, offer-never,
offer-later and the nine site-data scripts answer by finger.
