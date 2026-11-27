# Finger suite report — 2026-11-27T13:47:24

Shells: enyo, mochi, mojo. Scripts: 3. 1460 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-clipboard-out | **pass** | 10 ok, 0 failed | CHECK ok 34-quiet: no line jihad-dl\/dialog  for 4 s; frames: kept/enyo-flash-clipboard-out-menu_.jpg | cavekit-flash.md R7 |
| enyo | flash-page-rotate | **pass** | 41 ok, 0 failed | CHECK ok 75-plugin: plugin-container 31023: alive (state S, cpu ticks 2770 to 2841); frames: kept/enyo-flash-page-rotate-landscape-left_.jpg, kept/enyo-flash-page-rotate-landscape-right_.jpg | cavekit-flash.md R11 |
| enyo | keyboard-arbitration | **pass** | 8 ok, 0 failed | kernel keyboard: up | cavekit-input-bridging.md R7 |
| mochi | flash-clipboard-out | **pass** | 10 ok, 0 failed | CHECK ok 34-quiet: no line jihad-dl\/dialog  for 4 s; frames: kept/mochi-flash-clipboard-out-menu_.jpg | cavekit-flash.md R7 |
| mochi | flash-page-rotate | **pass** | 41 ok, 0 failed | CHECK ok 75-plugin: plugin-container 15563: alive (state S, cpu ticks 3874 to 3937); frames: kept/mochi-flash-page-rotate-landscape-left_.jpg, kept/mochi-flash-page-rotate-landscape-right_.jpg | cavekit-flash.md R11 |
| mochi | keyboard-arbitration | **pass** | 8 ok, 0 failed | kernel keyboard: up | cavekit-input-bridging.md R7 |
| mojo | flash-clipboard-out | **pass** | 10 ok, 0 failed | CHECK ok 34-quiet: no line jihad-dl\/dialog  for 4 s; frames: kept/mojo-flash-clipboard-out-menu_.jpg | cavekit-flash.md R7 |
| mojo | flash-page-rotate | **pass** | 41 ok, 0 failed | CHECK ok 75-plugin: plugin-container 683: alive (state S, cpu ticks 3473 to 3543); frames: kept/mojo-flash-page-rotate-landscape-left_.jpg, kept/mojo-flash-page-rotate-landscape-right_.jpg | cavekit-flash.md R11 |
| mojo | keyboard-arbitration | **pass** | 8 ok, 0 failed | kernel keyboard: up | cavekit-input-bridging.md R7 |

## The device at the end

```
DEVICE ok job-enyo: (144520/456996599) jihad (start) running, process 9215
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (144525/865781338) jihad-mochi (start) running, process 26447
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (144531/154997931) jihad-mojo (start) running, process 11527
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
DEVICE ok overall: 1% of /tmp used
```

## Every test's lines

### enyo / flash-clipboard-out — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=text&clip=1: connected at +2 s, load done at +9 s, 6 content frames at +9 s; the GPU path, frames off the main thread (the express l
    WAIT ok 16-text ready = [ready text ver=WEB 10,3,185,65 stage=400x300]
    WAIT ok 19-text clip = [clip set]
    CHECK ok 20-clipboard: the system clipboard holds [jihad-prime-41]
    CHECK ok 22-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 24-line: [jihad-bs] hold at 224,385 editable=1 wasFocused=1
    WAIT ok 27-text pfv = [pf jihad-prime-41]
    CHECK ok 29-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 31-text file = [file browse false]
    WAIT ok 33-text file = [file download false]
    CHECK ok 34-quiet: no line jihad-dl\|dialog  for 4 s

