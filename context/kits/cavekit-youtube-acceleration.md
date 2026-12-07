---
created: "2026-11-23"
last_edited: "2026-12-07"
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

**Where it stands (2026-12-07, 11:30 AM New York):** the device's hardware H.264 decoder plays a page's video (engine
patches 0145 to 0152; T-695, T-696), its pictures the software decoder's to the number at 360, 480 and 720 rows (Enyo;
360 rows in Mochi and Mojo). YouTube plays on it at 480p in landscape full screen in the three shells, under 2 % of its frames
dropped in every 60 s window of nine runs, the daemon at 124 to 128 % of a core and 271 to 370 MB (T-697,
docs/rounds/t697-2026-12-06 yt13). It is off by default: Settings' Hardware video decoding row waits for R1. Met: 4 of
26 criteria (R1's picture, the page, two videos; R2's 480 rows). Open in R1: a seek and a resume after the give-back
within a second, the engine's media page, the next video's hardware after a failure, a closed card's give-back, the
HTML half of the Flash-after run (hw21, being run again), the setting's device round (hw22, queued), webOS 3.0.5 (a
stock device). Open in R2: the screen's content rate, 720p (not offered in a
576-row box), the first frame's time, a seek and a quality change, ten minutes (the last three being measured: yt14).
R3 not begun; R4 waits for T-698.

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
  video uses can be read by a tool (and is shown on the engine's media page) *(2026-12-07, T-695: decoded in hardware
  from a file served over HTTP and through Media Source Extensions at 640x360 (baseline and main), 854x480 and 1280x720
  (high), 30 pictures a second: every size in Enyo (hw2, hw3), 360 rows and Media Source in Mochi and Mojo (hw8,
  docs/rounds/t695-2026-12-05); YouTube's own Media Source stream in the three shells (docs/rounds/t697-2026-12-06
  yt7, yt13). Which decoder plays is read by a tool from the daemon's log, the module's "open: executing" and "not
  taken" lines that the suite's scripts wait on. Left: the engine's media page names no decoder)*
- [x] The picture is right: frames of a reference clip decoded in hardware match the same frames decoded in software
  within a stated tolerance (colours, no tiles or stripes, no green edge), at 360, 480 and 720 rows *(2026-12-06, T-695: every capture of the hardware's picture is the software decoder's to the number at 640x360, 854x480 and 1280x720, from a file, through Media Source Extensions and across a change of size: docs/rounds/t695-2026-12-05, hw2, hw3, hw8)*
- [x] The video is part of the page as before: it scrolls, zooms and rotates with the page, takes CSS, sits under
  what the page lays over it (controls, captions), plays full screen, and its sound stays within 100 ms of its picture *(2026-12-06, T-695/T-718: the hardware video under a label and a caption, with rounded corners, a tall page scrolled, zoomed and turned to a landscape: as software's (hw9); under a CSS rotation drawn whole since engine 0151 (hw14; it collapsed before, with either decoder); full screen in Enyo, Mochi and Mojo (engine 0149, hw11, hw13); the sound within 100 ms of its picture in the three shells with the sink's lead (engine 0148, hw6, hw8): docs/rounds/t695-2026-12-05)*
- [ ] Pause, resume, a seek, the clip's end and a change of size in mid-stream (360 to 480 rows, as an adaptive
  stream does) each go on within a second, with no stale or torn frame shown *(2026-12-06, T-695/T-696: a pause 4 to
  82 ms and a resume 96 to 352 ms (hw3, hw4, hw8); the change of size in one source buffer (640x360 main to 854x480
  high) with the pictures still the software decoder's to the number (hw3, hw8); the clip played to its end in the
  straight plays (hw3, hw6); a seek 720 to 1132 ms in the three shells, the software decoder's alike (1194 ms, hw3); a
  resume after the decoder was given back 1.2 to 1.4 s (a new open and the decode from the key picture before the
  position, hw10). Left: a seek, and a resume after the give-back, within a second)*
- [ ] **Software is the fallback, by itself**: when the hardware decoder cannot be opened (dead since a boot, held by
  another process, refusing the stream), the video plays in software within three seconds, the page is told of no
  error, and the next video tries the hardware again *(2026-12-06, T-696, engine 0147: an open refused, an open that
  hangs, the component's error and pictures that stop in mid-stream each go on in software inside the three seconds (2
  to 11 ms after a refused open, the hung one given up at 1.5 s, the stopped pictures at 2.0 s), the page told of no
  error, the clock's longest stand-still 2 to 114 ms (Enyo, hw4, hw6, hw8; a refused open in Mochi and Mojo, hw8); a
  second video while the first holds the decoder plays in software (the three shells, hw4, hw8). After a failure the
  module asks no hardware for 2000 ms. Left: the next video taking the hardware again after a failure, read on the
  device)*
- [ ] The decoder is held only while a video plays in a card in front: a paused video, a card behind another and a
  closed card give it and its memory back within five seconds, and Flash video in another card plays after
  *(2026-12-06/07, T-696: given back 4 s after a pause in the three shells (hw4, hw8; Mochi three of three in hw10)
  and behind another app, the close 16 to 29 ms (hw6, hw8; 9 to 13 s before the daemon's children stopped holding
  its pipe, bb3cc746), the hardware taken again back in front. A Flash H.264 video in a second card played to its end,
  drawn, after an HTML video on the hardware decoder was paused, in Enyo, Mochi and Mojo (`flash-after-html-video`,
  hw20); the HTML video's own checks missed its start (it began during the page's load), so that half is being run
  again (hw21). Left: a closed card, and hw21's HTML half)*
