# Finger suite report — 2026-12-07T13:47:17

Shells: enyo. Scripts: 1. 411 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | yt-bbb-sw | **fail** | 9 ok, 1 failed | CHECK FAIL 26-probe-has: the probe's answer [m0 total=0 dropped=0 paused=true 0x0] lacks [paused=false]; frames: kept/enyo-yt-bbb-sw-26-probe-has_.jpg, kept/enyo-yt-bbb-sw-yt-bbb-sw_.jpg | cavekit-youtube-acceleration.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (39616/368182403) jihad (start) running, process 27644
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (39621/433552328) jihad-mochi (start) running, process 11718
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (39627/554758401) jihad-mojo (start) running, process 23686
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

### enyo / yt-bbb-sw — fail

    enyo card on https://m.youtube.com/watch?v=aqz-KE-bpKQ: connected at +2 s, load done at +19 s, 10 content frames at +19 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 13-rect sel:video
    CHECK ok 15-quiet: no line jihad-omx. create for 20 s
    CHECK ok 16-quiet: no line FATAL SIGNAL for 20 s
    CHECK ok 18-quiet: no line FATAL SIGNAL for 5 s
    CHECK ok 20-quiet: no line FATAL SIGNAL for 20 s
    CHECK ok 22-quiet: no line FATAL SIGNAL\|play() refused for 60 s
    CHECK FAIL 26-probe-has: the probe's answer [m0 total=0 dropped=0 paused=true 0x0] lacks [paused=false]
    CHECK ok 27-quiet: no line FATAL SIGNAL\|play() refused for 60 s
    CHECK ok 30-quiet: no line FATAL SIGNAL\|play() refused for 60 s
    CHECK ok 33-quiet: no line FATAL SIGNAL\|play() refused for 60 s

