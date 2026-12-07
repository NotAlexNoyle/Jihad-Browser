# Finger suite report — 2026-12-07T11:15:46

Shells: enyo. Scripts: 1. 213 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | youtube-first-frame-sw | **fail** | 4 ok, 3 failed | CHECK FAIL 17-wait-quiet: the line came: [jihad-bs] js-console (no source):0:0 compat: youtube [m.youtube.com] play() refused: 32 s since the last gesture (click); no start of this element / CHECK FAIL 18-wait-line: no line play() allowed within the bound / CHECK FAIL 23-probe-lacks: the probe's ans; frames: kept/enyo-youtube-first-frame-sw-17-wait-quiet_.jpg, kept/enyo-youtube-first-frame-sw-18-wait-line_.jpg, kept/enyo-youtube-first-frame-sw-yt-first-sw_.jpg, kept/enyo-youtube-first-frame-sw-23-probe-lacks_.jpg | cavekit-youtube-acceleration.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (30326/692890869) jihad (start) running, process 32297
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (30333/286947164) jihad-mochi (start) running, process 6835
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (30337/685321385) jihad-mojo (start) running, process 16180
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

### enyo / youtube-first-frame-sw — fail

    enyo card on https://m.youtube.com/watch?v=dQw4w9WgXcQ: connected at +2 s, load done at +24 s, 59 content frames at +24 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 13-rect sel:video
    CHECK ok 15-probe-has: the probe's answer holds [armed video]
    CHECK FAIL 17-wait-quiet: the line came: [jihad-bs] js-console (no source):0:0 compat: youtube [m.youtube.com] play() refused: 32 s since the last gesture (click); no start of this element
    CHECK FAIL 18-wait-line: no line play() allowed within the bound
    CHECK ok 19-quiet: no line jihad-omx. create\|FATAL SIGNAL\|play() refused for 15 s
    CHECK ok 22-probe-has: the probe's answer holds [tap=ok]
    CHECK FAIL 23-probe-lacks: the probe's answer [tap=ok pre=0 first=none dur=-1 video=none playing=none] holds [first=none]

