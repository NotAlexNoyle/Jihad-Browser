# Finger suite report — 2026-11-24T10:02:23

Shells: enyo, mochi, mojo. Scripts: 5. 2876 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-crash | **pass** | 39 ok, 0 failed | CHECK ok 70-rss-within: the daemon's resident memory 144024 kB, 9404 kB from the mark (at most 30720); frames: kept/enyo-flash-crash-stopped_.jpg, kept/enyo-flash-crash-held_.jpg | cavekit-flash.md R10 |
| enyo | flash-dialog-card-closed | **pass** | 10 ok, 0 failed | CHECK ok 26-rss-within: the daemon's resident memory 125152 kB, 3456 kB from the mark (at most 51200) | cavekit-flash.md R10 |
| enyo | flash-largest-title | **pass** | 25 ok, 0 failed | CHECK ok 58-rss-within: the daemon's resident memory 133496 kB, 13648 kB from the mark (at most 102400); frames: kept/enyo-flash-largest-title-meteors_.jpg, kept/enyo-flash-largest-title-bloons_.jpg | cavekit-flash.md R10 |
| enyo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 50-plugin: plugin-container 776: alive (state S, cpu ticks 2389 to 2510); frames: kept/enyo-flash-two-cards-second_.jpg, kept/enyo-flash-two-cards-cardview_-screen.jpg, kept/enyo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| enyo | flash-two-shells | **pass** | 19 ok, 0 failed | the other shell (mochi) up: mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen; frames: kept/enyo-flash-two-shells-cardview_-screen.jpg, kept/enyo-flash-two-shells-other_-screen.jpg | cavekit-flash.md R10 |
| mochi | flash-crash | **pass** | 39 ok, 0 failed | CHECK ok 70-rss-within: the daemon's resident memory 144844 kB, 8516 kB from the mark (at most 30720); frames: kept/mochi-flash-crash-stopped_.jpg, kept/mochi-flash-crash-held_.jpg | cavekit-flash.md R10 |
| mochi | flash-dialog-card-closed | **pass** | 10 ok, 0 failed | CHECK ok 26-rss-within: the daemon's resident memory 126820 kB, 416 kB from the mark (at most 51200) | cavekit-flash.md R10 |
| mochi | flash-largest-title | **pass** | 25 ok, 0 failed | CHECK ok 58-rss-within: the daemon's resident memory 129848 kB, 4312 kB from the mark (at most 102400); frames: kept/mochi-flash-largest-title-meteors_.jpg, kept/mochi-flash-largest-title-bloons_.jpg | cavekit-flash.md R10 |
| mochi | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 50-plugin: plugin-container 32520: alive (state R, cpu ticks 2891 to 3003); frames: kept/mochi-flash-two-cards-second_.jpg, kept/mochi-flash-two-cards-cardview_-screen.jpg, kept/mochi-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mochi | flash-two-shells | **pass** | 19 ok, 0 failed | the other shell (mojo) up: mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-; frames: kept/mochi-flash-two-shells-cardview_-screen.jpg, kept/mochi-flash-two-shells-other_-screen.jpg | cavekit-flash.md R10 |
| mojo | flash-crash | **fail** | 38 ok, 1 failed | CHECK FAIL 70-rss-within: the daemon's resident memory 191556 kB, 56228 kB over the mark (at most 30720); frames: kept/mojo-flash-crash-stopped_.jpg, kept/mojo-flash-crash-held_.jpg, kept/mojo-flash-crash-70-rss-within_.jpg | cavekit-flash.md R10 |
| mojo | flash-dialog-card-closed | **fail** | 9 ok, 1 failed | CHECK FAIL 20-wait-line: no line runaway script has nobody to ask within the bound; frames: kept/mojo-flash-dialog-card-closed-20-wait-line_.jpg | cavekit-flash.md R10 |
| mojo | flash-largest-title | **pass** | 25 ok, 0 failed | CHECK ok 58-rss-within: the daemon's resident memory 145984 kB, 24764 kB from the mark (at most 102400); frames: kept/mojo-flash-largest-title-meteors_.jpg, kept/mojo-flash-largest-title-bloons_.jpg | cavekit-flash.md R10 |
| mojo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 50-plugin: plugin-container 32707: alive (state S, cpu ticks 1861 to 1983); frames: kept/mojo-flash-two-cards-second_.jpg, kept/mojo-flash-two-cards-cardview_-screen.jpg, kept/mojo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mojo | flash-two-shells | **pass** | 19 ok, 0 failed | the other shell (enyo) up: enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-; frames: kept/mojo-flash-two-shells-cardview_-screen.jpg, kept/mojo-flash-two-shells-other_-screen.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (27336/378380485) jihad (start) running, process 12035
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (27344/242642557) jihad-mochi (start) running, process 9764
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (27350/495496185) jihad-mojo (start) running, process 10243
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

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 26 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 18-rect sel:embed
    CHECK ok 19-plugin: plugin-container 14520: alive (state S, cpu ticks 146 to 185)
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 23-probe-has: the probe's answer holds [marked]
    CHECK ok 26-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 27-line: [jihad-flash] the player stopped (1 of the 3 that hold it)
    WAIT ok 28-differs sel:embed
    WAIT ok 29-still sel:embed
    WAIT ok 30-content sel:embed
    WAIT ok 33-line: [jihad-flash] a tap on a stopped movie's box: that movie is started again
    WAIT ok 34-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 35-plugin: plugin-container 15315: alive (state S, cpu ticks 76 to 160)
    CHECK ok 36-audio: the movie's audio: open running audible
    WAIT ok 37-changed sel:embed
    CHECK ok 39-probe-has: the probe's answer holds [marked]
    CHECK ok 41-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 42-line: [jihad-flash] the player stopped (2 of the 3 that hold it)
    WAIT ok 44-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 45-plugin: plugin-container 15643: alive (state S, cpu ticks 81 to 152)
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
    CHECK ok 66-plugin: plugin-container 17705: alive (state S, cpu ticks 91 to 167)
    CHECK ok 67-audio: the movie's audio: open running audible
    WAIT ok 68-changed sel:embed
    CHECK ok 69-plugins: plugin-containers: 17705:S (at most 1)
    CHECK ok 70-rss-within: the daemon's resident memory 144024 kB, 9404 kB from the mark (at most 30720)

