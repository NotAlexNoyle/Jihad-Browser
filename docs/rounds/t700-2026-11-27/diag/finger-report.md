# Finger suite report — 2026-11-27T13:36:03

Shells: mojo. Scripts: 1. 216 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | kbd-arb-diag | **fail** | 4 ok, 2 failed | kernel keyboard: up; frames: kept/mojo-kbd-arb-diag-s0-sample_.jpg, kept/mojo-kbd-arb-diag-s1-tapped_.jpg, kept/mojo-kbd-arb-diag-19-region-equal_.jpg, kept/mojo-kbd-arb-diag-s2-key_.jpg, kept/mojo-kbd-arb-diag-23-region-equal_.jpg | cavekit-input-bridging.md R7 |

## The device at the end

```
DEVICE ok job-enyo: (142596/216056528) jihad (start) running, process 2835
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (142601/424067342) jihad-mochi (start) running, process 29449
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (142606/280422303) jihad-mojo (start) running, process 10178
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
DEVICE ok overall: 1% of /tmp used
```

## Every test's lines

### mojo / kbd-arb-diag — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +3 s, load done at +9 s, 12 content frames at +9 s; the GPU path, frames off the main thread (the express 
    WAIT ok 11-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 14-region-equal: region 150,30-620,78: colours 170 hash ec3a4e80 rows 48 uniform 30 light 35-77 blue none = the sample's hash
    CHECK ok 16-number: n-down = 1 (wanted 1..1)
    CHECK FAIL 19-region-equal: region 150,30-620,78: colours 187 hash 372dedae rows 48 uniform 28 light 35-77 blue none, the sample's hash ec3a4e80
    WAIT ok 21-text keydown = [keydown 65 97]
    CHECK FAIL 23-region-equal: region 150,30-620,78: colours 187 hash 372dedae rows 48 uniform 28 light 35-77 blue none, the sample's hash ec3a4e80

