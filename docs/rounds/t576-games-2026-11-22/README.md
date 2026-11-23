# T-576: the six rewritten scripts in the three shells (2026-11-22 23:47 to 2026-11-23 09:56, engine 0129)

The owner, 2026-11-22: keep scripting until every window reacts in the three shells
(`docs/rounds/t576-scripts-2026-11-22/` is how the six scripts were rewritten). `run.sh`: the six games on the
software path (`soft`), the four keys games on the emulated hardware keyboard in each shell (`<shell>-hw`), the six
in each shell with a picture after every window (`<shell>-<game>-windows.jpg`), and Desktop Tower Defense once more
in each shell without pictures (they shift its waves: its rate is that reading). `stock.sh`: the stock browser's
minutes of the same games with the new scripts. Every other game's entry is
`docs/rounds/t576-games-2026-11-21b/`'s, copied, so `report.md` (`game-report.py`) is the whole corpus.

**All eighteen sheets were looked at before any number.**

| game | software path | Enyo (hardware keys) | Mochi | Mojo | the stock browser, the same script |
|---|---|---|---|---|---|
| Alien Hominid | 12/12, 19.2 | 12/12, 19.2 (20.6) | 12/12, 19.2 (19.4) | 12/12, 19.2 (20.2) | 12/12, 19.2 |
| Desktop Tower Defense | 12/12, 14.6 | 12/12, 22.2 | 12/12, 23.4 | 12/12, 21.4 | 12/12, 24.2 |
| Happy Wheels | 12/12, 14.4 | 12/12, 14.4 (17.4) | 12/12, 14.6 (20.2) | 12/12, 11.8 (16.0) | did not start (below) |
| Red Ball 4 | 12/12, 13.4 | 12/12, 11.8 (17.0) | 12/12, 11.8 (16.2) | 12/12, 11.2 (16.0) | did not start (below) |
| Wonderputt | 12/12, 7.0 | 12/12, 15.2 | 12/12, 15.0 | 12/12, 15.4 | 0/12: it does not play there, as before |
| Motherload, the script of x9 (`motherload.sh`) | 12/12, 14.4 | 12/12, 13.4 (12/12, 23.0) | 12/12, 13.6 (12/12, 23.2) | 12/12, 13.0 (12/12, 21.4) | 6/12: one game at 21 to 25, then its intro's dialog stands |
| Motherload, the script as the round began (`run.sh`) | 12/12, 15.6 | 12/12, 19.4 (**11/12**) | 12/12, 20.6 (**9/12**) | **11/12**, 22.6 (**11/12**) | |

(windows that reacted of twelve, the screen's changes a second; in brackets the minute on the emulated hardware
keyboard.)

## What the sheets show

- **Alien Hominid**: two games in the minute in every shell, the credits and GO between them; every window is the
  alien moving and shooting or the game starting again.
- **Desktop Tower Defense**: the towers go up square by square through the minute, the creeps walk the lane, no game
  over. The windows with a wave are 21 to 24 a second, those between waves 3 to 10 (nothing moves but the new tower).
- **Happy Wheels**: the rider on the first ramp, started again every second window; in Mojo's third and fifth
  windows he has gone over the edge and the level is its fall.
- **Red Ball 4**: the ball goes through the level to the laser (windows 0 to 4). From there every window is the same
  ten seconds: the ball starts from the flag, rolls into the beam and the screen fades (several windows' pictures are
  that fade: dark, the game's own). The ball answers the keys in every one of them; a person would wait for the beam.
- **Wonderputt**: the ball in the first bowl, putted at every tap (the 64 x 48 cells see it).
- **Motherload** as the round began was not done: Mojo's ninth window (8 of 129 pictures new) is the miner standing
  99 ft down with the tank low, and the hardware keyboard's legs (no pictures here) sat in the fuel vendor's dialog
  from the third window on with the sky going round behind it (`docs/rounds/t576-scripts-2026-11-22/`, x8): no play
  at all. Its script was rewritten (x9: four pushes of 0.8 s in the five seconds a window measures) and its legs run
  again (`motherload.sh`, 2026-11-23 09:02): **12 of 12 in the three shells, on the software path and on the hardware
  keyboard**, two or three games and their ends in every minute (`<shell>-motherload-windows.jpg`). On the system
  keyboard it runs at 13 a second, on the hardware keyboard at 21 to 23: the system keyboard's own cost
  (`docs/rounds/t576-threads-2026-11-19/`), as in the stock browser's first game here (21 to 25).

## Against the stock browser's same play

- **Desktop Tower Defense**: the stock browser plays the 24 towers' game at 24.2 a second (26.2 was four towers'),
  so the bar is 21.8: Enyo's 22.2 and Mochi's 23.4 hold it, Mojo's 21.4 is just under. What still fails in all three
  is the spacing of the frames (p90 65, 63 and 71 ms against the stock browser's 53): frames the daemon had and
  did not show, which is `docs/rounds/t576-count-2026-11-22/`'s finding and the rate work's next step.
- **Alien Hominid**: the same 19.2 as the stock browser.
- **Happy Wheels and Red Ball 4 do not start in the stock browser with these scripts** (twice: `stock.sh` and
  `motherload.sh`; `stock-happy-wheels-demo-windows.jpg`: a blue card throughout; `stock-red-ball-4-v3-windows.jpg`:
  the title with its advertisement, PLAY never taken). Their start steps are timed for this browser's load. Both are
  judged against the software path's minute, not the stock browser's, so no verdict hangs on it; `stock-before.json`
  keeps the stock entries as they were (the old scripts: 9/12 at 12.8 and 12/12 at 15.8).
- **Motherload in the stock browser**: one game played as here (21 to 25 a second on the hardware keyboard), and
  after its end the new game's "Transmission received" dialog stands for the last six windows: the script's tap
  that dismisses it here does not reach it there. Not its bar either (a keys game: the software path's minute).

`report.md` with Motherload's legs: **pass 65, fail 25, limit 21** of 111 (62 / 28 / 21 as the round itself ended; the
round before: 52 / 38 / 21). What fails: the rates under a touch (Age of War, Raft Wars, Effing Meteors, Indestructo
Copter, Paper Airplane, Desktop Tower Defense's spacing), the two games the stock browser cannot run to give a bar
(Bloons TD 5, GemCraft: held to their authored rate), and Flight of the Hamsters' one window in Mojo.