### enyo / flash-dialog-card-closed — pass

    enyo card on http://192.168.1.245:8097/title/website-viewer: connected at +2 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 14-rect m
    WAIT ok 15-still m
    CHECK ok 18-dialog: the dialog's reply pipe stands: /var/palm/jihad/enyo/dialog-1.fifo
    WAIT ok 20-line: [jihad-bs] dialog confirm: the player's runaway script has nobody to ask: it is ended
    WAIT ok 21-card-open: load done
    WAIT ok 22-rect sel:embed
    CHECK ok 23-plugin: plugin-container 20942: alive (state S, cpu ticks 2912 to 2958)
    CHECK ok 24-audio: the movie's audio: open running audible
    CHECK ok 25-plugins: plugin-containers: 20942:R (at most 1)
    CHECK ok 26-rss-within: the daemon's resident memory 125152 kB, 3456 kB from the mark (at most 51200)

### enyo / flash-largest-title — pass

    enyo card on http://192.168.1.245:8097/title/effing-meteors: connected at +2 s, load done at +14 s, 109 content frames at +14 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 15-rect sel:embed
    CHECK ok 16-plugin: plugin-container 24946: alive (state S, cpu ticks 706 to 914)
    WAIT ok 20-changed sel:embed
    CHECK ok 23-quiet: no line no such line xyzzy for 20 s
    CHECK ok 25-quiet: no line no such line xyzzy for 20 s
    CHECK ok 27-quiet: no line no such line xyzzy for 20 s
    CHECK ok 28-plugin: plugin-container 24946: alive (state S, cpu ticks 1339 to 1349)
    CHECK ok 29-plugins: plugin-containers: 24946:S (at most 1)
    CHECK ok 30-memory-left: left 940736 kB (free 192960, cached 286176, free swap 461600), the player's resident memory 53872 kB, the daemon's 121388 kB, the kernel's kills for memory since the script began: 0 (at least 153600 left)
    WAIT ok 32-launch: load done
    WAIT ok 33-rect sel:embed
    CHECK ok 34-plugin: plugin-container 24946: alive (state R, cpu ticks 1737 to 2007)
    CHECK ok 37-quiet: no line no such line xyzzy for 6 s
    CHECK ok 39-quiet: no line no such line xyzzy for 5 s
    CHECK ok 41-quiet: no line no such line xyzzy for 6 s
    CHECK ok 43-quiet: no line no such line xyzzy for 8 s
    CHECK ok 45-quiet: no line no such line xyzzy for 6 s
    CHECK ok 47-quiet: no line no such line xyzzy for 20 s
    CHECK ok 49-quiet: no line no such line xyzzy for 20 s
    CHECK ok 51-quiet: no line no such line xyzzy for 20 s
    WAIT ok 53-changed sel:embed
    CHECK ok 54-plugin: plugin-container 24946: alive (state R, cpu ticks 16213 to 16487)
    CHECK ok 55-plugins: plugin-containers: 24946:R (at most 1)
    CHECK ok 56-memory-left: left 868848 kB (free 113824, cached 293424, free swap 461600), the player's resident memory 118700 kB, the daemon's 132880 kB, the kernel's kills for memory since the script began: 0 (at least 153600 left)
    CHECK ok 58-rss-within: the daemon's resident memory 133496 kB, 13648 kB from the mark (at most 102400)

