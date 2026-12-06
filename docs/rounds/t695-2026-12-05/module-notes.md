# T-695: the hardware H.264 decoder module, as built (2026-12-05, revised after the review)

U = third_party/uxp/dom/media. J = U/platforms/jihadomx. Nothing is committed. Nothing was run on the device: every
item under "Device checks" is unproven there. It compiles and links in the ARM engine build:
`build/webos-oe/in-container.sh --arm build/webos-oe/build-goanna-arm.sh build 4 mozconfig.goanna-arm-pgo use`.
First build 11:14 PM (New York), 4:24, exit 0. After the review's changes, on the final sources: 11:48 PM, 2:44,
"Your build was successful!", exit 0, libxul.so linked 11:51 PM (it holds the self test's and the give-up's lines
and no longer the reorder pref). The new files' only warnings are `-Wmissing-profile` (no PGO profile for new code,
as for any engine change built on the old profile). No bundle was made and nothing was pushed.

## What it is

A platform decoder module of our own (design B of brief.md), placed before FFVPX/FFmpeg in PDMFactory when
`media.jihad-omx.enabled` is true (default false). It opens `OMX.qcom.video.decoder.avc` through
`/usr/lib/libOmxCore.so` inside `CreateVideoDecoder`, and answers null whenever the hardware cannot be had, so
PDMFactory goes on to FFmpeg with no error. The OMX call order is omx-probe.c's (open, port change by Atlas's rule,
end of stream) with Flash's teardown order (flush both ports, Idle, Loaded, FreeHandle).

## Files

New, `J/` (3537 lines with the build file):

| File | Lines | What |
|---|---|---|
| JihadOmxCore.{h,cpp} | 75 + 212 | the core loaded once (dlopen, OMX_Init), the single-holder token, the "decline until" time and its escalation, the list of videos the hardware failed on, `Log`, `NowMs`, the trace switch |
| JihadOmxSession.{h,cpp} | 203 + 930 | one use of the component: Open, Close, Reconfigure, FlushPorts, SendInput, GiveBack; the three callbacks and the table that maps them to a live session; every wait timed |
| JihadOmxPicture.{h,cpp} | 91 + 313 | the tile layout from the stream's width and height, `DetileToPlanes` (tiles to Y, Cb, Cr in one pass), `SelfTest`; no engine types |
| JihadOmxVideoDecoder.{h,cpp} | 60 + 1384 | the MediaDataDecoder shell and the worker (its own thread, the only caller of the component) |
| JihadOmxDecoderModule.cpp | 243 | the module (SupportsMimeType, Supports, CreateVideoDecoder), `StreamNotTaken`, `CreateJihadOmxDecoderModule()` |
| moz.build | 26 | SOURCES (not unified), `/media/openmax_il/il112` and `/dom/media/platforms` on the include path |

Changed (84 lines added, 6 removed):

