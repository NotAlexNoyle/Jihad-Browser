# Finger suite report — 2026-11-22T11:55:50

Shells: enyo. Scripts: 1. 94 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-video-flowplayer | **fail** | 8 ok, 1 failed | CHECK FAIL 15-flash-rate: content 0,83-478,511: 3.0 s, flips 15 (5.0/s), changes 0 (0.0/s), reads 18, distinct 1, spacing median 189 p90 212 max 212 ms (wanted 5..40/s); frames: kept/enyo-flash-video-flowplayer-15-flash-rate_.jpg | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (54971/161248021) jihad (start) running, process 21764
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (54976/482769204) jihad-mochi (start) running, process 10937
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (54981/48244462) jihad-mojo (start) running, process 22714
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
DEVICE ok device-scripts: none left in /tmp
DEVICE ok test-pads-enyo: none
DEVICE ok dialog-pipes-enyo: none
DEVICE ok test-pads-mochi: none
DEVICE ok dialog-pipes-mochi: none
DEVICE ok test-pads-mojo: none
DEVICE ok dialog-pipes-mojo: none
DEVICE ok tmp-dumps: none
DEVICE ok volume-subscribers: none without its daemon
DEVICE ok media-scratch: none
DEVICE ok overall: 47% of /tmp used
```

## Every test's lines

### enyo / flash-video-flowplayer — fail

    enyo card on http://192.168.1.245:8097/title/i004-vp6a: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 10-rect m
    WAIT ok 11-content m
    CHECK ok 12-flash-rate: content 0,83-478,511: 5.0 s, flips 74 (14.8/s), changes 74 (14.8/s), reads 75, distinct 75, spacing median 67 p90 83 max 110 ms (wanted 5..40/s)
    CHECK ok 13-audio: the movie's audio: open running audible
    CHECK ok 14-flash-drawn: drawn: region 0,83-478,511: colours 4096 hash 6b8e994c rows 428 uniform 103 light 83-483 blue none
    CHECK FAIL 15-flash-rate: content 0,83-478,511: 3.0 s, flips 15 (5.0/s), changes 0 (0.0/s), reads 18, distinct 1, spacing median 189 p90 212 max 212 ms (wanted 5..40/s)
    WAIT ok 16-still m
    CHECK ok 17-flash-drawn: drawn: region 0,83-478,511: colours 4096 hash 6b8e994c rows 428 uniform 103 light 83-483 blue none
    CHECK ok 18-plugin: plugin-container 19376: alive (state S, cpu ticks 817 to 830)