### enyo / flash-two-cards — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s, 8 content frames at +8
    WAIT ok 16-rect sel:embed
    CHECK ok 17-flash-rate: content 40,123-440,421: 3.0 s, flips 64 (21.3/s), changes 64 (21.3/s), reads 65, distinct 65, spacing median 40 p90 78 max 201 ms (wanted 5..100/s)
    WAIT ok 18-card-second: load done
    WAIT ok 19-rect sel:embed
    CHECK ok 20-plugins: plugin-containers: 776:S (at most 1)
    CHECK ok 21-flash-rate: content 40,123-440,421: 3.0 s, flips 39 (13.0/s), changes 38 (12.7/s), reads 41, distinct 39, spacing median 66 p90 106 max 209 ms (wanted 2..100/s)
    WAIT ok 23-text down = [down 101 100]
    WAIT ok 26-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 31-rect sel:embed
    WAIT ok 32-changed m
    CHECK ok 33-flash-rate: content 40,123-440,421: 3.0 s, flips 44 (14.7/s), changes 44 (14.7/s), reads 45, distinct 45, spacing median 53 p90 120 max 203 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 776:S (at most 1)
    WAIT ok 40-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 44-rect sel:embed
    WAIT ok 45-changed m
    CHECK ok 46-flash-rate: content 40,123-440,421: 3.0 s, flips 16 (5.3/s), changes 16 (5.3/s), reads 23, distinct 17, spacing median 190 p90 233 max 274 ms (wanted 2..100/s)
    WAIT ok 48-text down = [down 201 150]
    CHECK ok 49-plugins: plugin-containers: 776:S (at most 1)
    CHECK ok 50-plugin: plugin-container 776: alive (state S, cpu ticks 2389 to 2510)

### enyo / flash-two-shells — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +10 s, 7 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,123-440,421: 3.0 s, flips 59 (19.7/s), changes 59 (19.7/s), reads 61, distinct 60, spacing median 39 p90 81 max 255 ms (wanted 5..100/s)
    WAIT ok 17-text down = [down 101 100]
    CHECK ok 18-plugins: plugin-containers: 6892:R (at most 1)
    CHECK ok 20-plugins: plugin-containers: 5603:S (at most 1)
    WAIT ok 23-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 30-rect sel:embed
    WAIT ok 31-changed m
    CHECK ok 33-flash-rate: content 40,119-440,417: 3.0 s, flips 54 (18.0/s), changes 54 (18.0/s), reads 56, distinct 55, spacing median 42 p90 103 max 209 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 5603:S (at most 1)
    WAIT ok 39-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 45-rect sel:embed
    WAIT ok 46-changed m
    CHECK ok 47-flash-rate: content 40,123-440,421: 3.0 s, flips 68 (22.7/s), changes 67 (22.3/s), reads 69, distinct 68, spacing median 40 p90 74 max 109 ms (wanted 5..100/s)
    WAIT ok 49-text down = [down 201 150]
    CHECK ok 50-plugins: plugin-containers: 6892:S (at most 1)
    CHECK ok 52-plugins: plugin-containers: 5603:S (at most 1)