### enyo / flash-page-rotate — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&w=300&h=225&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +3 s, load done at +9 s, 9 content 
    WAIT ok 16-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 17-flash-rate: content 40,123-340,346: 3.0 s, flips 61 (20.3/s), changes 60 (20.0/s), reads 63, distinct 61, spacing median 40 p90 99 max 246 ms (wanted 5..100/s)
    CHECK ok 18-flash-behind: the colour ff0000 in 183 of 192 cells (wanted yes)
    CHECK ok 19-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 21-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 23-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 25-line: [jihad-bs] emitGeometry contentSize=1024x1139 win=1024x686 mZoom=1.3333
    WAIT ok 26-settled: the card's scroll 0 0
    CHECK ok 28-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 29-flash-rate: content 122,684-347,982: 3.0 s, flips 66 (22.0/s), changes 66 (22.0/s), reads 67, distinct 66, spacing median 40 p90 67 max 115 ms (wanted 5..100/s)
    CHECK ok 30-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 31-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 33-flash-at: the movie reported down 32,32 for stage 30,30 (within 3)
    CHECK ok 35-flash-at: the movie reported down 371.95,271.95 for stage 370,270 (within 3)
    CHECK ok 36-plugin: plugin-container 31023: alive (state S, cpu ticks 853 to 918)
    WAIT ok 39-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x686 mZoom=0.7500
    WAIT ok 40-settled: the card's scroll 0 0
    CHECK ok 41-flash-rate: content 40,123-340,346: 3.0 s, flips 69 (23.0/s), changes 69 (23.0/s), reads 70, distinct 70, spacing median 39 p90 63 max 128 ms (wanted 5..100/s)
    CHECK ok 42-flash-behind: the colour ff0000 in 134 of 192 cells (wanted yes)
    CHECK ok 43-flash-behind: the colour 00ffff in 136 of 192 cells (wanted yes)
    CHECK ok 45-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 47-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 49-launch: load done
    WAIT ok 50-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 52-line: [jihad-bs] emitGeometry contentSize=1024x1138 win=1024x686 mZoom=1.0000
    WAIT ok 53-settled: the card's scroll 0 0
    CHECK ok 55-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 56-flash-rate: content 420,41-645,339: 3.0 s, flips 62 (20.7/s), changes 62 (20.7/s), reads 64, distinct 63, spacing median 41 p90 70 max 275 ms (wanted 5..100/s)
    CHECK ok 57-flash-behind: the colour ff0000 in 180 of 192 cells (wanted yes)
    CHECK ok 58-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 60-flash-at: the movie reported down 30.65,30.65 for stage 30,30 (within 3)
    CHECK ok 62-flash-at: the movie reported down 370.6,270.6 for stage 370,270 (within 3)
    CHECK ok 63-plugin: plugin-container 31023: alive (state S, cpu ticks 2024 to 2086)
    WAIT ok 66-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x942 mZoom=0.7500
    WAIT ok 67-settled: the card's scroll 0 0
    CHECK ok 68-flash-rate: content 40,123-340,346: 3.0 s, flips 65 (21.7/s), changes 65 (21.7/s), reads 66, distinct 66, spacing median 40 p90 62 max 184 ms (wanted 5..100/s)
    CHECK ok 69-flash-behind: the colour ff0000 in 148 of 192 cells (wanted yes)
    CHECK ok 70-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 72-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 74-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    CHECK ok 75-plugin: plugin-container 31023: alive (state S, cpu ticks 2770 to 2841)

### enyo / keyboard-arbitration — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +2 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off the main thread (the express 
    WAIT ok 12-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 14-number: n-down = 1 (wanted 1..1)
    WAIT ok 18-text keydown = [keydown 65 97]
    CHECK ok 19-region-equal: region 150,30-620,78: colours 165 hash e80d768f rows 48 uniform 0 light 55-58 blue none = the sample's hash
    CHECK ok 23-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 26-settled: the card's scroll 0 0
    CHECK ok 27-region-changed: region 150,30-620,78: colours 73 hash 9abd95e1 rows 48 uniform 0 light none blue none against the sample's hash e80d768f
    CHECK ok 29-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)

### mochi / flash-clipboard-out — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=text&clip=1: connected at +3 s, load done at +9 s, 4 content frames at +9 s; the GPU path, frames off the main thread (the express 
    WAIT ok 16-text ready = [ready text ver=WEB 10,3,185,65 stage=400x300]
    WAIT ok 19-text clip = [clip set]
    CHECK ok 20-clipboard: the system clipboard holds [jihad-prime-41]
    CHECK ok 22-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 24-line: [jihad-bs] hold at 224,385 editable=1 wasFocused=1
    WAIT ok 27-text pfv = [pf jihad-prime-41]
    CHECK ok 29-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 31-text file = [file browse false]
    WAIT ok 33-text file = [file download false]
    CHECK ok 34-quiet: no line jihad-dl\|dialog  for 4 s

