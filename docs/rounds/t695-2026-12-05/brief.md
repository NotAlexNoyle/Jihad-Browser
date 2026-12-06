# Research brief: T-695, hardware H.264 in the engine's media pipeline (cavekit-youtube-acceleration.md R1)

Paths: R = /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser, U = R/third_party/uxp/dom/media,
W = /tmp/claude-1000/s/261093294550/scratchpad/web (fetched sources). "Derived" = my arithmetic on measured
numbers. "Unverified" = not checked on the device or in this build. Nothing was built or run on the device.

## TL;DR
Write a small decoder module of our own against the IL core (design B), placed before FFmpeg in PDMFactory, opening
the component inside CreateVideoDecoder so a refusal falls through to FFmpeg with no error. UXP's own OMX layer is
dead code with unbounded waits and three behaviours this component breaks. Before any engine code, run the existing
probe with OMX_PROBE_FORMAT=0x15: the open-source twin of the device's libOmxVdec accepts linear NV12 on
SetParameter, and the probe only ever asked for 0x7FA30C00. If the device agrees, the de-tile disappears.

## (a) Facts

### 1. Engine side
- Selection: PDMFactory::CreateDecoder walks mCurrentPDMs and takes the first module whose SupportsMimeType is true
  and whose decoder is non-null (U/platforms/PDMFactory.cpp:222-230). Order is set in CreatePDMs: FFVPX, FFmpeg,
  Agnostic (PDMFactory.cpp:355-375). H.264 is always wrapped in H264Converter (PDMFactory.cpp:292-300); a null
  inner decoder sets mLastError and the loop goes on to the next module (U/platforms/wrappers/H264Converter.cpp:
  214-217). This is the error-free fallback hook.
- H264Converter gives Annex-B to any module not answering kNeedAVCC (H264Converter.cpp:31-32, 110-111), re-adds
  SPS/PPS at the first key picture after a Flush or Drain (:125-141), and on an in-band SPS change flushes, shuts
  down and recreates the decoder (:287-300). It does NOT forward CreateDecoderParams::mOptions (:200-212), so
  Option::HardwareDecoderNotAllowed (U/MediaFormatReader.cpp:386-393) never reaches a module.
- Failure handling in the reader: an Init rejection is fatal to the page (MediaFormatReader.cpp:427-433). A decode
  error NS_ERROR_DOM_MEDIA_NEED_NEW_DECODER shuts the decoder down, makes a new one and seeks internally, no error
  to the page (:1521-1548). mHardwareDecodingDisabled is set only for DECODE_ERR at the first frame from a decoder
  whose IsHardwareAccelerated() is true (:1521-1535).
- MSE size change: a new stream id drains, shuts down and recreates the decoder (:1201-1235).
- Feeding contract: Input is not called again until InputExhausted (U/platforms/PlatformDecoderModule.h:225-228).
- The OMX layer (U/platforms/omx): OmxDataDecoder (1037 lines), OmxPromiseLayer (381), OmxDecoderModule (44),
  OmxPlatformLayer (302). Compiled unconditionally (U/platforms/moz.build:31-33) and unreachable: nothing in the
  tree creates OmxDecoderModule (grep: only its own files), OmxPlatformLayer::SupportsMimeType returns false and
  ::Create returns nullptr (omx/OmxPlatformLayer.cpp:286-300); OmxPromiseLayer would dereference that null
  (omx/OmxPromiseLayer.cpp:27, 39). No MOZ_OMX, no media.omx.* pref, no PureOmxPlatformLayer, no core loader here.
  Upstream added them later: PureOmxPlatformLayer.cpp (405 lines), OmxCoreLibLinker.cpp (113 lines,
  PR_LoadLibraryWithFlags, pref media.omx.core-lib-path, MOZ_OMX), written for the promise-based decoder API
  (gecko-dev esr68; absent in esr60; copies in W/esr68-*).
- What breaks on this component if OmxDataDecoder is reused as is: (1) Config returns the output port's
  SetParameter result (OmxPlatformLayer.cpp:194-227); this component answers 0x80001005 there (Flash's trace line
  4); (2) only OMX_COLOR_FormatYUV420Planar is accepted (OmxDataDecoder.cpp:986); (3) an EOS output buffer is
  treated as empty (:333-336), while this component's last picture carries data and EOS (trace: len=196608
  flags=11); (4) Flush() and Shutdown() block on a monitor with no timeout (:200-216, 226-247).
