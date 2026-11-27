# Review of 2026-11-27 (ck:inspector on Fable, read only, host only)

What had not been reviewed since `docs/rounds/review-2026-11-24`: engine 0135 and the daemon's `thaw()` call, the Mochi
label fix (`3b25abee`), `wait quiet` and the blocker's compile line (`fcea5264`), `fl_since` and `fl_daemon_pid`
(`65cf5ae9`, `655a9cd7`), the finger library's turned geometry (`94df82d6`), the saved data's removal (`84651467`) and
`docs/rounds/t583-2026-11-25/battery-round.sh`. Engine 0136 landed while it read. Nothing was run on the device.
Fifteen findings: no P0, no P1, seven P2, eight P3. The tools were not changed while the Flash round played on them
(a library changed under a round is another round); the "state" column is brought up to date as each is answered.

| id | sev | where | what | state |
|---|---|---|---|---|
| H-001 | P2 | `BrowserPageGoanna.cpp` `thaw()`; `nsPluginHost.cpp` `jihad_plugin_palm_page_focus`; `PluginInstanceParent::NPP_HandleEvent` | the gain-focus of a thaw is a waiting call on the plugin child, one an instance, from the main thread under the frame lock: a busy player holds the card coming in front, a hung one for up to `dom.ipc.plugins.timeoutSecs` (45 s) | answered 2026-11-27: the call is gone from `thaw()` (`flash-two-cards` holds its rate without it on engine 0136, `docs/rounds/t700-2026-11-27`) |
| H-002 | P2 | `battery-round.sh:53`, `finger-run.py` `device_ready` | a piece counts as done when the device was lost inside it: the runner waits 300 s a script, records each a fail and still prints its report line | fixed 2026-11-27 after the round (not yet run: the next round by this script) |
| H-003 | P2 | `battery-round.sh:22-31` | the plan is written again at every start and by `--plan`, and the done-list holds line numbers: a script added between a stop and a start shifts the pieces; `--plan` beside a running copy empties the file it reads | fixed 2026-11-27 after the round (not yet run: the next round by this script) |
| H-004 | P2 | `battery-round.sh` | no lock: a second start plays the same piece beside the first, two device sessions, the merged report rewritten by both | fixed 2026-11-27 after the round (not yet run: the next round by this script) |
| H-005 | P2 | `fingerlib.sh` `fl_wait_quiet` with `fl_since` | since `fcea5264` each look begins where the last one's size reading ended, and `tail -c` takes the file's end as it is a moment later: bytes written between the two can be read by neither look, in the check for "must not happen" | fixed 2026-11-27: each look begins 8 KB before the last one's end, never before the wait's mark |
| H-006 | P2 | `fingerlib.sh` `fl_bring`, `fl_drag_off`, `fl_tap_off`, `fl_hold_off`; the README | turned, `fl_bring` tests and scrolls by the panel's y, which is the page's horizontal axis, and the offset verbs add along the panel's axes; no script taps an element while turned yet, and the README says taps on elements follow | answered 2026-11-27: turned, an element is not scrolled to (it must be in view), and the README says the offset verbs are the upright card's |
| H-007 | P2 | `BrowserAdapter.cpp` `thaw()`, `handlePenDown`, `js_cardActivated` | the adapter clears `mFrozen` before `init()` passes and in `handlePenDown` without sending the thaw: `cardActivated(true)` then sends none and the page stays frozen in front (the path is read; whether webOS ever orders the events so is not known) | fixed 2026-11-27: a refused thaw leaves the adapter frozen, a pen down on a frozen card thaws it with the daemon told; 24 of 24 runs of the card scripts in the three shells on it (`adapter/`) |
| H-008 | P3 | `fingerlib.sh:378` | turned right, `fl_phys` is one panel column off (`768 - top - v` for `767 - top - v`; measured on two kept frames) | fixed 2026-11-27 (767) |
| H-009 | P3 | `fingerlib.sh` `fl_phys`, `fl_turn` | `turn down` sets the orientation and the geometry has no such case | fixed 2026-11-27 by the landscapes' pattern (not yet read off a frame) |
| H-010 | P3 | `fingerlib.sh` `fl_init` | a script ended while turned leaves the next one upright in the library and turned on the device: its calibration fails and the round stops | fixed 2026-11-27: `fl_init` turns the device up when the last script left it turned |
| H-011 | P3 | `nsPluginHost.cpp:4335`, `BrowserPageGoanna.cpp:1502` | "N of its movies told" counts an instance not running and a dead child's | answered 2026-11-27: the call is gone from `thaw()` (`flash-two-cards` holds its rate without it on engine 0136, `docs/rounds/t700-2026-11-27`) |
| H-012 | P3 | `BrowserPageGoanna.cpp:1498`, engine 0136 | with 0136 nothing sends lose-focus any more, so the thaw's gain-focus has no known reason left and costs H-001 at every thaw: `flash-two-cards` with the call off, on 0136, says whether it can go | answered 2026-11-27: the call is gone from `thaw()` (`flash-two-cards` holds its rate without it on engine 0136, `docs/rounds/t700-2026-11-27`) |
| H-013 | P3 | `jihadContentBlocker.js:1071` | the load from the cache still prints the old compile's milliseconds on its main line || fixed (in the next bundle) |
| H-014 | P3 | `battery-round.sh:44` | one empty battery reading stops the round; in the pause it waits for ever | fixed 2026-11-27 after the round (not yet run: the next round by this script) |
| H-015 | P3 | `game-round.py:116` | the saved data removed is the corpus host's for every port and shell; a late flush of the stock browser's player could put a save back (a note beside the line) | fixed: the note beside the line (2026-11-27 evening) |

