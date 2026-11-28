# Finger suite report — 2026-11-28T04:33:56

Shells: enyo, mochi, mojo. Scripts: 1. 751 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-page-rotate | **pass** | 41 ok, 0 failed | CHECK ok 75-plugin: plugin-container 17278: alive (state S, cpu ticks 4083 to 4150); frames: kept/enyo-flash-page-rotate-landscape-left_.jpg, kept/enyo-flash-page-rotate-landscape-right_.jpg | cavekit-flash.md R11 |
| mochi | flash-page-rotate | **pass** | 41 ok, 0 failed | CHECK ok 75-plugin: plugin-container 24853: alive (state S, cpu ticks 4200 to 4264); frames: kept/mochi-flash-page-rotate-landscape-left_.jpg, kept/mochi-flash-page-rotate-landscape-right_.jpg | cavekit-flash.md R11 |
| mojo | flash-page-rotate | **pass** | 41 ok, 0 failed | CHECK ok 75-plugin: plugin-container 32347: alive (state S, cpu ticks 4172 to 4243); frames: kept/mojo-flash-page-rotate-landscape-left_.jpg, kept/mojo-flash-page-rotate-landscape-right_.jpg | cavekit-flash.md R11 |

## The device at the end

```
DEVICE ok job-enyo: (197002/120509545) jihad (start) running, process 23258
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (197008/364041099) jihad-mochi (start) running, process 30894
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (197013/594383765) jihad-mojo (start) running, process 6066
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
DEVICE ok overall: 47% of /tmp used
```

## Every test's lines

### enyo / flash-page-rotate — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&w=300&h=225&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s, 5 content 
    WAIT ok 16-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 17-flash-rate: content 40,123-340,346: 3.0 s, flips 67 (22.3/s), changes 66 (22.0/s), reads 68, distinct 67, spacing median 38 p90 73 max 152 ms (wanted 5..100/s)
    CHECK ok 18-flash-behind: the colour ff0000 in 140 of 192 cells (wanted yes)
    CHECK ok 19-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 21-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 23-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 25-line: [jihad-bs] emitGeometry contentSize=1024x1138 win=1024x686 mZoom=1.3333
    WAIT ok 26-settled: the card's scroll 0 0
    CHECK ok 28-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 29-flash-rate: content 122,684-347,982: 3.0 s, flips 69 (23.0/s), changes 69 (23.0/s), reads 70, distinct 70, spacing median 39 p90 60 max 147 ms (wanted 5..100/s)
    CHECK ok 30-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 31-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 33-flash-at: the movie reported down 32,32 for stage 30,30 (within 3)
    CHECK ok 35-flash-at: the movie reported down 371.95,271.95 for stage 370,270 (within 3)
    CHECK ok 36-plugin: plugin-container 17278: alive (state S, cpu ticks 1175 to 1234)
    WAIT ok 39-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x686 mZoom=0.7500
    WAIT ok 40-settled: the card's scroll 0 0
    CHECK ok 41-flash-rate: content 40,123-340,346: 3.0 s, flips 64 (21.3/s), changes 64 (21.3/s), reads 65, distinct 65, spacing median 38 p90 70 max 192 ms (wanted 5..100/s)
    CHECK ok 42-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 43-flash-behind: the colour 00ffff in 150 of 192 cells (wanted yes)
    CHECK ok 45-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 47-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 49-launch: load done
    WAIT ok 50-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 52-line: [jihad-bs] emitGeometry contentSize=1024x1138 win=1024x686 mZoom=1.3333
    WAIT ok 53-settled: the card's scroll 0 0
    CHECK ok 55-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 56-flash-rate: content 420,41-645,339: 3.0 s, flips 62 (20.7/s), changes 62 (20.7/s), reads 64, distinct 62, spacing median 40 p90 63 max 291 ms (wanted 5..100/s)
    CHECK ok 57-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 58-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 60-flash-at: the movie reported down 30.65,30.65 for stage 30,30 (within 3)
    CHECK ok 62-flash-at: the movie reported down 370.6,270.6 for stage 370,270 (within 3)
    CHECK ok 63-plugin: plugin-container 17278: alive (state S, cpu ticks 2939 to 3005)
    WAIT ok 66-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x942 mZoom=0.7500
    WAIT ok 67-settled: the card's scroll 0 0
    CHECK ok 68-flash-rate: content 40,123-340,346: 3.0 s, flips 62 (20.7/s), changes 62 (20.7/s), reads 65, distinct 63, spacing median 40 p90 68 max 272 ms (wanted 5..100/s)
    CHECK ok 69-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 70-flash-behind: the colour 00ffff in 137 of 192 cells (wanted yes)
    CHECK ok 72-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 74-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    CHECK ok 75-plugin: plugin-container 17278: alive (state S, cpu ticks 4083 to 4150)

