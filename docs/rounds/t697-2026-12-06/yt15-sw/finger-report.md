# Finger suite report — 2026-12-07T12:39:46

Shells: enyo. Scripts: 1. 409 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | yt-live-sw | **fail** | 9 ok, 1 failed | CHECK FAIL 25-probe-has: the probe's answer [m0 total=0 dropped=0 paused=true 0x0] lacks [paused=false]; frames: kept/enyo-yt-live-sw-25-probe-has_.jpg, kept/enyo-yt-live-sw-yt-live-sw_.jpg | cavekit-youtube-acceleration.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (35565/141223631) jihad (start) running, process 17373
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (35570/218114000) jihad-mochi (start) running, process 18486
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (35575/187379630) jihad-mojo (start) running, process 26188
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
DEVICE ok overall: 4% of /tmp used
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### enyo / yt-live-sw — fail

    enyo card on https://m.youtube.com/watch?v=rFZHOHl-L8A: connected at +2 s, load done at +20 s, 12 content frames at +20 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 12-rect sel:video
    CHECK ok 14-quiet: no line jihad-omx. create for 20 s
    CHECK ok 15-quiet: no line FATAL SIGNAL for 20 s
    CHECK ok 17-quiet: no line FATAL SIGNAL for 5 s
    CHECK ok 19-quiet: no line FATAL SIGNAL for 20 s
    CHECK ok 21-quiet: no line FATAL SIGNAL\|play() refused for 60 s
    CHECK FAIL 25-probe-has: the probe's answer [m0 total=0 dropped=0 paused=true 0x0] lacks [paused=false]
    CHECK ok 26-quiet: no line FATAL SIGNAL\|play() refused for 60 s
    CHECK ok 29-quiet: no line FATAL SIGNAL\|play() refused for 60 s
    CHECK ok 32-quiet: no line FATAL SIGNAL\|play() refused for 60 s

