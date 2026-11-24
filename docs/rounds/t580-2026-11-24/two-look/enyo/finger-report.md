# Finger suite report — 2026-11-24T08:20:54

Shells: enyo. Scripts: 1. 141 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | two-look | **pass** | 14 ok, 0 failed | WAIT ok 40-rect sel:embed; frames: kept/enyo-two-look-second_.jpg, kept/enyo-two-look-cardview_.jpg, kept/enyo-two-look-cardview_-screen.jpg, kept/enyo-two-look-picked_.jpg, kept/enyo-two-look-picked_-screen.jpg, kept/enyo-two-look-cardview2_-screen.jpg, kept/enyo-two-look-picked2_-screen.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (18521/97036712) jihad (start) running, process 4097
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (18524/790654784) jihad-mochi (start) running, process 3365
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (18528/347931525) jihad-mojo (start) running, process 4356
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
DEVICE ok overall: 3% of /tmp used
```

## Every test's lines

### enyo / two-look — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 10-rect sel:embed
    CHECK ok 11-plugin: plugin-container 644: alive (state S, cpu ticks 137 to 183)
    WAIT ok 12-card-second: load done
    WAIT ok 13-rect sel:embed
    CHECK ok 14-plugins: plugin-containers: 644:S (at most 1)
    CHECK ok 15-plugin: plugin-container 644: alive (state S, cpu ticks 265 to 289)
    CHECK ok 19-quiet: no line no such line xyzzy for 5 s
    CHECK ok 24-quiet: no line no such line xyzzy for 3 s
    WAIT ok 28-rect sel:embed
    CHECK ok 31-plugin: plugin-container 644: alive (state S, cpu ticks 559 to 605)
    CHECK ok 32-audio: the movie's audio: open running audible
    CHECK ok 34-quiet: no line no such line xyzzy for 5 s
    CHECK ok 38-quiet: no line no such line xyzzy for 3 s
    WAIT ok 40-rect sel:embed

