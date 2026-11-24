# Finger suite report — 2026-11-24T05:59:51

Shells: enyo, mochi, mojo. Scripts: 1. 572 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-crash | **pass** | 30 ok, 0 failed | CHECK ok 54-rss-within: the daemon's resident memory 151480 kB, 24144 kB from the mark (at most 30720); frames: kept/enyo-flash-crash-stopped_.jpg, kept/enyo-flash-crash-held_.jpg | cavekit-flash.md R10 |
| mochi | flash-crash | **pass** | 30 ok, 0 failed | CHECK ok 54-rss-within: the daemon's resident memory 145440 kB, 6428 kB from the mark (at most 30720); frames: kept/mochi-flash-crash-stopped_.jpg, kept/mochi-flash-crash-held_.jpg | cavekit-flash.md R10 |
| mojo | flash-crash | **pass** | 30 ok, 0 failed | CHECK ok 54-rss-within: the daemon's resident memory 149172 kB, 13952 kB from the mark (at most 30720); frames: kept/mojo-flash-crash-stopped_.jpg, kept/mojo-flash-crash-held_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (10486/717159304) jihad (start) running, process 26587
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (10491/35925377) jihad-mochi (start) running, process 32303
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (10495/827654117) jihad-mojo (start) running, process 6472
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

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +8 s, 14 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 14-rect sel:embed
    CHECK ok 15-plugin: plugin-container 22186: alive (state S, cpu ticks 122 to 169)
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 20-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 21-line: [jihad-flash] the player stopped (1 of the 3 that hold it)
    WAIT ok 22-differs sel:embed
    WAIT ok 23-still sel:embed
    WAIT ok 24-content sel:embed
    WAIT ok 27-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 28-plugin: plugin-container 22889: alive (state S, cpu ticks 82 to 164)
    CHECK ok 29-audio: the movie's audio: open running audible
    CHECK ok 31-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 32-line: [jihad-flash] the player stopped (2 of the 3 that hold it)
    WAIT ok 34-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 35-plugin: plugin-container 23078: alive (state S, cpu ticks 82 to 171)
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
    CHECK ok 50-plugin: plugin-container 24806: alive (state S, cpu ticks 81 to 162)
    CHECK ok 51-audio: the movie's audio: open running audible
    WAIT ok 52-changed sel:embed
    CHECK ok 53-plugins: plugin-containers: 24806:S (at most 1)
    CHECK ok 54-rss-within: the daemon's resident memory 151480 kB, 24144 kB from the mark (at most 30720)

### mochi / flash-crash — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 14-rect sel:embed
    CHECK ok 15-plugin: plugin-container 28030: alive (state S, cpu ticks 132 to 179)
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 20-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 21-line: [jihad-flash] the player stopped (1 of the 3 that hold it)
    WAIT ok 22-differs sel:embed
    WAIT ok 23-still sel:embed
    WAIT ok 24-content sel:embed
    WAIT ok 27-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 28-plugin: plugin-container 28710: alive (state S, cpu ticks 89 to 166)
    CHECK ok 29-audio: the movie's audio: open running audible
    CHECK ok 31-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 32-line: [jihad-flash] the player stopped (2 of the 3 that hold it)
    WAIT ok 34-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 35-plugin: plugin-container 28949: alive (state S, cpu ticks 93 to 169)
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
    CHECK ok 50-plugin: plugin-container 30539: alive (state S, cpu ticks 77 to 160)
    CHECK ok 51-audio: the movie's audio: open running audible
    WAIT ok 52-changed sel:embed
    CHECK ok 53-plugins: plugin-containers: 30539:S (at most 1)
    CHECK ok 54-rss-within: the daemon's resident memory 145440 kB, 6428 kB from the mark (at most 30720)

### mojo / flash-crash — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 15 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 14-rect sel:embed
    CHECK ok 15-plugin: plugin-container 1273: alive (state S, cpu ticks 146 to 192)
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 20-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 21-line: [jihad-flash] the player stopped (1 of the 3 that hold it)
    WAIT ok 22-differs sel:embed
    WAIT ok 23-still sel:embed
    WAIT ok 24-content sel:embed
    WAIT ok 27-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 28-plugin: plugin-container 2297: alive (state S, cpu ticks 76 to 142)
    CHECK ok 29-audio: the movie's audio: open running audible
    CHECK ok 31-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 32-line: [jihad-flash] the player stopped (2 of the 3 that hold it)
    WAIT ok 34-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 35-plugin: plugin-container 2729: alive (state S, cpu ticks 74 to 159)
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
    CHECK ok 50-plugin: plugin-container 4788: alive (state S, cpu ticks 77 to 163)
    CHECK ok 51-audio: the movie's audio: open running audible
    WAIT ok 52-changed sel:embed
    CHECK ok 53-plugins: plugin-containers: 4788:S (at most 1)
    CHECK ok 54-rss-within: the daemon's resident memory 149172 kB, 13952 kB from the mark (at most 30720)

