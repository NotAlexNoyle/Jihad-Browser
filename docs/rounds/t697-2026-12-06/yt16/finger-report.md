# Finger suite report — 2026-12-07T13:07:05

Shells: mojo. Scripts: 1. 381 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | youtube-seek-quality | **fail** | 26 ok, 4 failed | kernel keyboard: up; frames: kept/mojo-youtube-seek-quality-40-probe-has_.jpg, kept/mojo-youtube-seek-quality-44-probe-has_.jpg, kept/mojo-youtube-seek-quality-71-probe-has_.jpg, kept/mojo-youtube-seek-quality-74-probe-has_.jpg, kept/mojo-youtube-seek-quality-yt-turned-up_.jpg | cavekit-youtube-acceleration.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (37173/158615173) jihad (start) running, process 31168
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (37179/407874430) jihad-mochi (start) running, process 11718
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (37184/573702578) jihad-mojo (start) running, process 23686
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
DEVICE ok overall: 2% of /tmp used
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### mojo / youtube-seek-quality — fail

    mojo card on https://m.youtube.com/watch?v=dQw4w9WgXcQ: connected at +3 s, load done at +22 s, 13 content frames at +22 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 28-rect sel:video
    WAIT ok 30-line: [jihad-omx] create: 854x480 (shown 854x480), BT.709, limited range; swap-chroma 0, flush mode 1, split-headers 1
    CHECK ok 31-quiet: no line FATAL SIGNAL for 20 s
    CHECK ok 33-quiet: no line FATAL SIGNAL for 5 s
    CHECK ok 35-quiet: no line FATAL SIGNAL for 20 s
    CHECK ok 37-probe-has: the probe's answer holds [now=large]
    CHECK FAIL 40-probe-has: the probe's answer [threw ReferenceError: w is not defined] lacks [fwd=true]
    CHECK ok 41-quiet: no line FATAL SIGNAL\|play() refused for 10 s
    CHECK ok 43-probe-has: the probe's answer holds [paused=false]
    CHECK FAIL 44-probe-has: the probe's answer [paused=false t=38.0 past90=false grew=true now=large 854x480 fs=on] lacks [past90=true]
    CHECK ok 45-probe-has: the probe's answer holds [grew=true]
    CHECK ok 48-probe-has: the probe's answer holds [setPlaybackQualityRange]
    CHECK ok 55-probe-has: the probe's answer holds [asked medium]
    CHECK ok 56-quiet: no line FATAL SIGNAL\|play() refused for 15 s
    CHECK ok 58-probe-has: the probe's answer holds [now=medium]
    CHECK ok 59-probe-has: the probe's answer holds [grew=true]
    CHECK ok 60-probe-has: the probe's answer holds [paused=false]
    CHECK ok 63-probe-has: the probe's answer holds [asked large]
    CHECK ok 64-quiet: no line FATAL SIGNAL\|play() refused for 15 s
    CHECK ok 66-probe-has: the probe's answer holds [now=large]
    CHECK ok 67-probe-has: the probe's answer holds [grew=true]
    CHECK ok 68-probe-has: the probe's answer holds [paused=false]
    CHECK FAIL 71-probe-has: the probe's answer [threw ReferenceError: w is not defined] lacks [asked to leave]
    CHECK ok 72-quiet: no line FATAL SIGNAL\|play() refused for 10 s
    CHECK FAIL 74-probe-has: the probe's answer [paused=false t=83.1 past90=false grew=true now=large 854x480 fs=on] lacks [fs=none]
    CHECK ok 75-probe-has: the probe's answer holds [paused=false]
    CHECK ok 76-probe-has: the probe's answer holds [grew=true]
    CHECK ok 79-quiet: no line FATAL SIGNAL\|play() refused for 10 s
    CHECK ok 82-probe-has: the probe's answer holds [paused=false]
    CHECK ok 83-probe-has: the probe's answer holds [grew=true]

