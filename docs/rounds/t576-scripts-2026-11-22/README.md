# T-576: six scripts rewritten until every window reacts (2026-11-22, Enyo, engine 0129)

The owner, 2026-11-22, of the minutes a scripted play could not hold "reacted throughout" in: keep scripting, not a
recorded limit. `x1`, `x2`, `x3`, `x5`, `x6a` are explorations (`game-round.py --actshots`: a picture after every
action; it slows the game's clock to a third and is never a reading; four sheets of those pictures are kept, `*-actions.jpg` and `x1-wonderputt-hole.jpg`). `x4`, `x6`, `x7` are
minutes at the real pace with a picture after every window (`*-windows.jpg`). `<label>-games.json` is the script
tried, `<label>.json` the result. (The script files of `x1`, `x2` and `x3` are gone: they bore the label's own name
and the run wrote its results over them; `game-round.py` now refuses that.)

| game | what its minute lacked | the script now | read |
|---|---|---|---|
| Alien Hominid | the ten lives go in 25 s; the credits stood still until a tap at a window's end | GO tapped first in every window, then shots to both sides | `x4`: 12 of 12, 19.6 a second |
| Desktop Tower Defense | four squares tapped in turn: six towers, the game over after 110 s with gold unspent | 24 pellet towers on distinct squares, two rows along the creeps' lane first | `x4`: 12 of 12, 22.4 (with pictures) |
| Happy Wheels | the rider thrown off answers no key | the level restarted every second window (the menu's button, "restart level") | `x4`: 12 of 12, 14.6 |
| Red Ball 4 | the ball stood at the first step: one arrow at a time cannot jump it | a jump and the way at once (`key2`) | `x4`: 12 of 12, 11.8; the ball goes through the level |
| Wonderputt | the ball is smaller than a cell of the reaction's pictures | taps at the hole; the pictures in 64 x 48 cells (the game's `grid`) | `x5`: the six windows read all react |
| Motherload | the tank is dry 50 s into any game; and a window's measured five seconds held one push of half a second | the end is part of the minute (dismiss, Continue and the first push at once; NEW GAME after the five seconds), and four pushes of 0.8 s fill the measured span | `x7`: 12 of 12 once; the three shells' round then missed windows; `x9` (2026-11-23): 12 of 12 in five runs |

## What the explorations found, for whoever scripts a game next

- **Four actions make a window**, each followed by 0.9 s, so a cycle of 4 x N actions is N windows' plan, and what
  a window shows in its first second decides whether half its pictures are new.
- **A window is judged against the five seconds before it.** A still screen that follows play is new (it reacts); a
  still screen that follows itself is not. So the tap that leaves a dead screen (GO, Continue) goes first in a window,
  and whatever must load (a new game) is started so that it loads over the next control.
- **A push of the system keyboard's joystick longer than about a second does not hold** (Motherload's miner went
  nowhere on 2.5 s pushes and a fifth of the screen on 0.6 s ones). On a hardware keyboard a key is held as long as
  asked.
- **A long hold on a movie is the shell's**: its own bar comes up over the card and the game gets nothing
  (Wonderputt).
- **Motherload**: its shops' dialogs open for a miner come to rest at their doors (the fuel pump's once in six runs,
  the ore processor's once); a key closes a dialog. The pump's buttons: $5 (0.59,0.35), $10 (0.80,0.35), Fill Tank
  (0.70,0.79); the cash at the start is $20. The tank lasts some 50 s at the real pace whether the miner digs or
  stands (the explorations' 130 s were the pictures slowing the game). Its sky changes with the hour, which the
  reaction's pictures take for new in the first windows of a game.
- **Wonderputt**: a tap putts toward its point with the distance for its strength; the first hole is at
  (0.165,0.75), the ball starts in the small bowl at (0.39,0.82) and a tap at the hole does not lift it out of the
  bowl (it moves, which is what a window needs; holing out took six strokes of other taps in `x1`).
- **An exploration of a game with a long start is cut short** by the session's own time limit (Wonderputt: 23 and
  27 of 48 pictures): the pictures there are, are good.
- **A minute's pictures in the first windows of the six games are in `x4-*-windows.jpg`, `x7-motherload-windows.jpg`.**

The three shells, the software path and the hardware keyboard: `docs/rounds/t576-games-2026-11-22/`.

## Motherload again (2026-11-23: `x8`, `x9`)

The three shells' round missed Motherload windows: Mojo one (the miner stood 99 ft down with the tank low: 8 of 129
pictures new), the hardware keyboard's legs one to three.

- **`x8a`, the script as it stood on the emulated hardware keyboard, with pictures**: from the third window on the
  screen is the fuel vendor's dialog ("$5 of fuel purchased": the window's first tap falls on its button), the sky
  going round behind it. "12 of 12" there was the sky: **no play at all**, and a count is not a sheet.
- **`x8b`, `x8c`, `x8d`** (`x8-games.json`: a key in every one of a window's four actions): the hardware keyboard and
  Enyo 12 of 12, **Mojo 11 again** (`x8c`, w8: 38 of 123, the miner 107 ft down, the tank low).
- **Why**: the window is measured for five seconds from its start and the actions run on after it. The first action
  (two taps and a push of half a second) and the two seconds' wait filled the measured span with one push, x8's with
  two. Near the surface the sky and the shops make every picture new; deep down nothing moves but the miner, the
  control already holds the idle exhaust and the blinking "FUEL LOW", and a miner in motion for a second of five is
  under half the pictures.
- **`x9`** (`x9-games.json`): the first two actions are four pushes of 0.8 s (dig, a side, dig, the other side) with
  one pause; NEW GAME and a last dig come after the five seconds. `x9a`, `x9b` Mojo, `x9c` Enyo, `x9d` Mochi, `x9e`
  the hardware keyboard: **12 of 12 in all five**, the weakest window 47 of 75; two games and their ends in each
  minute (`x9a-motherload-windows.jpg`, `x9e-motherload-windows.jpg`). It is `tools/host/flash-games.json`'s script now.

For whoever scripts a game next: **what a window measures is its first five seconds**, which with pauses of 0.9 s is
the first two or three actions; put the play there, and the housekeeping (a new game, a wait) after it.
