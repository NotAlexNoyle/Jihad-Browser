# Finger suite report — 2026-12-07T11:24:48

Shells: enyo. Scripts: 1. 828 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | youtube-10min | **fail** | 20 ok, 2 failed | CHECK FAIL 83-probe-has: the probe's answer [all dropped 0 of 0 (? %) bad=10 of 10 resets=1 paused=true now=large 0x0] lacks [bad=0 of 10] / CHECK FAIL 84-probe-has: the probe's answer [all dropped 0 of 0 (? %) bad=10 of 10 resets=1 paused=true now=large 0x0] lacks [paused=false]; frames: kept/enyo-youtube-10min-yt-10min_.jpg, kept/enyo-youtube-10min-83-probe-has_.jpg, kept/enyo-youtube-10min-84-probe-has_.jpg | cavekit-youtube-acceleration.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (31483/279059533) jihad (start) running, process 31405
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (31488/712330051) jihad-mochi (start) running, process 6835
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (31494/309174197) jihad-mojo (start) running, process 16180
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

### enyo / youtube-10min — fail

    enyo card on https://m.youtube.com/watch?v=rFZHOHl-L8A: connected at +1 s, load done at +20 s, 17 content frames at +20 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 32-rect sel:video
    WAIT ok 34-line: [jihad-omx] create: 854x480 (shown 854x480), BT.709, limited range; swap-chroma 0, flush mode 1, split-headers 1
    CHECK ok 35-quiet: no line FATAL SIGNAL for 20 s
    CHECK ok 37-quiet: no line FATAL SIGNAL for 5 s
    CHECK ok 39-quiet: no line FATAL SIGNAL for 20 s
    CHECK ok 41-probe-has: the probe's answer holds [now=large]
    CHECK ok 43-quiet: no line FATAL SIGNAL\|play() refused for 60 s
    CHECK ok 47-probe-has: the probe's answer holds [paused=false]
    CHECK ok 49-quiet: no line FATAL SIGNAL\|play() refused for 60 s
    CHECK ok 52-quiet: no line FATAL SIGNAL\|play() refused for 60 s
    CHECK ok 55-quiet: no line FATAL SIGNAL\|play() refused for 60 s
    CHECK ok 58-quiet: no line FATAL SIGNAL\|play() refused for 60 s
    CHECK ok 61-quiet: no line FATAL SIGNAL\|play() refused for 60 s
    CHECK ok 64-quiet: no line FATAL SIGNAL\|play() refused for 60 s
    CHECK ok 67-quiet: no line FATAL SIGNAL\|play() refused for 60 s
    CHECK ok 70-quiet: no line FATAL SIGNAL\|play() refused for 60 s
    CHECK ok 73-quiet: no line FATAL SIGNAL\|play() refused for 60 s
    CHECK ok 76-quiet: no line FATAL SIGNAL\|play() refused for 60 s
    CHECK ok 80-rss-within: the daemon's resident memory 265144 kB, -41916 kB from the mark (at most 20480)
    CHECK FAIL 83-probe-has: the probe's answer [all dropped 0 of 0 (? %) bad=10 of 10 resets=1 paused=true now=large 0x0] lacks [bad=0 of 10]
    CHECK FAIL 84-probe-has: the probe's answer [all dropped 0 of 0 (? %) bad=10 of 10 resets=1 paused=true now=large 0x0] lacks [paused=false]
    CHECK ok 85-probe-has: the probe's answer holds [now=large]