- Frame delivery: FFmpeg hands I420 planes to VideoData::CreateAndCopyData (U/platforms/ffmpeg/
  FFmpegVideoDecoder.cpp:345; U/MediaData.cpp:284-352), which makes a PlanarYCbCrImage. CopyData de-interleaves
  a semi-planar chroma plane when mCbSkip/mCrSkip are 1 (R/third_party/uxp/gfx/layers/ImageContainer.cpp:474,
  526-532), so linear NV12 needs no pixel code of ours. Direct fill: AllocateAndGetNewBuffer + AdoptData
  (ImageContainer.cpp:549-566).
- Colour conversion: unchanged by this task. GPU path (default, PICKUP.md:3487-3488): the video is its own image
  layer, planes uploaded as textures (R/context/kits/cavekit-gpu-rendering.md:94). Software path:
  BasicPlanarYCbCrImage (patch 0035; PICKUP.md:6443-6447).
- Which decoder plays: HTMLMediaElement.mozDebugReaderData, ChromeOnly (R/third_party/uxp/dom/webidl/
  HTMLMediaElement.webidl:105-106), prints "video decoder: <GetDescriptionName()>" and "hardware video decoding"
  (MediaFormatReader.cpp:2292-2323, 1450-1457). No about:media page was found in this tree (grep of toolkit;
  unverified beyond that): the plan must name "the engine's media page".
- Engine levers that already release a decoder: media.dormant-on-pause-timeout-ms, default 5000, on a seekable
  paused stream (U/MediaPrefs.h:137; U/MediaDecoderStateMachine.cpp:646-672, 1299-1301);
  media.suspend-bkgnd-video.enabled, default false, delay 10000 ms, swaps in a blank decoder (MediaPrefs.h:41,
  135-136; MediaDecoderStateMachine.cpp:554-561; MediaFormatReader.cpp:2356-2373). The card's activity reaches the
  docshell at R/render/goanna/GoannaRenderPage.cpp:3794-3799; that this flips the decoder's visibility is unverified.

### 2. What the project has
- Engine changes are commits on the fork branch; R/build/engine/patch-queue.sh regenerates
  R/build/desktop/patches (144 patches, last 0144). Media patches: 0030, 0034 (cubeb), 0035 (YCbCr CopyData), 0089
  (autoplay pref), 0093 (media.ffvpx.vpx.enabled: a module declining a codec so the next takes it, the model for a
  pref-gated module), 0096 (FFmpeg audio).
- FFmpeg 4.4.5, h264/aac/mp3 decoders only, NEON, shared libavcodec.so.58 (R/build/webos-oe/build-ffmpeg-arm.sh:
  29-41); loaded by FFmpegRuntimeLinker (U/platforms/ffmpeg/FFmpegRuntimeLinker.cpp:27-58). T-501, T-508
  (R/context/plans/build-site.md:914, 867).
- Prefs: R/packaging/prefs/jihad-platform-prefs.js:143-154 (webm pinned, ffvpx VPx off). No hardware pref yet.
- Earlier decisions: T-594 DONE, "a decoder module would be ours" (build-site.md:646); T-611 weighed Atlas, never
  shipped there, 6 pictures a second end to end (R/docs/rounds/t611-2026-11-27/README.md:7-9) and sketched the
  module as a Qualcomm platform layer under UXP's OmxDataDecoder (:33-41). The two rows point at different
  designs. T-696 owns fallback, sharing and the pref (build-site.md:524); T-695 the first four criteria.
- Baseline: 360p on YouTube drops 22.7 %, daemon at 1.0-1.2 cores (kit:13-14; build-site.md:645).

### 3. Device facts measured
- The probe ran under the daemon's loader and libraries, in process, as root (R/docs/rounds/t594-2026-11-27/
  probe2-dev.sh:3-12): 640x360, 900 of 900 pictures, 9.9 s, cpu 1400 ms; 854x480, 900 in 7.8 s, cpu 1730 ms
  (probe2.txt:23, 45). Derived: 1.6 and 1.9 ms of CPU a picture, 5-6 % of a core at 30 fps. Clips are constrained
  baseline only (R/render/goanna/test/make-media-assets.sh:31-33): main, high and 720 rows are unmeasured.
