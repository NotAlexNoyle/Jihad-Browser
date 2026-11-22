# T-576: the windows that did not react, looked at (2026-11-21, engine 0127, Enyo)

`run.sh`: the 13 games whose minute had not reacted in every window (`docs/rounds/t576-games-2026-11-21/report.md`),
played again with a picture after each window (`game-round.py --winshots`) and each window's own numbers kept (json
`wins`: reads holding a picture the control never showed / reads). `game-sheets.py` makes one sheet a game
(`enyo-<game>-windows.jpg`), a window that did not react bordered red; the single pictures are removed after.

**Every window that did not react is the game's own state. No input was lost in any.**

| game | the windows | what the picture shows | done |
|---|---|---|---|
| QWOP | 2 | the runner fallen, "press space to restart", and the window's keys were Q W O P | space first in every window: 12 of 12 |
| SAS: Zombie Assault | 2 | the death screen, in the half of the cycle with no tap on "replay?" | replay? and NORMAL tapped first in every window: 12 of 12 |
| Happy Wheels | 4 | the rider rocking in the first dip: 500 ms pushes do not carry him out | arrows held 900 ms (`arrow_ms`, new), a lean in every window: 12 of 12 |
| Fancy Pants 1 | 2 | running against the first room's wall (23 and 34 of about 70 reads new: under half) | a jump after every step: 12 of 12 |
| Red Ball 4 | 1 | the ball against a step, 31 of 63 reads new | arrows held 800 ms; to be read in the round |
| GemCraft | 2 | the tutorial's "Place gems into towers" over the board; the stock browser's minute has the same windows | two more taps and a wait at the start; 11 of 12 in the trial (the first wave not yet on the board), a longer wait since |
| Bloons TD 5 | 2 | "Select Game Mode", then the round not started | Medium and GO tapped at the start; 11 of 12 in the trial, GO added |
| Desktop Tower Defense | 1 | "Game over" in the last window | left as it was (fewer "send next" ended the game sooner: 7 of 12) |
| Motherload | 2 | GAME OVER (the tank runs dry inside two minutes), then the title for the ten seconds NEW GAME takes | none: the game's own way back |
| Alien Hominid | 1 | the replay's "use the arrow keys" page after a death | none |
| Wonderputt | 8 | the course, a ball of a few pixels; holes 1 and 2 are played (the course changes) | none: the reacted check's 16 x 12 cells cannot see the ball |
| Achievement Unlocked, Super Mario Flash | 0 | 12 of 12 in this run (11 of 12 in the round) | |

`enyo-fixed.json`, `fixed.log`, `enyo-fixed-<game>-windows.jpg`: the first trial of the rewritten scripts
(`tools/host/flash-games.json`, each with its note). The three shells on them:
`docs/rounds/t576-games-2026-11-21b/`.

Left as they are, each with its sheet: **Motherload** and **Alien Hominid** (a game that ends inside the minute and
takes a window or two to come back) and **Wonderputt** (played, and not seen by the check). How a minute with such
windows is to be judged against R6's "reacted throughout" is the owner's.

`run.sh` also played Fantastic Contraption on its fixed script into the games round, and Red Ball 4's soak
(`docs/rounds/t576-soaks-2026-11-21c/`).
