# Finger suite report — 2026-12-07T08:10:32

Shells: enyo. Scripts: 1. 94 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | yt-quality-keys | **pass** | 2 ok, 0 failed | CHECK ok 14-probe-has: the probe's answer holds ["n":] | cavekit-youtube-acceleration.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (19095/425434525) jihad (start) running, process 18416
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (19101/45519710) jihad-mochi (start) running, process 12558
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (19106/34873191) jihad-mojo (start) running, process 3782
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

### enyo / yt-quality-keys — pass

    enyo card on https://m.youtube.com/watch?v=ZgZM0ewM4lU: connected at +2 s, load done at +21 s, 22 content frames at +21 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 12-rect sel:video
    CHECK ok 14-probe-has: the probe's answer holds ["n":]

