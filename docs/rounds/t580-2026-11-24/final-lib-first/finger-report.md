# Finger suite report — 2026-11-24T19:39:21

Shells: enyo. Scripts: 1. 676 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-input-tap | **fail** | 2 ok, 2 failed | the session did not reach its end (rc 124); frames: kept/enyo-flash-input-tap-11-number_.jpg, kept/enyo-flash-input-tap-12-number_.jpg | cavekit-flash.md R5 |

## The device at the end

```
DEVICE ok job-enyo: (30362/348604490) jihad (start) running, process 26328
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE FAIL job-mochi: (30371/305256787) jihad-mochi (stop) waiting
DEVICE FAIL daemons-mochi: 0 daemons
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: 
DEVICE FAIL job-mojo: (30422/349169072) jihad-mojo (stop) waiting
DEVICE FAIL daemons-mojo: 0 daemons
DEVICE ok hand-daemon-mojo: none
DEVICE ok hooks-mojo: none
DEVICE ok adapter-gates-mojo: none
DEVICE ok proxy-mojo: network.proxy.type unset
DEVICE ok history-mojo: browser.sessionhistory.max_entries the default
DEVICE ok cards-mojo: none
DEVICE ok audio-lib-mojo: the device's own
DEVICE ok look-mojo: 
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
DEVICE FAIL overall: 1% of /tmp used
novacom: unexpected EOF from server
```

## Every test's lines

### enyo / flash-input-tap — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +2 s, load done at +10 s, 5 content frames at +10 s; the GPU path, frames off the main thread (the express lane) 
    WAIT ok 8-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 10-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK FAIL 11-number: n-down = [] (wanted 1..1)
    CHECK FAIL 12-number: n-up = [] (wanted 1..1)

