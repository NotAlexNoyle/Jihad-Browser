# Finger suite report — 2026-11-28T10:45:55

Shells: enyo, mochi. Scripts: 2. 630 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-crash | **pass** | 39 ok, 0 failed | CHECK ok 73-rss-within: the daemon's resident memory 154944 kB, 14656 kB from the mark (at most 30720); frames: kept/enyo-flash-crash-stopped_.jpg, kept/enyo-flash-crash-held_.jpg | cavekit-flash.md R10 |
| enyo | site-handoff-mailto | **fail** | 1 ok, 3 failed | CHECK FAIL 15-wait-line: no line url handoff rule [0-9]*: \^mailto: within the bound / CHECK FAIL 17-wait-line: no line url handed off: mailto to com.palm.app.email within the bound / CHECK FAIL 20-wait-text: state never read loaded within the bound; frames: kept/enyo-site-handoff-mailto-15-wait-line_.jpg, kept/enyo-site-handoff-mailto-17-wait-line_.jpg, kept/enyo-site-handoff-mailto-20-wait-text_.jpg | cavekit-navigation-events.md R6 |
| mochi | flash-crash | **pass** | 39 ok, 0 failed | CHECK ok 73-rss-within: the daemon's resident memory 141340 kB, 15812 kB from the mark (at most 30720); frames: kept/mochi-flash-crash-stopped_.jpg, kept/mochi-flash-crash-held_.jpg | cavekit-flash.md R10 |
| mochi | site-handoff-mailto | **fail** | 1 ok, 3 failed | CHECK FAIL 15-wait-line: no line url handoff rule [0-9]*: \^mailto: within the bound / CHECK FAIL 17-wait-line: no line url handed off: mailto to com.palm.app.email within the bound / CHECK FAIL 20-wait-text: state never read loaded within the bound; frames: kept/mochi-site-handoff-mailto-15-wait-line_.jpg, kept/mochi-site-handoff-mailto-17-wait-line_.jpg, kept/mochi-site-handoff-mailto-20-wait-text_.jpg | cavekit-navigation-events.md R6 |

## The device at the end

```
DEVICE ok job-enyo: (11611/88377604) jihad (start) running, process 28026
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (11617/15920566) jihad-mochi (start) running, process 7693
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (11623/223964714) jihad-mojo (start) running, process 19326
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
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### enyo / flash-crash — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +4 s, load done at +10 s, 8 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugin: plugin-container 17404: alive (state S, cpu ticks 134 to 183)
    CHECK ok 23-audio: the movie's audio: open running audible
    CHECK ok 26-probe-has: the probe's answer holds [marked]
    CHECK ok 29-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 30-line: [jihad-flash] the player stopped (1 of the 3 that hold it)
    WAIT ok 31-differs sel:embed
    WAIT ok 32-still sel:embed
    WAIT ok 33-content sel:embed
    WAIT ok 36-line: [jihad-flash] a tap on a stopped movie's box: that movie is started again
    WAIT ok 37-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 38-plugin: plugin-container 18169: alive (state S, cpu ticks 81 to 169)
    CHECK ok 39-audio: the movie's audio: open running audible
    WAIT ok 40-changed sel:embed
    CHECK ok 42-probe-has: the probe's answer holds [marked]
    CHECK ok 44-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 45-line: [jihad-flash] the player stopped (2 of the 3 that hold it)
    WAIT ok 47-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 48-plugin: plugin-container 18580: alive (state S, cpu ticks 91 to 158)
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
    CHECK ok 69-plugin: plugin-container 20826: alive (state R, cpu ticks 82 to 170)
    CHECK ok 70-audio: the movie's audio: open running audible
    WAIT ok 71-changed sel:embed
    CHECK ok 72-plugins: plugin-containers: 20826:S (at most 1)
    CHECK ok 73-rss-within: the daemon's resident memory 154944 kB, 14656 kB from the mark (at most 30720)

### enyo / site-handoff-mailto — fail

    enyo card on http://192.168.1.245:8077/jihad-handoff.html?v=1: connected at +1 s, load done at +6 s, 6 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 14-text state = [loaded]
    CHECK FAIL 15-wait-line: no line url handoff rule [0-9]*: \^mailto: within the bound
    CHECK FAIL 17-wait-line: no line url handed off: mailto to com.palm.app.email within the bound
    CHECK FAIL 20-wait-text: state never read loaded within the bound

### mochi / flash-crash — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugin: plugin-container 29547: alive (state S, cpu ticks 138 to 187)
    CHECK ok 23-audio: the movie's audio: open running audible
    CHECK ok 26-probe-has: the probe's answer holds [marked]
    CHECK ok 29-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 30-line: [jihad-flash] the player stopped (1 of the 3 that hold it)
    WAIT ok 31-differs sel:embed
    WAIT ok 32-still sel:embed
    WAIT ok 33-content sel:embed
    WAIT ok 36-line: [jihad-flash] a tap on a stopped movie's box: that movie is started again
    WAIT ok 37-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 38-plugin: plugin-container 30414: alive (state S, cpu ticks 80 to 166)
    CHECK ok 39-audio: the movie's audio: open running audible
    WAIT ok 40-changed sel:embed
    CHECK ok 42-probe-has: the probe's answer holds [marked]
    CHECK ok 44-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 45-line: [jihad-flash] the player stopped (2 of the 3 that hold it)
    WAIT ok 47-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 48-plugin: plugin-container 30770: alive (state S, cpu ticks 77 to 170)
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
    CHECK ok 69-plugin: plugin-container 32676: alive (state R, cpu ticks 85 to 166)
    CHECK ok 70-audio: the movie's audio: open running audible
    WAIT ok 71-changed sel:embed
    CHECK ok 72-plugins: plugin-containers: 32676:S (at most 1)
    CHECK ok 73-rss-within: the daemon's resident memory 141340 kB, 15812 kB from the mark (at most 30720)

### mochi / site-handoff-mailto — fail

    mochi card on http://192.168.1.245:8077/jihad-handoff.html?v=1: connected at +1 s, load done at +6 s, 7 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 14-text state = [loaded]
    CHECK FAIL 15-wait-line: no line url handoff rule [0-9]*: \^mailto: within the bound
    CHECK FAIL 17-wait-line: no line url handed off: mailto to com.palm.app.email within the bound
    CHECK FAIL 20-wait-text: state never read loaded within the bound

