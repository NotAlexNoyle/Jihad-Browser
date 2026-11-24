# Finger suite report — 2026-11-24T05:36:03

Shells: enyo. Scripts: 1. 108 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | look-crash2 | **fail** | 9 ok, 1 failed | CHECK FAIL 22-audio: the movie's audio: closed, wanted running; frames: kept/enyo-look-crash2-after5_.jpg, kept/enyo-look-crash2-after12_.jpg, kept/enyo-look-crash2-22-audio_.jpg, kept/enyo-look-crash2-back_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (08591/323497005) jihad (start) running, process 9495
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (08597/498124410) jihad-mochi (start) running, process 17752
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (08603/315049003) jihad-mojo (start) running, process 2355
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

### enyo / look-crash2 — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +3 s, load done at +9 s, 18 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 11-rect sel:embed
    CHECK ok 12-plugin: plugin-container 6878: alive (state S, cpu ticks 130 to 173)
    CHECK ok 13-audio: the movie's audio: open running audible
    CHECK ok 16-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    CHECK ok 17-quiet: no line FATAL SIGNAL for 5 s
    CHECK ok 20-quiet: no line FATAL SIGNAL for 7 s
    CHECK FAIL 22-audio: the movie's audio: closed, wanted running
    WAIT ok 25-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    WAIT ok 26-rect sel:embed
    CHECK ok 27-plugin: plugin-container 7580: alive (state S, cpu ticks 99 to 177)

