# Finger suite report — 2026-11-25T02:10:11

Shells: mojo. Scripts: 1. 235 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | flash-crash-look | **fail** | 39 ok, 30 failed | CHECK FAIL 23-rss-within: no reading (marked none, now 131544) / CHECK FAIL 25-rss-within: no reading (marked none, now 131548) / CHECK FAIL 34-rss-within: no reading (marked none, now 129804) / CHECK FAIL 40-rss-within: no reading (marked none, now 129584) / CHECK FAIL 42-rss-within: no reading (ma; frames: kept/mojo-flash-crash-look-23-rss-within_.jpg, kept/mojo-flash-crash-look-25-rss-within_.jpg, kept/mojo-flash-crash-look-34-rss-within_.jpg, kept/mojo-flash-crash-look-stopped_.jpg, kept/mojo-flash-crash-look-40-rss-within_.jpg, kept/mojo-flash-crash-look-42-rss-within_.jpg, kept/mojo-flash-crash-look-44-rss-within_.jpg, kept/mojo-flash-crash-look-46-rss-within_.jpg, kept/mojo-flash-crash-look-48-rss-within_.jpg, kept/mojo-flash-crash-look-54-rss-within_.jpg, kept/mojo-flash-crash-look-56-rss-within_.jpg, kept/mojo-flash-crash-look-59-rss-within_.jpg, kept/mojo-flash-crash-look-61-rss-within_.jpg, kept/mojo-flash-crash-look-63-rss-within_.jpg, kept/mojo-flash-crash-look-66-rss-within_.jpg, kept/mojo-flash-crash-look-68-rss-within_.jpg, kept/mojo-flash-crash-look-70-rss-within_.jpg, kept/mojo-flash-crash-look-72-rss-within_.jpg, kept/mojo-flash-crash-look-74-rss-within_.jpg, kept/mojo-flash-crash-look-76-rss-within_.jpg, kept/mojo-flash-crash-look-held_.jpg, kept/mojo-flash-crash-look-81-rss-within_.jpg, kept/mojo-flash-crash-look-84-rss-within_.jpg, kept/mojo-flash-crash-look-86-rss-within_.jpg, kept/mojo-flash-crash-look-89-rss-within_.jpg, kept/mojo-flash-crash-look-91-rss-within_.jpg, kept/mojo-flash-crash-look-93-rss-within_.jpg, kept/mojo-flash-crash-look-95-rss-within_.jpg, kept/mojo-flash-crash-look-97-rss-within_.jpg, kept/mojo-flash-crash-look-99-rss-within_.jpg, kept/mojo-flash-crash-look-102-rss-within_.jpg, kept/mojo-flash-crash-look-103-rss-within_.jpg | cavekit-flash.md R10 |

## The device at the end

```
(not checked)
```

## Every test's lines

### mojo / flash-crash-look — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugin: plugin-container 24163: alive (state S, cpu ticks 135 to 184)
    CHECK FAIL 23-rss-within: no reading (marked none, now 131544)
    CHECK ok 24-audio: the movie's audio: open running audible
    CHECK FAIL 25-rss-within: no reading (marked none, now 131548)
    CHECK ok 28-probe-has: the probe's answer holds [marked]
    CHECK ok 31-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    CHECK ok 32-rss-within: the daemon's resident memory 129960 kB, -1596 kB from the mark (at most 999999)
    WAIT ok 33-line: [jihad-flash] the player stopped (1 of the 3 that hold it)
    CHECK FAIL 34-rss-within: no reading (marked none, now 129804)
    WAIT ok 35-differs sel:embed
    WAIT ok 36-still sel:embed
    WAIT ok 37-content sel:embed
    CHECK FAIL 40-rss-within: no reading (marked none, now 129584)
    WAIT ok 41-line: [jihad-flash] a tap on a stopped movie's box: that movie is started again
    CHECK FAIL 42-rss-within: no reading (marked none, now 129584)
    WAIT ok 43-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK FAIL 44-rss-within: no reading (marked none, now 130680)
    CHECK ok 45-plugin: plugin-container 25184: alive (state S, cpu ticks 102 to 186)
    CHECK FAIL 46-rss-within: no reading (marked none, now 133860)
    CHECK ok 47-audio: the movie's audio: open running audible
    CHECK FAIL 48-rss-within: no reading (marked none, now 133864)
    WAIT ok 49-changed sel:embed
    CHECK ok 51-probe-has: the probe's answer holds [marked]
    CHECK ok 53-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    CHECK FAIL 54-rss-within: no reading (marked none, now 132508)
    WAIT ok 55-line: [jihad-flash] the player stopped (2 of the 3 that hold it)
    CHECK FAIL 56-rss-within: no reading (marked none, now 132092)
    WAIT ok 58-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK FAIL 59-rss-within: no reading (marked none, now 136716)
    CHECK ok 60-plugin: plugin-container 25969: alive (state S, cpu ticks 95 to 148)
    CHECK FAIL 61-rss-within: no reading (marked none, now 138588)
    CHECK ok 62-audio: the movie's audio: open running audible
    CHECK FAIL 63-rss-within: no reading (marked none, now 138588)
    CHECK ok 65-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    CHECK FAIL 66-rss-within: no reading (marked none, now 137224)
    WAIT ok 67-line: [jihad-flash] the player stopped 3 times in 60 s: no player is started for 60 s
    CHECK FAIL 68-rss-within: no reading (marked none, now 137100)
    CHECK FAIL 70-rss-within: no reading (marked none, now 137432)
    WAIT ok 71-line: [jihad-flash] a tap on a stopped movie's box while Flash is held: the box says so
    CHECK FAIL 72-rss-within: no reading (marked none, now 137432)
    CHECK ok 73-quiet: no line InstantiatePluginInstance for 6 s
    CHECK FAIL 74-rss-within: no reading (marked none, now 137324)
    CHECK ok 75-plugins: plugin-containers: none (at most 0)
    CHECK FAIL 76-rss-within: no reading (marked none, now 137324)
    WAIT ok 77-content sel:embed
    WAIT ok 80-load
    CHECK FAIL 81-rss-within: no reading (marked none, now 148044)
    WAIT ok 82-rect sel:embed
    CHECK ok 83-quiet: no line InstantiatePluginInstance for 6 s
    CHECK FAIL 84-rss-within: no reading (marked none, now 146208)
    CHECK ok 85-plugins: plugin-containers: none (at most 0)
    CHECK FAIL 86-rss-within: no reading (marked none, now 146208)
    WAIT ok 87-content sel:embed
    CHECK ok 88-quiet: no line InstantiatePluginInstance for 46 s
    CHECK FAIL 89-rss-within: no reading (marked none, now 146416)
    CHECK FAIL 91-rss-within: no reading (marked none, now 146428)
    WAIT ok 92-line: [jihad-flash] a tap on a stopped movie's box: that movie is started again
    CHECK FAIL 93-rss-within: no reading (marked none, now 146428)
    WAIT ok 94-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK FAIL 95-rss-within: no reading (marked none, now 149128)
    CHECK ok 96-plugin: plugin-container 28243: alive (state S, cpu ticks 105 to 189)
    CHECK FAIL 97-rss-within: no reading (marked none, now 149176)
    CHECK ok 98-audio: the movie's audio: open running audible
    CHECK FAIL 99-rss-within: no reading (marked none, now 149176)
    WAIT ok 100-changed sel:embed
    CHECK ok 101-plugins: plugin-containers: 28243:S (at most 1)
    CHECK FAIL 102-rss-within: no reading (marked none, now 149180)
    CHECK FAIL 103-rss-within: no reading (marked none, now 149180)