### mochi / flash-page-rotate — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&w=300&h=225&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s, 6 content
    WAIT ok 16-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 17-flash-rate: content 40,119-340,342: 3.0 s, flips 58 (19.3/s), changes 58 (19.3/s), reads 59, distinct 59, spacing median 41 p90 94 max 186 ms (wanted 5..100/s)
    CHECK ok 18-flash-behind: the colour ff0000 in 153 of 192 cells (wanted yes)
    CHECK ok 19-flash-behind: the colour 00ffff in 144 of 192 cells (wanted yes)
    CHECK ok 21-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 23-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 25-line: [jihad-bs] emitGeometry contentSize=1024x1157 win=1024x690 mZoom=1.3333
    WAIT ok 26-settled: the card's scroll 0 0
    CHECK ok 28-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 29-flash-rate: content 118,684-343,982: 3.0 s, flips 53 (17.7/s), changes 53 (17.7/s), reads 56, distinct 54, spacing median 41 p90 97 max 327 ms (wanted 5..100/s)
    CHECK ok 30-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 31-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 33-flash-at: the movie reported down 32,32 for stage 30,30 (within 3)
    CHECK ok 35-flash-at: the movie reported down 371.95,271.95 for stage 370,270 (within 3)
    CHECK ok 36-plugin: plugin-container 15563: alive (state S, cpu ticks 1114 to 1174)
    WAIT ok 39-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x946 mZoom=0.7500
    WAIT ok 40-settled: the card's scroll 0 0
    CHECK ok 41-flash-rate: content 40,119-340,342: 3.0 s, flips 72 (24.0/s), changes 72 (24.0/s), reads 73, distinct 73, spacing median 39 p90 60 max 124 ms (wanted 5..100/s)
    CHECK ok 42-flash-behind: the colour ff0000 in 168 of 192 cells (wanted yes)
    CHECK ok 43-flash-behind: the colour 00ffff in 187 of 192 cells (wanted yes)
    CHECK ok 45-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 47-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 49-launch: load done
    WAIT ok 50-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 52-line: [jihad-bs] emitGeometry contentSize=1024x1139 win=1024x690 mZoom=1.3333
    WAIT ok 53-settled: the card's scroll 0 0
    CHECK ok 55-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 56-flash-rate: content 424,41-649,339: 3.0 s, flips 60 (20.0/s), changes 60 (20.0/s), reads 64, distinct 61, spacing median 38 p90 80 max 265 ms (wanted 5..100/s)
    CHECK ok 57-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 58-flash-behind: the colour 00ffff in 140 of 192 cells (wanted yes)
    CHECK ok 60-flash-at: the movie reported down 30.65,30.65 for stage 30,30 (within 3)
    CHECK ok 62-flash-at: the movie reported down 370.6,270.6 for stage 370,270 (within 3)
    CHECK ok 63-plugin: plugin-container 15563: alive (state S, cpu ticks 2821 to 2885)
    WAIT ok 66-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x946 mZoom=0.7500
    WAIT ok 67-settled: the card's scroll 0 0
    CHECK ok 68-flash-rate: content 40,119-340,342: 3.0 s, flips 72 (24.0/s), changes 72 (24.0/s), reads 73, distinct 73, spacing median 39 p90 56 max 110 ms (wanted 5..100/s)
    CHECK ok 69-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 70-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 72-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 74-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    CHECK ok 75-plugin: plugin-container 15563: alive (state S, cpu ticks 3874 to 3937)

### mochi / keyboard-arbitration — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +2 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off the main thread (the express
    WAIT ok 12-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 14-number: n-down = 1 (wanted 1..1)
    WAIT ok 18-text keydown = [keydown 65 97]
    CHECK ok 19-region-equal: region 150,30-620,78: colours 173 hash 60c76c31 rows 48 uniform 19 light 40-66 blue none = the sample's hash
    CHECK ok 23-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 26-settled: the card's scroll 0 0
    CHECK ok 27-region-changed: region 150,30-620,78: colours 66 hash 2f75eb14 rows 48 uniform 19 light 40-66 blue 39-67 against the sample's hash 60c76c31
    CHECK ok 29-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)

