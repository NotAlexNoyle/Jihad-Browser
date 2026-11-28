# Finger suite report — 2026-11-28T05:47:38

Shells: enyo. Scripts: 1. 65 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | photos-probe | **pass** | 2 ok, 0 failed | WAIT ok 12-line: [jihad-bs] saveImage q=-1: saved (215 bytes) in the folder asked, shown, a name of 16 characters | cavekit-image-menu.md R4 |

## The device at the end

```
DEVICE ok job-enyo: (200742/944777857) jihad (start) running, process 9467
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (200746/726347337) jihad-mochi (start) running, process 32303
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (200750/339235189) jihad-mojo (start) running, process 4163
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
DEVICE FAIL tmp-dumps: /tmp/fl-restart.png 
DEVICE ok volume-subscribers: none without its daemon
DEVICE ok media-scratch: none
DEVICE FAIL overall: 47% of /tmp used
novacom: unexpected EOF from server
```

## Every test's lines

### enyo / photos-probe — pass

    enyo card on http://192.168.1.245:8077/jihad-image-menu.html?v=2: connected at +2 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 10-text state = [loaded]
    WAIT ok 12-line: [jihad-bs] saveImage q=-1: saved (215 bytes) in the folder asked, shown, a name of 16 characters