### mochi / flash-crash — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 3 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 18-rect sel:embed
    CHECK ok 19-plugin: plugin-container 13764: alive (state S, cpu ticks 130 to 176)
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 23-probe-has: the probe's answer holds [marked]
    CHECK ok 26-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 27-line: [jihad-flash] the player stopped (1 of the 3 that hold it)
    WAIT ok 28-differs sel:embed
    WAIT ok 29-still sel:embed
    WAIT ok 30-content sel:embed
    WAIT ok 33-line: [jihad-flash] a tap on a stopped movie's box: that movie is started again
    WAIT ok 34-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 35-plugin: plugin-container 14636: alive (state S, cpu ticks 89 to 165)
    CHECK ok 36-audio: the movie's audio: open running audible
    WAIT ok 37-changed sel:embed
    CHECK ok 39-probe-has: the probe's answer holds [marked]
    CHECK ok 41-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 42-line: [jihad-flash] the player stopped (2 of the 3 that hold it)
    WAIT ok 44-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 45-plugin: plugin-container 14967: alive (state S, cpu ticks 77 to 158)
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
    CHECK ok 66-plugin: plugin-container 17094: alive (state S, cpu ticks 79 to 157)
    CHECK ok 67-audio: the movie's audio: open running audible
    WAIT ok 68-changed sel:embed
    CHECK ok 69-plugins: plugin-containers: 17094:S (at most 1)
    CHECK ok 70-rss-within: the daemon's resident memory 144844 kB, 8516 kB from the mark (at most 30720)

### mochi / flash-dialog-card-closed — pass

    mochi card on http://192.168.1.245:8097/title/website-viewer: connected at +1 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 14-rect m
    WAIT ok 15-still m
    CHECK ok 18-dialog: the dialog's reply pipe stands: /var/palm/jihad/mochi/dialog-1.fifo
    WAIT ok 20-line: [jihad-bs] dialog confirm: the player's runaway script has nobody to ask: it is ended
    WAIT ok 21-card-open: load done
    WAIT ok 22-rect sel:embed
    CHECK ok 23-plugin: plugin-container 20162: alive (state S, cpu ticks 2759 to 2807)
    CHECK ok 24-audio: the movie's audio: open running audible
    CHECK ok 25-plugins: plugin-containers: 20162:S (at most 1)
    CHECK ok 26-rss-within: the daemon's resident memory 126820 kB, 416 kB from the mark (at most 51200)

### mochi / flash-largest-title — pass

    mochi card on http://192.168.1.245:8097/title/effing-meteors: connected at +1 s, load done at +15 s, 132 content frames at +15 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 15-rect sel:embed
    CHECK ok 16-plugin: plugin-container 24132: alive (state R, cpu ticks 796 to 969)
    WAIT ok 20-changed sel:embed
    CHECK ok 23-quiet: no line no such line xyzzy for 20 s
    CHECK ok 25-quiet: no line no such line xyzzy for 20 s
    CHECK ok 27-quiet: no line no such line xyzzy for 20 s
    CHECK ok 28-plugin: plugin-container 24132: alive (state S, cpu ticks 1386 to 1397)
    CHECK ok 29-plugins: plugin-containers: 24132:S (at most 1)
    CHECK ok 30-memory-left: left 935140 kB (free 221364, cached 253928, free swap 459848), the player's resident memory 52532 kB, the daemon's 126644 kB, the kernel's kills for memory since the script began: 0 (at least 153600 left)
    WAIT ok 32-launch: load done
    WAIT ok 33-rect sel:embed
    CHECK ok 34-plugin: plugin-container 24132: alive (state S, cpu ticks 1775 to 2043)
    CHECK ok 37-quiet: no line no such line xyzzy for 6 s
    CHECK ok 39-quiet: no line no such line xyzzy for 5 s
    CHECK ok 41-quiet: no line no such line xyzzy for 6 s
    CHECK ok 43-quiet: no line no such line xyzzy for 8 s
    CHECK ok 45-quiet: no line no such line xyzzy for 6 s
    CHECK ok 47-quiet: no line no such line xyzzy for 20 s
    CHECK ok 49-quiet: no line no such line xyzzy for 20 s
    CHECK ok 51-quiet: no line no such line xyzzy for 20 s
    WAIT ok 53-changed sel:embed
    CHECK ok 54-plugin: plugin-container 24132: alive (state S, cpu ticks 18165 to 18438)
    CHECK ok 55-plugins: plugin-containers: 24132:R (at most 1)
    CHECK ok 56-memory-left: left 870024 kB (free 150532, cached 259644, free swap 459848), the player's resident memory 117004 kB, the daemon's 129848 kB, the kernel's kills for memory since the script began: 0 (at least 153600 left)
    CHECK ok 58-rss-within: the daemon's resident memory 129848 kB, 4312 kB from the mark (at most 102400)

