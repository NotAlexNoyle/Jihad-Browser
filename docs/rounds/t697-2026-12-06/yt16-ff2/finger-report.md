# Finger suite report — 2026-12-07T13:21:48

Shells: enyo. Scripts: 1. 162 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | youtube-first-frame-sw | **pass** | 7 ok, 0 failed | CHECK ok 23-probe-lacks: the probe's answer lacks [first=none]; frames: kept/enyo-youtube-first-frame-sw-yt-first-sw_.jpg | cavekit-youtube-acceleration.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (37835/772657710) jihad (start) running, process 21015
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (37841/976110006) jihad-mochi (start) running, process 11718
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (37848/625662004) jihad-mojo (start) running, process 23686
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

### enyo / youtube-first-frame-sw — pass

    enyo card on https://m.youtube.com/watch?v=dQw4w9WgXcQ: connected at +2 s, load done at +18 s, 6 content frames at +18 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_G
    WAIT ok 13-rect sel:video
    CHECK ok 15-probe-has: the probe's answer holds [armed video]
    CHECK ok 17-quiet: no line jihad-omx. create\|FATAL SIGNAL\|play() refused for 45 s
    WAIT ok 18-line: [jihad-bs] js-console (no source):0:0 compat: youtube [m.youtube.com] play() allowed: the player carrying on a start 34 s ago on the same page (click 38 s ago, 9 pictures shown)
    CHECK ok 19-quiet: no line jihad-omx. create\|FATAL SIGNAL\|play() refused for 15 s
    CHECK ok 22-probe-has: the probe's answer holds [tap=ok]
    CHECK ok 23-probe-lacks: the probe's answer lacks [first=none]

