# Engine 0129 and the reworked Find, on the device (2026-11-22 morning, the three shells)

`run.sh`, after `docs/rounds/t576-games-2026-11-21b/` ended: the daemon and components with Find's steps inside a text
field reworked after the review (`docs/rounds/review-2026-11-21b/`), and engine patch 0129 (a drag that began on a
plugin starts no drag gesture of the page's; 0128 had taken the selection drag away).

## Find

`finger-report.md`, `finger-<shell>-find-*.txt`: the suite's eleven find scripts in each shell, **33 runs, all pass**.
`find-field-two` is new (24 checks): "zebra" nine times in the finder's order, two of them in one text field and one
in an email field; forward through all and round, back from 9 to 4, the field on the screen at its matches.
`kept/<shell>-find-field-two-second-in-field_.jpg` is its frame for the eye: the second "zebra" in the field drawn
selected, the page scrolled to it.

## The drag games on 0129 (Enyo)

`enyo.json`, `enyo-<game>-windows.jpg`. As on 0128: nothing lost with the gesture gone.

| game | windows reacted | content | spacing p90 | the lane shut for a page change |
|---|---|---|---|---|
| Raft Wars | 12 of 12 | 13.0 a second | 71 ms | 3 |
| Fantastic Contraption | 12 | 17.6 | 67 | 3 |
| Ragdoll Cannon 2 | 12 | 7.8 | 94 | 5 |
| Paper Airplane | 10 (the plane on the floor) | 5.6 | 178 | 2 |
| Bubble Tanks 2 (`enyo-bt2`) | 12 | 28.2 | 54 | 2 |

**Bubble Tanks 2's first minute never began** (`enyo-bubble-tanks-2-windows.jpg`: "Click to Play" in every window, 0
of 12). Its 2.2 MB loaded late in that run (the first picture has the bar at 89 %), so the start's tap fell before
the button was there, and a drag does not click it. Played again at once, alone (`enyo-bt2`): 12 of 12. A start by
the clock, not the browser; `game-round.py` waits a fixed time after the first screen.

`drag/` is the suite's `flash-input-drag-page` (new), with `flash-input-lock` and `flash-video-flowplayer` beside it,
in the three shells, 9 runs, all pass: three long drags on an engaged movie; the movie counts their moves, the page
counts no `dragstart` and no selection change, nothing is selected and the page does not scroll. (The script's first
form failed and was the script: its drags ran past the movie's lower edge in Mochi and Mojo, and it counted the one
selection change of the tap that takes the lock. Not seen failing on an engine before 0129: none was put back.)
`flash-video-flowplayer` is there for its own correction (its second reading of the rate fell past the 14 s clip's
end: `docs/rounds/t578-lane-2026-11-22/`).

## Happy Wheels with a hardware keyboard's own script

The round before had 1, 2 and 2 windows of 12 reacting on the emulated hardware keyboard: the 900 ms holds written for
the system keyboard's pushes throw the rider off at once where a key is really held. `flash-games.json` gives the game
its own script there (`hw`: the keys and the 500 ms that held 12 of 12 on 2026-11-21; `game-round.py` takes a game's
`hw` entry under `JIHAD_KERNEL_KEYS=1`).

| | windows reacted | content | spacing p90 |
|---|---|---|---|
| the software path (`soft`) | 12 of 12 | 15.6 a second | 92 ms |
| Enyo (`enyo-hw`) | 12 | 24.0 | 62 |
| Mochi (`mochi-hw`) | 12 | 22.6 | 67 |
| Mojo (`mojo-hw`) | 10 | 23.0 | 65 |

Mojo's last two windows: the rider has fallen off the bridge and out of the picture
(`mojo-hw-happy-wheels-demo-windows.jpg`). These four minutes replace the round's in
`docs/rounds/t576-games-2026-11-21b/` (its report: pass 52, fail 38, limit 21).
