# T-578: the videos on engine 0131, and the list update that stopped a movie (2026-11-23 evening to 2026-11-24)

The sixteen `flash-video-*` scripts in the three shells on the day's build (engine 0131, the pump that returns at each
plugin frame, the lane's copy with NEON), then T-578's open items one by one. What came out of it that was not looked
for: **the content blocker's list update held the daemon's main thread 5.5 to 7 s and stopped a playing movie for 8 to
12 s** (section 4). Every script named here is in this folder and says what it ran.

## 1. The sixteen scripts (`run.sh`, `finger-report.md`): 47 of 48 pass

The clips' rows are 2026-11-22's within their spread (`docs/rounds/t578-2026-11-22/`): the day's work on the frame's
way to the card (T-576) neither cost nor gave the videos anything that shows here.

| clip (authored) | Enyo | Mochi | Mojo |
|---|---|---|---|
| Spark 240 (24/s, 20 s) | dropped 34, 20.8/s | 42, 21.9 | 46, 22.2 |
| Spark 360 | 40, 20.8 | 30, 20.8 | 41, 21.0 |
| Spark 480 | 59, 19.3 | 81, 19.3 | 41, 20.6 |
| Spark 120 (12/s, 29.7 s) | 21, 12.2 | 9, 11.5 | 21, 10.8 |
| Spark 480, sheep (25/s, 8.8 s) | 89, 12.8 | 91, 14.0 | 91, 13.8 |
| H.264 240 (24/s, 20 s) | 87, 18.6 | 51, 17.0 | 47, 17.5 |
| H.264 360 | 41, 19.0 | 72, 18.3 | 32, 18.5 |
| H.264 480 | 78, 17.8 | 70, 13.0 | 55, 17.4 |
| H.264 (MP4) 360 (30/s, 10 s) | 29, 22.7 | 21, 22.7 | 22, 23.7 |
| VP6 alpha 430 (15/s, 14 s) | 24, 10.4 | 17, 14.7 | 17, 13.4 |
| VP6 176 (24/s, 151 s) | 22.7/s | 21.0 | 22.6 |
| VP6 272 (24/s, 86.8 s) | 22.8/s | 20.0 | 23.0 |

(the player's dropped frames at `Play.Stop`, the screen's content rate over the script's reading.) Every clip ends at
its length by the player's report and is drawn at its end; the audio stream was running at every reading.

**The one failure was the script's**: Mochi's `flash-video-mediaelement` read the rate of a still picture, the clip's
last frame (`kept/mochi-flash-video-mediaelement-13-flash-rate_.jpg`). `clock.sh` (the clock of every step, once in
each shell): the clip is ten seconds and starts by itself with the page, the runner's own steps before a script's
first line take four to ten of them, and the reading of 5 s began 3 to 4 s after that line. In all three shells the
clip ended inside the reading; in the failed run before it. The script now loads its page again itself and reads the
rate first, 3 s long. `verify.sh`, twice in each shell: 23.7, 23.7 and 14.0 a second, then 22.0, 28.3 and 29.0, each
reading whole inside the clip.

## 2. Two of the kit's open words, now measured (`verify.sh`, `verify2.sh`)

- **"The audio stream is open and running for each clip's whole length"** (R8): the watch began some 4 s into a clip.
  It begins at the stream's first reported second now (`audio-watch` straight after the first `video t=` line in the
  eleven scripts that watch). Running at every reading from there in every run of both scripts: 13 to 16 readings in
  the 20 s clips, 23 to 26 in the 29.7 s one, 10 to 15 in the 14 s one.