- Ports: input 2 x 1 MB; output 18 buffers before the stream's sizes are known, 9 after; 640x360 stride 640 slice
  368, 368640 B; 854x480 stride 864, 663552 B (probe2.txt:9-12, 31-34). /dev/msm_vidc_dec is root:luna 0660 (:2).
- Flash's whole sequence (R/docs/rounds/t584-2026-11-27/probe59-1-mochi-omx.txt): GetHandle; SetParameter port 0
  ok, port 1 refused 0x80001005 (lines 2-4); Idle and PortEnable, Executing after 395 ms (5-10); 18 FillThisBuffer;
  SPS/PPS as a plain first buffer; PortSettingsChanged; PortDisable, 18 empty returns, PortEnable, 9 new buffers,
  33 ms in all (37-69); first picture 523 ms after GetHandle (70). EOS on the last input, the last picture out
  with flags 0x11 (2892-2895). Teardown: Flush(all), Idle, PortDisable 0 and 1, Loaded, FreeHandle, 47 ms
  (2896-2911).
- Pipeline of two pictures: picture N comes back 16 ms after N+2 goes in, never before (README.md:583-584).
  Flash seeks by freeing the component and taking a new one (:598-599): flush-then-continue is NOT in any trace.
- R/render/goanna/JihadOmxShim.c: SetParameter of the output definition on an enabled port is refused
  (IncorrectStateOperation), accepted when the port is down; the count can be raised then (lines 612-622); the
  component's least is 5 (:613); callbacks arrive on the component's threads and the player expects one at a time
  (:376-380); this player's timestamps are ms, the standard's are us (:545-546).
- Atlas's rule, kept in the probe: after PortSettingsChanged give no output buffer back, wait for all, free, then
  re-enable; else pmem leaks and reallocation fails above 320 rows (t611 README:16-18; R/tools/device/omx-probe/
  omx-probe.c:80-88, 115-149).
- Cross-ABI: one glibc (2.23) serves the whole process, so in-process use is safe as long as no object is shared
  with a glibc 2.8 process (sem_t, pshared mutex: PICKUP.md:7153-7175). libOmxVdec needs no PmLogLib (t611
  README:36). The probe is the proof.
- Dead decoder: "pmem_kalloc: Kernel 0x2 memory arena is not initialized" until a reboot (PICKUP.md:1390-1392).
  How the IL calls fail then is unrecorded.

### 4. Output format
- 0x7FA30C03 = QOMX_COLOR_FormatYUV420PackedSemiPlanar64x32Tile2m8ka; the only format enumerated; 0x7FA30C00
  refused with 0x80001005 (probe2.txt:8, 53).