### mochi / flash-two-cards — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 11 content frames at 
    WAIT ok 16-rect sel:embed
    CHECK ok 17-flash-rate: content 40,119-440,417: 3.0 s, flips 67 (22.3/s), changes 67 (22.3/s), reads 68, distinct 68, spacing median 40 p90 58 max 141 ms (wanted 5..100/s)
    WAIT ok 18-card-second: load done
    WAIT ok 19-rect sel:embed
    CHECK ok 20-plugins: plugin-containers: 32520:S (at most 1)
    CHECK ok 21-flash-rate: content 40,119-440,417: 3.0 s, flips 49 (16.3/s), changes 48 (16.0/s), reads 50, distinct 49, spacing median 51 p90 101 max 131 ms (wanted 2..100/s)
    WAIT ok 23-text down = [down 101 100]
    WAIT ok 26-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 31-rect sel:embed
    WAIT ok 32-changed m
    CHECK ok 33-flash-rate: content 40,119-440,417: 3.0 s, flips 45 (15.0/s), changes 42 (14.0/s), reads 47, distinct 43, spacing median 52 p90 98 max 207 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 32520:S (at most 1)
    WAIT ok 40-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 44-rect sel:embed
    WAIT ok 45-changed m
    CHECK ok 46-flash-rate: content 40,119-440,417: 3.0 s, flips 16 (5.3/s), changes 14 (4.7/s), reads 22, distinct 15, spacing median 188 p90 274 max 297 ms (wanted 2..100/s)
    WAIT ok 48-text down = [down 201 150]
    CHECK ok 49-plugins: plugin-containers: 32520:S (at most 1)
    CHECK ok 50-plugin: plugin-container 32520: alive (state R, cpu ticks 2891 to 3003)

### mochi / flash-two-shells — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +9 s, 6 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,119-440,417: 3.0 s, flips 65 (21.7/s), changes 65 (21.7/s), reads 67, distinct 66, spacing median 40 p90 62 max 158 ms (wanted 5..100/s)
    WAIT ok 17-text down = [down 101 100]
    CHECK ok 18-plugins: plugin-containers: 6239:S (at most 1)
    CHECK ok 20-plugins: plugin-containers: 4913:R (at most 1)
    WAIT ok 23-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 30-rect sel:embed
    WAIT ok 31-changed m
    CHECK ok 33-flash-rate: content 40,114-440,412: 3.0 s, flips 58 (19.3/s), changes 58 (19.3/s), reads 60, distinct 59, spacing median 39 p90 108 max 219 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 4913:S (at most 1)
    WAIT ok 39-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 45-rect sel:embed
    WAIT ok 46-changed m
    CHECK ok 47-flash-rate: content 40,119-440,417: 3.0 s, flips 56 (18.7/s), changes 56 (18.7/s), reads 57, distinct 57, spacing median 39 p90 123 max 196 ms (wanted 5..100/s)
    WAIT ok 49-text down = [down 201 150]
    CHECK ok 50-plugins: plugin-containers: 6239:S (at most 1)
    CHECK ok 52-plugins: plugin-containers: 4913:S (at most 1)

