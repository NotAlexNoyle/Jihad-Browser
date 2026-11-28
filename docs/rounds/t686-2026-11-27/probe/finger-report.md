# Finger suite report — 2026-11-27T23:43:26

Shells: enyo, mochi, mojo. Scripts: 1. 269 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | login-offer-probe | **fail** | 2 ok, 1 failed | site data: up (enyo):; frames: kept/enyo-login-offer-probe-15-wait-line_.jpg, kept/enyo-login-offer-probe-sheet_-screen.jpg, kept/enyo-login-offer-probe-key_-screen.jpg | cavekit-login-autofill.md R1 |
| mochi | login-offer-probe | **fail** | 2 ok, 1 failed | site data: up (mochi):; frames: kept/mochi-login-offer-probe-15-wait-line_.jpg, kept/mochi-login-offer-probe-sheet_-screen.jpg, kept/mochi-login-offer-probe-key_-screen.jpg | cavekit-login-autofill.md R1 |
| mojo | login-offer-probe | **fail** | 2 ok, 1 failed | site data: up (mojo):; frames: kept/mojo-login-offer-probe-15-wait-line_.jpg, kept/mojo-login-offer-probe-sheet_-screen.jpg, kept/mojo-login-offer-probe-key_-screen.jpg | cavekit-login-autofill.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (179084/974803089) jihad (start) running, process 21099
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (179091/832886644) jihad-mochi (start) running, process 25525
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (179098/876808419) jihad-mojo (start) running, process 29792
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
DEVICE ok overall: 2% of /tmp used
```

## Every test's lines

### enyo / login-offer-probe — fail

    enyo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +3 s, load done at +9 s, 3 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job
    WAIT ok 12-rect user
    CHECK FAIL 15-wait-line: no line login offer: the card is told 'save' within the bound
    WAIT ok 18-line: [jihad-bs] login offer: the card answered later (no offer stands: dropped)

### mochi / login-offer-probe — fail

    mochi card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +2 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job
    WAIT ok 12-rect user
    CHECK FAIL 15-wait-line: no line login offer: the card is told 'save' within the bound
    WAIT ok 18-line: [jihad-bs] login offer: the card answered later (no offer stands: dropped)

### mojo / login-offer-probe — fail

    mojo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +6 s, 3 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 12-rect user
    CHECK FAIL 15-wait-line: no line login offer: the card is told 'save' within the bound
    WAIT ok 18-line: [jihad-bs] login offer: the card answered later (no offer stands: dropped)