- The open-source omx_vdec.cpp (CyanogenMod android_hardware_qcom_media, gingerbread; same "get_extension_index:
  Error, Not implemented" string as the device, line 3296) explains all three refusals: a 1080P build enumerates
  only the tile format (W/omx_vdec.cpp:2440-2452); SetParameter(VideoPortFormat) takes exactly two values,
  OMX_COLOR_FormatYUV420SemiPlanar (0x15, linear NV12) or the tile format, else BadParameter (:2752-2776); the
  output definition needs the driver's exact buffer size and a disabled port or Loaded (:2630-2646, 2653-2664).
  **0x15 was never asked.** Whether the device's library and kernel take it is unverified.
- Layout (VLC modules/codec/omxil/qcom.c, LGPL 2.1+, W/qcom.c:42-124; kernel docs V4L2_PIX_FMT_NV12MT): 64x32
  tiles in Z order, width in tiles rounded to even, luma plane rounded to 8192 B, chroma plane after it, CbCr.
  Derived check: the formula gives 368640 B for 640x360, 663552 for 854x480 and 196608 for 432x240, the three
  sizes measured. For 1280x720 it gives 1433600 B a buffer, 12.9 MB for 9. The port's stride (864) is not the tile
  pitch (896): the module computes its own geometry. Chroma order on this device is unverified (Atlas's rotator
  recipe swaps Cr and Cb: R/../Atlas/atlas-wpe-backend/gst-mdpdetile/README.md).
- Atlas: /dev/msm_rotator format 12 to 5 with /dev/pmem_adsp buffers, 2.6 ms at 640 wide, 9.8 ms at 720 rows, plus
  three CPU copies (t611 README:20-22).
- Software de-tile, ESTIMATE (no measurement; assumes 250-500 MB/s effective for 64-byte runs with a NEON chroma
  split on a Cortex-A9): 640x360 (0.35 MB out) 0.7-1.4 ms; 854x480 (0.61 MB) 1.2-2.5 ms; 1280x720 (1.38 MB)
  2.8-5.5 ms: 2-17 % of a core at 30 fps. If the buffers are mapped uncached (40-80 MB/s assumed): 4-9, 8-15,
  17-35 ms, and 720 rows fails. The CyanogenMod TouchPad kernel marks pmem_smipool cached (W/board.c:2613-2617)
  and the library opens it without O_SYNC (W/omx_vdec.cpp:3907); the webOS kernel is unverified.

### 5. R1's criteria and what each forces
1. Baseline/main/high to 720p, file/HTTP/MSE, decoder readable: a module in PDMFactory (all three sources share
   MediaFormatReader); GetDescriptionName and IsHardwareAccelerated; main/high/720 clips for the probe first.
2. Picture right at 360/480/720: de-tile or linear NV12, crop to the SPS size, the colour space FFmpeg would set
   (FFmpegVideoDecoder.cpp:313-340). H.264 decode is bit-exact, so the tolerance can be near zero on planes.
3. Part of the page, sound within 100 ms: deliver a PlanarYCbCrImage as FFmpeg does (no overlay, no rotator
   surface); pass the sample's time through nTimeStamp in us. The two-picture pipeline is hidden by the reader's
   queue, but InputExhausted must fire on the input's return, not on output.
4. Pause, seek, end, size change within a second: Flush (unproven on this component), EOS with data, recreate on
   SPS/stream change (about 0.05 s down, 0.5 s up, derived from Flash's trace).
5. Software fallback within 3 s, no error: open inside CreateVideoDecoder and return null on refusal; every wait
   timed; later failures as NEED_NEW_DECODER plus a per-reader "no hardware" flag; never reject Init.
6. Held only while playing in front, back within 5 s: dormant timeout below 5000, background suspend on; Shutdown
   frees synchronously with bounded waits.
7. Two videos: a process-wide single-holder token; the second CreateVideoDecoder returns null.
8. A pref, default off until met: read in CreatePDMs, as patch 0093.
9. Nothing only CE has: /usr/lib/libOmxCore.so and /dev/msm_vidc_dec only; no rotator, no CE library.

## (b) Candidate designs

**A. Revive platforms/omx with a pure platform layer.** Reuses OmxDataDecoder's buffer bookkeeping, port change,
flush, drain; H264Converter. To write: the platform layer (model: upstream's 405 lines) with a dlopen of the core,
a module hook, the four fixes of section 1, timeouts in Flush/Shutdown, the token. Risks: code never run in UXP,
promise chains hard to read from a device log, unbounded waits against criteria 5 and 6. Meets 1-4 once fixed;
5-7 need the same additions as B.

**B. A new small module on the IL directly, modelled on omx-probe.c.** Reuses the probe's proven sequence and
Flash's trace as the reference order, H264Converter, CreateAndCopyData, the 0093 pref pattern. To write: about
700-900 lines (module, decoder with one worker thread and timed waits, de-tile), a PDMFactory hook, the option
forwarding in H264Converter. Risks: our own flush/drain/shutdown ordering; device-specific by design. Meets every
criterion by construction; 4 depends on the flush experiment.

**C. A helper process on the device's glibc holding the decoder, frames over shared memory.** Reuses the probe
as the helper's core. To write: helper (PDK toolchain), protocol, client module, shm images: about twice B. Gains:
a hung or crashed component is killed, release is certain. Risks: latency, a second copy, more to ship. Not needed
while in-process decode holds (T-594); the fallback if the daemon proves less tolerant than the probe.

## (c) Recommendation: B

1. S, device: experiment 0 (below).
2. S: clips for main, high and 720 rows in make-media-assets.sh; the comparison tool on the host.
3. M: JihadOmxDecoderModule + decoder: dlopen, token, open to Executing inside CreateVideoDecoder, feed, port
   change, output, EOS, Shutdown, all waits timed; pref media.jihad.omx.enabled (name open), default false.
4. S or M: output as linear NV12 through CopyData, or the de-tile (NEON; clean-room from the kernel's layout
   description, since VLC's file is LGPL).
5. S: PDMFactory hook before FFVPX/FFmpeg; H264Converter forwards mOptions; description strings.
6. M: Flush/seek, NEED_NEW_DECODER on run-time failure, the size change (recreate; time it).
7. M, device: frames against software at 360/480/720, A/V offset, pause/seek/end/size scripts, the tool's readout.
8. S: patch-queue entries, prefs file, bundle check. T-696 then takes release timing, two videos, Flash after.

**Experiment 0 (kills or reshapes the plan).** With tools/device/omx-probe: (1) OMX_PROBE_FORMAT=0x15 at 360 and
480 (the switch exists, omx-probe.c:198-203); (2) add a timed de-tile and dump three pictures for a host compare
against FFmpeg; (3) main and high clips, 720 rows; (4) a flush in mid-stream, then on from a key picture; (5) a
second probe while the first decodes, and one while Flash plays H.264. B is wrong if 720p high does not decode in
process, or if neither linear output nor a de-tile under about 10 ms at 480 rows exists (then the rotator, or C).

## (d) Open questions for the device
- Does the library take 0x15, and does the kernel then give linear NV12?
- Is the output mapping cached; the real de-tile cost; chroma order; crop at 854 and 1280 wide?
- Main and high profile with B-frames: timestamps out in display order? Buffer count and pmem at 720 rows?
- Does Flush leave the component usable, and how long does it take in mid-stream?
- What fails, and how fast, when another process holds the decoder or the arena is dead (cannot be provoked)?
- Does the daemon's user (not root, if so) reach /dev/msm_vidc_dec and the pmem nodes? Flash in the daemon's child
  does, so probably yes; unverified.
- Resume after the dormant release decodes from the last key picture: does a 5 s GOP still resume within a second?
- Does SetIsActive(false) reach the media decoder's visibility in this embedding?

## Citations
1. R/context/kits/cavekit-youtube-acceleration.md:41-64; R/context/plans/build-site.md:523-524, 645-646, 728, 867, 914
2. U/platforms/PDMFactory.cpp; U/platforms/wrappers/H264Converter.cpp; U/MediaFormatReader.cpp; U/MediaPrefs.h;
   U/MediaDecoderStateMachine.cpp; U/platforms/omx/*; U/platforms/moz.build:31-33
3. R/third_party/uxp/gfx/layers/ImageContainer.cpp:474-566; U/MediaData.cpp:284-352
4. R/tools/device/omx-probe/omx-probe.c; R/docs/rounds/t594-2026-11-27/probe2.txt, probe2-dev.sh
5. R/docs/rounds/t584-2026-11-27/README.md:568-675, probe59-1-mochi-omx.txt; R/render/goanna/JihadOmxShim.c
6. R/docs/rounds/t611-2026-11-27/README.md; R/docs/PICKUP.md:1390-1392, 3487-3488, 7153-7175
7. https://raw.githubusercontent.com/CyanogenMod/android_hardware_qcom_media/gingerbread/mm-video/vidc/vdec/src/omx_vdec.cpp
8. https://raw.githubusercontent.com/videolan/vlc/3.0.x/modules/codec/omxil/qcom.c
9. https://www.kernel.org/doc/html/v4.19/media/uapi/v4l/pixfmt-nv12mt.html
10. https://raw.githubusercontent.com/CyanogenMod/hp-kernel-tenderloin/ics/arch/arm/mach-msm/board-tenderloin.c
11. https://raw.githubusercontent.com/mozilla/gecko-dev/esr68/dom/media/platforms/omx/PureOmxPlatformLayer.cpp (and OmxCoreLibLinker.cpp)
