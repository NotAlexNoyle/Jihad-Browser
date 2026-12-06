# T-695, 2026-12-05: the device's AVC decoder asked the brief's questions (experiment 0)

`brief.md` is the research (design B: a small decoder module of our own on the device's OpenMAX core, before FFmpeg).
Its first experiment was to settle what the module must do with the pictures and whether the design holds. Both
rounds ran the probe (`tools/device/omx-probe`) as the daemon runs, under its loader and libraries, in process.

## `probe.sh` (8:00 PM): is linear NV12 to be had?

No. `SetParameter(OMX_IndexParamVideoPortFormat, 0x15)` answers 0x80001019 ("Set output format failed" on the
library's own line), and the pictures stay tiled: the buffers are the tile layout's size (368640 B at 640x360, 663552
at 854x480) and a dump read as tiles is exact (below). The port's definition then REPORTS colour format 0x15 all the
same: the definition's format is not to be believed after the ask. So the module never asks, and always un-tiles.

## `probe2.sh` (8:21 PM): profiles, 720 rows, the order out, the picture, the copy, a flush, two decoders

| asked | answer |
|---|---|
| main profile with B pictures, 640x360 | 900 of 900 pictures, 78.7 a second, 16 % of a core |
| high profile, 854x480 | 900 of 900, 102.6 a second, 29 % |
| high profile, 1280x720 | 900 of 900, 47.4 a second with every picture copied out (63 % of a core, the copy 12.1 ms a picture); 10 buffers of 1433600 B (14.3 MB) |
| the order out (each unit given its own presentation time, B pictures) | display order, each picture with its own time: 0 of 900 before the one ahead of it, in the three clips. No reorder queue |
| the picture against FFmpeg's (`tools/host/omx-picture-compare.py`) | EXACT (no sample differs) at 640x360 main (pictures 1, 100, 450), 854x480 high, 1280x720 high; the layout: 64x32 tiles in the Z order, luma then chroma, each plane to 8192 B; chroma CbCr; offset 0, the whole buffer filled |
| a copy out of the decoder's buffers | 118 to 184 MB/s: 2.0 ms a picture at 360 rows, 12.1 ms at 720 (so an un-tile that reads each byte once costs about that: 6 % of a core at 360 rows and 30 pictures a second, some 36 % at 720) |
| a flush in mid-stream (OMX_CommandFlush, both ports), then on from the next key picture with the headers again | done in 12 ms, every buffer back; the first picture 46 ms after the flush was sent; 400 pictures after it, no error |
| two decoders at once (360 rows, then 480 two seconds in) | both decode to their ends (900 and 900; 71 and 75 a second) |
| the first picture after the first unit goes in | 38 to 172 ms (after the 0.4 s to Executing) |
| the kernel's arena | never lost; memory free 200 MB before and 196 MB after |

`dumps/*.png` are the dumped pictures un-tiled by the host tool, to be looked at (the raw dumps are not kept in the
repository: `probe2.sh` makes them again).

## What it settles for the module

- B holds: 720 rows of the high profile decode in process, and the un-tile is a copy's cost (under 10 ms at 480 rows).
- Always the tile layout, the geometry from the stream's own size; chroma CbCr.
- Pictures go on as they come out (display order, their own times); the last one carries data and the end flag.
- A seek is a flush (12 ms), not a new component (0.4 s): the reopen is the fallback when a flush does not finish.
- Two components can be open at once on this device, so "held by another" is not what a second video would meet;
  the kit's "one in hardware, the other in software" is the module's own rule to keep (its single-holder token),
  and T-696's "Flash video after" has room: Flash and the page could even decode together.
- Still open for the device: what the calls answer when the arena is dead (cannot be provoked), the daemon's own
  user at /dev/msm_vidc_dec (the probe ran as root; Flash's child of the daemon opens it, so probably), a change of
  size in mid-stream, and the cost of the un-tile itself against the plain copy.

## The module's first run on the device (`hw1.sh`, 2026-12-06, 1:35 AM): it opens, a picture comes, the daemon dies

Engine 0145 with `media.jihad-omx.enabled` true, Enyo, the four clips each in hardware and in software
(`suite/`, `hw1.log`, `hw1/`).

| | 360 base | 360 main | 480 high | 720 high |
|---|---|---|---|---|
| the self test (layout, un-tile, NEON against the plain loop) | ok, 145 ms | ok, 121 ms | ok | ok |
| the open to Executing (budget 1300 ms) | 494 ms | 479 ms | 503 ms | 516 ms |
| the port before the stream is known, and after | 18 buffers of 368640 B, 640x368; then 9 | 18; then 10 | 18 of 663552 B; then 10 | 11 of 1433600 B; then 10 |
| the first picture | filled 368640 of 368640 B, time 0, its sample known | the same | 663552 B | 1433600 B |
| then | SIGSEGV | SIGSEGV | SIGSEGV | SIGSEGV |
| the software run of the same clip | pass | pass | pass | pass |

The daemon's own user opens `/dev/msm_vidc_dec` (the README's open point above: settled), the component runs as
the probe's did, and the daemon died four times in mid-decode without the kernel's arena being lost: the kernel
released the client each time (`vid_dec_release`, "arena lost: 0") and the next run opened in the same half second.

**The crash** (the same stack and the same kind of address each time, `hw1/crash-*.txt`): the compositor's
`BufferTextureHost::Upload` reading the Cb plane past the end of the texture's shared memory. The module asked the
image "are you a shared texture?" (`AsSharedPlanarYCbCrImage()`) before writing a picture straight into its buffer,
and the engine's `SharedPlanarYCbCrImage` never overrode that question: every image answered no, the daemon's images
ARE shared textures, and `SharedPlanarYCbCrImage::AdoptData()` takes its plane offsets from `GetBuffer()`, which
returns null in that class ("this should never be used"), so the descriptor's offsets were the planes' absolute
addresses. Nothing upstream calls that pair of functions. Fixed in the engine: the class answers the question
(`gfx/layers/ipc/SharedPlanarYCbCrImage.h`), so the module takes its two-copy way (a scratch buffer, then the
engine's own `CopyData`) for shared textures. One copy into a shared texture (the tiles cut to the texture's own
strides) is an optimisation for later: at 720 rows the second copy is some 2 to 3 ms of a picture's 12.

## The second run (`hw2.sh`, 2:45 AM): the same pictures as software, at every size

Engine 0146 (the shared image answers what it is). Enyo, the four clips, three captures each after a seek and the
play to the end (`hw2.log`, `hw2/`):

- **The picture**: all twelve captures (360 base, 360 main, 480 high, 720 high; 3.3 s, 14.967 s, 25 s) are the
  software run's to the number: the canvas sums differ by 0 parts in a million, the 8x8 grids by 0 of 255
  (`hw-compare.py`). No tile, stripe or green edge can hide in that.
- The open took 454 to 676 ms; a seek's flush 0 to 7 ms (the OMX flush, the buffers given back: fourteen of them, none
  fell back to a reopen); the close 521 to 626 ms, `OMX_FreeHandle` 0; "errno 9" from the vendor's library: none; the
  kernel's arena not lost.
- Pictures go "through a scratch buffer and the image's CopyData" (two copies), as meant for a shared texture.
- Every hardware script is marked "fail" by its own log wait: `wait line '[jihad-omx] open: executing'` is a grep
  pattern and the brackets a set. The line is there in each run (`hw2-hw-*-omx.txt`); the pattern is corrected.
- The page's frame counts over these runs (seeks in them, so not a rate): 360 main 506 with 40 dropped in hardware,
  292 with 180 in software; 720 high 515 with 359 dropped in hardware, 292 with 246 in software. A straight play is
  measured next (`suite2/*-play-*`, `hw3.sh`).

## The third run (`hw3.sh`, 5:30 to 6:10 AM): Media Source, a change of size, a straight play, the sound

Engine 0146, Enyo, the first suite again and `suite2`, each script in hardware and in software (`hw3.log`, `hw3/`).

- **The picture, 19 captures**: the software run's to the number in every one (the first suite's twelve again;
  through Media Source Extensions at 3.3, 14.967 and 25 s; and across a change of size in one source buffer, 640x360
  main profile to 10 s then 854x480 high profile: 3.3 s and 8.5 s at 640x360, 14.967 s at 854x480; the last picture
  after a seek to 26 s). The module is made anew at the change (`create: 854x480`), the page told `resize`.