- **"A seek changes the reported time to the target within 2 s"** (R8): the check read the stream's time up to 4 s
  after the press. The test page stamps the seek itself now (`jihad-flash-instr.html`: `vseekms`, from the line that
  says the press asked for it to the stream's first report of a time at the target; `vseekt`, that time).
  `flash-video-controls` in the three shells, twice (`fixed2-1`, `fixed2-2`): **48, 542 and 946 ms, then 590, 390
  and 504 ms**, the time 40.3 to 41.0 s for a seek to 40. (The first form stamped the stream's `Seek.Notify`: it
  comes at once, 0 and 134 ms, and still carries the time before the seek, 17 and 23 s. And Enyo and Mojo ran the
  page of before out of their caches: the video scripts ask for it as `?v=2` now.)

## 3. VP6 alpha reads two ways from run to run (open)

The 15-a-second clip on the screen, every reading of the three days: 13.3 to 14.7 a second with a spacing p90 of 123
to 145 ms, or 7.8 to 11.9 with a p90 of 133 to 186 ms. Both in every shell (Enyo 10.4, 11.2, 9.0, 13.8, 12.6; Mochi
14.7, 11.3, 14.5, 11.7, 11.9; Mojo 13.4, 7.8, 14.1, 13.6, 13.3), two of the fifteen under the clip's bar of 9.8 (the
stock browser's own three runs: 9.0, 10.9, 11.6). Not the list update of section 4 (the clip is over before the
blocker's first look). `count.sh` (the daemon's count of the player's frames each quarter second, six plays) is
written for it; see section 7 for whether it ran.

## 4. The movie that stopped 8 s before its end: the content blocker's list update

`verify.sh` and `verify2.sh`, Mojo, `flash-video-controls` (the 87 s clip): in three runs of five the movie's last
report stood 7 to 9 s before its `Play.Stop`, and the movie's own count of its frames stopped with it
(`fixed2-2/kept/mojo-flash-video-controls-38-number_.jpg`). Never in Enyo or Mochi.

- `mojo-end.sh` (the script with the daemon's count of the player's frames each second and its ticks of 150 ms and
  more): the daemon took 23 frames a second, then 2, 2, 1, then **none for 6.7 s**, and one tick was **5985 ms in the
  engine's events, 2.9 s of it CPU** (5994 ms in the next run). The movie's calls into its page wait on that thread.
- `mojo-end2.sh` (the stall sampler on events of 0.8 s and more, `mojo-end/stall-*.txt`): the event is JavaScript
  (26 % compiled code, the string converter, `NativeDefineProperty`), and the log's next line after it is
  `blocker installed: heap purged`. It is `jihadContentBlocker.js`'s update: **Mojo's lists were four days and two
  hours old that evening** (`jihad.blocking.lastUpdate`), Enyo's and Mochi's eight hours, so only Mojo's daemon
  fetched and compiled them, 90 to 210 s after its start, and the suite puts each shell's prefs back after a run, so
  it did so in every Mojo run long enough.
- What the update did on the main thread: the compile in slices of 8000 lines (**200 to 600 ms each** on the device),
  then one event of **5.5 to 7 s**: the compile's finish, eight cache files written each with its flush to the flash,
  all of them read back, six indexes built, the sheet registered; then a full collection, one more second.

### The fix (`render/goanna/components/jihadContentBlocker.js`, `Main.cpp`, `EngineHost`)

- The compile takes its lines out of the text as it goes (no array of every line first) and runs in slices by the
  clock; its finish, the texts of the cache's files and the indexes' builds are loops in slices too (`drive`,
  `buildIndexSliced`, `runSteps`: a step an event).
- Every file of the update is written off the main thread (the copy and the safe stream's flush on the stream
  copier's thread), and only the sheet's file is waited for; the tables' indexes are built on the texts as their
  files are written, the lists are installed, and `meta.json`, taken away first, is written last when every other
  file is whole (a run cut short leaves no cache that reads as one).
- The full collection after an update waits for the last card to leave when a card is open.
- A downloaded list is held against the copy it would replace by size, not by reading and counting that copy
  (0.1 to 0.2 s).
- **The daemon says its pace** (`jihad-daemon-pace`: quiet, work, plugin; `Main.cpp`'s tick, `JihadNotifyPace`), and
  a slice is 250 ms in a quiet daemon, 12 ms beside work or a plugin, 40 ms for a first start's compile beside work
  that is no plugin's. Why it has to be told: the engine's events run from the daemon's tick, one slice a tick when
  nothing else is ready, and the quiet tick is 100 ms.

`blocker-cmp.js` (host, `node blocker-cmp.js <the file of before> <the file now> easylist.txt easyprivacy.txt`): the
sliced compile's result from the bundled lists is the old code's byte for byte (3.1 MB as JSON), as are the six
tables' indexes, the sliced texts and four edge cases.

### How it was reached, and what each step measured (`update/`, `update*.sh`)

The clip is the corpus's VP6 of 151 s on the instrumented page; `update/update-diag.test` brings the blocker's first
look to 50 s after the daemon's start (`jihad.blocking.firstLookSeconds`, a test's preference) and reads the movie's
longest wait between two of its reports (`vreportgap`: one a second when nothing holds it; 1.0 to 1.2 s in a run
with no update).

| the blocker | the movie's longest wait | the update's compile, then its cache | what was left |
|---|---|---|---|
| as it was (`mojo-end*`, the 87 s clip) | 8.5 to 12 s | slices of 200 to 600 ms, then one event of 5.5 to 7 s | |
| slices of 12 ms, a file an event (`update2.sh`) | 3.2, 2.8 s | | each file's flush 0.4 to 0.8 s on the main thread; a tick of 1.9 s |
| the files written off the thread (`update3.sh`) | 2.1 s | | the finish 1.8 s, the texts of `paths.kv` and `hosts.txt` 0.55 and 0.6 s as plain loops |
| those loops in slices (`update4.sh`) | **1.17, 1.16 s** | 19 to 21 s in 370 slices, 12 to 13 s | with no cache and nothing else going on: 46 s and 27 s (`blocking2.sh`) |
| a slice's length by the slices' own spacing (`update5.sh`) | 1.6, 2.2 s | 11 to 12 s, 7 s | long slices beside the movie: the guess was wrong there |
| by the daemon's word, quiet or not (`update6.sh`) | 1.28, 1.18 s | 19 to 20 s, 13 to 17 s; in a quiet daemon 8.1 s, 5.5 s | no cache, beside the first page's load: 15.5 s, 4.4 s (`cold.sh`) |
| three words, 40 ms for a first compile (`update7.sh`) | **1.55, 1.42 s** | 17 to 19 s, 11 s; quiet 8.1 s, 5.8 s | no cache, beside the first page's load: 12.9 s, 4.7 s |

In the last form no event of an update is longer than 0.66 s (the install: the sheet's registration and the prefs'
save). (Five of the first ten `update-diag` runs read too early and saw no update: the script waited for the text
`video t=13`, which the clip's thirteenth second gives as well as its hundred and thirtieth. It waits for the
blocker's own last line now.)

### Does it still block (`blocking*.sh`, `cold.sh`, the suite's new `blocking-rules.test`)

`blocking-rules.test` (new in the suite, `needs: internet`): the test page's listed host, typed rule, path rule and
script each refused by the daemon's own line, the page's own image loaded.

- From the cache, the three shells: every rule's line in each of `cached`, `cached2`, `cached3`, and the whole script
  passes in `cached4` and `cached5` (the first forms read the page's own image out of a text the tool cuts short;
  the row has an id now).
- A compile with no cache (Mojo, `meta.json` taken away): `cold` (the slices of 12 ms: the four rules refused after
  the compile's 46 s) and `cold3` (refused after it); in `cold4` and `cold5` the script's page loaded before the
  lists were in place, 20 and 18 s after the card, and nothing of it was refused, which is what the kit says of a
  first page; `cached4` and `cached5` in Mojo then ran from the caches those compiles wrote.

## 5. The clips' bars on five runs of the stock browser (`stock.sh`, `bars.py`)

The bars rested on three runs of 2026-11-18 whose spread is wide (`docs/rounds/t578-2026-11-17/`). Two more
(`stock-run4`, `stock-run5`, `video-round.py` in the stock browser) make five; a clip's bar is 90 % of the lower of its
authored rate and the median of the five (R3). Seven of the suite's scripts carry a new figure.

| clip | authored | the stock browser's runs | median | bar | the script's bar now |
|---|---|---|---|---|---|
| gen-spark-240 | 24 | 10.9, 11.5, 16.8, 13.9, 15.8 | 13.9 | 12.5 | 12.5 |
| gen-spark-360 | 24 | 16.1, 12.4, 14.2, 11.4, 16.8 | 14.2 | 12.8 | 12.8 |
| gen-spark-480 | 24 | 16.0, 12.8, 9.2, 14.7, 13.0 | 13.0 | 11.7 | 11.7 |
| gen-h264-240 | 24 | 9.5, 12.5, 13.1, 16.2, 14.3 | 13.1 | 11.8 | 11.8 |
| gen-h264-360 | 24 | 15.0, 14.9, 13.0, 15.1, 13.7 | 14.9 | 13.4 | 13.4 |
| gen-h264-480 | 24 | 13.1, 7.9, 10.3, 9.3, 10.7 | 10.3 | 9.3 | 9.3 |
| mrandmrs-vp6 | 24 | 15.9, 6.5, 12.2, 7.8, 9.7 | 9.7 | 8.7 | 8.7 |
| harrypotter-vp6 | 24 | 7.9, 9.1, 7.0, 8.1, 10.0 | 8.1 | 7.3 | 7.3 |
| i004-vp6a | 15 | 9.0, 10.9, 11.6, 10.7, 10.9 | 10.9 | 9.8 | 9.8 |
| zelda-spark | 12 | 7.1, 8.5, 9.6, 8.7, 8.9 | 8.7 | 7.8 | 7.8 |
| sheep-spark | 25 | 9.0, 3.5, 7.7, 4.2, 8.8 | 7.7 | 6.9 | 6.9 |
| bbb-h264-360 | 30 | 6.5, 10.5, 8.3, 12.7, 9.7 | 9.7 | 8.7 | 8.7 |

(before: 10.3, 12.8, 11.5, 11.2, 13.4, 9.3, 11.0, 7.1, 9.8, 7.7, 6.9, 7.5, in the table's order.) The stock browser's
own spread stays wide (VP6 176: 6.5 to 15.9 a second; its longest wait between two frames up to 1.9 s in these two
runs), and every reading of section 1 is over its clip's new bar: the 24-a-second clips by a half and more.

## 6. What is in the tree from this round

`jihadContentBlocker.js`, `Main.cpp`, `EngineHost.{h,cpp}` (section 4); `jihad-flash-instr.html` (`vseekms`,
`vseekt`, `vreportgap`, `vreportgapat`, the `vend` line's "ms before"); `jihad-blocking.html` (the own image's row has
an id); the suite's `flash-video-*` scripts (the audio watch from the first second, `?v=2`, MediaElement's own load,
the seek's checks) and `blocking-rules.test`.
