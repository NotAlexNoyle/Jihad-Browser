# T-576: the games under the bar, after the day's fixes (2026-11-23 15:39 to 18:57, engine 0131, the three shells)

The daemon and engine of 2026-11-23's afternoon (`docs/rounds/t576-count-2026-11-22/`: the pump returning at each
plugin frame, the lane's copy with NEON, the popover shim's click listener asking the player nothing, the pen's click
sent without a wait). Every other game's entry is `docs/rounds/t576-games-2026-11-22/`'s, copied, so `report.md` is
the whole corpus: **pass 71, fail 19, limit 21** of 111 (65 / 25 / 21 that morning; 52 / 38 / 21 on 2026-11-22).

- `run.sh`: the seven games that failed somewhere, in the three shells, a picture after every window
  (`<shell>-<game>-windows.jpg`; those minutes' numbers are kept as `<shell>-pictures.json`), and Desktop Tower
  Defense once more without pictures.
- `rate.sh`: **the rate like for like**. A picture after every window costs a game frames (Age of War 14.2 a second
  with them, 15.4 to 17.6 without), and the stock browser's entries were of several days and both ways. So the five
  games judged against the stock browser's rate were played with no pictures, in the stock browser and then in each
  shell, in one evening.

| game | the stock browser | Enyo | Mochi | Mojo |
|---|---|---|---|---|
| Effing Meteors | 12.4, p90 100 | **12.4**, 100 | **12.6**, 104 | **12.8**, 94 |
| Age of War | 17.4, p90 78 (bar 15.7) | 15.4, 86 | **17.6**, 81 | 14.8, 85 |
| Indestructo Copter | 13.6, p90 94 | 13.4, 108 (spacing) | 13.2, 106 (spacing) | **13.8**, 102 |
| Desktop Tower Defense | 22.4, p90 57 | 22.0, 71 (spacing) | 22.0, 69 (spacing) | 21.6, 70 (spacing) |
| Raft Wars | 16.4, p90 58 (bar 14.8) | 13.0, 70 | 13.2, 73 | 15.4, 68 (spacing) |
| Paper Airplane | 6.6, p90 116 (bar 5.9) | 5.2, 180 | 7.0, 172 (spacing) | 10.2, 145 (10 of 12 windows) |
| Flight of the Hamsters (with pictures) | 13.4, 11 of 12 | **16.8** | **17.2** | **16.0** |

(the screen's changes a second and the 90th percentile of the time between two; bold: the shell's verdict is pass.)

- **Effing Meteors and Flight of the Hamsters pass in the three shells**; Age of War in Mochi, Indestructo Copter in
  Mojo. Before the day: Effing Meteors 10.2 to 10.8, Age of War 12.8 to 14.8, Raft Wars 11.4 to 13.0.
- **What still fails is close and of two kinds.** The rate: Age of War in Enyo and Mojo (15.4 and 14.8 against a bar
  of 15.7; the same afternoon's other Enyo minutes read 16.8 and 17.6, so the game's own course is within that),
  Raft Wars in Enyo and Mochi, Paper Airplane in Enyo. **The spacing**: Desktop Tower Defense, Indestructo Copter,
  Raft Wars in Mojo hold the stock browser's rate and have a wider gap between frames (p90 70 ms against 57): the
  three or four frames a second the lane publishes and the screen does not show
  (`docs/rounds/t576-count-2026-11-22/README.md`, its last section).
- **The stock browser's minutes of Raft Wars and Paper Airplane are the earlier ones** (`stock-nofit.json` keeps
  what `rate.sh` read: 25.0 and 19.2 a second, another state of each game: those two are played by a drag, and the
  stock browser's page has to be opened with `JIHAD_GAME_QUERY=?fit=1` for the drag to land in the game, which
  `rate.sh` did not do. With no picture such a minute cannot be told from play; with the query and pictures it was
  16.4 and 6.6, `docs/rounds/t576-games-2026-11-21/`).
- **The two windows that did not react are the games' own**: Desktop Tower Defense's game over in the last window of
  Enyo's pictured minute (`enyo-desktop-tower-defense-windows.jpg`; 12 of 12 without pictures), and Paper Airplane's
  plane gliding through a window in Mojo (`mojo-paper-airplane-windows.jpg`).
- The other failures of the corpus are as before: Bloons TD 5 and GemCraft (the stock browser cannot run them, so
  their bar is their authored rate).