- [x] Two videos at once (one page, or two cards): one has the hardware and the other plays in software; neither
  fails *(2026-12-06, T-696: the second video told "the hardware decoder is held" and plays in software, both clocks moving, in Enyo, Mochi and Mojo: hw4, hw8)*
- [ ] A setting turns hardware decoding off, and it is on by default only when the criteria above are met
  *(2026-12-07, T-696: the Hardware video decoding row in the three shells' about:settings, bound to
  `media.jihad-omx.enabled`, its default written in the platform's prefs as the engine's own, off, until this
  requirement is met; a host test passes 9 of 9 (`prefs-hwvideo-row`). Left: its device round, `settings-hwvideo-row`
  in the three shells (hw22, queued))* *(2026-12-07: the setting is built and works in the three shells (hw22: off, no decoder made; on, one made); the default stays off until R1's other criteria are met: this criterion closes when it is turned on)*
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
  menu only if it too stays under 10 % *(2026-12-07, T-697: not offered on this device: YouTube offers no level
  taller than its player's box, and the tallest box here, landscape full screen, is 1024x576, its levels 480p and
  under (yt11). Open)*
- [ ] From the tap on a video to its first frame takes no longer than before the change, recorded *(2026-12-07:
  `youtube-first-frame-hw` and `-sw` written, being measured in Enyo (yt14). On the clip page the hardware's first
  picture came 0.2 to 1.5 s later than software's, the open's half second (docs/rounds/t695-2026-12-05 hw3))*
- [ ] A seek, a change of quality, full screen and a rotation of the device each leave the video playing
  *(2026-12-07: full screen and a turn to landscape, with the player's own change from 360p to 480p after them, left
  the video playing in nine runs of nine (yt13). A seek, a change of quality from the player's menu, leaving full
  screen and turning back: `youtube-seek-quality`, being measured in the three shells (yt14))*
- [ ] Ten minutes of play: memory does not grow by more than 20 MB after the first minute, the dropped frames stay
  under the bar, and the device answers throughout (cavekit-device-headroom.md R1's probes) *(2026-12-07:
  `youtube-10min` written, being measured in Enyo (yt14))*
- [ ] What is already met stays met: nothing plays by itself (`youtube-no-next`, `youtube-feed-no-preview`)
  *(2026-12-07, T-697: the play gate (`jihadWebCompat.js` YT_QUIET) lets a start the person made carry on for 60 s
  while the page keeps the watch address it had at that start, so a pre-roll ad and then the video play (it had
  refused the video itself and left it at 0:00: yt3 to yt7); autonav moves the address first and a feed preview never
  had a person's start, so neither plays. `youtube-no-next` passes in Enyo on the new gate, reading the page's own
  address (yt12; the daemon's load line no longer carries the query since T-711). Left: the three shells and
  `youtube-feed-no-preview`, at the end (R4))*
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
  the gain is the browser's and not one site's *(2026-12-06, T-695, the hardware decoder, 30 s at 30 pictures a
  second: 480 rows started 5 s after the page's load 11 and 16 of 899 dropped (1.2 to 1.8 %, hw19), started with the
  load 91 to 129 (hw18, hw19: the start shares both cores with the load); 360 rows 36 to 52 of 899 (4.0 to 5.8 %, hw3,
  hw11); 720 rows 325 to 633 of 902 (36 to 70 %, hw3, hw11). docs/rounds/t695-2026-12-05. Left: 720 rows, and 360
  rows read again after the load)*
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
- 2026-12-07: everything since 2026-11-23. The hardware decoder module built and run on the device (engine 0145 to
  0152: the module, the shared planar image, the give-back, the video sink's lead (125 ms by the platform's prefs), a page's full screen in the
  card, the CPU band compositor's video leaf (off), no edge antialiasing on the GPU path, the skip threshold; T-695,
  T-696, T-718). R1: the picture, the page and two videos met (2026-12-06, hw2 to hw14); evidence and what is left
  added to the format, the steps, the fallback, the give-back (the Flash part of `flash-after-html-video` played in the
  three shells, hw20; its HTML half run again in hw21) and the setting (the Settings row, default off; hw22 queued).
  R2: the first criterion met (YouTube offers no level taller than its box; the browser's 480 rows written into
  YouTube's quality preference when none is kept; 480p in landscape full screen in the three shells); the second
  measured by the page's count in nine runs (under 2 % dropped in every 60 s window, the daemon 124 to 128 % of a core,
  271 to 370 MB), the screen's content rate left; the play gate keyed on the watch address (a pre-roll ad then the
  video); the first frame, a seek and quality, and ten minutes being measured (yt14). R4: the project's clips read at
  360, 480 and 720 rows. A status paragraph added under the owner's answers.
- 2026-11-23: written at the owner's word, with two answers asked the same day (hardware decoding and the pages;
  480p under 5 % dropped). Takes over cavekit-device-headroom.md's open YouTube criteria. Nothing built yet beyond
  T-594's probe.
