# Finger suite report — 2026-11-24T09:16:17

Shells: enyo. Scripts: 1. 572 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | dialog-close-look | **fail** | 3 ok, 1 failed | the session did not reach its end (rc 124); frames: kept/enyo-dialog-close-look-14-card-open_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (22271/755991095) jihad (start) running, process 30658
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (22276/213301317) jihad-mochi (start) running, process 30954
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (22280/768394945) jihad-mojo (start) running, process 10450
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
DEVICE FAIL overall: 2% of /tmp used
novacom: unexpected EOF from server
```

## Every test's lines

### enyo / dialog-close-look — fail

    enyo card on http://192.168.1.245:8097/title/website-viewer: connected at +3 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 9-rect m
    WAIT ok 10-still m
    CHECK ok 12-dialog: the dialog's reply pipe stands: /var/palm/jihad/enyo/dialog-1.fifo
    CHECK FAIL 14-card-open: no load done in a new card for http://192.168.1.245:8077/jihad-flash-tone.html

