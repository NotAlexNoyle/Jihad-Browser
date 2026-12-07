# Finger suite report — 2026-12-07T09:02:44

Shells: enyo. Scripts: 1. 230 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | yt-fs-480 | **fail** | 5 ok, 1 failed | CHECK FAIL 24-probe-has: the probe's answer [t=0.0 total=0 dropped=0 paused=true size=0x0] lacks [paused=false]; frames: kept/enyo-yt-fs-480-yt-fs_.jpg, kept/enyo-yt-fs-480-24-probe-has_.jpg | cavekit-youtube-acceleration.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (22350/711381896) jihad (start) running, process 32313
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (22359/826641301) jihad-mochi (start) running, process 2886
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (22367/999244410) jihad-mojo (start) running, process 23301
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

### enyo / yt-fs-480 — fail

    enyo card on https://m.youtube.com/watch?v=ZgZM0ewM4lU: connected at +2 s, load done at +22 s, 12 content frames at +22 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 13-rect sel:video
    WAIT ok 15-line: [jihad-omx] create: 640x360 (shown 640x360), BT.709, limited range; swap-chroma 0, flush mode 1, split-headers 1
    CHECK ok 16-quiet: no line FATAL SIGNAL for 25 s
    CHECK ok 18-quiet: no line FATAL SIGNAL for 20 s
    CHECK ok 21-quiet: no line FATAL SIGNAL for 60 s
    CHECK FAIL 24-probe-has: the probe's answer [t=0.0 total=0 dropped=0 paused=true size=0x0] lacks [paused=false]

