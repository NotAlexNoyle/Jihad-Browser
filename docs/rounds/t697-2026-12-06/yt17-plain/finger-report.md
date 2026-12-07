# Finger suite report — 2026-12-07T13:42:17

Shells: enyo. Scripts: 1. 298 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | yt-bbb-plain | **pass** | 5 ok, 0 failed | CHECK ok 19-quiet: no line FATAL SIGNAL\/play() refused for 60 s; frames: kept/enyo-yt-bbb-plain-yt-bbb-plain-1min_.jpg, kept/enyo-yt-bbb-plain-yt-bbb-plain-3min_.jpg | cavekit-youtube-acceleration.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (39205/68513001) jihad (start) running, process 16511
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (39209/833921297) jihad-mochi (start) running, process 11718
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (39214/159560406) jihad-mojo (start) running, process 23686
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

### enyo / yt-bbb-plain — pass

    enyo card on https://m.youtube.com/watch?v=aqz-KE-bpKQ: connected at +2 s, load done at +21 s, 16 content frames at +21 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 12-rect sel:video
    CHECK ok 14-quiet: no line FATAL SIGNAL for 20 s
    CHECK ok 16-quiet: no line FATAL SIGNAL\|play() refused for 60 s
    CHECK ok 18-quiet: no line FATAL SIGNAL\|play() refused for 60 s
    CHECK ok 19-quiet: no line FATAL SIGNAL\|play() refused for 60 s

