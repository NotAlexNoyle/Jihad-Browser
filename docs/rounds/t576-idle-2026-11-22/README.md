# T-576: Age of War left alone, and what a touch costs (2026-11-22 evening, Enyo, engine 0129 as committed)

Age of War started as ever and then not played: the battle goes on by itself for some 40 s until the base falls
("Defeat!", `*-windows.jpg`). The windows' "input" is four taps where the game has nothing, so a window against its
own control (`CNT`: the screen's changes a second in each) reads what the taps themselves cost. `*-games.json` are the
scripts; the first four windows of each run are the battle.

| the four "taps" of a window | controls (nothing touched) | windows | lost |
|---|---|---|---|
| stock browser, taps on the sky (`stock-idle`) | 25.6, 27.6, 28.6 | 26.8, 26.4, 24.0 | 5 % |
| Enyo, taps on the sky (`enyo-idle2`, `enyo-idle3`) | 28.2 to 30.2 | 19.6 to 23.8 | **25 %** |
| Enyo, clicks put to the daemon itself: no touch, no card (`enyo-click`) | 28.0 to 31.4 | 30.0, 26.8, 25.4, 28.8 | 6 % |
| Enyo, taps on the system's bar at the top of the screen: a touch that is not the page's (`enyo-bar`) | 27.6 to 30.8 | 25.2, 27.0, 23.8, 24.4 | **14 %** |

- **Left alone, the game runs here as fast as in the stock browser** (28 to 30 a second against 26 to 29; the first
  run, `enyo-idle`, has 24 at 75 % of a core where the stock player had 27 at 88 %: the same frames for the same CPU).
- **A touch costs our player frames wherever it lands**: a seventh of a window for four taps on the system's own
  bar, which the card's page never hears of. On the page it is a quarter. A click that reaches the daemon with no
  touch behind it costs what a tap costs the stock browser.
- So the rates under the bar (Age of War, Effing Meteors: taps; Raft Wars: a drag, a touch the whole window long)
  are not the player's pace: with nothing touched it matches the stock player's. Under a touch fewer frames reach
  the screen (the windows' flips fall with their changes: 102 to 118 a window against 140 to 150 in the controls)
  while the player's thread keeps its share of a core (79 to 82 % in those windows).

## The player at nice 0: not it (`run4.sh`)

The stock player is the browser's server at nice 0; ours is a child of the daemon at nice 5 (the daemon sets it for
itself and its players since 2026-11-07, `cavekit-device-headroom.md` R1), the same as LunaSysMgr and the web app
manager, whose threads a touch wakes. The same minutes with the player's threads at nice 0 (`JIHAD_PLAYER_NICE=0`):

| | controls | windows |
|---|---|---|
| taps on the sky (`nice0-sky`) | 28.6 to 31.0 | 25.4, 20.4, 23.6 |
| taps on the system's bar (`nice0-bar`) | 27.8 to 29.4 | 25.8, 23.4, 25.8 |
| the three games as played (`nice0-play`) | Raft Wars 18.8, Age of War 20.0, Effing Meteors 13.7 | 12.9, 14.7, 10.5 |

Nothing moved: as at nice 5. (Found the same on 2026-11-19 by the minute's mean.)

## What is known and what is not

- Known: the loss is under a touch; it is larger when the touch is the page's (a quarter) than when it is the
  system's (a seventh) or when the click comes with no touch (a sixteenth); the player's CPU does not fall with it;
  no placement of threads (`docs/rounds/t576-pin-2026-11-22/`, `t576-daemon-core-2026-11-22/`) and no nice level
  changes it.
- **Not known: the stock browser's own loss under the same taps.** Its three battle windows read 26.8, 26.4 and 24.0
  against controls of 25.6, 27.6 and 28.6: +5 %, -4 %, -16 %, a mean of 5 % from three windows. Ours is from eight.
  More stock minutes are wanted before the 14 % of a touch on the system's bar is called ours.
- Not known: where the frames go. The lane was open through these windows (2 or 3 closes for a change of the page's
  in a minute). Next: the daemon's own work on a click (`BrowserPageGoanna::pump`, the PM_CLICK case: a hit test
  that flushes layout, the activation, the synthesised mouse events) timed in its log, and the card's side of a tap
  (the adapter and the shell's JS) by a tap that the card takes and does not pass on.