### mochi / flash-page-rotate — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&w=300&h=225&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +3 s, load done at +9 s, 6 content
    WAIT ok 16-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 17-flash-rate: content 40,119-340,342: 3.0 s, flips 69 (23.0/s), changes 69 (23.0/s), reads 70, distinct 70, spacing median 41 p90 68 max 131 ms (wanted 5..100/s)
    CHECK ok 18-flash-behind: the colour ff0000 in 140 of 192 cells (wanted yes)
    CHECK ok 19-flash-behind: the colour 00ffff in 153 of 192 cells (wanted yes)
    CHECK ok 21-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 23-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 25-line: [jihad-bs] emitGeometry contentSize=1024x1139 win=1024x690 mZoom=1.3333
    WAIT ok 26-settled: the card's scroll 0 0
    CHECK ok 28-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 29-flash-rate: content 118,684-343,982: 3.0 s, flips 71 (23.7/s), changes 71 (23.7/s), reads 72, distinct 72, spacing median 39 p90 64 max 163 ms (wanted 5..100/s)
    CHECK ok 30-flash-behind: the colour ff0000 in 140 of 192 cells (wanted yes)
    CHECK ok 31-flash-behind: the colour 00ffff in 148 of 192 cells (wanted yes)
    CHECK ok 33-flash-at: the movie reported down 32,32 for stage 30,30 (within 3)
    CHECK ok 35-flash-at: the movie reported down 371.95,271.95 for stage 370,270 (within 3)
    CHECK ok 36-plugin: plugin-container 24853: alive (state S, cpu ticks 1261 to 1325)
    WAIT ok 39-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x946 mZoom=0.7500
    WAIT ok 40-settled: the card's scroll 0 0
    CHECK ok 41-flash-rate: content 40,119-340,342: 3.0 s, flips 63 (21.0/s), changes 63 (21.0/s), reads 65, distinct 64, spacing median 41 p90 65 max 317 ms (wanted 5..100/s)
    CHECK ok 42-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 43-flash-behind: the colour 00ffff in 136 of 192 cells (wanted yes)
    CHECK ok 45-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 47-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 49-launch: load done
    WAIT ok 50-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 52-line: [jihad-bs] emitGeometry contentSize=1024x1139 win=1024x690 mZoom=1.3333
    WAIT ok 53-settled: the card's scroll 0 0
    CHECK ok 55-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 56-flash-rate: content 424,41-649,339: 3.0 s, flips 66 (22.0/s), changes 66 (22.0/s), reads 67, distinct 67, spacing median 38 p90 64 max 200 ms (wanted 5..100/s)
    CHECK ok 57-flash-behind: the colour ff0000 in 141 of 192 cells (wanted yes)
    CHECK ok 58-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 60-flash-at: the movie reported down 30.65,30.65 for stage 30,30 (within 3)
    CHECK ok 62-flash-at: the movie reported down 370.6,270.6 for stage 370,270 (within 3)
    CHECK ok 63-plugin: plugin-container 24853: alive (state S, cpu ticks 3070 to 3132)
    WAIT ok 66-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x946 mZoom=0.7500
    WAIT ok 67-settled: the card's scroll 0 0
    CHECK ok 68-flash-rate: content 40,119-340,342: 3.0 s, flips 69 (23.0/s), changes 69 (23.0/s), reads 70, distinct 70, spacing median 40 p90 80 max 126 ms (wanted 5..100/s)
    CHECK ok 69-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 70-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 72-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 74-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    CHECK ok 75-plugin: plugin-container 24853: alive (state S, cpu ticks 4200 to 4264)