- 18 opens (417 to 606 ms), 28 OMX flushes, none failed, nothing "not taken"; the arena not lost.
- **A straight play, 30 s at 30 pictures a second** (the page's own count, `getVideoPlaybackQuality`):

  | clip | hardware: dropped of shown | software |
  |---|---|---|
  | 640x360 main | 40 of 899 (4.4 %) | 109 of 898 (12 %) |
  | 854x480 high | 139 of 900 (15 %) | 632 of 900 (70 %) |
  | 1280x720 high | 633 of 902 (70 %) | 798 of 905 (88 %) |

  The decoder itself does 103 pictures a second at 480 rows (the probe): what drops 15 % there is after it (two
  copies of a picture, its upload as three textures, the page's frame to the card). R2's bar is under 5 % at 480
  rows: the next thing to measure is where a 480-row picture's 33 ms go.
- **The first picture** comes 0.2 to 1.5 s later in hardware than in software in these runs (1.3 to 2.5 s after the
  page's start against 0.9 to 1.6): the open's half second and more. R2 asks "no longer than before".
- **The sound against the picture** (`*-sync`: the sync clip in a `<video>` with sound; 13 events paired): the sound
  is heard BEFORE its picture, 111 ms at the median in hardware (70 to 230) and 109 in software (to 162). Not the
  decoder's: every `<video>`'s pictures reach the screen some 110 ms after the sink's clock shows them (the
  compositor, the card, the system's compositor). The kit's bar is 100 ms either way. The engine's video sink gets a
  lead for it (`media.jihad.video-lead-ms`, VideoSink.cpp), set by the platform's prefs and measured next.
- **A pause, a resume, seeks, timed by the page** (`*-steps`): the pause 12 ms, the resume 352 ms in hardware (4 and
  420 in software); the first seek 1128 ms in hardware and 1194 in software ("a new frame painted with the time
  moving" after `seeked`). The script's waits for a second of the clock between its steps missed it and the clip
  ran out under the later seeks, in both runs: rewritten with no wait between the steps.
- The hardware scripts' "fail" on their log wait was the verb: `wait line` reads what came after the last mark,
  `wait log` the whole log. Corrected in the three suites.

## T-696 on the device (`hw4.sh`, 6:20 to 6:38 AM): software by itself, the give-back, two videos

The engine with T-696's change and its review's fixes (`review-t696-2026-12-06.md`), Enyo, `suite3` and four scripts
of the earlier suites as a regression (`hw4.log`, `hw4/`).

| script | result | what the log and the page say |
|---|---|---|
| `fb-open-fail` (the open made to fail) | pass | software 8 ms after the hardware was asked for; the clock's longest stand-still 2 ms; no error to the page; "no hardware decoding for the next 2000 ms" |
| `fb-open-hang` (the open stays 5 s in OMX_GetHandle) | pass | given up at 1500 ms, software plays (stand-still 90 ms once playing; the first picture 2.4 s after the page's start); the stuck open ends by itself at 5.2 s and is closed |
| `fb-error` (the component's error after 100 pictures) | pass | software goes on, the clock's longest stand-still 60 ms. But the close, "freed as it was", stayed 13.0 s inside OMX_FreeHandle (the watcher gave the worker up at 1.58 s and answered the reader) |
| `fb-no-picture` (pictures thrown away after 100) | pass | failed by the rule at 2004 ms, software on; stand-still 94 ms; the close 3 ms |
| `gb-pause` | pass | "give back: the video is paused" 4 s after the pause, the close 21 ms; the resume 1504 ms ("slow": a new open, 708 ms, and the seek's decode); the capture after it right |
| `gb-behind` (the card behind another app) | **fail** | "give back: the video plays in a page that is not shown", then the close stayed 9.19 s inside OMX_FreeHandle (the kernel: STOP_DONE, nothing for 9.17 s, the driver's release). Back in front within that time the video was "not taken: the hardware decoder is held" and went on in software |
| `two-videos` | pass | the first in hardware, the second "not taken: the hardware decoder is held, software plays this video", both clocks moving |
| `hw-360-main`, `hw-720-high`, `hw-mse-switch` | pass | as hw3 (the first two with their log wait corrected) |
| `hw-steps` (rewritten) | pass | the pause 10 ms, the resume 96 ms, three seeks 1048, 1132 and 720 ms |

So criterion 5 (software by itself, no error) holds in the four cases; 7 (two videos) holds; 6 holds for a pause and
fails behind another card on the close's time. Why OMX_FreeHandle takes 20 ms, half a second or nine to thirteen
seconds is not known yet: `hw5.sh` reads what each thread of the daemon waits on during it.

## The descriptor fix and the lead on the device (`hw5.sh`, `hw6.sh`, 6:40 to 7:22 AM)

**Why OMX_FreeHandle stood 9 to 13 s** (`hw5`: every task of the daemon's name, state and kernel wait channel read
through the close, three runs behind another card, one at a pause): 10.6, 11.1 and 13.1 s behind a card, 23 and 29
ms at a pause. During it one "JihadOmx" thread waits on a futex (the worker, in the library's join) and one in
`pipe_wait`: the vendor library's message thread, still reading its pipe after the library closed it. The daemon
forks a script while a page's sound plays (the level's subscriber, `jihadExecScript`); the script inherited the
write end of that pipe, so the thread saw no end until the script was replaced. A pause stops the sound and the
script first: 23 ms. A clip's end: half a second (hw2, hw3). Fixed in the daemon: its children close every
descriptor above the standard three (bb3cc746).

**`hw6`, the daemon with it and the engine with the sink's lead:**

| script | result | |
|---|---|---|
| `gb-behind`, twice | pass, pass | the close 16 and 16 ms (and 34, 19 at the clip's end); back in front the video takes the hardware again; the clock's longest stand-still 1072 and 954 ms |
| `fb-error` | "fail" by the script | the close 29 ms where it was 13 s; the reader told 29 ms after the error, the clip played to its end (898 frames, the stand-still 68 ms). The script's wait for one second of the clock missed it: the fallback scripts play to "ended" now |
| `gb-pause` | pass | the resume 828 ms (1504 in hw4) |
| `two-videos`, `hw-play-360-main` | pass | 40 of 899 dropped, as hw3 |
| the sync clip, lead 110 ms | pass, pass | hardware: the sound 9.5 ms after its picture at the median (-56 to 25); software: 1.0 (-57 to 32) |
| the sync clip, no lead | fail | hardware -103 (-157 to -75) |

The lead is engine patch 0148 and 125 ms in the platform's prefs. T-696 is engine patch 0147.

## Where a 480-row picture's 33 ms go (`hw7.sh`, 7:50 AM)

A straight play in hardware on Enyo with the daemon's own GPU lines kept (`hw7-*-gpu.txt.gz`): 480 rows 147 of 900
dropped, 360 rows 29, 720 rows 502. The lines of a frame, 480 rows:

    compositor thread: band frame 100: rows 155..367 ... compose 4.6 ms, shift 0.0 ms, read 28.0 ms ... all 33.1 ms
    glFinish 0.0 ms, glReadPixels 301 rows 22.0 ms, CPU swizzle+flip 1.6 ms
    upload totals: GL 400 uploads, 1.46 ms each
    cpu bands: 120 band frames, 0 composed on the CPU (0 could be); not: scaled 120 ...

Every frame of a video is composed on the GPU and read back: 33 to 37 ms a band frame on the compositor thread (the
read alone 10 to 41 ms for 212 to 301 rows of 768), where a 30-a-second video has 33. The decoder is not the limit
(103 pictures a second at 480 rows); the readback is, for hardware and software alike. The engine's CPU band
compositor (T-505: `JihadCpuBands`, CompositorBridgeParent.cpp) composes a band of simple layers with no GPU and no
readback, and takes none of these because a video is an image layer it does not know (and this page's tiles are
scaled by the page's zoom, 0.78). T-697's first lever: a video leaf there (planar YCbCr scaled and converted by
libyuv into the band), being built behind a switch.

## Mochi and Mojo for the first time, and the page (`hw8.sh`, 7:56 to 8:50 AM)

The engine with T-696 (0147) and the sink's lead at 125 ms by the platform's prefs (0148), pushed to the three shells.

- **Mochi and Mojo pass what Enyo passed:** the pictures (360 main) against software, Media Source with the change of
  size (each part's first seek 786 to 864 ms), the steps (pause 4 to 82 ms, resume 112 and 128, seeks 1058 to 1112 and
  764 to 766), the sound against the picture with the lead (Mochi median 30 ms after, latest 60; Mojo median 6,
  latest 58; Enyo median 23, latest 50: the bar is 100), the give-back behind a card (the close 27 and 29 ms; Enyo's
  9 to 13 s before bb3cc746), two videos, a failed open (software 2 to 11 ms after). Enyo's four fallbacks pass,
  played to their ends (the longest stand-still of the clock 106 to 114 ms).
- **Mochi's give-back at a pause failed once:** the resume reopened the decoder (418 ms) and the reader fed it the
  rest of the clip from its key picture at 4.0 s, 780 pictures to the end of the stream in some seconds, while the
  page's clock did not reach 8 s in 15. Enyo (three runs) and Mojo resumed and played on. Played again with the media
  state machine's and the reader's own log (`suite6/gb-pause-log`, hw10).
- **The page** (`suite4`): its frames came out half painted with either decoder (white where the page's dark
  background is, the video's box black or empty), so they say nothing of the hardware's picture, which a plain page
  shows right (hw2's frames during play). Split into one part at a time (`suite5`, hw9). And **full screen never
  came**: `full-screen-api.enabled` is false in the engine's defaults, and the window of this embedding (a content
  docshell with no chrome above it) refused every element's request besides. Being built: the engine finishes a
  page's full screen inside the card's view, the daemon tells the card (`page-fullscreen`), the shells hide their
  bars, and the card's back gesture leaves it.

## The video as a part of its page, one part at a time (`hw9.sh`, 9:27 AM)

`suite5` on Enyo, each part in hardware and in software, the paused picture's frame kept from the screen:

- a label and a caption laid over the video: drawn over it, the two decoders' frames the same (0.3 of 255);
- rounded corners by CSS: the video clipped to them, the same in both (0.5);
- a tall page: at rest and scrolled the same (0.6); zoomed by a pinch and turned to a landscape the video zooms and
  turns with the page in both (the frames differ only in where the gestures left the page);
- **a turn of three degrees by CSS: the video is not drawn at all, in hardware and in software alike** (the page's
  text stands where it was, nothing where the video is). A renderer fault, not the decoder's: T-718.

So R1's "part of the page as before" holds but for a rotated video (and suite4's half-painted frames were the
rotation's). Full screen is on the device next (hw11).

## Mochi's resume after the give-back, three more times (`hw10.sh`, 9:41 AM)

Three runs pass: the decoder given back 4 s after the pause, taken again at play, the clock on. The stall of hw8 (the
reader fed the rest of the clip while the clock stood) did not come again: one run in nine resumes over the three
shells. The media state machine's log asked for (MOZ_LOG) did not appear in the daemon's log, so that run's cause is
not read; it stays open, to be looked at if it comes again. **Each resume took 1.2 to 1.4 s** (the page's own timing:
from play() to a new frame with the clock moving), against R1's "within a second": a new open (0.4 to 0.9 s) and the
decode from the key picture before the position. The kit's criteria meet here: the decoder given back within five
seconds of a pause, and a resume within a second. Levers: show the key picture at once on a resume after the
give-back (a fast seek, the picture a moment back) and decode on; or keep the decoder through a pause until another
video asks for it (against the "within five seconds" of the kit).

## Full screen, and the CPU's video leaf (`hw11.sh`, 9:46 to 10:47 AM)

Engines 0149 (a page's full screen in the card's view) and 0150 (the CPU band compositor's video leaf, behind
`JIHAD_GPU_CPU_VIDEO`), the daemon telling the card `page-fullscreen`, the shells hiding their bars; pushed whole, each
shell's card JS proven reloaded.

**Full screen** (`suite7`, hardware and software, the three shells): the video's button fills the whole card with it
(the window 768x1024: the shell's bars and the system's status bar gone, the shell's log "page full screen on ... bars
hidden, system full screen on"), it plays on, a turn to a landscape fills 1024x768 with it, and the page's 0.78 zoom
does not crop it (the review's F1 for this page). Leaving it: the page's own exit (as a player's button calls it) left
it in every shell ("page full screen off ... bars back"); the emulated keyboard's Escape did not (webOS takes Escape
for its Back, and the TouchPad has no gesture area: the shells' back handler is reached by a Back the TouchPad lacks).
Mojo passed all three scripts; Enyo's and Mochi's runs failed on that Escape step and on the 30 s clip ending under
the long scripts (looped now: `?loop=1`). A person on a TouchPad leaves by the page's control.

**The video leaf** (Enyo, each clip once with the leaf and once without):

| clip | dropped, the GPU's way | dropped, the CPU's way | band frames in 30 s (GPU / CPU) |
|---|---|---|---|
| 640x360 hardware | 52 of 899 | 36 | 700 / 840 |
| 854x480 hardware | 161 of 900 | 167 | 620 / 720 |
| 1280x720 hardware | 452 of 901 | 325 | 420 / 540 |
| 854x480 software | 696 of 898 | 499 | 300 / 420 |

Every band frame went the CPU's way with the switch (700 of 700), its draw 19 to 23 ms where the GPU's was 33 to 37,
and the paused picture on the screen the GPU's within 1 of 255 (`hw-shot-*`: 3.5 to 4.2 % of blocks over 8 levels,
the chroma at the test pattern's sharp edges). More frames reach the card at 360 and 720 rows and in software, but not
at 480 rows: this page stands at zoom 0.78, so the CPU also scales the page's tiles under the video in every band
frame, and the band frames still come at some 24 a second. What sets that pace is read next from the frame
pipeline's own lines (`hw13`).

## What paces a video's frames, and what drops them (an analysis of hw7 and hw11, noon)

Read from the daemon's own lines and the code (an analysis by a subagent, its scripts in the scratchpad):

- **The pace is two steps one after the other.** Only one band job is ever in flight: the main thread posts the next
  job only after its tick has polled and published the last (`gpuRestart` after `msgPainted`; a band frame reads inside
  the compositor's task, so the "composed, being read" state that would start a second job never comes). The period is
  the job plus the main thread's turnaround: at 480 rows 48 ms by the GPU's way (job 33, turnaround about 15) and 41.7
  by the CPU's (job 21, turnaround about 20); at 360 rows 43 and 36. So a faster composite alone barely moves the rate.
  The express lane (a frame published while the main thread is away 40 ms or more) came 12 times in 30 s: not the pace.
- **What the page counts as dropped** (getVideoPlaybackQuality) is the video sink's late discards and the state
  machine's skips to the next key picture (when decoded video falls 60 ms behind the clock); pictures the compositor
  replaces before compositing them are not counted. At 480 rows one skip in the first seconds (an OMX flush beside the
  main thread's long pumps) was some 80 of the 147 dropped; the sink's late discards about 67.
- Levers, in order: (1) for the hardware decoder, skip to a key picture only when video is far behind (built:
  `media.jihad-omx.skip-behind-ms`, 400, engine pending; it decodes three times faster than real time); (2) overlap the
  turnaround with the next composite (the express lane's takeover on a job done, or a second band job), on the CPU's
  way, which would bring the period to the larger of the two, 30 a second at 480 rows; (3) shorten the turnaround
  (the main thread is the one frame thread not boosted). The timeline lines (`JIHAD_GPU_TIMELINE=1`,
  `JIHAD_TICK_LONG_MS=8`) would settle whether the turnaround is work or a wait for a core.

## Which elements a CSS rotation breaks (`hw12.sh`, noon)

`jihad-rotate.html`, each element beside its twin turned three degrees, Enyo, hardware and software: the colour box
and the image are drawn turned and right; **the canvas and the video collapse into a thin slanted sliver** (the
software-decoded video not drawn at all). The first two are painted into the page's own layer, where the painter does
the turn; the canvas and the video are layers of their own whose turn the compositor applies: the compositor's way
with a rotated layer is wrong in this daemon (T-718, being looked into).

## The morning's work deployed (`hw13.sh`, 12:08 to 12:48 PM)

The adapter built with the PDK's gcc (T-707's hold fields), the engine and daemon, the adapter and every changed card
JS pushed (each shell proven reloaded). Full screen (`suite7`, the clip looped): **pass in Enyo, Mochi and Mojo**. The
image hold menu's scripts (copy, linked, page-hold, Persona) pass in the three shells: the hold menus' T-708..T-710
changes and their keeping out of a Persona's colours broke nothing. The 480-row plays (this engine without the skip
threshold): by the CPU's way 86 of 899 dropped (hw11: 167), at zoom 1 by the CPU's way 114, by the GPU's way 190: a
run varies by tens of frames, so a lever needs repeats to be judged (hw14 on).

## The rotation fix, the threshold, the overlap's first measure (`hw14.sh`, 1:26 to 1:44 PM)

- **Rotation (T-718)**: with engine 0151 the turned canvas and the turned video are drawn whole beside the turned box
  and image, hardware and software (`hw14/kept/*-rotate-rows_.jpg`).
- **The skip threshold (0152)** did not prevent the skips: the daemon's new line says why: at a play's start the video
  is **460 to 860 ms behind the clock**, asking again and again until the key picture comes. Not a short lag.
- **The overlap** (the version before its review's fixes): 69 of 150 frames posted while the one before was composed,
  42 waiting for a buffer the card had not returned; the drops unchanged (155 to 173 at 480 rows by either way). A
  verify run of it dropped 42 (its rows differ where the video moves, as a reference composed later must).
- What the page counts as dropped is not the compositor's pace: the video falls behind at the start. Suspect: a
  hardware decoder cuts the state machine's decoded-picture queue from 10 to 3 (`media.video-queue.hw-accel-size`,
  T-695's first review's F-005, never set), so a pause of the reader or the main thread starves it. hw15 measures 3
  against 10, three times each way.

## The decoded-picture queue for a hardware decoder (`hw15.sh`, 1:45 to 2:04 PM)

The 480-row play, Enyo, `media.video-queue.hw-accel-size` 3 (upstream: a hardware decoder's frames thought to be in GPU
memory) against 10 (the software queue), each by the GPU's and the CPU's way of composing, three times interleaved:

| | queue 3 | queue 10 |
|---|---|---|
| the GPU's way, dropped of 900 | 180, 146, 170 | 112, 100, 100 |
| the CPU's way, dropped of 900 | 145, 118, (third run not reached) | 105, 106 |

A third fewer frames dropped with 10 in every pairing; set in the platform's prefs. Still some 11 %: the video still
falls behind the clock at the start (each run 5 to 20 skips to a key picture asked, the first 400 to 485 ms behind),
about the hardware decoder's open time (0.42 s). `hw16` keeps a play's first seconds whole to see where.

## Where the dropped frames come from (`hw16.sh`, `hw17.sh`, 2:05 to 2:15 PM)

The 480-row play with the decoded queue at 10, the timeline and the long ticks, and (hw17) the module's per-picture
trace, its daemon log from the decoder's making kept whole. In the play's first 1.6 s the hardware's pictures come out
at only 17 to 20 a second: the page's load is still ending on both cores (the main thread's pumps 117 to 461 ms, its
layer paints 131 ms) and the reader feeds the decoder slowly. The video falls behind the clock, 430 to 980 ms within a
second, and the state machine asks again and again to skip; the one skip it makes jumps from 1.6 s of the clip to
4.1 s: some **75 pictures thrown away, most of the run's 98**. After that the pictures keep real time to the end. In
hw17's second run there was one skip and 51 dropped. So the lever is the start: not to skip there but let the
decoder catch up (it runs three times faster than real time once the load is done). `hw18` sets the threshold at
400, 1500 and 4000 ms, three runs each.

## The skip threshold, and a play started after the load (`hw18.sh`, `hw19.sh`, 2:15 to 2:43 PM)

- **hw18**, the threshold at 400, 1500 and 4000 ms (the CPU's way, the queue 10): 108 and 123 dropped at 400 (10 to 13
  skips), 108 and 111 at 1500 and 97 at 4000 (no skip): the pictures the video falls behind on at the start are lost
  whether skipped or discarded late by the sink. The threshold stays 400.
- **hw19**, the same clip (the CPU's way, the queue 10) started 5 s after the page's load against started with it:
  **16 and 11 of 899 dropped** (1.2 to 1.8 %) against 129, 91 and 106 (one late run lost its link to the device after
  the shells' restart). So at 480 rows the hardware path is inside R2's 5 % on a page that has loaded; what it loses is
  a start shared with the page's own load (both cores busy, the decoder fed at 17 to 20 pictures a second for 1.6 s).
  YouTube, where a person taps play on a loaded page, is the measure that counts (T-697).
