# Finger suite report — 2026-11-24T03:54:42

Shells: enyo. Scripts: 1. 108 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | look-crash | **fail** | 15 ok, 2 failed | CHECK FAIL 29-plugin: plugin-container none: gone, wanted alive (state ?, cpu ticks ? to ?) / CHECK FAIL 40-rss-within: the daemon's resident memory 158552 kB, 21392 kB over the mark (at most 20480); frames: kept/enyo-look-crash-alive_.jpg, kept/enyo-look-crash-killed1_.jpg, kept/enyo-look-crash-back1_.jpg, kept/enyo-look-crash-killed2_.jpg, kept/enyo-look-crash-29-plugin_.jpg, kept/enyo-look-crash-killed3_.jpg, kept/enyo-look-crash-back3_.jpg, kept/enyo-look-crash-40-rss-within_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (02509/765417591) jihad (start) running, process 4468
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (02516/546231959) jihad-mochi (start) running, process 13539
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (02522/224967515) jihad-mojo (start) running, process 19196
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

### enyo / look-crash — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 11-plugin: plugin-container 2011: alive (state S, cpu ticks 143 to 190)
    CHECK ok 12-audio: the movie's audio: open running audible
    CHECK ok 16-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 20-rect sel:embed
    CHECK ok 21-plugin: plugin-container 2394: alive (state S, cpu ticks 78 to 128)
    CHECK ok 22-audio: the movie's audio: open running audible
    CHECK ok 25-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 28-rect sel:embed
    CHECK FAIL 29-plugin: plugin-container none: gone, wanted alive (state ?, cpu ticks ? to ?)
    CHECK ok 30-audio: the movie's audio: open running audible
    CHECK ok 32-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 35-rect sel:embed
    CHECK ok 36-plugin: plugin-container 2745: alive (state S, cpu ticks 96 to 145)
    CHECK ok 37-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 2745:S (at most 1)
    CHECK FAIL 40-rss-within: the daemon's resident memory 158552 kB, 21392 kB over the mark (at most 20480)