### mojo / flash-crash — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 18-rect sel:embed
    CHECK ok 19-plugin: plugin-container 13064: alive (state S, cpu ticks 158 to 205)
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 23-probe-has: the probe's answer holds [marked]
    CHECK ok 26-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 27-line: [jihad-flash] the player stopped (1 of the 3 that hold it)
    WAIT ok 28-differs sel:embed
    WAIT ok 29-still sel:embed
    WAIT ok 30-content sel:embed
    WAIT ok 33-line: [jihad-flash] a tap on a stopped movie's box: that movie is started again
    WAIT ok 34-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 35-plugin: plugin-container 13971: alive (state S, cpu ticks 78 to 163)
    CHECK ok 36-audio: the movie's audio: open running audible
    WAIT ok 37-changed sel:embed
    CHECK ok 39-probe-has: the probe's answer holds [marked]
    CHECK ok 41-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)
    WAIT ok 42-line: [jihad-flash] the player stopped (2 of the 3 that hold it)
    WAIT ok 44-line: [jihad-npapi] pluginHost->InstantiatePluginInstance rv=0x0 owner=1
    CHECK ok 45-plugin: plugin-container 14514: alive (state S, cpu ticks 78 to 162)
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
    CHECK ok 66-plugin: plugin-container 16667: alive (state S, cpu ticks 74 to 144)
    CHECK ok 67-audio: the movie's audio: open running audible
    WAIT ok 68-changed sel:embed
    CHECK ok 69-plugins: plugin-containers: 16667:S (at most 1)
    CHECK FAIL 70-rss-within: the daemon's resident memory 191556 kB, 56228 kB over the mark (at most 30720)

### mojo / flash-dialog-card-closed — fail

    mojo card on http://192.168.1.245:8097/title/website-viewer: connected at +1 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 14-rect m
    WAIT ok 15-still m
    CHECK ok 18-dialog: the dialog's reply pipe stands: /var/palm/jihad/mojo/dialog-1.fifo
    CHECK FAIL 20-wait-line: no line runaway script has nobody to ask within the bound
    WAIT ok 21-card-open: load done
    WAIT ok 22-rect sel:embed
    CHECK ok 23-plugin: plugin-container 19910: alive (state S, cpu ticks 5704 to 5750)
    CHECK ok 24-audio: the movie's audio: open running audible
    CHECK ok 25-plugins: plugin-containers: 19910:S (at most 1)
    CHECK ok 26-rss-within: the daemon's resident memory 144100 kB, 20308 kB from the mark (at most 51200)

### mojo / flash-largest-title — pass

    mojo card on http://192.168.1.245:8097/title/effing-meteors: connected at +1 s, load done at +12 s, 129 content frames at +12 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 15-rect sel:embed
    CHECK ok 16-plugin: plugin-container 24802: alive (state R, cpu ticks 385 to 649)
    WAIT ok 20-changed sel:embed
    CHECK ok 23-quiet: no line no such line xyzzy for 20 s
    CHECK ok 25-quiet: no line no such line xyzzy for 20 s
    CHECK ok 27-quiet: no line no such line xyzzy for 20 s
    CHECK ok 28-plugin: plugin-container 24802: alive (state S, cpu ticks 1271 to 1281)
    CHECK ok 29-plugins: plugin-containers: 24802:S (at most 1)
    CHECK ok 30-memory-left: left 928012 kB (free 245108, cached 227312, free swap 455592), the player's resident memory 53280 kB, the daemon's 137344 kB, the kernel's kills for memory since the script began: 0 (at least 153600 left)
    WAIT ok 32-launch: load done
    WAIT ok 33-rect sel:embed
    CHECK ok 34-plugin: plugin-container 24802: alive (state R, cpu ticks 1540 to 1808)
    CHECK ok 37-quiet: no line no such line xyzzy for 6 s
    CHECK ok 39-quiet: no line no such line xyzzy for 5 s
    CHECK ok 41-quiet: no line no such line xyzzy for 6 s
    CHECK ok 43-quiet: no line no such line xyzzy for 8 s
    CHECK ok 45-quiet: no line no such line xyzzy for 6 s
    CHECK ok 47-quiet: no line no such line xyzzy for 20 s
    CHECK ok 49-quiet: no line no such line xyzzy for 20 s
    CHECK ok 51-quiet: no line no such line xyzzy for 20 s
    WAIT ok 53-changed sel:embed
    CHECK ok 54-plugin: plugin-container 24802: alive (state R, cpu ticks 14467 to 14745)
    CHECK ok 55-plugins: plugin-containers: 24802:R (at most 1)
    CHECK ok 56-memory-left: left 856032 kB (free 165756, cached 234680, free swap 455596), the player's resident memory 121592 kB, the daemon's 145984 kB, the kernel's kills for memory since the script began: 0 (at least 153600 left)
    CHECK ok 58-rss-within: the daemon's resident memory 145984 kB, 24764 kB from the mark (at most 102400)

