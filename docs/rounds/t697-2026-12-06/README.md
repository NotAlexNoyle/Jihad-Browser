# T-697: YouTube at 480p with the hardware decoder (2026-12-06 on)

The 30 s clip measurements are in docs/rounds/t695-2026-12-05 (hw16-hw19). Here: YouTube itself.

## yt1, yt2: YouTube's watch page, the hardware decoder on and off (2026-12-07, 4:47 and 5:41 AM)

`tools/device/finger/yt-play-hw.sh` (yt-play.sh with `media.jihad-omx.enabled` set for the run): the lite technique,
rows capped at 480 (YouTube picked 640x360 every time), the play tapped at 25 s, 60 s measured, the page's probe 75 s
after its root.
- Software: 225 of 1449 dropped (15.5 %), 325 of 1155 (28 %); one run of yt1 gave no probe.
- Hardware: **one run of five played** (yt1 run 3: 2 of 709 dropped, 0.3 %, the video at 23 s when probed); the
  other four stayed at 0:00 with YouTube's spinner, then its poster (kept frames `yt2-<k>-hw1-a.png` 30 s into the play,
  `-b` at the end). The module logged decoders created and opened, one given back as "all of the video is decoded"
  (the state machine's Completed, which releases decoders: upstream's own rule) and another created that never said
  it opened. yt3 traces it (JIHAD_OMX_TRACE, the daemon log kept from the first decoder).
