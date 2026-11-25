# Finger suite report — 2026-11-24T21:50:05

Shells: enyo, mochi, mojo. Scripts: 6. 3303 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-crash-loop | **pass** | 26 ok, 0 failed | CHECK ok 51-rss-within: the daemon's resident memory 145596 kB, 9200 kB from the mark (at most 30720); frames: kept/enyo-flash-crash-loop-held_.jpg | cavekit-flash.md R10 |
| enyo | flash-crash | **pass** | 39 ok, 0 failed | CHECK ok 70-rss-within: the daemon's resident memory 143004 kB, 6776 kB from the mark (at most 30720); frames: kept/enyo-flash-crash-stopped_.jpg, kept/enyo-flash-crash-held_.jpg | cavekit-flash.md R10 |
| enyo | flash-input-lock | **pass** | 15 ok, 0 failed | CHECK ok 31-card-scroll-min: the card's scroll y 97 (at least 30) | cavekit-flash.md R5 |
| enyo | flash-input-tap | **pass** | 12 ok, 0 failed | CHECK ok 23-number: n-up = 1 (wanted 1..1) | cavekit-flash.md R5 |
| enyo | flash-largest-title | **fail** | 24 ok, 1 failed | CHECK FAIL 20-wait-changed: the region sel:embed did not change within the bound; frames: kept/enyo-flash-largest-title-20-wait-changed_.jpg, kept/enyo-flash-largest-title-meteors_.jpg, kept/enyo-flash-largest-title-bloons_.jpg | cavekit-flash.md R10 |
| enyo | flash-two-shells | **pass** | 19 ok, 0 failed | the other shell (mochi) up: mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen; frames: kept/enyo-flash-two-shells-cardview_-screen.jpg, kept/enyo-flash-two-shells-other_-screen.jpg | cavekit-flash.md R10 |
| mochi | flash-crash-loop | **pass** | 26 ok, 0 failed | CHECK ok 51-rss-within: the daemon's resident memory 135872 kB, 8256 kB from the mark (at most 30720); frames: kept/mochi-flash-crash-loop-held_.jpg | cavekit-flash.md R10 |
| mochi | flash-crash | **pass** | 39 ok, 0 failed | CHECK ok 70-rss-within: the daemon's resident memory 144508 kB, 8220 kB from the mark (at most 30720); frames: kept/mochi-flash-crash-stopped_.jpg, kept/mochi-flash-crash-held_.jpg | cavekit-flash.md R10 |
| mochi | flash-input-lock | **pass** | 15 ok, 0 failed | CHECK ok 31-card-scroll-min: the card's scroll y 98 (at least 30) | cavekit-flash.md R5 |
| mochi | flash-input-tap | **pass** | 12 ok, 0 failed | CHECK ok 23-number: n-up = 1 (wanted 1..1) | cavekit-flash.md R5 |
| mochi | flash-largest-title | **pass** | 25 ok, 0 failed | CHECK ok 58-rss-within: the daemon's resident memory 128832 kB, 4480 kB from the mark (at most 102400); frames: kept/mochi-flash-largest-title-meteors_.jpg, kept/mochi-flash-largest-title-bloons_.jpg | cavekit-flash.md R10 |
| mochi | flash-two-shells | **pass** | 19 ok, 0 failed | the other shell (mojo) up: mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-; frames: kept/mochi-flash-two-shells-cardview_-screen.jpg, kept/mochi-flash-two-shells-other_-screen.jpg | cavekit-flash.md R10 |
| mojo | flash-crash-loop | **fail** | 25 ok, 1 failed | CHECK FAIL 51-rss-within: the daemon's resident memory 202536 kB, 72812 kB over the mark (at most 30720); frames: kept/mojo-flash-crash-loop-held_.jpg, kept/mojo-flash-crash-loop-51-rss-within_.jpg | cavekit-flash.md R10 |
| mojo | flash-crash | **pass** | 39 ok, 0 failed | CHECK ok 70-rss-within: the daemon's resident memory 167624 kB, 26952 kB from the mark (at most 30720); frames: kept/mojo-flash-crash-stopped_.jpg, kept/mojo-flash-crash-held_.jpg | cavekit-flash.md R10 |
| mojo | flash-input-lock | **pass** | 15 ok, 0 failed | CHECK ok 31-card-scroll-min: the card's scroll y 98 (at least 30) | cavekit-flash.md R5 |
| mojo | flash-input-tap | **pass** | 12 ok, 0 failed | CHECK ok 23-number: n-up = 1 (wanted 1..1) | cavekit-flash.md R5 |
| mojo | flash-largest-title | **fail** | 24 ok, 1 failed | CHECK FAIL 20-wait-changed: the region sel:embed did not change within the bound; frames: kept/mojo-flash-largest-title-20-wait-changed_.jpg, kept/mojo-flash-largest-title-meteors_.jpg, kept/mojo-flash-largest-title-bloons_.jpg | cavekit-flash.md R10 |
| mojo | flash-two-shells | **pass** | 19 ok, 0 failed | the other shell (enyo) up: enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-; frames: kept/mojo-flash-two-shells-cardview_-screen.jpg, kept/mojo-flash-two-shells-other_-screen.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (40872/344713122) jihad (start) running, process 22593
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (40881/123977416) jihad-mochi (start) running, process 14195
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (40892/592004969) jihad-mojo (start) running, process 20926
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
DEVICE ok overall: 2% of /tmp used
```

## Every test's lines

### enyo / flash-crash-loop — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-loop.html: connected at +2 s, load done at +10 s, 21 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 15-rect m
    CHECK ok 16-plugin: plugin-container 5103: alive (state S, cpu ticks 158 to 205)
    CHECK ok 19-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 20-line: [jihad-flash] the player stopped (1 of the 3 that hold it)
    CHECK ok 22-probe-has: the probe's answer holds [tried 1]
    WAIT ok 23-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 24-plugin: plugin-container 5383: alive (state S, cpu ticks 106 to 198)
    CHECK ok 26-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 27-line: [jihad-flash] the player stopped (2 of the 3 that hold it)
    CHECK ok 29-probe-has: the probe's answer holds [tried 2]
    WAIT ok 30-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 31-plugin: plugin-container 5591: alive (state S, cpu ticks 105 to 202)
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
    CHECK ok 50-plugin: plugin-container 7797: alive (state S, cpu ticks 100 to 186)
    CHECK ok 51-rss-within: the daemon's resident memory 145596 kB, 9200 kB from the mark (at most 30720)

### enyo / flash-crash — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 20 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 18-rect sel:embed
    CHECK ok 19-plugin: plugin-container 10989: alive (state R, cpu ticks 158 to 203)
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 23-probe-has: the probe's answer holds [marked]
    CHECK ok 26-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 27-line: [jihad-flash] the player stopped (1 of the 3 that hold it)
    WAIT ok 28-differs sel:embed
    WAIT ok 29-still sel:embed
    WAIT ok 30-content sel:embed
    WAIT ok 33-line: [jihad-flash] a tap on a stopped movie's box: that movie is started again
    WAIT ok 34-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 35-plugin: plugin-container 11863: alive (state S, cpu ticks 60 to 148)
    CHECK ok 36-audio: the movie's audio: open running audible
    WAIT ok 37-changed sel:embed
    CHECK ok 39-probe-has: the probe's answer holds [marked]
    CHECK ok 41-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 42-line: [jihad-flash] the player stopped (2 of the 3 that hold it)
    WAIT ok 44-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 45-plugin: plugin-container 12208: alive (state S, cpu ticks 89 to 173)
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
    CHECK ok 66-plugin: plugin-container 14324: alive (state S, cpu ticks 81 to 140)
    CHECK ok 67-audio: the movie's audio: open running audible
    WAIT ok 68-changed sel:embed
    CHECK ok 69-plugins: plugin-containers: 14324:S (at most 1)
    CHECK ok 70-rss-within: the daemon's resident memory 143004 kB, 6776 kB from the mark (at most 30720)

### enyo / flash-input-lock — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +2 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express l
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 9-settled: the card's scroll 0 98
    CHECK ok 10-card-scroll-min: the card's scroll y 98 (at least 30)
    CHECK ok 11-number: n-move = 0 (wanted 0..0)
    WAIT ok 13-settled: the card's scroll 0 0
    CHECK ok 15-number: n-down = 1 (wanted 1..1)
    CHECK ok 16-number: n-up = 1 (wanted 1..1)
    CHECK ok 17-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 20-settled: the card's scroll 0 0
    CHECK ok 21-card-scroll: the card's scroll y 0 (want 0 within 10); the engine's 0
    CHECK ok 22-number: n-move = 8 (wanted 5..400)
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 30-settled: the card's scroll 0 97
    CHECK ok 31-card-scroll-min: the card's scroll y 97 (at least 30)

### enyo / flash-input-tap — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +3 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (
    WAIT ok 8-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 10-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK ok 11-number: n-down = 1 (wanted 1..1)
    CHECK ok 12-number: n-up = 1 (wanted 1..1)
    CHECK ok 15-flash-at: the movie reported down 101,60 for stage 100,60 (within 3)
    CHECK ok 16-number: n-down = 2 (wanted 2..2)
    CHECK ok 17-number: n-up = 2 (wanted 2..2)
    WAIT ok 18-launch: load done
    WAIT ok 19-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 21-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK ok 22-number: n-down = 1 (wanted 1..1)
    CHECK ok 23-number: n-up = 1 (wanted 1..1)

### enyo / flash-largest-title — fail

    enyo card on http://192.168.1.245:8097/title/effing-meteors: connected at +2 s, load done at +17 s, 81 content frames at +17 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 15-rect sel:embed
    CHECK ok 16-plugin: plugin-container 25338: alive (state R, cpu ticks 804 to 1016)
    CHECK FAIL 20-wait-changed: the region sel:embed did not change within the bound
    CHECK ok 23-quiet: no line no such line xyzzy for 20 s
    CHECK ok 25-quiet: no line no such line xyzzy for 20 s
    CHECK ok 27-quiet: no line no such line xyzzy for 20 s
    CHECK ok 28-plugin: plugin-container 25338: alive (state R, cpu ticks 8642 to 8907)
    CHECK ok 29-plugins: plugin-containers: 25338:R (at most 1)
    CHECK ok 30-memory-left: left 959592 kB (free 60176, cached 379472, free swap 519944), the player's resident memory 60896 kB, the daemon's 116836 kB, the kernel's kills for memory since the script began: 0 (at least 153600 left)
    WAIT ok 32-launch: load done
    WAIT ok 33-rect sel:embed
    CHECK ok 34-plugin: plugin-container 25338: alive (state R, cpu ticks 9908 to 10174)
    CHECK ok 37-quiet: no line no such line xyzzy for 6 s
    CHECK ok 39-quiet: no line no such line xyzzy for 5 s
    CHECK ok 41-quiet: no line no such line xyzzy for 6 s
    CHECK ok 43-quiet: no line no such line xyzzy for 8 s
    CHECK ok 45-quiet: no line no such line xyzzy for 6 s
    CHECK ok 47-quiet: no line no such line xyzzy for 20 s
    CHECK ok 49-quiet: no line no such line xyzzy for 20 s
    CHECK ok 51-quiet: no line no such line xyzzy for 20 s
    WAIT ok 53-changed sel:embed
    CHECK ok 54-plugin: plugin-container 25338: alive (state R, cpu ticks 26950 to 27216)
    CHECK ok 55-plugins: plugin-containers: 25338:R (at most 1)
    CHECK ok 56-memory-left: left 888804 kB (free 39056, cached 329996, free swap 519752), the player's resident memory 122300 kB, the daemon's 133840 kB, the kernel's kills for memory since the script began: 0 (at least 153600 left)
    CHECK ok 58-rss-within: the daemon's resident memory 133840 kB, 19184 kB from the mark (at most 102400)

### enyo / flash-two-shells — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +10 s, 8 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,123-440,421: 3.0 s, flips 69 (23.0/s), changes 69 (23.0/s), reads 71, distinct 70, spacing median 40 p90 62 max 210 ms (wanted 5..100/s)
    WAIT ok 17-text down = [down 101 100]
    CHECK ok 18-plugins: plugin-containers: 5889:R (at most 1)
    CHECK ok 20-plugins: plugin-containers: 4470:S (at most 1)
    WAIT ok 23-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 30-rect sel:embed
    WAIT ok 31-changed m
    CHECK ok 33-flash-rate: content 40,119-440,417: 3.0 s, flips 65 (21.7/s), changes 65 (21.7/s), reads 66, distinct 66, spacing median 39 p90 75 max 203 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 4470:S (at most 1)
    WAIT ok 39-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 45-rect sel:embed
    WAIT ok 46-changed m
    CHECK ok 47-flash-rate: content 40,123-440,421: 3.0 s, flips 62 (20.7/s), changes 61 (20.3/s), reads 63, distinct 62, spacing median 42 p90 84 max 221 ms (wanted 5..100/s)
    WAIT ok 49-text down = [down 201 150]
    CHECK ok 50-plugins: plugin-containers: 5889:S (at most 1)
    CHECK ok 52-plugins: plugin-containers: 4470:S (at most 1)

### mochi / flash-crash-loop — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-loop.html: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 15-rect m
    CHECK ok 16-plugin: plugin-container 13016: alive (state S, cpu ticks 156 to 201)
    CHECK ok 19-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 20-line: [jihad-flash] the player stopped (1 of the 3 that hold it)
    CHECK ok 22-probe-has: the probe's answer holds [tried 1]
    WAIT ok 23-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 24-plugin: plugin-container 13296: alive (state S, cpu ticks 106 to 199)
    CHECK ok 26-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 27-line: [jihad-flash] the player stopped (2 of the 3 that hold it)
    CHECK ok 29-probe-has: the probe's answer holds [tried 2]
    WAIT ok 30-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 31-plugin: plugin-container 13505: alive (state S, cpu ticks 103 to 201)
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
    CHECK ok 50-plugin: plugin-container 15646: alive (state S, cpu ticks 105 to 191)
    CHECK ok 51-rss-within: the daemon's resident memory 135872 kB, 8256 kB from the mark (at most 30720)

### mochi / flash-crash — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 16 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 18-rect sel:embed
    CHECK ok 19-plugin: plugin-container 18645: alive (state S, cpu ticks 117 to 165)
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 23-probe-has: the probe's answer holds [marked]
    CHECK ok 26-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 27-line: [jihad-flash] the player stopped (1 of the 3 that hold it)
    WAIT ok 28-differs sel:embed
    WAIT ok 29-still sel:embed
    WAIT ok 30-content sel:embed
    WAIT ok 33-line: [jihad-flash] a tap on a stopped movie's box: that movie is started again
    WAIT ok 34-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 35-plugin: plugin-container 19431: alive (state S, cpu ticks 83 to 165)
    CHECK ok 36-audio: the movie's audio: open running audible
    WAIT ok 37-changed sel:embed
    CHECK ok 39-probe-has: the probe's answer holds [marked]
    CHECK ok 41-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 42-line: [jihad-flash] the player stopped (2 of the 3 that hold it)
    WAIT ok 44-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 45-plugin: plugin-container 19752: alive (state S, cpu ticks 97 to 170)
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
    CHECK ok 66-plugin: plugin-container 21861: alive (state S, cpu ticks 88 to 166)
    CHECK ok 67-audio: the movie's audio: open running audible
    WAIT ok 68-changed sel:embed
    CHECK ok 69-plugins: plugin-containers: 21861:S (at most 1)
    CHECK ok 70-rss-within: the daemon's resident memory 144508 kB, 8220 kB from the mark (at most 30720)

### mochi / flash-input-lock — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +2 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express 
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 9-settled: the card's scroll 0 97
    CHECK ok 10-card-scroll-min: the card's scroll y 97 (at least 30)
    CHECK ok 11-number: n-move = 0 (wanted 0..0)
    WAIT ok 13-settled: the card's scroll 0 0
    CHECK ok 15-number: n-down = 1 (wanted 1..1)
    CHECK ok 16-number: n-up = 1 (wanted 1..1)
    CHECK ok 17-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 20-settled: the card's scroll 0 0
    CHECK ok 21-card-scroll: the card's scroll y 0 (want 0 within 10); the engine's 0
    CHECK ok 22-number: n-move = 9 (wanted 5..400)
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 30-settled: the card's scroll 0 98
    CHECK ok 31-card-scroll-min: the card's scroll y 98 (at least 30)

### mochi / flash-input-tap — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +2 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (
    WAIT ok 8-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 10-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK ok 11-number: n-down = 1 (wanted 1..1)
    CHECK ok 12-number: n-up = 1 (wanted 1..1)
    CHECK ok 15-flash-at: the movie reported down 101,60 for stage 100,60 (within 3)
    CHECK ok 16-number: n-down = 2 (wanted 2..2)
    CHECK ok 17-number: n-up = 2 (wanted 2..2)
    WAIT ok 18-launch: load done
    WAIT ok 19-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 21-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK ok 22-number: n-down = 1 (wanted 1..1)
    CHECK ok 23-number: n-up = 1 (wanted 1..1)

### mochi / flash-largest-title — pass

    mochi card on http://192.168.1.245:8097/title/effing-meteors: connected at +1 s, load done at +14 s, 107 content frames at +14 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 15-rect sel:embed
    CHECK ok 16-plugin: plugin-container 383: alive (state R, cpu ticks 540 to 796)
    WAIT ok 20-changed sel:embed
    CHECK ok 23-quiet: no line no such line xyzzy for 20 s
    CHECK ok 25-quiet: no line no such line xyzzy for 20 s
    CHECK ok 27-quiet: no line no such line xyzzy for 20 s
    CHECK ok 28-plugin: plugin-container 383: alive (state S, cpu ticks 1440 to 1451)
    CHECK ok 29-plugins: plugin-containers: 383:S (at most 1)
    CHECK ok 30-memory-left: left 967120 kB (free 206364, cached 245232, free swap 515524), the player's resident memory 54284 kB, the daemon's 124904 kB, the kernel's kills for memory since the script began: 0 (at least 153600 left)
    WAIT ok 32-launch: load done
    WAIT ok 33-rect sel:embed
    CHECK ok 34-plugin: plugin-container 383: alive (state R, cpu ticks 1772 to 2017)
    CHECK ok 37-quiet: no line no such line xyzzy for 6 s
    CHECK ok 39-quiet: no line no such line xyzzy for 5 s
    CHECK ok 41-quiet: no line no such line xyzzy for 6 s
    CHECK ok 43-quiet: no line no such line xyzzy for 8 s
    CHECK ok 45-quiet: no line no such line xyzzy for 6 s
    CHECK ok 47-quiet: no line no such line xyzzy for 20 s
    CHECK ok 49-quiet: no line no such line xyzzy for 20 s
    CHECK ok 51-quiet: no line no such line xyzzy for 20 s
    WAIT ok 53-changed sel:embed
    CHECK ok 54-plugin: plugin-container 383: alive (state R, cpu ticks 16466 to 16731)
    CHECK ok 55-plugins: plugin-containers: 383:S (at most 1)
    CHECK ok 56-memory-left: left 903884 kB (free 135752, cached 252608, free swap 515524), the player's resident memory 119112 kB, the daemon's 128832 kB, the kernel's kills for memory since the script began: 0 (at least 153600 left)
    CHECK ok 58-rss-within: the daemon's resident memory 128832 kB, 4480 kB from the mark (at most 102400)

### mochi / flash-two-shells — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +10 s, 5 content frames at 
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,119-440,417: 3.0 s, flips 50 (16.7/s), changes 50 (16.7/s), reads 53, distinct 51, spacing median 43 p90 99 max 540 ms (wanted 5..100/s)
    WAIT ok 17-text down = [down 101 100]
    CHECK ok 18-plugins: plugin-containers: 10919:S (at most 1)
    CHECK ok 20-plugins: plugin-containers: 9607:S (at most 1)
    WAIT ok 23-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 30-rect sel:embed
    WAIT ok 31-changed m
    CHECK ok 33-flash-rate: content 40,114-440,412: 3.0 s, flips 59 (19.7/s), changes 59 (19.7/s), reads 61, distinct 60, spacing median 36 p90 92 max 230 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 9607:S (at most 1)
    WAIT ok 39-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 45-rect sel:embed
    WAIT ok 46-changed m
    CHECK ok 47-flash-rate: content 40,119-440,417: 3.0 s, flips 57 (19.0/s), changes 57 (19.0/s), reads 61, distinct 58, spacing median 39 p90 95 max 306 ms (wanted 5..100/s)
    WAIT ok 49-text down = [down 201 150]
    CHECK ok 50-plugins: plugin-containers: 10919:S (at most 1)
    CHECK ok 52-plugins: plugin-containers: 9607:S (at most 1)

### mojo / flash-crash-loop — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-loop.html: connected at +1 s, load done at +8 s, 19 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 15-rect m
    CHECK ok 16-plugin: plugin-container 17598: alive (state S, cpu ticks 115 to 164)
    CHECK ok 19-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 20-line: [jihad-flash] the player stopped (1 of the 3 that hold it)
    CHECK ok 22-probe-has: the probe's answer holds [tried 1]
    WAIT ok 23-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 24-plugin: plugin-container 17835: alive (state S, cpu ticks 108 to 200)
    CHECK ok 26-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 27-line: [jihad-flash] the player stopped (2 of the 3 that hold it)
    CHECK ok 29-probe-has: the probe's answer holds [tried 2]
    WAIT ok 30-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 31-plugin: plugin-container 18024: alive (state R, cpu ticks 97 to 193)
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
    CHECK ok 50-plugin: plugin-container 20114: alive (state S, cpu ticks 104 to 188)
    CHECK FAIL 51-rss-within: the daemon's resident memory 202536 kB, 72812 kB over the mark (at most 30720)

### mojo / flash-crash — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 18-rect sel:embed
    CHECK ok 19-plugin: plugin-container 23185: alive (state S, cpu ticks 114 to 162)
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 23-probe-has: the probe's answer holds [marked]
    CHECK ok 26-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 27-line: [jihad-flash] the player stopped (1 of the 3 that hold it)
    WAIT ok 28-differs sel:embed
    WAIT ok 29-still sel:embed
    WAIT ok 30-content sel:embed
    WAIT ok 33-line: [jihad-flash] a tap on a stopped movie's box: that movie is started again
    WAIT ok 34-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 35-plugin: plugin-container 23972: alive (state S, cpu ticks 79 to 167)
    CHECK ok 36-audio: the movie's audio: open running audible
    WAIT ok 37-changed sel:embed
    CHECK ok 39-probe-has: the probe's answer holds [marked]
    CHECK ok 41-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 42-line: [jihad-flash] the player stopped (2 of the 3 that hold it)
    WAIT ok 44-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 45-plugin: plugin-container 24480: alive (state S, cpu ticks 88 to 147)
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
    CHECK ok 66-plugin: plugin-container 26736: alive (state S, cpu ticks 90 to 174)
    CHECK ok 67-audio: the movie's audio: open running audible
    WAIT ok 68-changed sel:embed
    CHECK ok 69-plugins: plugin-containers: 26736:S (at most 1)
    CHECK ok 70-rss-within: the daemon's resident memory 167624 kB, 26952 kB from the mark (at most 30720)

### mojo / flash-input-lock — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +1 s, load done at +8 s, 14 content frames at +8 s; the GPU path, frames off the main thread (the express 
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 9-settled: the card's scroll 0 53
    CHECK ok 10-card-scroll-min: the card's scroll y 53 (at least 30)
    CHECK ok 11-number: n-move = 0 (wanted 0..0)
    WAIT ok 13-settled: the card's scroll 0 0
    CHECK ok 15-number: n-down = 1 (wanted 1..1)
    CHECK ok 16-number: n-up = 1 (wanted 1..1)
    CHECK ok 17-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 20-settled: the card's scroll 0 0
    CHECK ok 21-card-scroll: the card's scroll y 0 (want 0 within 10); the engine's 0
    CHECK ok 22-number: n-move = 9 (wanted 5..400)
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 30-settled: the card's scroll 0 98
    CHECK ok 31-card-scroll-min: the card's scroll y 98 (at least 30)

### mojo / flash-input-tap — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 8-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 10-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK ok 11-number: n-down = 1 (wanted 1..1)
    CHECK ok 12-number: n-up = 1 (wanted 1..1)
    CHECK ok 15-flash-at: the movie reported down 101,60 for stage 100,60 (within 3)
    CHECK ok 16-number: n-down = 2 (wanted 2..2)
    CHECK ok 17-number: n-up = 2 (wanted 2..2)
    WAIT ok 18-launch: load done
    WAIT ok 19-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 21-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK ok 22-number: n-down = 1 (wanted 1..1)
    CHECK ok 23-number: n-up = 1 (wanted 1..1)

### mojo / flash-largest-title — fail

    mojo card on http://192.168.1.245:8097/title/effing-meteors: connected at +1 s, load done at +12 s, 95 content frames at +12 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 15-rect sel:embed
    CHECK ok 16-plugin: plugin-container 5285: alive (state R, cpu ticks 570 to 822)
    CHECK FAIL 20-wait-changed: the region sel:embed did not change within the bound
    CHECK ok 23-quiet: no line no such line xyzzy for 20 s
    CHECK ok 25-quiet: no line no such line xyzzy for 20 s
    CHECK ok 27-quiet: no line no such line xyzzy for 20 s
    CHECK ok 28-plugin: plugin-container 5285: alive (state R, cpu ticks 8105 to 8358)
    CHECK ok 29-plugins: plugin-containers: 5285:R (at most 1)
    CHECK ok 30-memory-left: left 935372 kB (free 175940, cached 253972, free swap 505460), the player's resident memory 61720 kB, the daemon's 192344 kB, the kernel's kills for memory since the script began: 0 (at least 153600 left)
    WAIT ok 32-launch: load done
    WAIT ok 33-rect sel:embed
    CHECK ok 34-plugin: plugin-container 5285: alive (state R, cpu ticks 9061 to 9309)
    CHECK ok 37-quiet: no line no such line xyzzy for 6 s
    CHECK ok 39-quiet: no line no such line xyzzy for 5 s
    CHECK ok 41-quiet: no line no such line xyzzy for 6 s
    CHECK ok 43-quiet: no line no such line xyzzy for 8 s
    CHECK ok 45-quiet: no line no such line xyzzy for 6 s
    CHECK ok 47-quiet: no line no such line xyzzy for 20 s
    CHECK ok 49-quiet: no line no such line xyzzy for 20 s
    CHECK ok 51-quiet: no line no such line xyzzy for 20 s
    WAIT ok 53-changed sel:embed
    CHECK ok 54-plugin: plugin-container 5285: alive (state R, cpu ticks 24673 to 24932)
    CHECK ok 55-plugins: plugin-containers: 5285:R (at most 1)
    CHECK ok 56-memory-left: left 919000 kB (free 152320, cached 261220, free swap 505460), the player's resident memory 121004 kB, the daemon's 154572 kB, the kernel's kills for memory since the script began: 0 (at least 153600 left)
    CHECK ok 58-rss-within: the daemon's resident memory 154572 kB, 31896 kB from the mark (at most 102400)

### mojo / flash-two-shells — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 6 content frames at +9
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,114-440,412: 3.0 s, flips 64 (21.3/s), changes 63 (21.0/s), reads 66, distinct 64, spacing median 38 p90 80 max 330 ms (wanted 5..100/s)
    WAIT ok 17-text down = [down 101 100]
    CHECK ok 18-plugins: plugin-containers: 17134:R (at most 1)
    CHECK ok 20-plugins: plugin-containers: 15779:S (at most 1)
    WAIT ok 23-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 30-rect sel:embed
    WAIT ok 31-changed m
    CHECK ok 33-flash-rate: content 40,123-440,421: 3.0 s, flips 55 (18.3/s), changes 54 (18.0/s), reads 59, distinct 55, spacing median 40 p90 79 max 545 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 15779:S (at most 1)
    WAIT ok 39-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 45-rect sel:embed
    WAIT ok 46-changed m
    CHECK ok 47-flash-rate: content 40,114-440,412: 3.0 s, flips 53 (17.7/s), changes 53 (17.7/s), reads 54, distinct 54, spacing median 43 p90 91 max 195 ms (wanted 5..100/s)
    WAIT ok 49-text down = [down 201 150]
    CHECK ok 50-plugins: plugin-containers: 17134:S (at most 1)
    CHECK ok 52-plugins: plugin-containers: 15779:S (at most 1)

