# T-576: 15-minute soaks on engine 0126 (2026-11-21, Enyo)

`game-round.py enyo DIR --only … --seconds 450`: 90 windows; the player's resident memory is read after each one. The
soak line compares the median rate of the first six windows with the last six, and the memory after the sixth window
with the last (cavekit-flash.md R6: both within 10 %). `enyo.log`, `enyo.json`.

| game | kind | rate, minute 1 → end | player RSS, minute 1 → end (max) | faults | |
|---|---|---|---|---|---|
| Effing Meteors | other | 11.2 → 11.2 | 61.1 → 58.7 MB (73.6) | 0 | **ok** |
| Robot Unicorn Attack | other | 10.6 → 11.0 | 62.2 → 67.0 MB (85.4) | 0 | **ok** |
| Bubble Tanks 2 | heavy | 26.6 → 22.8 | 38.6 → 39.4 MB (42.6) | 0 | memory ok; the rate 14 % down |
| Age of War | heavy | 16.6 → 1.8 | 40.6 → 42.3 MB (48.8) | 0 | memory ok; the game's own load grows (below) |
| Hobo 2 | heavy | 7.4 → 0.4 | 44.9 → 44.2 MB | 0 | void: the device left USB during it (below) |
| Red Ball 4 | heavy | — | — | — | not run: the device was gone |

- **R6's two "others" are met:** Helicopter (2026-11-15, engine 0113) and now Effing Meteors and Robot Unicorn Attack
  hold both readings. **One heavy game holds** (Happy Wheels, 2026-11-15); a second is open.
- **Bubble Tanks 2** falls steadily, minute by minute (26.6, 26.7, 25.5, 24.2 … 23.1), with the memory flat. It fell
  the same way on 2026-11-14 (22.0 → 19.6, 11 %). The arena fills as the game goes on. The stock browser cannot play
  this game (its minute never leaves the menu), so there is no stock reading to compare.
- **Age of War** stays in play to the end (the last frame: the battle, both bases standing). Its rate falls as units
  pile up on the field (17.5, 11.4, 9.4 … 2.0 a minute). The game's own work grows; it does not hold one state, so it
  cannot be a soak's reading.
- **The device left USB at about 05:10** during Hobo 2's soak (reacting windows 14 of 90, rate 0.4 at the end). It had
  not come back by 06:00. It needs someone at the TouchPad (the battery after more than a day of games on USB power,
  or a freeze).
