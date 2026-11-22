# T-576: the games round on engine 0128, the three shells (2026-11-21 23:01 to 2026-11-22 09:49)

`run.sh`, 10 h 48 min, the device on USB throughout and not restarted (up 2 h 20 min at the start, 13 h 09 min at the
end; battery 100 % → 98 %). Engine 0128 (a press on a movie no longer starts the page's selection drag) and the
daemon whose plugin lane backs its whole-frame beat off while the page stands still
(`docs/rounds/t576-raft-2026-11-21/`), with the scripts rewritten from the windows' pictures
(`docs/rounds/t576-windows-2026-11-21/`). Every game that is not a recorded limit, three shells, a picture after every
window (`<shell>-<game>-windows.jpg`), each window's numbers and the lane's line in the json (`wins`, `lane`).

`report.md` is `game-report.py` on this directory: **pass 52, fail 38, limit 21** of 111 (the round before: 42 / 48 /
21; 2026-11-16: 13 / 77 / 21); 51 / 39 / 21 as the round itself ended, before Happy Wheels' four hardware-keyboard
minutes were played again (below). 17 games pass in the three shells; 13 fail somewhere.

## What the pictures say first

Every window that did not react was looked at on its sheet before any number was read. None is a lost input: each is
the game's own state, the classes of `docs/rounds/t576-windows-2026-11-21/README.md`.

| game | windows that did not react (Enyo / Mochi / Mojo) | what the sheet shows |
|---|---|---|
| Motherload | 2 / 2 / 2 (w7, w8 in each) | the tank runs dry, the game ends and starts again: the same two windows in every shell |
| Alien Hominid | 1 / 1 / 0 | the player dies and the intro replays |
| Wonderputt | 7 / 8 / 7 | played; a ball too small for the check, the board still |
| Red Ball 4 | 5 / 2 / 1 | the ball rolled to and fro on the first ledge: pictures its control had shown; it moves on in the last windows |
| Happy Wheels | 0 / 3 / 6 | the rider thrown off (Mojo: from w6 on the empty chair on a ledge, nothing left to answer a key) |
| Desktop Tower Defense | 1 / 1 / 2 | "Score: 34. Play at a harder level…": the game is over in the last window (two in Mojo) |
| Bloons TD 5 | 1 / 1 / 1 (w0) | the first window falls before the first wave |
| Paper Airplane | 0 / 2 / 0 | the plane lies on the floor while its distance counts |
| Flight of the Hamsters | 0 / 0 / 1 | the last window falls between two hamsters |

**Happy Wheels on a hardware keyboard reacted in 1, 2 and 2 windows of 12** (`<shell>-hw.json`; 12 of 12 in each
shell the round before). That is the script, not the browser: the 900 ms holds written on 2026-11-21 for the system
keyboard's pushes throw the rider off at once where a key is really held. The game now has its own script for a
hardware keyboard (`flash-games.json` `hw`, the keys that held 12 of 12); its minutes were played again on engine
0129 (`docs/rounds/t576-0129-2026-11-22/`) and replace this round's in `<shell>-hw.json` and `soft.json`: 12, 12 and
10 of 12 windows (Mojo's rider falls off the bridge in the tenth), 24.0, 22.6 and 23.0 a second against the software
path's 15.6.

**Desktop Tower Defense's spacing (p90 119 ms; 59 the round before) is the picture after each window, not the
browser.** The same script without `--winshots` on the same engine read 25.4 a second, p90 56
(`docs/rounds/t576-raft-2026-11-21/enyo-0128.json`). The pictures shift when the script's "send next wave" taps fall,
and every second window then stands between two waves on an empty board (8, 6, 11 a second among windows of 24).
An instrument that moves a game's timing changes the game it reads.

## The rates

| | Enyo | Mochi | Mojo | the bar (90 %) |
|---|---|---|---|---|
| **Raft Wars** (stock 16.4, p90 58) | 13.0, p90 71 | 11.4, p90 79 | 12.0, p90 77 | 14.8 |
| the round before (engine 0127) | 10.2, p90 94 | 9.0, p90 101 | 9.2, p90 106 | |
| Age of War (stock 17.4) | 14.8 | 12.8 | 13.2 | 15.7 |
| Effing Meteors (stock 12.2) | 10.8 | 10.4 | 10.2 | 11.0 |
| Indestructo Copter (stock 14.4, p90 87) | 14.2, p90 99 | 11.4, p90 131 | 13.2, p90 125 | 13.0 |
| Paper Airplane (stock 6.6, p90 116) | 6.0, p90 177 | 5.6, p90 180 | 5.4, p90 188 | 5.9 |
| Desktop Tower Defense (stock 26.2) | 22.8 | 22.0 | 15.6 | 23.6 (see above) |
| GemCraft, Bloons TD 5, Wonderputt (the stock browser shows none of them; software path 11.0, 3.2, 5.8) | 14.6, 5.6, 12.8 | 12.4, 5.8, 12.6 | 11.4, 5.8, 12.8 | 27.0: the authored rate, which this player reaches nowhere |

- **The drag fix holds in the three shells**: Raft Wars a quarter to a third faster, its spacing a quarter tighter;
  the lane shut for a page change 2, 0 and 4 times in its minute where it had shut at each of some 45 drags.
- **Still under the stock browser's bar**: Raft Wars (70-79 % of the stock rate), Age of War (74-85 %), Effing Meteors
  (84-89 %), Paper Airplane and Indestructo Copter by their spacing. The player's own cost a frame is the stock
  player's (`docs/rounds/t576-raft-2026-11-21/`): what is left is after the player.
- **GemCraft, Bloons TD 5 and Wonderputt are held to their authored rate** because the software path's minute did not
  react in every window (9, 11 and 4 of 12: the same game states), so R3's second bar does not apply by the report's
  rule. Each shell is over the software path's rate in all three.
- **The keys games on a hardware keyboard** (`<shell>-hw`) are over the software path played the same way in every
  game and shell: QWOP 22 against 16.4, Bloxorz 19-21 against 13.4, Fancy Pants 20 against 15.2, Bubble Tanks 2 29-32
  against 18.4, Hobo 2 9.8 against 8.6, Super Mario Flash 15.4 against 14.2.
- **No fault in any minute**: no plugin exit, no closed card, no fault line of the daemon's in 90 games.

## What is left of R6 after this round

1. The rates of five games against the stock browser's bar (above): an optimisation of the path after the player.
2. The minutes a scripted play cannot hold "reacted throughout" in: the game ends itself (Motherload, Alien Hominid,
   Desktop Tower Defense's last window, Happy Wheels' rider), returns to pictures already shown (Red Ball 4, Paper
   Airplane), or moves too little for the check (Wonderputt). The owner's to say how such a minute is judged.
