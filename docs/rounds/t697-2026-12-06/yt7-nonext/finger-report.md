# Finger suite report — 2026-12-07T07:31:27

Shells: enyo. Scripts: 1. 176 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | youtube-no-next | **fail** | 5 ok, 1 failed | CHECK FAIL 17-url: load done uri=[https://m.youtube.com/watch?<13 bytes>] lacks jNQXAC9IVRw; frames: kept/enyo-youtube-no-next-17-url_.jpg | cavekit-device-headroom.md R4 |

## The device at the end

```
DEVICE ok job-enyo: (16830/385327557) jihad (start) running, process 22215
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (16836/141142371) jihad-mochi (start) running, process 14558
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (16841/593846961) jihad-mojo (start) running, process 15724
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

### enyo / youtube-no-next — fail

    enyo card on https://m.youtube.com/watch?v=jNQXAC9IVRw: connected at +2 s, load done at +21 s, 21 content frames at +21 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 9-rect sel:video
    WAIT ok 11-line: [jihad-bs] js-console (no source):0:0 compat: youtube [m.youtube.com] play() allowed: 2206 ms after a click
    CHECK ok 13-probe-has: the probe's answer holds ["paused":false]
    CHECK ok 14-quiet: no line play() allowed for 70 s
    CHECK ok 16-probe-has: the probe's answer holds ["paused":true]
    CHECK FAIL 17-url: load done uri=[https://m.youtube.com/watch?<13 bytes>] lacks jNQXAC9IVRw

