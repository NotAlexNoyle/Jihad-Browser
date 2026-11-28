# Finger suite report — 2026-11-28T00:52:41

Shells: enyo. Scripts: 1. 135 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | photos-probe | **fail** | 1 ok, 1 failed | CHECK FAIL 12-wait-line: no line saveImage q=-1: saved within the bound; frames: kept/enyo-photos-probe-12-wait-line_.jpg | cavekit-image-menu.md R4 |

## The device at the end

```
DEVICE ok job-enyo: (183111/823019049) jihad (start) running, process 30457
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (183117/178909567) jihad-mochi (start) running, process 23566
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (183122/458111047) jihad-mojo (start) running, process 19410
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
DEVICE FAIL media-scratch: /media/internal/jihad-finger 
DEVICE FAIL overall: 1% of /tmp used
novacom: unexpected EOF from server
```

## Every test's lines

### enyo / photos-probe — fail

    enyo card on http://192.168.1.245:8077/jihad-image-menu.html?v=2: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 10-text state = [loaded]
    CHECK FAIL 12-wait-line: no line saveImage q=-1: saved within the bound

