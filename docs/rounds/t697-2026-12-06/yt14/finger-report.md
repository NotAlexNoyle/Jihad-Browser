# Finger suite report — 2026-12-07T11:08:35

Shells: mojo. Scripts: 1. 255 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | youtube-seek-quality | **fail** | 22 ok, 8 failed | CHECK FAIL 51-probe-has: the probe's answer [paused=true t=98.9 past90=true grew=false now=medium 640x360 fs=on] lacks [grew=true] / CHECK FAIL 52-probe-has: the probe's answer [paused=true t=98.9 past90=true grew=false now=medium 640x360 fs=on] lacks [paused=false] / CHECK FAIL 58-probe-has: the pr; frames: kept/mojo-youtube-seek-quality-51-probe-has_.jpg, kept/mojo-youtube-seek-quality-52-probe-has_.jpg, kept/mojo-youtube-seek-quality-58-probe-has_.jpg, kept/mojo-youtube-seek-quality-59-probe-has_.jpg, kept/mojo-youtube-seek-quality-66-probe-has_.jpg, kept/mojo-youtube-seek-quality-67-probe-has_.jpg, kept/mojo-youtube-seek-quality-yt-turned-up_.jpg, kept/mojo-youtube-seek-quality-73-probe-has_.jpg, kept/mojo-youtube-seek-quality-74-probe-has_.jpg | cavekit-youtube-acceleration.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (29936/239178204) jihad (start) running, process 29722
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (29943/782150944) jihad-mochi (start) running, process 6835
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (29949/586925905) jihad-mojo (start) running, process 16180
DEVICE ok daemons-mojo: one daemon
DEVICE ok hand-daemon-mojo: none
DEVICE ok hooks-mojo: none
DEVICE ok adapter-gates-mojo: none
DEVICE ok proxy-mojo: network.proxy.type unset
DEVICE ok history-mojo: browser.sessionhistory.max_entries the default
DEVICE ok cards-mojo: none
DEVICE ok audio-lib-mojo: the device's own
DEVICE ok look-mojo: {"returnValue":true,"theme":null}
DEVICE ok gate-files: none in /tmp
DEVICE ok test-pads-enyo: none
DEVICE ok dialog-pipes-enyo: none
DEVICE ok test-pads-mochi: none
DEVICE ok dialog-pipes-mochi: none
DEVICE ok test-pads-mojo: none
DEVICE ok dialog-pipes-mojo: none
DEVICE ok tmp-dumps: none
DEVICE ok volume-subscribers: none without its daemon
DEVICE ok media-scratch: none
DEVICE ok overall: 3% of /tmp used
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### mojo / youtube-seek-quality — fail

    mojo card on https://m.youtube.com/watch?v=dQw4w9WgXcQ: connected at +1 s, load done at +19 s, 27 content frames at +19 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 25-rect sel:video
    WAIT ok 27-line: [jihad-omx] create: 854x480 (shown 854x480), BT.709, limited range; swap-chroma 0, flush mode 1, split-headers 1
    CHECK ok 28-quiet: no line FATAL SIGNAL for 20 s
    CHECK ok 30-quiet: no line FATAL SIGNAL for 5 s
    CHECK ok 32-quiet: no line FATAL SIGNAL for 20 s
    CHECK ok 34-probe-has: the probe's answer holds [now=large]
    CHECK ok 37-probe-has: the probe's answer holds [fwd=true]
    CHECK ok 38-quiet: no line FATAL SIGNAL\|play() refused for 10 s
    CHECK ok 40-probe-has: the probe's answer holds [paused=false]
    CHECK ok 41-probe-has: the probe's answer holds [past90=true]
    CHECK ok 42-probe-has: the probe's answer holds [grew=true]
    CHECK ok 45-probe-has: the probe's answer holds [setPlaybackQualityRange]
    CHECK ok 47-probe-has: the probe's answer holds [asked medium]
    CHECK ok 48-quiet: no line FATAL SIGNAL\|play() refused for 15 s
    CHECK ok 50-probe-has: the probe's answer holds [now=medium]
    CHECK FAIL 51-probe-has: the probe's answer [paused=true t=98.9 past90=true grew=false now=medium 640x360 fs=on] lacks [grew=true]
    CHECK FAIL 52-probe-has: the probe's answer [paused=true t=98.9 past90=true grew=false now=medium 640x360 fs=on] lacks [paused=false]
    CHECK ok 54-probe-has: the probe's answer holds [asked large]
    CHECK ok 55-quiet: no line FATAL SIGNAL\|play() refused for 15 s
    CHECK ok 57-probe-has: the probe's answer holds [now=large]
    CHECK FAIL 58-probe-has: the probe's answer [paused=true t=98.9 past90=true grew=false now=large 854x480 fs=on] lacks [grew=true]
    CHECK FAIL 59-probe-has: the probe's answer [paused=true t=98.9 past90=true grew=false now=large 854x480 fs=on] lacks [paused=false]
    CHECK ok 62-probe-has: the probe's answer holds [asked to leave]
    CHECK ok 63-quiet: no line FATAL SIGNAL\|play() refused for 10 s
    CHECK ok 65-probe-has: the probe's answer holds [fs=none]
    CHECK FAIL 66-probe-has: the probe's answer [paused=true t=98.9 past90=true grew=false now=large 854x480 fs=none] lacks [paused=false]
    CHECK FAIL 67-probe-has: the probe's answer [paused=true t=98.9 past90=true grew=false now=large 854x480 fs=none] lacks [grew=true]
    CHECK ok 70-quiet: no line FATAL SIGNAL\|play() refused for 10 s
    CHECK FAIL 73-probe-has: the probe's answer [paused=true t=98.9 past90=true grew=false now=large 854x480 fs=none] lacks [paused=false]
    CHECK FAIL 74-probe-has: the probe's answer [paused=true t=98.9 past90=true grew=false now=large 854x480 fs=none] lacks [grew=true]