| File | What |
|---|---|
| U/MediaFormatReader.cpp (+16) | review F-001: after NEED_NEW_DECODER the reader seeks back to the last picture it returned (see "The reader's change") |
| U/MediaPrefs.h (+9) | the four prefs and their defaults (this is where media prefs default in this tree, as patch 0093's did; nothing was added to all.js) |
| U/platforms/moz.build (+7) | `jihadomx` built when OS_TARGET is Linux, `MOZ_JIHAD_OMX` defined for PDMFactory.cpp |
| U/platforms/PDMFactory.h (+3), .cpp (+21) | the module made first in CreatePDMs when the pref is on; in CreateDecoder's loop the module (and only it) is also asked `Supports(config)` |
| U/platforms/wrappers/H264Converter.h (+3), .cpp (+25 -6) | mOptions handed on to the inner CreateVideoDecoder; a `MediaResult*` handed in; a decoder that cannot be made in mid-stream is reported as NEED_NEW_DECODER when the module said so, else FATAL as before |

`U/platforms/omx` is untouched.

## Switches

Prefs (U/MediaPrefs.h; read when a decoder is made, `enabled` also when a PDMFactory is made):

| Pref | Default | Meaning |
|---|---|---|
| media.jihad-omx.enabled | false | the module exists and takes H.264 |
| media.jihad-omx.swap-chroma | false | chroma pairs taken as Cr Cb (the device gives Cb Cr) |
| media.jihad-omx.flush | 1 | 1: OMX_CommandFlush on both ports. 0: close the component, open a new one at the next input |
| media.jihad-omx.split-headers | true | the SPS/PPS that lead the first sample after an open or a flush go in a buffer of their own, flagged CODECCONFIG (as the probe sends them). false: the sample goes whole |

Environment: `JIHAD_OMX_TRACE` (any value): one line per input buffer and per picture. `JIHAD_OMX_SELFTEST` (any
value): once a process, when the first module is made (so only with the enabling pref on, at the first video), the
un-tiling is run on a made-up picture and one line is logged: `[jihad-omx] selftest: ok (...), N ms` or
`[jihad-omx] selftest: FAILED at WxH: the Y|Cb|Cr plane differs at row R column C, NEON|plain loop path, chroma ...`.

**A pref for the lead to set with the enabling pref (review F-005, not set here: `packaging/prefs` is outside this
tree):** `media.video-queue.hw-accel-size` = 10 in `packaging/prefs/jihad-platform-prefs.js`. `IsHardwareAccelerated()`
is true, which makes the state machine keep 3 decoded pictures instead of 10 (`sVideoQueueHWAccelSize`,
U/MediaDecoderStateMachine.cpp:160-171, 3068): that limit is for pictures held in GPU memory, and ours are ordinary
images, so 100 ms in hand would underrun at any hiccup.

Gone since the first build: `media.jihad-omx.reorder`, `JIHAD_OMX_REORDER_DEPTH` and the reorder queue (the device
gives display order), and everything of linear NV12 (never asked; the port's colour format is logged, never acted on).

## How it behaves

- **Threads.** One worker thread a decoder ("JihadOmx", PR_CreateThread, not joined) makes every call into the
  component, the open and the close included. The component's callbacks only write down what happened under the
  session's lock and wake the worker; their two log lines (an error, a port change) are written after the locks are
  let go. The reader's side (Create, Input, Flush, Drain, Shutdown) posts a request and waits a bounded time.
- **Callbacks and a session's life.** The component is given a number, new at each Open, not the session's address.
  A table maps the number to the session while it is open. A callback after the Close, from an earlier Open's
  component, or after a FreeHandle that failed finds nothing and does nothing. A buffer handed back that is not the
  session's, or that the session holds already, is dropped (logged once a session).
- **Bounds.** Reader side: open 1500 ms, Flush 2000 ms, Shutdown 3000 ms, and 100 ms for a worker already given up.
  Worker side: the open has ONE limit of 1300 ms for everything (GetHandle, the buffers, Idle, Executing); port
  change 2000 ms a wait; OMX flush 1500 ms; close 800 ms a step; drain 3000 ms; a sample waiting for an input buffer
  3000 ms; 30 samples in with no picture for 2000 ms. When the reader's wait ends first the worker is left to finish
  by itself (it still closes the component and gives the token back when the call it is stuck in returns); if it
  never returns, the thread, the session and the token are leaked and the hardware stays unavailable to the process.
- **Given up.** A flush not answered in 2000 ms, or an input arriving while the worker has been inside one call of
  the component for more than 3000 ms (each call is marked "busy since"), makes the reader give the decoder up:
  every input is answered with NEED_NEW_DECODER from the reader's own thread, the worker's callbacks are all
  dropped, the module declines for 10 s, the video goes in the failed list, and Shutdown waits 100 ms, not 3000.
  The log names the call the worker is inside.
- **Token.** Process-wide, one holder. Taken in CreateVideoDecoder, given back by the worker when the component is
  closed (FreeHandle returned), also when the open fails. A second video gets null and plays in software.
- **What is taken.** `Supports()` (asked by PDMFactory before the module gets a stream) wants: the SPS in the
  container's extra data; profile_idc 66, 77, 88 or 100; chroma_format_idc 1; not interlaced; no crop at the left
  or top; at most 1280x720 by the SPS and by the track; not declining; token free. `CreateVideoDecoder` also
  refuses: pref off; no callback (MP4Decoder::IsVideoAccelerated's throw-away decoder); HardwareDecoderNotAllowed;
  a video in the failed list; an open that failed or was not answered. Every refusal is a null, no error.
- **Declines.** After a failure in mid-stream or a give-up: 10 s. After a stream refused in mid-stream (an in-band
  SPS of a kind not taken): 10 s and the video in the failed list. After an open that failed: 2 s, then 10 s, then
  60 s for failures in a row; an open that succeeds starts the count again.
- **The failed list.** The image container's address of each video the hardware failed on (compared only, the
  newest 32 kept, for the process's life). Such a video is never given to the hardware again. A new video whose
  container happens to get a freed one's address plays in software too.
- **Feeding.** One sample at a time into a free input buffer, nTimeStamp = mTime (us), flags ENDOFFRAME.
  InputExhausted is sent when the sample is with the component AND an input buffer is free, never on output.
  A sample larger than the input buffer (1 MB) is a failure (software goes on from the last picture).
- **Output.** Each filled buffer is un-tiled and given to the reader at once, in the order the component gives
  them, then handed back to the component (not after a port change, not the buffer that carries end of stream).
  Duration, offset and key flag come from a map by timestamp (64 entries).
- **Copies.** `DetileToPlanes` reads each byte of the decoder's buffer that belongs to a row of the picture once
  (rows below the picture are skipped, tiles are read whole across) and writes Y, Cb and Cr in that one pass: luma
  as 64-byte memcpy runs, chroma split with NEON (`vld2q_u8`) where the compiler has NEON, else a byte loop.
  Way 1, one copy: when the container's image is not a shared texture image, the planes are written straight into
  the image's own buffer (`AllocateAndGetNewBuffer`, `AdoptData`, `VideoData::CreateFromImage`). Way 2, two copies:
  when it is a `SharedPlanarYCbCrImage` (or there is no container), the planes go to a scratch buffer and
  `VideoData::CreateAndCopyData` copies them from there (memcpy from ordinary memory; this keeps the texture
  recycler, which the direct way would bypass for that image class). The class is asked once: after the first
  shared image no image is made only to be asked. The log says which way at the first picture and at each change.
  The image's rows are whole tiles long (Y stride = tiles across x 64: 640, 896 for 854 wide, 1280).
- **Port change.** omx-probe.c's reconfigure(): no output buffer given back after the event, every one freed as it
  comes back, port disabled, definition read and set back, port enabled, new buffers allocated and handed over.
- **Drain.** An empty input buffer with EOS, stamped with the latest end time of the samples fed; the picture in
  the buffer that carries EOS is delivered, then DrainComplete. Also completed 250 ms after an EOS event with no
  flagged buffer, or after 3000 ms. After EOS the component gets no more input until it is closed and opened again
  (at the next input, or by a flush).
- **Flush.** Nothing fed since the open: nothing done. Else mode 1: OMX_CommandFlush(OMX_ALL), wait for both
  completions, hand the output buffers back; if that fails or times out: free the handle, open again at the next
  input. Mode 0, and always after EOS: close now, open again at the next input.
- **Shutdown.** The reader's callback is cleared first (under the lock every callback call holds), then the worker
  closes: flush both ports, Idle, Loaded with every buffer freed, FreeHandle; the first step that does not answer
  in 800 ms ends the walk and the handle is freed as it is. Then the token is released. The shell's destructor
  calls Shutdown if the reader did not.
- **Failures after creation.** Init never rejects. A failure (error event, port change failed, stall, no picture,
  picture that does not fit, reopen failed) closes the component at once, releases the token, declines for 10 s,
  puts the video in the failed list, and the reader gets `NS_ERROR_DOM_MEDIA_NEED_NEW_DECODER` in place of the next
  InputExhausted. The worker tells the reader nothing (no picture, InputExhausted, error or drain end) while a
  flush is asked for, after a give-up or after Shutdown: MediaFormatReader release-asserts on an error during an
  internal seek, and an internal seek begins with a flush.
- **Log.** `[jihad-omx] ...` on stderr: create (settings), open (handle ms, ports, total ms), port lines, the first
  picture after each open or port change, reconfigure, flush (what and ms), drain, reset, FAILED, GIVEN UP,
  shutdown (ms, samples in, pictures out), each refusal ("not taken: ..."), each decline. No URL anywhere.
- **Names.** GetDescriptionName: "jihad omx h264 hardware decoder". IsHardwareAccelerated: true.

## The reader's change (review F-001), exactly

U/MediaFormatReader.cpp, in `Update`'s branch for an error that is not fatal, after the existing
`if (decoder.mFirstFrameTime) { InternalSeek(first frame); return; }`:

    if (needsNewDecoder && decoder.mLastDecodedSampleTime) {
      InternalSeek(aTrack, InternalSeekTarget(decoder.mLastDecodedSampleTime.ref(), true));
      return;
    }

`needsNewDecoder` is true for NS_ERROR_DOM_MEDIA_NEED_NEW_DECODER, or for a DECODE_ERR at the first frame of a
hardware decoder (and that second case always has `mFirstFrameTime` set, so it is caught by the branch above and never
reaches the new lines). So the new lines run only for NEED_NEW_DECODER after at least one picture was returned to
the state machine since the last seek. Then: the decoder is shut down (as before), the demuxer is sent back to the key
picture at or before the last picture returned, a new decoder is made at the first sample, and every picture up to
and including the last one returned is dropped (`aDropTarget` true), as line 1481 does after a drain that followed a
wait for data. Before: the demuxer was skipped FORWARD to the next key picture (the pictures between never shown),
and when the demuxer knew no next key picture (a clip's last GOP) FATAL was raised to the page.

Nothing changes for: any other error code (DECODE_ERR and the rest go the ways they went, `needsNewDecoder` false);
a NEED_NEW_DECODER before the first picture (`mFirstFrameTime` branch, as before); a NEED_NEW_DECODER with no
picture returned since a seek and no first-frame time (falls through to the old skip, as before); audio or video
alike otherwise.

Who sends that code in this tree: our module; H264Converter (only when a module set it in `*mError`, which only ours
does); `ipc/VideoDecoderChild.cpp` (the GPU-process decoder, which PDMFactory makes on Windows only). FFmpeg's
decoders never send it (they send DECODE_ERR, OUT_OF_MEMORY, FATAL). **If FFmpeg ever returned NEED_NEW_DECODER**
after a picture was returned: its decoder would be shut down, a new FFmpeg decoder made, and playback would go on
from the last picture returned with no picture lost and no error, where before it skipped to the next key picture or
failed FATAL in the last GOP. The cost is decoding again from the previous key picture to that point.

## Checked on the host

- `JihadOmxPicture.cpp` compiled alone with the host g++ and run: the buffer sizes for 640x360, 854x480, 432x240
  and 1280x720 are the device's (368640, 663552, 196608, 1433600); `TileIndex` equals the Python tool's for every
  plane up to 24 x 24 tiles; a synthetic picture tiled by the tool's layout comes back exact for six sizes, both
  chroma orders, with guard bytes intact.
- The three device dumps (dumps/d-main360-100.raw, d-high480-100.raw, d-high720-100.raw) un-tiled by the C++ and by
  tools/host/omx-picture-compare.py's `detile_plane`: 0 bytes differ in Y, Cb and Cr.
- **The NEON path has now run, under emulation:** `JihadOmxPicture.cpp` built with the project's cross compiler
  (`-march=armv7-a -mfpu=neon`, `vld2` present in the binary) and run under `qemu-arm -cpu cortex-a9` on the host:
  `SelfTest` says "ok (256x144, 426x240, 854x480, 1280x720; NEON path and plain loop agree)", and the three device
  dumps un-tiled by that ARM build differ from the Python tool's in 0 bytes. It has not run on the device's CPU:
  `JIHAD_OMX_SELFTEST=1` does that before any video.
- `SelfTest` catches a wrong tile index and a wrong chroma split (two mutations tried on the host: both FAILED with
  the plane and place named).
- Every new and changed .cpp passed a syntax-only pass with the cross compiler before each build.

## Device checks (assumptions, none proven on the device)

1. The worker is a plain NSPR thread, not an engine task queue: images are made on it
   (`ImageContainer::CreatePlanarYCbCrImage`, the recycle bin or a shared texture) and the reader's callback is
   called from it. Other decoders call back from foreign threads; making images there is the part to watch.
2. `dlopen("/usr/lib/libOmxCore.so", RTLD_NOW | RTLD_GLOBAL)` inside the daemon (the probe did it in a process of
   its own): symbol clashes, and whether the daemon's user reaches /dev/msm_vidc_dec and the pmem nodes.
3. The first sample: SPS/PPS as a CODECCONFIG buffer, then the picture (the probe's way). Later samples go whole,
   and a stream that repeats SPS/PPS inside its key pictures sends them in-band, which the probe never did (it
   skips them). Samples with AUD/SEI before the slices, and pictures of several slices, in one buffer.
4. Which image class the device's container gives (one copy or two): read the `picture:` line. If it is the
   shared one, a later step is to un-tile straight into the texture (`SharedPlanarYCbCrImage::Allocate` and
   `BorrowMappedYCbCrData`).
5. The image handed over with rows of whole tiles (stride 896 for 854 wide) and `AdoptData` in place of
   `CopyData`: the GPU upload and the software path (BasicPlanarYCbCrImage, patch 0035) must both show it right.
6. The close in mid-stream: Flush(OMX_ALL), Idle, Loaded + FreeBuffer, FreeHandle is Flash's order joined to the
   probe's, not seen as one sequence; and FreeHandle on a component that is not Loaded (the path after any
   failure or time-out) is assumed to release the driver. Count the vendor library's "read from pipe failed ...
   errno 9" at teardown (probe2.txt:75, one of six): the module closes more often than the probe did.
7. End of stream then more input (a seek after the end, MSE going on after a drain): the component is closed and
   opened again, about 0.4 s. OMX flush after EOS was not tried, so it is not used there.
8. OMX flush (mode 1) with an output port change still pending, and a flush before the first picture.
9. The open inside CreateVideoDecoder blocks the reader's task queue for the open's time (Flash's trace: 0.4 s of
   which Idle to Executing is most). The open's one limit is 1300 ms: if the device's open is slower than that on a
   loaded system, every video falls to software and the declines grow (2, 10, 60 s). The open line gives the ms.
10. How a dead decoder ("pmem arena not initialized") or a decoder held by another process fails, and how fast:
    whatever it does, the reader waits 1500 ms at most, and the third failure in a row costs nothing for a minute.
11. The stall rule (no input buffer back in 3000 ms while a sample waits) and the no-picture rule (30 samples in, no
    picture for 2000 ms) are failures. A legitimate longer hold by the component would be cut.
12. `nFilledLen` below the layout's size, or a buffer smaller than it, is a failure; above it is logged once.
13. Colour space and range come from the SPS's VUI (BT.709 for matrix 1, else BT.601; full range by its flag).
    FFmpeg would also set an identity matrix for RGB (matrix 0); this module leaves BT.601 there.
14. A callback's number in `pAppData` (not a pointer): the component must hand it back unchanged, as the standard
    says. If it did not, no callback would be matched and the open would time out (software, logged).
15. `mozDebugReaderData` shows the description through H264Converter (not looked at).

## The review (review-2026-12-05.md), finding by finding

Each was checked against the code before any change. None was wrong.

| # | Result | What was done |
|---|---|---|
| F-001 | done | The reader's change above (U/MediaFormatReader.cpp, 16 lines). |
| F-002 | done | `StreamNotTaken()` in JihadOmxDecoderModule.cpp: profile_idc 66/77/88/100 and chroma_format_idc 1 only, asked in `Supports()` and again in `CreateVideoDecoder`. The dead `mBitDepth != 8` test is gone. |
| F-003 | done | `Step`, rule 7: 30 samples handed over since the last picture (or since the open, a flush, a reset) and 2000 ms since the first of them: `Fail`. Wider than asked: it also catches a component that stops giving pictures in mid-stream. The worker ticks every 50 ms while the count stands at 30 or more. |
| F-004 | done | Shutdown waits 100 ms for a worker already given up. `kOpenAnswerMs` 1500; `Session::Open` takes one budget (1300 ms) and its Idle and Executing waits share one deadline that starts before the core is loaded. Open failures decline 2 s, 10 s, 60 s in a row, reset by a success (`DeclineAfterOpenFailure`, `NoteOpenSuccess`). After a give-up the token is still held by the stuck worker, so the Create that follows an SPS change's Flush and Shutdown is refused at once: 2000 + 100 ms in all. |
| F-005 | for the lead | Not edited (outside this tree). Listed under "Switches": `media.video-queue.hw-accel-size` 10. |
| F-006 | done | One gate, `WorkerMayCall()` (no flush asked for, not given up, not shut down, read under the session lock), before all four of the worker's callback calls. An error dropped by it is not lost: the decoder stays failed and the next input is answered with it. The reader's own answers after a give-up (`ReaderCallError`, `ReaderCallDrainComplete`) are separate and ungated. Stricter than asked in one point: DrainComplete is gated on a pending flush too (the reader's Flush has cancelled that drain). |
| F-007 | done | The EOS buffer carries the latest end time (time plus duration) of the samples fed since the last flush, not 0. The latest end, not the last fed sample's: with B pictures the last fed is not the last shown. |
| F-008 | done, another way | Not by comparing the callback's component with the handle (whether this core hands the same pointer back was never seen, and a mismatch would drop every callback). The component gets a number in place of the session's address; a table maps it to the session between Open and the end of Close; callbacks hold the table's lock while they write. So a callback after FreeHandle, from a previous handle, or after a failed FreeHandle reaches no session, and nothing needs leaking. Buffers not in `mIn`/`mOut`, or held already, are dropped. `mIn` is now written under the lock. |
| F-009 | done | The callbacks' two log lines are written after both locks are released. No log line is written under the session lock anywhere. |
| F-010 | done | Every SPS check is in `Supports()` (one function, `StreamNotTaken`), so an interlaced or cropped clip is passed by with no decline. `CreateVideoDecoder` repeats the checks for the mid-stream path only (an in-band SPS change): there it declines 10 s and puts the video in the failed list, which ends the loop the review describes, since the next asking is refused in CreateVideoDecoder whatever the container's headers say. |
| F-011 | done | `RememberFailedContainer` / `IsFailedContainer` in JihadOmxCore: addresses compared only, newest 32, process life. Set by `Fail`, by a give-up and by a mid-stream refusal; asked in `CreateVideoDecoder`. Not set by a failed open (that is the hardware's state, not the video's). |
| F-012 | done, with a hole | Every call of the component is wrapped (`Session::Busy`): "busy since" and the call's name under the session lock. `Worker::Input` gives the decoder up when the present call has lasted over 3000 ms. The hole: when the worker sticks while the reader is waiting for InputExhausted and sends no further input, nothing runs on the reader's side; the video stands still until a seek (Flush gives up in 2000 ms) or the teardown (3000 ms). Closing it needs a second thread or a timer on the reader's queue. |
| F-013 | done as told | No gtest. `SelfTest` in JihadOmxPicture.cpp behind `JIHAD_OMX_SELFTEST`, run once when the first module is made: the four sizes, NEON path and plain loop, both chroma orders, each plane against the value every place must hold. Run on the host and under qemu-arm (above). |
| F-014 | left | T-696: the token is still held while the component is closed (after the end, after a mode-0 flush, after a failed OMX flush). |
| F-015 | done | The destructor calls Shutdown (once: a flag). The image class is asked once. An over-long `nFilledLen` is logged once. The reorder queue, its pref and its env switch are removed. A sample over 1 MB stays a failure (software goes on from the last picture, by F-001). The "errno 9" at teardown is in device check 6. |

## Found in the tree, and what was done

1. API generation: callback-based (`MediaDataDecoderCallback`: Output, InputExhausted, DrainComplete, Error), Init
   returns a promise. `NS_ERROR_DOM_MEDIA_NEED_NEW_DECODER` and `Option::HardwareDecoderNotAllowed` both exist.
   Media prefs default in `U/MediaPrefs.h`. FFmpeg's decoder here uses neither ReorderQueue nor its DurationMap.
2. PDMFactory keeps an H264Converter that has NO decoder inside when the container gives no SPS (avc3), and
   H264Converter then makes the decoder at the first sample, where a null from the module is FATAL to the page.
   So PDMFactory asks our module `Supports(config)` first: a stream without headers in its container is never
   taken. Other modules are asked as before.
3. H264Converter makes a new decoder in mid-stream when the SPS changes, and a null there was FATAL too. The
   module sets `*aParams.mError` to NEED_NEW_DECODER when it refuses, H264Converter reports that code, the reader
   asks PDMFactory again, and a decline or the failed list makes that asking pass the module by.
4. `MP4Decoder::IsVideoAccelerated` makes a decoder with no callback: refused, so the hardware is not opened for it.
5. The probe sends the headers as their own CODECCONFIG buffer; the brief said "send as they come". The module
   follows the probe for the first sample (pref split-headers, default true).
6. Flush mode 0 does not open inside Flush as the brief said: it closes there and opens at the next input. The
   reader calls Flush before Shutdown and right after creation. A flush with nothing fed does nothing at all.
7. `mozilla::Atomic` has no 64-bit type on ARM32: the decline time sits under a small mutex.
8. `MP4Decoder::IsH264` in this tree also answers true for "video/mp4" and "video/webm; codecs=avc1"; the module
   uses it as FFmpeg's module does.

## Not done

- No device run, no bundle, no patch-queue entry, no prefs file change (`media.jihad-omx.enabled` is nowhere set,
  nor `media.video-queue.hw-accel-size`).
- T-696's parts (release when paused or behind another card, Flash after, F-014) are not here beyond the token and
  the bounded Shutdown.
- The hole of F-012 (above).
