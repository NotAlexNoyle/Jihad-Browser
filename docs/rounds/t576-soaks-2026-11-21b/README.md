# T-576: the three soaks left open, on the job's daemon (2026-11-21, engine 0127, Enyo)

`game-round.py enyo DIR --only qwop,hobo-2,red-ball-4-v3 --seconds 450 --smaps`: 90 windows a game, the player's
resident memory read after each, its mappings after the first minute and at the end (`enyo-<game>-smaps.txt`).
`enyo.log`, `enyo.json`. The device stayed on USB throughout (the battery rose from 40 % to 46 %).

| game | rate, minute 1 → end | player RSS, minute 1 → end (max) | reacted | faults | |
|---|---|---|---|---|---|
| Hobo 2 (heavy) | 8.4 → 6.2 | 45.8 → 50.2 MB (51.1) | 89 of 90 | 0 | memory inside 10 % (9.8); the rate 26 % down |
| QWOP | 18.4 → 15.8 | 35.6 → 65.6 MB (65.6) | 88 of 90 | 0 | **the memory grows 2 MB a minute**, the rate 14 % down |
| Red Ball 4 (heavy) | 12.0 → 12.2 | 89.4 → 104.9 MB (105.7) | 79 of 90 | 0 | the rate holds; **the memory 17 % up** |

- **QWOP grows when its rounds are played.** Here the runner runs, falls and is started again for 15 minutes, and
  the player grows from the first minute at a steady 2 MB a minute (`rss_w`: 33.1, 35.6, 37.1, 40.4 … 63.1 MB), as on
  2026-11-14 (1.4 MB a minute). All of it is anonymous memory (`enyo-qwop-smaps.txt`: `[anon]` 12.4 → 42.4 MB, every
  file mapping the same). The ten flat minutes of `docs/rounds/t576-qwop-2026-11-21/` were a game in which the runner
  knelt and no round ended; `docs/rounds/t576-qwop-2026-11-21b/` has both games' pictures, and the wrong turn taken
  before they were looked at.
- **Red Ball 4** grows too, more slowly (about 1 MB a minute), with its rate held. Like QWOP it is a game whose level
  starts again and again within the minute.
- **Hobo 2** holds its memory; its rate falls as its level fills with enemies (as Bubble Tanks 2's and Age of War's
  did): it does not hold one state, so its rate is no soak's reading.
- **R6's fifth criterion** stays open: two others hold both readings (Helicopter, Effing Meteors, Robot Unicorn
  Attack); of the heavy games only Happy Wheels (2026-11-15) holds both.
