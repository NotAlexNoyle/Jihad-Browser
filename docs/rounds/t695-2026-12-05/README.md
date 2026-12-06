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
