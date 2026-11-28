# Finger suite report — 2026-11-28T12:53:06

Shells: enyo, mochi, mojo. Scripts: 1. 383 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | site-handoff-mailto | **fail** | 1 ok, 2 failed | CHECK FAIL 17-wait-line: no line url handed off: mailto to com.palm.app.email within the bound / CHECK FAIL 20-wait-text: state never read loaded within the bound; frames: kept/enyo-site-handoff-mailto-17-wait-line_.jpg, kept/enyo-site-handoff-mailto-20-wait-text_.jpg | cavekit-navigation-events.md R6 |
| mochi | site-handoff-mailto | **fail** | 1 ok, 2 failed | CHECK FAIL 17-wait-line: no line url handed off: mailto to com.palm.app.email within the bound / CHECK FAIL 20-wait-text: state never read loaded within the bound; frames: kept/mochi-site-handoff-mailto-17-wait-line_.jpg, kept/mochi-site-handoff-mailto-20-wait-text_.jpg | cavekit-navigation-events.md R6 |
| mojo | site-handoff-mailto | **fail** | 1 ok, 2 failed | CHECK FAIL 17-wait-line: no line url handed off: mailto to com.palm.app.email within the bound / CHECK FAIL 20-wait-text: state never read loaded within the bound; frames: kept/mojo-site-handoff-mailto-17-wait-line_.jpg, kept/mojo-site-handoff-mailto-20-wait-text_.jpg | cavekit-navigation-events.md R6 |

## The device at the end

```
DEVICE ok job-enyo: (18978/121238252) jihad (start) running, process 22028
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (18990/207656324) jihad-mochi (start) running, process 26914
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (19004/874531877) jihad-mojo (start) running, process 31716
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
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### enyo / site-handoff-mailto — fail

    enyo card on http://192.168.1.245:8077/jihad-handoff.html?v=1: connected at +2 s, load done at +9 s, 5 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 15-text state = [loaded]
    CHECK FAIL 17-wait-line: no line url handed off: mailto to com.palm.app.email within the bound
    CHECK FAIL 20-wait-text: state never read loaded within the bound

### mochi / site-handoff-mailto — fail

    mochi card on http://192.168.1.245:8077/jihad-handoff.html?v=1: connected at +4 s, load done at +10 s, 5 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 15-text state = [loaded]
    CHECK FAIL 17-wait-line: no line url handed off: mailto to com.palm.app.email within the bound
    CHECK FAIL 20-wait-text: state never read loaded within the bound

### mojo / site-handoff-mailto — fail

    mojo card on http://192.168.1.245:8077/jihad-handoff.html?v=1: connected at +1 s, load done at +6 s, 3 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 15-text state = [loaded]
    CHECK FAIL 17-wait-line: no line url handed off: mailto to com.palm.app.email within the bound
    CHECK FAIL 20-wait-text: state never read loaded within the bound

