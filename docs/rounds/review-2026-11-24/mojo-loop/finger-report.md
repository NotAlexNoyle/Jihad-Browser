# Finger suite report — 2026-11-24T23:20:08

Shells: mojo. Scripts: 1. 164 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | flash-crash-loop | **fail** | 25 ok, 1 failed | CHECK FAIL 51-rss-within: the daemon's resident memory 165396 kB, 37468 kB over the mark (at most 30720); frames: kept/mojo-flash-crash-loop-held_.jpg, kept/mojo-flash-crash-loop-51-rss-within_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (43149/961400088) jihad (start) running, process 30295
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (43154/737383346) jihad-mochi (start) running, process 14195
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (43159/678436382) jihad-mojo (start) running, process 5652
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

### mojo / flash-crash-loop — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-loop.html: connected at +1 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 15-rect m
    CHECK ok 16-plugin: plugin-container 1097: alive (state S, cpu ticks 137 to 186)
    CHECK ok 19-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 20-line: [jihad-flash] the player stopped (1 of the 3 that hold it)
    CHECK ok 22-probe-has: the probe's answer holds [tried 1]
    WAIT ok 23-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 24-plugin: plugin-container 1341: alive (state S, cpu ticks 103 to 198)
    CHECK ok 26-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 27-line: [jihad-flash] the player stopped (2 of the 3 that hold it)
    CHECK ok 29-probe-has: the probe's answer holds [tried 2]
    WAIT ok 30-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 31-plugin: plugin-container 1550: alive (state S, cpu ticks 104 to 205)
    CHECK ok 33-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 34-line: [jihad-flash] the player stopped 3 times in 60 s: no player is started for 60 s
    CHECK ok 36-probe-has: the probe's answer holds [tried 3]
    WAIT ok 37-line: [jihad-npapi] InstantiatePluginInstance: the Flash guard holds, no player is started
    CHECK ok 39-probe-has: the probe's answer holds [tried 4]
    CHECK ok 41-probe-has: the probe's answer holds [tried 5]
    CHECK ok 42-quiet: no line InstantiatePluginInstance rv=0x0 for 8 s
    CHECK ok 43-plugins: plugin-containers: none (at most 0)
    CHECK ok 44-text-has: tries = [tries 5 spares shown 5] holds [tries 5 spares shown 5]
    WAIT ok 46-line: [jihad-flash] the hold is over
    CHECK ok 48-probe-has: the probe's answer holds [tried 6]
    WAIT ok 49-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 50-plugin: plugin-container 3862: alive (state S, cpu ticks 110 to 197)
    CHECK FAIL 51-rss-within: the daemon's resident memory 165396 kB, 37468 kB over the mark (at most 30720)

