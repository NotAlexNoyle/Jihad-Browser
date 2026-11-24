# Finger suite report — 2026-11-24T05:40:02

Shells: enyo. Scripts: 1. 173 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | look-crash3 | **fail** | 29 ok, 11 failed | CHECK FAIL 22-rss-within: no reading (marked none, now 133184) / CHECK FAIL 26-rss-within: no reading (marked none, now 131352) / CHECK FAIL 30-rss-within: no reading (marked none, now 138204) / CHECK FAIL 34-rss-within: no reading (marked none, now 136316) / CHECK FAIL 38-rss-within: no reading (ma; frames: kept/enyo-look-crash3-stopped1_.jpg, kept/enyo-look-crash3-22-rss-within_.jpg, kept/enyo-look-crash3-26-rss-within_.jpg, kept/enyo-look-crash3-30-rss-within_.jpg, kept/enyo-look-crash3-34-rss-within_.jpg, kept/enyo-look-crash3-38-rss-within_.jpg, kept/enyo-look-crash3-42-rss-within_.jpg, kept/enyo-look-crash3-46-rss-within_.jpg, kept/enyo-look-crash3-50-rss-within_.jpg, kept/enyo-look-crash3-54-rss-within_.jpg, kept/enyo-look-crash3-stopped6_.jpg, kept/enyo-look-crash3-59-rss-within_.jpg, kept/enyo-look-crash3-back6_.jpg, kept/enyo-look-crash3-65-rss-within_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (08896/337947761) jihad (start) running, process 18228
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (08901/245914130) jihad-mochi (start) running, process 17752
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (08906/482730573) jihad-mojo (start) running, process 2355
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

### enyo / look-crash3 — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 17 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 11-plugin: plugin-container 14544: alive (state S, cpu ticks 132 to 179)
    CHECK ok 12-audio: the movie's audio: open running audible
    CHECK ok 15-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    CHECK ok 16-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 18-rss-within: the daemon's resident memory 133460 kB, -2216 kB from the mark (at most 1)
    WAIT ok 20-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 21-plugin: plugin-container 14888: alive (state S, cpu ticks 79 to 167)
    CHECK FAIL 22-rss-within: no reading (marked none, now 133184)
    CHECK ok 24-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    CHECK ok 25-quiet: no line FATAL SIGNAL for 4 s
    CHECK FAIL 26-rss-within: no reading (marked none, now 131352)
    WAIT ok 28-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 29-plugin: plugin-container 15240: alive (state S, cpu ticks 81 to 168)
    CHECK FAIL 30-rss-within: no reading (marked none, now 138204)
    CHECK ok 32-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    CHECK ok 33-quiet: no line FATAL SIGNAL for 4 s
    CHECK FAIL 34-rss-within: no reading (marked none, now 136316)
    WAIT ok 36-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 37-plugin: plugin-container 15540: alive (state S, cpu ticks 92 to 168)
    CHECK FAIL 38-rss-within: no reading (marked none, now 145396)
    CHECK ok 40-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    CHECK ok 41-quiet: no line FATAL SIGNAL for 4 s
    CHECK FAIL 42-rss-within: no reading (marked none, now 143536)
    WAIT ok 44-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 45-plugin: plugin-container 15844: alive (state S, cpu ticks 87 to 168)
    CHECK FAIL 46-rss-within: no reading (marked none, now 144020)
    CHECK ok 48-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    CHECK ok 49-quiet: no line FATAL SIGNAL for 4 s
    CHECK FAIL 50-rss-within: no reading (marked none, now 142056)
    WAIT ok 52-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 53-plugin: plugin-container 16148: alive (state R, cpu ticks 76 to 160)
    CHECK FAIL 54-rss-within: no reading (marked none, now 144260)
    CHECK ok 56-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    CHECK ok 57-quiet: no line FATAL SIGNAL for 4 s
    CHECK FAIL 59-rss-within: no reading (marked none, now 142200)
    WAIT ok 61-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 62-plugin: plugin-container 16474: alive (state S, cpu ticks 78 to 164)
    CHECK ok 63-audio: the movie's audio: open running audible
    CHECK FAIL 65-rss-within: no reading (marked none, now 143276)

