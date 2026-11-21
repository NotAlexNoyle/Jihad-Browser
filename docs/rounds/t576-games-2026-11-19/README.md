# T-576: the games round on engine 0126 (2026-11-20; re-read that night)

`run.sh` (`game-round.py`, engine 0126: the player in UX/APP), from 01:28 to 12:53:

1. `soft.json`: the software path (Enyo, the daemon by hand with `JIHAD_GPU_COMPOSITOR=0`), every game, keys from the
   emulated hardware keyboard: the bar of a title the stock browser cannot play (R3) and of a keys game (R6).
2. `<shell>-hw.json`: the 16 keys games in each shell on the hardware keyboard (`JIHAD_KERNEL_KEYS=1`,
   `suite/fixtures/kernel-kbd.sh up`): a keys game's rate (the owner, 2026-11-19).
3. `<shell>.json`: every game on the system keyboard, as a person without a keyboard plays it.

`stock.json` is the 2026-11-16 stock round's. `report.md` is `game-report.py` on this directory.

**Mojo's third pass stopped at 9 of 37 games** (12:53): Claude Code ended the round's host shell because the host
was low on memory (other programs; not the round's). The device was left with a Mojo card and its player; both closed
by hand, no other state changed (the kernel keyboard was already down). Its other 28 games ran from 13:18 to 15:15
(the owner's go), merged into `mojo.json`, on `game-round.py` after the review's fixes (this shell's player by its
parent; no other shell's player was seen, `other_player` empty in all 28).

## What it says

| shell | pass | fail | limit | before the re-readings | 2026-11-16 (engine 0114) |
|---|---|---|---|---|---|
| Enyo | 10 | 20 | 7 | 10 / 20 / 7 | 5 / 25 / 7 |
| Mochi | 14 | 16 | 7 | 13 / 17 / 7 | 5 / 25 / 7 |
| Mojo | 12 | 18 | 7 | 10 / 20 / 7 | 3 / 27 / 7 |

**The re-readings of 2026-11-20 night** (`rerun-2026-11-20.sh`, merged; `report.md` regenerated):

- **Mojo's two passes again** on the shell's composited-layer fix (`5c7133ba`, `docs/rounds/t576-trial-2026-11-20/README.md`):
  Mojo now reads 1.01 of Enyo's rate (the median of 31 games; 0.98 on the hardware keyboard; it was 0.87). Mojo's
  fails beside the other shells' passes are gone: Bubble Tanks 2 28.2, Helicopter 23.8, Papa's Burgeria 20.0.
- **The three fixed scripts** in every pass. Age of War plays its minute in every shell (12/12, 13.6-14.4 a second).
  The stock browser's own minute was read again on the same script: 17.4 a second in play, where it had read the
  instructions page. Our shells fail its bar (15.7) by 1.3-2.1 a second. Alien Hominid passes in Mochi and misses by
  one window of twelve in Enyo and Mojo (the replay's intro). Motherload reacts in 10 of 12 windows everywhere (it was
  0-6): the two still windows are GAME OVER and the title before NEW GAME is taken.
- A first stock read of Age of War that night found no stock app on the device: the reboot that evening had come after
  the bench app's last removal (`stock-bench.sh up` installs it for a round, `down` removes it). It was read again under
  `stock-bench.sh up`; its failed reading was not kept.

- **No faults, the player alive** in every minute of the four passes but Duck Life 4's (its limit: the plugin hang
  timeout ends the player after its speed screen).
- **The keys games pass on the hardware keyboard.** Its minute reads 1.2-1.3 times the system keyboard's (medians of
  14 games in Enyo and Mochi), what the system keyboard's ~17 ms a frame of LunaSysMgr's work predicts
  (`docs/rounds/t576-threads-2026-11-19/README.md`). Bloxorz, Fireboy & Watergirl, Hobo 2 and Robot Unicorn Attack
  pass in every shell they ran in; Achievement Unlocked and Super Mario Flash pass in Mochi and miss in Enyo by one
  still window of twelve on the system keyboard (the rule: that minute must react in every window). Desktop Tower
  Defense (taps) the same, and 0.4 a second under the stock bar.
- **Most of the new passes are the bar, not the engine.** The system-keyboard minutes of the games that are not keys
  games read what they read on 2026-11-16 (the median ratio of 51 shell-game pairs is 0.99): the player's group moved
  the instrument's draws by 5-14 %, inside a game minute's spread. What moved the tally is R6's rule of 2026-11-19
  (keys games on the hardware keyboard against the software path) and a software-path bar for the games the stock
  browser never left a menu in (Papa's Burgeria, Bubble Tanks 2).
- **The rate gap that stands is the vector-heavy games against the stock browser:** Raft Wars 7.2 a second against
  25.0, Ragdoll Cannon 2 6.4-7.0 against 20.4, Paper Airplane 6.2-8.6 against 18.6, Indestructo Copter 10.2-10.8
  against 14.4. The software path is slower still in each (5.0, 3.2, 3.4, 9.4): the GPU path is not what holds them.
- **Mojo read about 0.87 of Enyo** before the re-readings (Mochi 0.99; on 2026-11-16 Mojo 0.89). The cause was the
  Mojo card painted in software (no composited layer for the plugin), fixed and re-read above. Learn to Fly 3 in Mojo
  ends after one window, as on 2026-11-16: its start tap opens a link, and Mojo pushes a scene on the same card
  (`t576-games-2026-11-15/README.md`; a limit already).
- **Age of War** read 8.8 and 10.4 against 17.4 and 16.6 on 2026-11-16. Both rounds ended its minute on the
  game's instructions page, the stock browser's minute too: its script never reached play. Fixed and re-read above.

## The low-reacting games (frames looked at, before the re-readings)

The re-readings replaced these games' frames in this directory; the scripts' account is in
`docs/rounds/t576-trial-2026-11-20/README.md`. Motherload's splash stall (three minutes here) did not come back in six
trials nor in the re-readings.

- **Motherload**: the software path's minute never left the XGen splash (`soft-motherload-play.jpg`); Mochi's
  hardware-keyboard minute started on it (`mochi-hw-motherload-first.jpg`, the report's "first screen 69.9 off its
  reference"). Its script's wait for the title is too short after a cold load. A script fault.
- **Alien Hominid**: the software path's minute ends on "PLAY AGAIN?" (`soft-alien-hominid-play.jpg`): the character
  dies within the minute and the windows after it see a still screen. A script that keeps it alive, or a minute
  that restarts it, is the fix.
- **QWOP** and **Red Ball 4** reacted in 11 of 12 in the software path: one still window each; no usable bar until a
  minute reacts in all twelve.
- **GemCraft** 9/12 and **Happy Wheels** 8-9/12 on the system keyboard (12/12 on the hardware keyboard).

Next for T-576: the soak scripts; QWOP's growth; the vector-heavy games' rate against the stock browser; Age of War's
1.3-2.1 a second under its bar.