### mojo / flash-page-rotate — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&w=300&h=225&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s, 8 content 
    WAIT ok 16-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 17-flash-rate: content 40,114-340,337: 3.0 s, flips 68 (22.7/s), changes 67 (22.3/s), reads 69, distinct 67, spacing median 37 p90 79 max 176 ms (wanted 5..100/s)
    CHECK ok 18-flash-behind: the colour ff0000 in 143 of 192 cells (wanted yes)
    CHECK ok 19-flash-behind: the colour 00ffff in 145 of 192 cells (wanted yes)
    CHECK ok 21-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 23-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 25-line: [jihad-bs] emitGeometry contentSize=1024x1157 win=1024x740 mZoom=1.0000
    WAIT ok 26-settled: the card's scroll 0 0
    CHECK ok 28-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 29-flash-rate: content 113,684-338,982: 3.0 s, flips 62 (20.7/s), changes 62 (20.7/s), reads 63, distinct 63, spacing median 40 p90 65 max 169 ms (wanted 5..100/s)
    CHECK ok 30-flash-behind: the colour ff0000 in 142 of 192 cells (wanted yes)
    CHECK ok 31-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 33-flash-at: the movie reported down 32,32 for stage 30,30 (within 3)
    CHECK ok 35-flash-at: the movie reported down 371.95,271.95 for stage 370,270 (within 3)
    CHECK ok 36-plugin: plugin-container 32347: alive (state S, cpu ticks 1254 to 1317)
    WAIT ok 39-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x996 mZoom=0.7500
    WAIT ok 40-settled: the card's scroll 0 0
    CHECK ok 41-flash-rate: content 40,114-340,337: 3.0 s, flips 64 (21.3/s), changes 64 (21.3/s), reads 66, distinct 65, spacing median 38 p90 67 max 299 ms (wanted 5..100/s)
    CHECK ok 42-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 43-flash-behind: the colour 00ffff in 136 of 192 cells (wanted yes)
    CHECK ok 45-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 47-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 49-launch: load done
    WAIT ok 50-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 52-line: [jihad-bs] emitGeometry contentSize=1024x1138 win=1024x740 mZoom=1.0000
    WAIT ok 53-settled: the card's scroll 0 0
    CHECK ok 55-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 56-flash-rate: content 429,41-654,339: 3.0 s, flips 64 (21.3/s), changes 64 (21.3/s), reads 65, distinct 65, spacing median 40 p90 79 max 152 ms (wanted 5..100/s)
    CHECK ok 57-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 58-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 60-flash-at: the movie reported down 30.65,30.65 for stage 30,30 (within 3)
    CHECK ok 62-flash-at: the movie reported down 370.6,270.6 for stage 370,270 (within 3)
    CHECK ok 63-plugin: plugin-container 32347: alive (state S, cpu ticks 3059 to 3123)
    WAIT ok 66-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x996 mZoom=0.7500
    WAIT ok 67-settled: the card's scroll 0 0
    CHECK ok 68-flash-rate: content 40,114-340,337: 3.0 s, flips 63 (21.0/s), changes 63 (21.0/s), reads 65, distinct 63, spacing median 40 p90 60 max 303 ms (wanted 5..100/s)
    CHECK ok 69-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 70-flash-behind: the colour 00ffff in 187 of 192 cells (wanted yes)
    CHECK ok 72-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 74-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    CHECK ok 75-plugin: plugin-container 32347: alive (state S, cpu ticks 4172 to 4243)

