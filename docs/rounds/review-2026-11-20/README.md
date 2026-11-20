# Adversarial review, 2026-11-20 (Codex)

Codex CLI, read-only sandbox, on engine patch 0126 (the Flash player joins UX/APP) and the T-576 tools of commit
`3ab199ee`: `PROMPT.md` (the brief: the code and the contracts, not my conclusions), `codex-review.md` (its report, six
findings and its other checks). Each finding was checked against the code before anything changed.

| # | finding | checked | done |
|---|---|---|---|
| 1 | `game-round.py` kills every plugin-container at a game's start and takes `pgrep -n`'s for its moves and pins: another shell's player | holds in general; in a round one shell plays at a time and the kill is what clears a lingering player, so a round's readings stand | the tool is running the T-576 games round; fixed after it (this shell's player by its parent, as `video-round.py` now does) |
| 2 | `JIHAD_ISOLATE` puts every process back to mask 3, not its own; `JIHAD_PIN` never unpins the daemon | holds (experiment switches, off in every round since 2026-11-19) | after the round, with 1: each mask saved and put back, the daemon's too |
| 3 | `game-report.py`: a keys game's software-path bar taken from any minute with windows, even one that did not react or was blank (a rate of 0 makes the bar 0); with none, the authored rate judged it; the hardware minute's first screen not checked | holds | a bar minute must be usable (reacted in every window, its picture there, the same player, no fault, the card up); a keys game without one is not judged on rate and says why; the hardware minute's own first screen is checked. The 2026-11-16 round reads the same tally (fail 77, limit 21, pass 13) |
| 4 | the life-cycle scripts pass with no player at all (`expect plugins 1` is at most one) | holds | `expect plugin 3 alive` after each new card (and the first load); the tone movie's `expect audio running 10` each time; `card-open` now checks that the old card is gone first and a card process is there after the load |
| 5 | `video-round.py` measures a trial whose move to the group failed or was partial; `0`/`none` mean something else to the engine | holds | the trial is marked `cgroup_ok: false` and said not to count unless this shell's player was found and each of its threads reads the group asked for; `stock`, `0`, `none` refused |
| 6 | `cputop.c` sums kHz in 32 bits: wraps after about 57 s of 20 ms samples | holds (the rounds' windows are 4 s: no reading was wrong) | 64-bit sum; a failed clock read is no longer a 0 MHz sample |

**Its caution on headroom.** With the player in UX/APP a page's ActionScript runs in the system UI's own group (as the
stock browser's player does); the throughput numbers do not show that the system is not starved by it
(cavekit-device-headroom.md R1). Not a measured defect; it is measured next: `headroom-stress.sh` (Learn to Fly 3 in
Mochi and YouTube in Enyo, the application manager's and the window server's answer times, the USB probe beside it) on
engine 0126 against the 2026-11-08 run, and the same with two busy movies in two shells. If the system is starved, the
player's group goes back to opt-in (`JIHAD_PLAYER_CGROUP`). **Measured** (`docs/rounds/headroom-2026-11-20/README.md`):
the stress held on 0126, and with two busy players the application manager, the screenshot and the USB probe read the
same in UX/APP as in REST/DAEMONS; the cost is WebAppMgr's share (58 → 41 %). The group stays.

Its other checks found the engine side sound: the group name cannot leave `/dev/cpuacct/` (no `..`, bounded), no page
reaches the environment, the plugin scan and non-plugin children skip the move, a missing group only logs, and writing
the main thread before `XRE_InitChildProcess` carries every later thread. `fl_daemon_pid`'s `/deviceroot/hl` match
avoids the Enyo-prefix collision; `cputop.c`'s field parsing is right after a comm with spaces or parentheses.
