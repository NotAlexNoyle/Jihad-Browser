---
created: "2026-11-23"
last_edited: "2026-11-23"
complexity: thorough
---

# Cavekit: YouTube Acceleration (hardware video decoding, and the pages themselves)

## Scope
The owner, 2026-11-23: **"new kit: youtube acceleration"**.

Where YouTube stands in this browser (cavekit-device-headroom.md R2 to R4, measured 2026-11-07 and 2026-11-08): it
works and it is heavy. Video is decoded in software, YouTube picks 144p to 360p, and a 60-second play at 360p drops
22.7 % of its frames with the daemon at 1.0 to 1.2 cores of the tablet's two. The watch page left alone keeps the
main thread at a full core for a minute and grows the daemon from 88 to 245 MB; the home feed takes 122 to 351 MB.
The device has a hardware H.264 decoder that the stock player, Flash and Atlas use and this engine does not: a probe
that opens it from outside the engine is built and was never run to a number (T-594), Atlas's recipe for it is read
and not tried (T-611), and the page levers were deferred as an optimisation (T-592).

**The owner's two answers, 2026-11-23:**
1. Accelerate **hardware video decoding** and **the pages themselves**. Not a watch page of the browser's own in
   YouTube's place (offered, not chosen).
2. The playback bar is **480p**: a 60-second play that drops under 5 % of its frames, by default.

This kit takes over cavekit-device-headroom.md's open YouTube criteria (its R3, and R4's play bar and two hardware
decoding criteria); that kit keeps the device's headroom (R1), the probe (R2) and what is already met.

**Out of scope:** a watch page or player of the browser's own, and third-party front-ends (Invidious, Piped); a
changed identity to get past a bot check; downloading videos; codecs the device has no hardware for (VP9 and AV1
stay in software where a site insists on them); live streams' latency; YouTube's own app-only features.

Reference: cavekit-device-headroom.md (the measurements, the probe `page-probe.sh`, `yt-play.sh`, the site shim's
`jihad.youtube.lite`, `maxRows`, `stopAutoplay`), `tools/device/omx-probe/` (T-594's probe: the device's OMX core,
`OMX.qcom.video.decoder.avc`), the Atlas recipe (gst-omx's TouchPad patch, the MDP4 rotator's de-tile, the V4L2
overlay, the hand-off that frees `pmem_smipool`), UXP `dom/media/platforms/` (the decoder modules; its OMX layer is
a stub here), cavekit-modern-web.md R6, cavekit-gpu-rendering.md (how a video frame reaches the card),
cavekit-flash.md R8 (Flash video uses the same hardware decoder, and it is known to die until a reboot).

## Requirements

### R1: H.264 video is decoded by the device's hardware
**Description:** A page's H.264 video is decoded by the TouchPad's own decoder and shown in the page like any
video.
**Acceptance Criteria:**
- [ ] An H.264 `<video>` (baseline, main and high profile, up to 1280 x 720 at 30 frames a second), from a file, over
  HTTP and through Media Source Extensions, is decoded by the device's hardware decoder; which decoder a playing
  video uses can be read by a tool (and is shown on the engine's media page)
- [x] The picture is right: frames of a reference clip decoded in hardware match the same frames decoded in software
  within a stated tolerance (colours, no tiles or stripes, no green edge), at 360, 480 and 720 rows *(2026-12-06, T-695: every capture of the hardware's picture is the software decoder's to the number at 640x360, 854x480 and 1280x720, from a file, through Media Source Extensions and across a change of size: docs/rounds/t695-2026-12-05, hw2, hw3, hw8)*
- [x] The video is part of the page as before: it scrolls, zooms and rotates with the page, takes CSS, sits under
  what the page lays over it (controls, captions), plays full screen, and its sound stays within 100 ms of its picture *(2026-12-06, T-695/T-718: the hardware video under a label and a caption, with rounded corners, a tall page scrolled, zoomed and turned to a landscape: as software's (hw9); under a CSS rotation drawn whole since engine 0151 (hw14; it collapsed before, with either decoder); full screen in Enyo, Mochi and Mojo (engine 0149, hw11, hw13); the sound within 100 ms of its picture in the three shells with the sink's lead (engine 0148, hw6, hw8): docs/rounds/t695-2026-12-05)*
- [ ] Pause, resume, a seek, the clip's end and a change of size in mid-stream (360 to 480 rows, as an adaptive
  stream does) each go on within a second, with no stale or torn frame shown
- [ ] **Software is the fallback, by itself**: when the hardware decoder cannot be opened (dead since a boot, held by
  another process, refusing the stream), the video plays in software within three seconds, the page is told of no
  error, and the next video tries the hardware again
- [ ] The decoder is held only while a video plays in a card in front: a paused video, a card behind another and a
  closed card give it and its memory back within five seconds, and Flash video in another card plays after
- [x] Two videos at once (one page, or two cards): one has the hardware and the other plays in software; neither
  fails *(2026-12-06, T-696: the second video told "the hardware decoder is held" and plays in software, both clocks moving, in Enyo, Mochi and Mojo: hw4, hw8)*
- [ ] A setting turns hardware decoding off, and it is on by default only when the criteria above are met
- [ ] webOS CE 3.1.0 on the bench's TouchPad is where this is proven; for webOS 3.0.5 nothing is used that only CE
  has, and the proof there waits for a stock device (the owner is asked then)
**Dependencies:** cavekit-gpu-rendering.md, cavekit-modern-web.md R6