### mojo / flash-two-cards — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +7 s, 6 content frames at +7
    WAIT ok 16-rect sel:embed
    CHECK ok 17-flash-rate: content 40,114-440,412: 3.0 s, flips 58 (19.3/s), changes 56 (18.7/s), reads 61, distinct 57, spacing median 39 p90 73 max 407 ms (wanted 5..100/s)
    WAIT ok 18-card-second: load done
    WAIT ok 19-rect sel:embed
    CHECK ok 20-plugins: plugin-containers: 32707:S (at most 1)
    CHECK ok 21-flash-rate: content 40,114-440,412: 3.0 s, flips 16 (5.3/s), changes 15 (5.0/s), reads 25, distinct 16, spacing median 62 p90 201 max 213 ms (wanted 2..100/s)
    WAIT ok 23-text down = [down 101 100]
    WAIT ok 26-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 31-rect sel:embed
    WAIT ok 32-changed m
    CHECK ok 33-flash-rate: content 40,114-440,412: 3.0 s, flips 42 (14.0/s), changes 41 (13.7/s), reads 43, distinct 42, spacing median 58 p90 127 max 189 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 32707:S (at most 1)
    WAIT ok 40-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 44-rect sel:embed
    WAIT ok 45-changed m
    CHECK ok 46-flash-rate: content 40,114-440,412: 3.0 s, flips 17 (5.7/s), changes 15 (5.0/s), reads 23, distinct 16, spacing median 179 p90 283 max 312 ms (wanted 2..100/s)
    WAIT ok 48-text down = [down 201 150]
    CHECK ok 49-plugins: plugin-containers: 32707:S (at most 1)
    CHECK ok 50-plugin: plugin-container 32707: alive (state S, cpu ticks 1861 to 1983)

### mojo / flash-two-shells — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +10 s, 7 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,114-440,412: 3.0 s, flips 61 (20.3/s), changes 61 (20.3/s), reads 63, distinct 62, spacing median 39 p90 99 max 266 ms (wanted 5..100/s)
    WAIT ok 17-text down = [down 101 100]
    CHECK ok 18-plugins: plugin-containers: 6519:S (at most 1)
    CHECK ok 20-plugins: plugin-containers: 5094:S (at most 1)
    WAIT ok 23-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 30-rect sel:embed
    WAIT ok 31-changed m
    CHECK ok 33-flash-rate: content 40,123-440,421: 3.0 s, flips 45 (15.0/s), changes 44 (14.7/s), reads 47, distinct 45, spacing median 49 p90 159 max 244 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 5094:S (at most 1)
    WAIT ok 39-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 45-rect sel:embed
    WAIT ok 46-changed m
    CHECK ok 47-flash-rate: content 40,114-440,412: 3.0 s, flips 67 (22.3/s), changes 67 (22.3/s), reads 68, distinct 68, spacing median 39 p90 62 max 140 ms (wanted 5..100/s)
    WAIT ok 49-text down = [down 201 150]
    CHECK ok 50-plugins: plugin-containers: 6519:S (at most 1)
    CHECK ok 52-plugins: plugin-containers: 5094:S (at most 1)

