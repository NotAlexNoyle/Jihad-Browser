# T-578: why a video dropped frames on the instrumented page (2026-11-22, Enyo, engine 0129)

R8's table (`docs/rounds/t578-2026-11-17/README.md`) had H.264 dropping 70 to 150 frames of 480 here and none in the
stock browser, "a defect, open, three causes ruled out". The lead of 2026-11-21: the instrumented player's page
writes the player's report lines as they come, each a change of the page's beside the movie, and the plugin lane
(`BrowserPageGoanna::pluginLaneFrame`: the player's frames straight into the card's slot) shuts at each.

## 1. The lane's reading on a video page

`lane.sh` is `game-round.py`'s `LANE` line for the suite's daemon log; `run.sh` runs one of the suite's scripts and
reads it. Six runs of `flash-video-spark-360` (`s1`..`s6`): the lane opened 28 to 31 times in a 20 s clip and shut 26
to 30 times for "the page changed (a composite asked)"; **198 to 220 of some 440 frames went by the lane.** After
each shut it waited half a second before it tried again (`pluginLaneClose`), so on this page it was shut more than
open, and the frames between went the compositor's way, which holds the player at two frames in flight.

## 2. The page still, the same clips (`before/`, the daemon of `1d986388`)

`jihad-flash-instr.html?quiet=1` applies the report lines only when the stream's `Play.Stop` has come: nothing of the
page changes while the clip plays. `suite/diag-<clip>-loud|quiet.test`, `diag.sh`, two runs each:

| clip | the page | dropped frames (the player's count, of 480) | shown on the screen | frames by the lane |
|---|---|---|---|---|
| H.264, 360 rows | as the suite has it | 44, 56 | 14.8, 15.0 a second | 252 of 522, 239 of 500 |
| | still | **5, 0** | **23.0, 22.1** | 817 of 1033, 795 of 1006 |
| Spark, 360 rows | as the suite has it | 43, 56 | 19.6, 20.5 | 213 of 442, 219 of 432 |
| | still | **7, 6** | **23.5, 23.5** | 484 of 503, 494 of 521 |
| H.264, 480 rows | as the suite has it | 72, 81 | 13.6, 14.6 | 202 of 391, 189 of 404 |
| | still | **4, 10** | **21.6, 22.9** | 689 of 799, 692 of 762 |

**The clips are authored at 24 a second. On a page that stands still this browser shows 22 to 23.5 of them and the
player drops next to nothing, H.264 and Spark alike.** The dropped frames of R8's table were the test page's own
changes, not the codec and not the decoder. (The stock browser's three runs drop none at 360 rows on the same
changing page, and up to 4 a second at 240 and 480 rows: a change of the page's costs it little or nothing.)

## 3. The lane opens again at once after a change of the page's

`pluginLaneClose`: after "the page changed" the lane waits only for the one frame of the normal path that shows the
change, as after its own beat, when it had lasted 150 ms; while each lane is shut again as soon as it opens (a script
that changes the page at every frame beside a movie) the wait doubles, 60 ms up to the half second it always was.
`JIHAD_PLUGIN_LANE_RETRY_MS` fixes the wait, for a measurement: `suite/diag-<clip>-old.test` runs the same loud page
with the old half second (the suite's new `env:` header line). The same daemon, two runs each (`first-wait/diag.log`):

| clip, the page as the suite has it | the wait | dropped | shown | by the lane |
|---|---|---|---|---|
| H.264, 360 rows | half a second | 54, 59 | 14.5, 15.4 a second | 255 of 486, 248 of 488 |
| | **new** | **37, 36** | **19.1, 19.3** | 460 of 639, 495 of 667 |
| Spark, 360 rows | half a second | 58, 51 | 18.8, 19.5 | 206 of 427, 221 of 444 |
| | **new** | **46, 46** | **21.6, 20.1** | 379 of 428, 386 of 452 |
| H.264, 480 rows | half a second | 69, 56 | 15.9, 13.6 | 239 of 428, 220 of 427 |
| | **new** | **54, 46** | **17.6, 18.9** | 402 of 504, 489 of 582 |

A quarter more of an H.264 clip's frames reach the screen on a page that keeps changing. What is left is about one
frame a change (some 35 changes in a clip: the lane's sessions carry 2 to 34 frames, `first-wait/diag-enyo-diag-h264-360-loud-1.txt`):
the one frame of the normal path that shows the change, during which the player waits. A change of the page's that
costs the video nothing, as in the stock browser, needs the page's frame composed while the lane goes on: an
optimisation, not done.

## 4. Two scripts' failures on the way, neither the browser's

- **`flash-video-flowplayer` failed in two runs of three** (`r-`, `r2-`): its second reading of the rate found a still
  picture, "Play again" on the kept frame. The clip is 14.0 s and plays from the page's load; the plugin has its place
  3 to 4 s into it (`suite/diag-flow-start.test`, four runs: the video is on the screen at 15 a second from the first
  reading on, for 10 to 11 s), and the script's checks took 11 s from there (`finger-run.py --clock`, new: the second
  each step began; `r3/`). Its first reading is now 3 s, not 5; nine runs in the three shells pass
  (`docs/rounds/t576-0129-2026-11-22/drag/`).
- **`flash-video-spark-360` failed once**, the first Spark clip after an H.264 one (`r-enyo-flash-video-spark-360`): 2
  pictures in 10 s on the screen while the player drew 5.5 frames a second, as an idle player does. Eight runs since
  pass (`r2-`, `r3/`, `s1`..`s6`: 13.6 a second and more). The log of that run was not kept (the lane reader read the wrong log then): not
  explained, the same shape as R8's "first clip after a restart drew late".

## 5. The look: a whole frame soon after such a lane opens (the review of 2026-11-22, F-001)

A lane that opens straight after a change of the page's is blind to whatever followed that change, so it has a short
first beat, the look: one whole frame of the normal path, then the lane again. `JIHAD_PLUGIN_LANE_LOOK_MS` is its
time (0: none). The same loud pages, two runs each, by turns in one session (`diag-enyo-*`,
`docs/rounds/review-2026-11-22/verify2/lane-diag.log`; `suite/diag-<clip>-look300.test` and `-nolook.test`):

| clip | the look | dropped | shown | by the lane |
|---|---|---|---|---|
| H.264, 360 rows | none | 23, 33 | 16.6, 17.8 a second | 531 of 699, 510 of 686 |
| | a third of a second | 49, 56 | 16.2, 12.2 | 399 of 561, 314 of 525 |
| | **0.8 s (the default)** | 31, 28 | **17.5, 18.6** | 512 of 676, 536 of 689 |
| Spark, 360 rows | none | 50, 57 | 21.7, 20.3 | 372 of 434, 360 of 423 |
| | a third of a second | 59, 42 | 21.6, 20.9 | 330 of 424, 340 of 429 |
| | **0.8 s** | 56, 44 | **22.0, 20.2** | 362 of 434, 357 of 435 |

At a third of a second the look came just before each change of a page that changes three times a second (21 to 24
closes "the time is up" in ten seconds, each a frame of the normal path the player waits for) and cost the H.264 clip
up to a third of its frames (`look-300/`, the first reading: 15.6 and 17.5). At 0.8 s the page's next change comes
first and shuts the lane by itself: the loud pages read as with no look at all, and a page that changes once and
then rests still has its whole frame within the second. The default is 0.8 s.
