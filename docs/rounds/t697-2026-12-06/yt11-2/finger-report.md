# Finger suite report — 2026-12-07T09:28:20

Shells: enyo. Scripts: 1. 264 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | yt-land-480 | **pass** | 8 ok, 0 failed | CHECK ok 31-probe-has: the probe's answer holds [paused=false]; frames: kept/enyo-yt-land-480-yt-land_.jpg | cavekit-youtube-acceleration.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (23911/844706482) jihad (start) running, process 32510
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (23927/226028108) jihad-mochi (start) running, process 1784
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (23939/633701291) jihad-mojo (start) running, process 14548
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

### enyo / yt-land-480 — pass

    enyo card on https://m.youtube.com/watch?v=dQw4w9WgXcQ: connected at +2 s, load done at +21 s, 16 content frames at +21 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 15-rect sel:video
    WAIT ok 17-line: [jihad-omx] create: 640x360 (shown 640x360), BT.709, limited range; swap-chroma 0, flush mode 1, split-headers 1
    CHECK ok 18-quiet: no line FATAL SIGNAL for 20 s
    CHECK ok 20-quiet: no line FATAL SIGNAL for 5 s
    CHECK ok 22-quiet: no line FATAL SIGNAL for 20 s
    CHECK ok 24-quiet: no line FATAL SIGNAL for 10 s
    CHECK ok 27-quiet: no line FATAL SIGNAL for 60 s
    CHECK ok 31-probe-has: the probe's answer holds [paused=false]

