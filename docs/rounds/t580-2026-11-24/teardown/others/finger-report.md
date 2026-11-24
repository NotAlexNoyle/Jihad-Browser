# Finger suite report — 2026-11-24T05:54:18

Shells: mochi, mojo. Scripts: 1. 332 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | leave | **pass** | 11 ok, 0 failed | CHECK ok 22-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?) | cavekit-flash.md R10 |
| mojo | leave | **pass** | 11 ok, 0 failed | CHECK ok 22-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?) | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (09910/956471860) jihad (start) running, process 3637
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (09916/339505488) jihad-mochi (start) running, process 13585
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (09921/379939561) jihad-mojo (start) running, process 18978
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

### mochi / leave — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 6 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 11-plugin: plugin-container 9354: alive (state S, cpu ticks 123 to 170)
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 15-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 17-rect sel:embed
    CHECK ok 18-plugin: plugin-container 10623: alive (state S, cpu ticks 91 to 167)
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 21-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 22-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### mojo / leave — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +9 s, 12 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 11-plugin: plugin-container 15046: alive (state S, cpu ticks 119 to 162)
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 15-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 17-rect sel:embed
    CHECK ok 18-plugin: plugin-container 16295: alive (state S, cpu ticks 3 to 131)
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 21-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 22-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