### mojo / flash-clipboard-out — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=text&clip=1: connected at +3 s, load done at +9 s, 12 content frames at +9 s; the GPU path, frames off the main thread (the express 
    WAIT ok 16-text ready = [ready text ver=WEB 10,3,185,65 stage=400x300]
    WAIT ok 19-text clip = [clip set]
    CHECK ok 20-clipboard: the system clipboard holds [jihad-prime-41]
    CHECK ok 22-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 24-line: [jihad-bs] hold at 224,385 editable=1 wasFocused=1
    WAIT ok 27-text pfv = [pf jihad-prime-41]
    CHECK ok 29-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 31-text file = [file browse false]
    WAIT ok 33-text file = [file download false]
    CHECK ok 34-quiet: no line jihad-dl\|dialog  for 4 s

### mojo / flash-page-rotate — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&w=300&h=225&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +7 s, 4 content 
    WAIT ok 16-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 17-flash-rate: content 40,114-340,337: 3.0 s, flips 64 (21.3/s), changes 64 (21.3/s), reads 66, distinct 65, spacing median 39 p90 63 max 290 ms (wanted 5..100/s)
    CHECK ok 18-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 19-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 21-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 23-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 25-line: [jihad-bs] emitGeometry contentSize=1024x1157 win=1024x740 mZoom=1.3333
    WAIT ok 26-settled: the card's scroll 0 0
    CHECK ok 28-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 29-flash-rate: content 113,684-338,982: 3.0 s, flips 62 (20.7/s), changes 62 (20.7/s), reads 63, distinct 63, spacing median 40 p90 67 max 192 ms (wanted 5..100/s)
    CHECK ok 30-flash-behind: the colour ff0000 in 143 of 192 cells (wanted yes)
    CHECK ok 31-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 33-flash-at: the movie reported down 32,32 for stage 30,30 (within 3)
    CHECK ok 35-flash-at: the movie reported down 371.95,271.95 for stage 370,270 (within 3)
    CHECK ok 36-plugin: plugin-container 683: alive (state S, cpu ticks 1448 to 1508)
    WAIT ok 39-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x996 mZoom=0.7500
    WAIT ok 40-settled: the card's scroll 0 0
    CHECK ok 41-flash-rate: content 40,114-340,337: 3.0 s, flips 73 (24.3/s), changes 73 (24.3/s), reads 74, distinct 74, spacing median 39 p90 52 max 151 ms (wanted 5..100/s)
    CHECK ok 42-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 43-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 45-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 47-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 49-launch: load done
    WAIT ok 50-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 52-line: [jihad-bs] emitGeometry contentSize=1024x1139 win=1024x740 mZoom=1.3333
    WAIT ok 53-settled: the card's scroll 0 0
    CHECK ok 55-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 56-flash-rate: content 429,41-654,339: 3.0 s, flips 62 (20.7/s), changes 62 (20.7/s), reads 63, distinct 63, spacing median 41 p90 71 max 179 ms (wanted 5..100/s)
    CHECK ok 57-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 58-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 60-flash-at: the movie reported down 30.65,30.65 for stage 30,30 (within 3)
    CHECK ok 62-flash-at: the movie reported down 370.6,270.6 for stage 370,270 (within 3)
    CHECK ok 63-plugin: plugin-container 683: alive (state S, cpu ticks 2712 to 2776)
    WAIT ok 66-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x996 mZoom=0.7500
    WAIT ok 67-settled: the card's scroll 0 0
    CHECK ok 68-flash-rate: content 40,114-340,337: 3.0 s, flips 70 (23.3/s), changes 70 (23.3/s), reads 71, distinct 71, spacing median 40 p90 57 max 142 ms (wanted 5..100/s)
    CHECK ok 69-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 70-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 72-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 74-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    CHECK ok 75-plugin: plugin-container 683: alive (state S, cpu ticks 3473 to 3543)

### mojo / keyboard-arbitration — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +2 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express l
    WAIT ok 12-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 14-number: n-down = 1 (wanted 1..1)
    WAIT ok 18-text keydown = [keydown 65 97]
    CHECK ok 19-region-equal: region 150,30-620,78: colours 187 hash 372dedae rows 48 uniform 28 light 35-77 blue none = the sample's hash
    CHECK ok 23-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 26-settled: the card's scroll 0 0
    CHECK ok 27-region-changed: region 150,30-620,78: colours 4 hash fa603661 rows 48 uniform 47 light 35-77 blue none against the sample's hash 372dedae
    CHECK ok 29-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)

