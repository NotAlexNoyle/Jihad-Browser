# Finger suite report — 2026-11-24T19:55:30

Shells: mojo. Scripts: 2. 397 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | flash-crash | **fail** | 38 ok, 1 failed | CHECK FAIL 70-rss-within: the daemon's resident memory 183880 kB, 43264 kB over the mark (at most 30720); frames: kept/mojo-flash-crash-stopped_.jpg, kept/mojo-flash-crash-held_.jpg, kept/mojo-flash-crash-70-rss-within_.jpg | cavekit-flash.md R10 |
| mojo | flash-dialog-card-closed | **pass** | 10 ok, 0 failed | CHECK ok 28-rss-within: the daemon's resident memory 139768 kB, 1032 kB from the mark (at most 51200) | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (31055/526327764) jihad (start) running, process 981
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE FAIL job-mochi: (31062/182159614) jihad-mochi (stop) waiting
DEVICE FAIL daemons-mochi: 0 daemons
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: 
DEVICE ok job-mojo: (31115/618642271) jihad-mojo (start) running, process 15921
DEVICE ok daemons-mojo: one daemon
DEVICE ok hand-daemon-mojo: none
DEVICE ok hooks-mojo: none
DEVICE ok adapter-gates-mojo: none
DEVICE ok proxy-mojo: network.proxy.type unset
DEVICE ok history-mojo: browser.sessionhistory.max_entries the default
DEVICE ok cards-mojo: none
DEVICE ok audio-lib-mojo: the device's own
DEVICE ok look-mojo: 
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
DEVICE FAIL overall: 2% of /tmp used
novacom: unexpected EOF from server
```

## Every test's lines

### mojo / flash-crash — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 4 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 18-rect sel:embed
    CHECK ok 19-plugin: plugin-container 4501: alive (state S, cpu ticks 122 to 172)
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 23-probe-has: the probe's answer holds [marked]
    CHECK ok 26-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 27-line: [jihad-flash] the player stopped (1 of the 3 that hold it)
    WAIT ok 28-differs sel:embed
    WAIT ok 29-still sel:embed
    WAIT ok 30-content sel:embed
    WAIT ok 33-line: [jihad-flash] a tap on a stopped movie's box: that movie is started again
    WAIT ok 34-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 35-plugin: plugin-container 5319: alive (state S, cpu ticks 69 to 163)
    CHECK ok 36-audio: the movie's audio: open running audible
    WAIT ok 37-changed sel:embed
    CHECK ok 39-probe-has: the probe's answer holds [marked]
    CHECK ok 41-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 42-line: [jihad-flash] the player stopped (2 of the 3 that hold it)
    WAIT ok 44-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 45-plugin: plugin-container 5854: alive (state S, cpu ticks 77 to 143)
    CHECK ok 46-audio: the movie's audio: open running audible
    CHECK ok 48-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 49-line: [jihad-flash] the player stopped 3 times in 60 s: no player is started for 60 s
    WAIT ok 51-line: [jihad-flash] a tap on a stopped movie's box while Flash is held: the box says so
    CHECK ok 52-quiet: no line InstantiatePluginInstance for 6 s
    CHECK ok 53-plugins: plugin-containers: none (at most 0)
    WAIT ok 54-content sel:embed
    WAIT ok 57-load
    WAIT ok 58-rect sel:embed
    CHECK ok 59-quiet: no line InstantiatePluginInstance for 6 s
    CHECK ok 60-plugins: plugin-containers: none (at most 0)
    WAIT ok 61-content sel:embed
    CHECK ok 62-quiet: no line InstantiatePluginInstance for 46 s
    WAIT ok 64-line: [jihad-flash] a tap on a stopped movie's box: that movie is started again
    WAIT ok 65-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 66-plugin: plugin-container 8153: alive (state R, cpu ticks 76 to 160)
    CHECK ok 67-audio: the movie's audio: open running audible
    WAIT ok 68-changed sel:embed
    CHECK ok 69-plugins: plugin-containers: 8153:S (at most 1)
    CHECK FAIL 70-rss-within: the daemon's resident memory 183880 kB, 43264 kB over the mark (at most 30720)

### mojo / flash-dialog-card-closed — pass

    mojo card on http://192.168.1.245:8097/title/website-viewer: connected at +1 s, load done at +7 s, 10 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 16-rect m
    WAIT ok 17-still m
    CHECK ok 20-dialog: the dialog's reply pipe stands: /var/palm/jihad/mojo/dialog-1.fifo
    WAIT ok 22-line: [jihad-bs] dialog confirm: the player's runaway script has nobody to ask: it is ended
    WAIT ok 23-card-open: load done
    WAIT ok 24-rect sel:embed
    CHECK ok 25-plugin: plugin-container 12000: alive (state S, cpu ticks 5548 to 5592)
    CHECK ok 26-audio: the movie's audio: open running audible
    CHECK ok 27-plugins: plugin-containers: 12000:S (at most 1)
    CHECK ok 28-rss-within: the daemon's resident memory 139768 kB, 1032 kB from the mark (at most 51200)

