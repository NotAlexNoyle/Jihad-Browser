# Finger suite report — 2026-11-24T05:45:49

Shells: enyo. Scripts: 1. 193 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-crash | **pass** | 30 ok, 0 failed | CHECK ok 54-rss-within: the daemon's resident memory 141260 kB, 5104 kB from the mark (at most 30720); frames: kept/enyo-flash-crash-stopped_.jpg, kept/enyo-flash-crash-held_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (09265/630800430) jihad (start) running, process 27925
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (09270/294793319) jihad-mochi (start) running, process 17752
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (09275/40878058) jihad-mojo (start) running, process 2355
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

### enyo / flash-crash — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +8 s, 19 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 14-rect sel:embed
    CHECK ok 15-plugin: plugin-container 23652: alive (state S, cpu ticks 131 to 177)
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 20-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 21-line: [jihad-flash] the player stopped (1 of the 3 that hold it)
    WAIT ok 22-differs sel:embed
    WAIT ok 23-still sel:embed
    WAIT ok 24-content sel:embed
    WAIT ok 27-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 28-plugin: plugin-container 24303: alive (state S, cpu ticks 96 to 177)
    CHECK ok 29-audio: the movie's audio: open running audible
    CHECK ok 31-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 32-line: [jihad-flash] the player stopped (2 of the 3 that hold it)
    WAIT ok 34-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 35-plugin: plugin-container 24505: alive (state R, cpu ticks 80 to 168)
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 38-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 39-line: [jihad-flash] the player stopped 3 times in 60 s: no player is started for 60 s
    WAIT ok 41-load
    WAIT ok 42-rect sel:embed
    CHECK ok 43-quiet: no line InstantiatePluginInstance for 6 s
    CHECK ok 44-plugins: plugin-containers: none (at most 0)
    WAIT ok 45-content sel:embed
    CHECK ok 47-quiet: no line InstantiatePluginInstance for 56 s
    WAIT ok 49-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 50-plugin: plugin-container 26164: alive (state S, cpu ticks 85 to 169)
    CHECK ok 51-audio: the movie's audio: open running audible
    WAIT ok 52-changed sel:embed
    CHECK ok 53-plugins: plugin-containers: 26164:S (at most 1)
    CHECK ok 54-rss-within: the daemon's resident memory 141260 kB, 5104 kB from the mark (at most 30720)