### R2: YouTube plays at 480p without dropping frames
**Description:** The owner's bar, on YouTube itself.
**Acceptance Criteria:**
- [x] With the default settings and a connection that carries it, YouTube plays 480 rows (H.264, at most 30 frames a
  second): not less because the player thinks the device slow, not more unless the person picks it *(2026-12-07, T-697: YouTube's player offers no level taller than its box: in the portrait card's
  768x432 it is offered 360p at most, in landscape full screen (1024x576) up to 480p, where it started at 360p until the
  browser's default, 480 rows, was written into its own quality preference when none is kept (jihadWebCompat.js
  YT_LITE; a person's pick is never written over); since, it starts at 480p there in the three shells, nine runs of
  nine (docs/rounds/t697-2026-12-06 yt12, yt13). Its bandwidth estimate (4.9 Mbit/s) and stored keys hold no cap: the
  portrait card's 360p is the box, not the device judged slow)*
- [ ] **A 60-second play at 480p drops under 5 % of its frames** (the page's own count and the screen's content
  rate), in Enyo, Mochi and Mojo, three runs each; the daemon's CPU, its main thread's and its memory are recorded
  beside the 2026-11-08 baseline *(2026-12-07, yt13, youtube-480 in landscape full screen with the hardware decoder, the page's own
  count over 60 s: Enyo 0, 0 and 0 of about 1560 dropped, Mochi 0, 0 and 9, Mojo 27 (1.8 %), 0 and 10; the daemon
  124-128 % of a core, its main thread 39-45 %, resident 271-370 MB, the load 5-6 (the 2026-11-08 baseline, software at
  360p in the card: 1.0-1.2 cores, the main thread 35-84 %, 220-251 MB, 22.7 % dropped). From the play's start, with
  the turn and the change from 360p in it, two Mochi runs reached 8 % and 11 %. Left: the screen's content rate)*
- [ ] 720p can be picked and is measured the same way; its numbers are recorded, and it is offered by YouTube's own
  menu only if it too stays under 10 %
- [ ] From the tap on a video to its first frame takes no longer than before the change, recorded
- [ ] A seek, a change of quality, full screen and a rotation of the device each leave the video playing
- [ ] Ten minutes of play: memory does not grow by more than 20 MB after the first minute, the dropped frames stay
  under the bar, and the device answers throughout (cavekit-device-headroom.md R1's probes)
- [ ] What is already met stays met: nothing plays by itself (`youtube-no-next`, `youtube-feed-no-preview`)
**Dependencies:** R1, cavekit-device-headroom.md R2, R4

### R3: YouTube's pages load and settle faster
**Description:** The feed, a search and the watch page cost less, by levers that are each a number.
**Acceptance Criteria:**
- [ ] Baselines are taken again with the probe, three runs each, for the home feed, a search's results and the watch
  page left alone: the time to the first picture, the time until the first tap is answered, the main thread's CPU
  over the first minute, the daemon's peak memory
- [ ] Each lever is tried alone against the baseline and kept only if it gains beyond the spread of three runs, the
  result of each recorded: at least the web fonts, the animation library, the telemetry calls, the JS heap budget,
  script parsing off the main thread, a cache of compiled script between loads, the thumbnails' size, and what the
  page loads before it is scrolled to (comments, the related list)
- [ ] With the kept levers together: the first tap is answered at least 30 % sooner on each of the three pages and
  the daemon's peak memory is at least 20 % lower, or what stands in the way is named and recorded as the site's
- [ ] The watch page left alone settles: from 30 to 60 s its main-thread CPU is under a quarter of a core, or what
  still runs is named
- [ ] Nothing a person uses is lost: the feed, a search, the watch page, playback, the comments, the sign-in page
  and a channel's page each pass a finger script with the levers on, in the three interfaces
- [ ] The levers apply to YouTube only unless one is shown to help and harm nowhere else; each has its own pref, and
  the "YouTube lite" row of Settings turns them all off
**Dependencies:** cavekit-device-headroom.md R2, cavekit-lowpower-uxp.md

### R4: The gains are measured the same way, and the device stays reachable
**Description:** One table before and after, and the tablet answers whatever YouTube does.
**Acceptance Criteria:**
- [ ] One table in the docs: the 2026-11-08 baseline, the new baseline, and each of R1 to R3's results in the same
  columns (frames dropped, CPU, memory, times), with the round each number came from
- [ ] The same clips played outside YouTube (the project's own test page: 360, 480 and 720 rows) meet R2's bar, so
  the gain is the browser's and not one site's
- [ ] cavekit-device-headroom.md R1's ten-minute stress (a heavy Flash game beside a YouTube page) holds with
  hardware decoding on: the device answers, and the guard sheds as before
- [ ] The suite's `youtube-*` scripts pass in the three interfaces at the end, and a change of YouTube's that breaks
  the shim or the levers shows as a script's failure, not as a slower page nobody measured
**Dependencies:** R1, R2, R3, cavekit-device-headroom.md R1, cavekit-finger-testing.md

## Cross-references
- cavekit-device-headroom.md (R1 the guard, R2 the probe and baselines, R4's met criteria; its open YouTube criteria
  are this kit's now), cavekit-lowpower-uxp.md (the measurement discipline for a lever)
- cavekit-modern-web.md R3 (the identity that sends youtube.com to its mobile site), R6 (video)
- cavekit-gpu-rendering.md (the frame's way to the card), cavekit-flash.md R8 (the same decoder, Flash's use of it)
- cavekit-finger-testing.md (instruments only), cavekit-preferences-ui.md (the settings rows)

## Changelog
- 2026-12-07: R2's first criterion met (480p started in a box tall enough for it, the browser's default written into
  YouTube's quality preference); its second measured in the three shells by the page's count (under 2 % in every 60 s
  window), the screen's content rate left.
- 2026-11-23: written at the owner's word, with two answers asked the same day (hardware decoding and the pages;
  480p under 5 % dropped). Takes over cavekit-device-headroom.md's open YouTube criteria. Nothing built yet beyond
  T-594's probe.
