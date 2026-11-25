# Finger suite report — 2026-11-25T00:39:00

Shells: mojo. Scripts: 2. 379 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | flash-crash-loop | **pass** | 26 ok, 0 failed | CHECK ok 54-rss-within: the daemon's resident memory 156808 kB, 16256 kB from the mark (at most 30720); frames: kept/mojo-flash-crash-loop-held_.jpg | cavekit-flash.md R10 |
| mojo | flash-crash | **fail** | 38 ok, 1 failed | CHECK FAIL 73-rss-within: the daemon's resident memory 203388 kB, 66444 kB over the mark (at most 30720); frames: kept/mojo-flash-crash-stopped_.jpg, kept/mojo-flash-crash-held_.jpg, kept/mojo-flash-crash-73-rss-within_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (48097/100365353) jihad (start) running, process 11666
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (48101/221769204) jihad-mochi (start) running, process 26313
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (48106/853150980) jihad-mojo (start) running, process 26526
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

### mojo / flash-crash-loop — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-loop.html: connected at +1 s, load done at +8 s, 16 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 18-rect m
    CHECK ok 19-plugin: plugin-container 15267: alive (state S, cpu ticks 141 to 183)
    CHECK ok 22-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 23-line: [jihad-flash] the player stopped (1 of the 3 that hold it)
    CHECK ok 25-probe-has: the probe's answer holds [tried 1]
    WAIT ok 26-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 27-plugin: plugin-container 15513: alive (state S, cpu ticks 99 to 186)
    CHECK ok 29-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 30-line: [jihad-flash] the player stopped (2 of the 3 that hold it)
    CHECK ok 32-probe-has: the probe's answer holds [tried 2]
    WAIT ok 33-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 34-plugin: plugin-container 15717: alive (state S, cpu ticks 104 to 192)
    CHECK ok 36-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 37-line: [jihad-flash] the player stopped 3 times in 60 s: no player is started for 60 s
    CHECK ok 39-probe-has: the probe's answer holds [tried 3]
    WAIT ok 40-line: [jihad-npapi] InstantiatePluginInstance: the Flash guard holds, no player is started
    CHECK ok 42-probe-has: the probe's answer holds [tried 4]
    CHECK ok 44-probe-has: the probe's answer holds [tried 5]
    CHECK ok 45-quiet: no line InstantiatePluginInstance rv=0x0 for 8 s
    CHECK ok 46-plugins: plugin-containers: none (at most 0)
    CHECK ok 47-text-has: tries = [tries 5 spares shown 5] holds [tries 5 spares shown 5]
    WAIT ok 49-line: [jihad-flash] the hold is over
    CHECK ok 51-probe-has: the probe's answer holds [tried 6]
    WAIT ok 52-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 53-plugin: plugin-container 17950: alive (state S, cpu ticks 104 to 189)
    CHECK ok 54-rss-within: the daemon's resident memory 156808 kB, 16256 kB from the mark (at most 30720)

### mojo / flash-crash — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 22 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugin: plugin-container 20857: alive (state S, cpu ticks 145 to 190)
    CHECK ok 23-audio: the movie's audio: open running audible
    CHECK ok 26-probe-has: the probe's answer holds [marked]
    CHECK ok 29-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 30-line: [jihad-flash] the player stopped (1 of the 3 that hold it)
    WAIT ok 31-differs sel:embed
    WAIT ok 32-still sel:embed
    WAIT ok 33-content sel:embed
    WAIT ok 36-line: [jihad-flash] a tap on a stopped movie's box: that movie is started again
    WAIT ok 37-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 38-plugin: plugin-container 21758: alive (state S, cpu ticks 87 to 177)
    CHECK ok 39-audio: the movie's audio: open running audible
    WAIT ok 40-changed sel:embed
    CHECK ok 42-probe-has: the probe's answer holds [marked]
    CHECK ok 44-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 45-line: [jihad-flash] the player stopped (2 of the 3 that hold it)
    WAIT ok 47-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 48-plugin: plugin-container 22336: alive (state S, cpu ticks 80 to 167)
    CHECK ok 49-audio: the movie's audio: open running audible
    CHECK ok 51-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 52-line: [jihad-flash] the player stopped 3 times in 60 s: no player is started for 60 s
    WAIT ok 54-line: [jihad-flash] a tap on a stopped movie's box while Flash is held: the box says so
    CHECK ok 55-quiet: no line InstantiatePluginInstance for 6 s
    CHECK ok 56-plugins: plugin-containers: none (at most 0)
    WAIT ok 57-content sel:embed
    WAIT ok 60-load
    WAIT ok 61-rect sel:embed
    CHECK ok 62-quiet: no line InstantiatePluginInstance for 6 s
    CHECK ok 63-plugins: plugin-containers: none (at most 0)
    WAIT ok 64-content sel:embed
    CHECK ok 65-quiet: no line InstantiatePluginInstance for 46 s
    WAIT ok 67-line: [jihad-flash] a tap on a stopped movie's box: that movie is started again
    WAIT ok 68-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 69-plugin: plugin-container 24582: alive (state S, cpu ticks 76 to 141)
    CHECK ok 70-audio: the movie's audio: open running audible
    WAIT ok 71-changed sel:embed
    CHECK ok 72-plugins: plugin-containers: 24582:S (at most 1)
    CHECK FAIL 73-rss-within: the daemon's resident memory 203388 kB, 66444 kB over the mark (at most 30720)

