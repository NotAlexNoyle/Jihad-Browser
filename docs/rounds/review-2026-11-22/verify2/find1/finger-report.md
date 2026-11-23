# Finger suite report — 2026-11-23T03:00:04

Shells: enyo. Scripts: 1. 127 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | find-field-many | **fail** | 9 ok, 3 failed | CHECK FAIL 33-probe-has: the probe's answer [sel5/] lacks [sel0/dark] / CHECK FAIL 41-wait-line: no line find-result: {'index':0, within the bound / CHECK FAIL 43-probe-has: the probe's answer [sel5/p1] lacks [sel0/end]; frames: kept/enyo-find-field-many-33-probe-has_.jpg, kept/enyo-find-field-many-41-wait-line_.jpg, kept/enyo-find-field-many-43-probe-has_.jpg | cavekit-find-on-page.md R2, R3, R4 |

## The device at the end

```
DEVICE ok job-enyo: (109239/810188914) jihad (start) running, process 18575
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (109253/4134096) jihad-mochi (start) running, process 13492
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (109263/610801799) jihad-mojo (start) running, process 14424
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
DEVICE ok overall: 48% of /tmp used
```

## Every test's lines

### enyo / find-field-many — fail

    enyo card on http://192.168.1.245:8077/jihad-find.html?field=zebra&many=1100&v=1: connected at +3 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express 
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 133 landed on document y 51)
    WAIT ok 17-line: [jihad-bs] notify: find-result: {"index":0,"total":870,"more":true,"wrapped":false} (pushed)
    WAIT ok 20-line: [jihad-bs] notify: find-result: {"index":0,"total":792,"more":true,"wrapped":false} (pushed)
    CHECK ok 22-probe-has: the probe's answer holds [sel0|end]
    WAIT ok 25-line: [jihad-bs] notify: find-result: {"index":0,"total":152,"more":true,"wrapped":false} (pushed)
    CHECK ok 26-visible: field on the screen at 16,835-232,867 (the reach ends at 1024, keyboard 0)
    CHECK ok 28-probe-has: the probe's answer holds [2-7]
    WAIT ok 31-line: [jihad-bs] notify: find-result: {"index":0,"total":339,"more":true,"wrapped":false} (pushed)
    CHECK FAIL 33-probe-has: the probe's answer [sel5|] lacks [sel0|dark]
    WAIT ok 36-line: [jihad-bs] notify: find-result: {"index":0,"total":836,"more":true,"wrapped":false} (pushed)
    CHECK ok 38-probe-has: the probe's answer holds [2-7]
    CHECK FAIL 41-wait-line: no line find-result: {'index':0, within the bound
    CHECK FAIL 43-probe-has: the probe's answer [sel5|p1] lacks [sel0|end]