Read and nothing found: the width of the path the saved data's removal deletes (a constant host, one `*` at the
random level, quoted, an unmatched pattern stays literal); a movie in a card behind given the focus; a destroyed
instance or a crashed child at the thaw's call; the guard's hold; `3b25abee`; `fl_since`'s order of readings;
`fl_daemon_pid`'s field and its patterns.

On T-700: 0135's mechanism could not have answered it (a page-level gain after each element blur is a lose and a gain
to the player at every tap on a field, two waiting calls); 0136 takes the blur away at its source. After a thaw the
movie has Palm's focus while the DOM's may be on a field: a T-700 script that changed cards between its steps would
have read the defect as gone (`flash-focus-field` changes none).

## The afternoon's review (an Opus subagent: Fable and Codex were out of credit; the owner, 2026-11-27: "if codex and fable are out of credit use an opus subagent")

The code of 2026-11-27 afternoon: T-584's instrument (94258dc1, 0a359eda), T-679's view question (016f7538), T-680 behind
its pref (f16d0751), the adapter (99c17dd4), the thaw (915b3cca), the battery round (c0fdbada), the finger library
(0946ec04), the plays. 21 findings: no P0, 2 P1, 6 P2, 13 P3. Each read against the code before it was answered.

| id | sev | what | state |
|---|---|---|---|
| J-001 | P1 | game-round.py never imported sys: `--sound` died at its first game, after deleting the recording | fixed `d0ee8f87` (the `--games` check had the same bug) |
| J-002 | P1 | the sink's latency added on top of a monitor that may already deliver samples as played | answered `58a8e2e5`: the recorder writes the server's stream latency each read; early judged without the sink's latency, late with it; the first round's `.t` files say which holds |
| J-003 | P2 | the sink's latency averaged over every sink (null sinks too) | fixed: pcm_output alone, while RUNNING |
| J-004 | P2 | one lowest anchor dates every sound after a gap in the samples early | fixed: each sound dated by the reads after it; gaps named |
| J-005 | P2 | flashes every 2 s: a clock wrong by whole periods pairs the wrong beep | fixed: 14 moments, irregular, on the frame grid |
| J-006 | P2 | a tap's answer looked for 1.5 s ahead, taps 1 s apart; "still" from one read | fixed: until the next tap; two reads 200 ms apart |
| J-007 | P2 | av-sync checks skipped silently without `sound-record-end`; a merged round's old answer read | fixed: linted, failed, deleted first |
| J-008 | P3 | the recording's length a guess; the recorder not pushed again after a restart | fixed |
| J-009 | P3 | the self-test's tolerance a frame against a 45 ms bar | fixed: exact within a read; a gap and an unanswered tap planted |
| J-010 | P3 | "the picture shown" is the flip, not the panel's scan-out (8-25 ms, unverified) | fixed: R14 says so (2026-11-27 evening); reported beside each reading |
| J-011 | P3 | the clips certified by another threshold than av-sync's | fixed: sound-read's onsets |
| J-012 | P2 | the list's bound cut by innerWidth/innerHeight, inverted when zoomed on the software path | fixed: the card's view alone; no list without room for two rows or with the field outside |
| J-013 | P3 | the view from the adapter's raw scroll where the render clamps its pan | fixed: the render pan on that path |
| J-014 | P3 | with the offer off, a never-save site's login sent as saved had its use noted | fixed: the old order with the offer off |
| J-015 | P3 | after a daemon restart the card keeps a key the daemon forgot | fixed in the daemon: an answer to no offer tells the card "none" |
| J-016 | P3 | a pen down thawed its card directly, the card in front before stayed thawed | fixed: through the manager (adapter built, not yet pushed) |
| J-017 | P3 | a piece with a device lost in its last script or a game cut short counted done | fixed |
| J-018 | P3 | fl_init's turn-up slept 2 s | fixed: waits for the upright window |
| J-019 | P3 | turned, fl_bring returns 0 for an element out of view | fixed (2026-11-27 evening): turned, an element whose centre is outside the turned card's view is said and refused; run by the next turned script |
| J-020 | P3 | the bar sampled with no settle; Mojo's redraw at a movie's tap unexplained | fixed (settle); the redraw open, row T-701 |
| J-021 | P3 | gemcraft's 8-step cycle spans two windows; paper-airplane's flight length unmeasured | open: the plays stand as run in rerun-a (their baseline is made from them); to be made window-sized when next changed |
