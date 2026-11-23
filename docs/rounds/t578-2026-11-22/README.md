# T-578: the videos on the daemon whose plugin lane opens again at once (2026-11-22 afternoon, the three shells)

`run.sh`, engine 0129 and the daemon with `pluginLaneClose`'s new wait (`docs/rounds/t578-lane-2026-11-22/`: after a
change of the page's the lane waits for the one frame that shows it, not half a second). Four games in Enyo first,
then the suite's sixteen `flash-video-*` scripts in the three shells: `finger-report.md`, 48 runs.

## Nothing lost where the page stands still (Enyo, `enyo.json`)

| game | windows reacted | content | spacing p90 | 2026-11-21b / 0129's morning |
|---|---|---|---|---|
| Raft Wars | 12 of 12 | 13.6 a second | 71 ms | 13.0, p90 71 |
| Age of War | 12 | 14.0 | 95 | 14.8 |
| Desktop Tower Defense | 11 (the game over in the last) | 24.0 | 58 | 25.4, p90 56 without pictures |
| Helicopter | 12 | 24.2 | 52 | 24.0 |

## The clips on the instrumented page: dropped frames and the rate on the screen

The player's own count of dropped frames at `Play.Stop` and the screen's content rate over the script's reading;
beside them the table of 2026-11-18 (`docs/rounds/t578-2026-11-17/README.md`, the daemon that waited half a second).
The page is the suite's, which writes the player's report lines as they come.

| clip (authored) | Enyo | Mochi | Mojo | 2026-11-18, Enyo / Mochi / Mojo |
|---|---|---|---|---|
| Spark 240 (24/s, 20 s) | dropped 43, 20.4/s | 40, 20.4 | 47, 20.9 | 87, 18.4 / 79, 18.0 / 93, 18.4 |
| Spark 360 | 36, 21.1 | 36, 20.8 | 49, 21.4 | 86, 19.0 / 93, 17.4 / 104, 16.5 |
| Spark 480 | 46, 20.9 | 63, 20.1 | 52, 20.9 | 120, 16.0 / 107, 17.6 / 146, 16.1 |
| Spark 120 (12/s, 29.7 s) | 15, 12.2 | 13, 12.4 | 9, 11.9 | 35, 12.0 / 31, 12.0 / 36, 12.1 |
| Spark 480, sheep (25/s, 8.8 s) | 97, 14.2 | 87, 10.0 | 90, 13.8 | 108, 9.6 / 107, 10.2 / 103, 12.6 |
| H.264 240 (24/s, 20 s) | 47, 18.0 | 52, 19.9 | 53, 17.4 | 91, 17.5 / 110, 16.4 / 116, 13.8 |
| H.264 360 | 41, 18.4 | 43, 18.1 | 35, 17.0 | 70, 16.8 / 91, 17.7 / 96, 14.1 |
| H.264 480 | 66, 19.5 | 57, 18.6 | 70, 18.1 | 119, 16.6 / 105, 17.9 / 150, 14.6 |
| H.264 (MP4) 360 (30/s, 10 s) | 17, 23.4 | 10, 17.0 | 11, (the reading fell past the end, below) | 33, 23.0 / 26, 20.6 / 25, 19.6 |
| VP6 alpha 430 (15/s, 14 s) | 19, 10.2 | 11, 11.8 | 19, 14.5 | 39, 10.5 / 35, 9.6 / 41, 10.4 |
| VP6 176 (24/s, 151 s) | 22.4/s | 23.0 | 19.5 | (dropped with a seek only) |
| VP6 272 (24/s, 86.8 s) | 22.3/s | 22.1 | 18.9 | |

**The dropped frames are about half of what they were in every clip and shell, and the 24-a-second clips reach the
screen at 17 to 21.4 a second** (13.8 to 19.0 before). Every clip ends at its length by the player's report (19.3 to
20.0 s of 20.0; 150.9 to 151.0 of 151.1; 86.5 to 86.8 of 86.8), and the audio stream was running at every one of the
second's readings through each clip (12 to 16 readings in the 20 s clips, 95 to 99 in the 151 s one, the stream the
plugin's). What still drops is the one frame of the normal path at each change of the page's (some 35 a clip); on a
page that stands still the same clips drop 0 to 10 (`docs/rounds/t578-lane-2026-11-22/`, section 2).

`flash-video-controls` (pause, resume, seek), `flash-video-slow` (the throttled and stalled download),
`flash-video-mediaelement` and `flash-video-flowplayer` pass in the three shells, the last but for Mojo's run below.

## Two failed runs, both Mojo, both a short clip's end

- `flash-video-flowplayer` (`kept/mojo-flash-video-flowplayer-18-flash-rate_.jpg`: "Play again" on the last frame): its
  second reading of the rate found the clip over, as in `docs/rounds/t578-lane-2026-11-22/` section 4.
- `flash-video-h264-mp4` (`kept/mojo-flash-video-h264-mp4-17-flash-rate_.jpg`: the page already says `Play.Stop
  t=10`): its one reading of the rate, 5 s long, in a clip of 10 s.

`rerun.sh` played both three times more in Mojo with the clock of every step (`mojo-again-1..3`): six passes, and the
margin they pass by is nothing. Flowplayer's second reading began 6 to 7 s after the script's first check and ended at
the clip's thirteenth or fourteenth second of fourteen; the MP4's reading began 4 to 5 s in and ended at the tenth or
eleventh second of ten. A step a second late, and the reading sees a still picture. Both scripts read earlier and
shorter now (Flowplayer's second reading 2 s, straight after the audio's check; the MP4's reading 3 s and first of
all), which leaves each some 3 s before its clip's end. `verify.sh`, twice in each shell with the clock (`fixed-1`,
`fixed-2`):

| | Enyo | Mochi | Mojo |
|---|---|---|---|
| Flowplayer, the second reading began at / read | 6 s, 7 s / 15.0, 15.0 a second | 6, 7 / 15.0, 15.0 | 7, 7 / 15.0, 14.5 |
| H.264 (MP4), the reading began at / read | (no run), 3 s / 23.0 | 1, 2 / 22.3, 26.3 | 3, 4 / 25.0, 22.0 |

Eleven of twelve pass, each reading whole inside its clip (the MP4 at 22 to 26 a second of its 30).

**The twelfth is not a verdict on the script, and is not explained**: Enyo's first MP4 run never came to its first
line. The runner's own record (`fixed-1/finger-report.md`): the card connected 20 s after its launch (3 s is usual),
the page's load was done at 80 s (6 to 9 s), no frame of the movie by 110 s, and the session's time ran out. The
whole card was slow, a minute before and after which the same shell ran as usual (Flowplayer before it, the second
round after it). Nothing of it was kept (the suite's daemon log is begun afresh by the next script). The device was
18 h up. If it comes again: `finger-run.py` should keep the daemon's log of a session that did not reach its end.
