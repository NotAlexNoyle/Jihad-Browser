# Finger suite report — 2026-11-25T03:05:06

Shells: enyo, mochi, mojo. Scripts: 1. 775 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-page-rotate | **pass** | 41 ok, 0 failed | CHECK ok 75-plugin: plugin-container 18621: alive (state S, cpu ticks 4081 to 4150); frames: kept/enyo-flash-page-rotate-landscape-left_.jpg, kept/enyo-flash-page-rotate-landscape-right_.jpg | cavekit-flash.md R11 |
| mochi | flash-page-rotate | **pass** | 41 ok, 0 failed | CHECK ok 75-plugin: plugin-container 26109: alive (state S, cpu ticks 4141 to 4203); frames: kept/mochi-flash-page-rotate-landscape-left_.jpg, kept/mochi-flash-page-rotate-landscape-right_.jpg | cavekit-flash.md R11 |
| mojo | flash-page-rotate | **pass** | 41 ok, 0 failed | CHECK ok 75-plugin: plugin-container 1274: alive (state S, cpu ticks 4344 to 4410); frames: kept/mojo-flash-page-rotate-landscape-left_.jpg, kept/mojo-flash-page-rotate-landscape-right_.jpg | cavekit-flash.md R11 |

## The device at the end

```
DEVICE ok job-enyo: (57256/353052172) jihad (start) running, process 24661
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (57261/495083133) jihad-mochi (start) running, process 32231
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (57268/679944909) jihad-mojo (start) running, process 7413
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

### enyo / flash-page-rotate — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&w=300&h=225&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +3 s, load done at +9 s, 8 content 
    WAIT ok 16-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 17-flash-rate: content 40,123-340,346: 3.0 s, flips 67 (22.3/s), changes 67 (22.3/s), reads 69, distinct 68, spacing median 38 p90 61 max 255 ms (wanted 5..100/s)
    CHECK ok 18-flash-behind: the colour ff0000 in 141 of 192 cells (wanted yes)
    CHECK ok 19-flash-behind: the colour 00ffff in 188 of 192 cells (wanted yes)
    CHECK ok 21-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 23-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 25-line: [jihad-bs] emitGeometry contentSize=1024x1157 win=1024x686 mZoom=1.0000
    WAIT ok 26-settled: the card's scroll 0 0
    CHECK ok 28-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 29-flash-rate: content 122,684-347,982: 3.0 s, flips 73 (24.3/s), changes 73 (24.3/s), reads 74, distinct 73, spacing median 40 p90 57 max 136 ms (wanted 5..100/s)
    CHECK ok 30-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 31-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 33-flash-at: the movie reported down 32,32 for stage 30,30 (within 3)
    CHECK ok 35-flash-at: the movie reported down 371.95,271.95 for stage 370,270 (within 3)
    CHECK ok 36-plugin: plugin-container 18621: alive (state S, cpu ticks 1228 to 1289)
    WAIT ok 39-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x686 mZoom=0.7500
    WAIT ok 40-settled: the card's scroll 0 0
    CHECK ok 41-flash-rate: content 40,123-340,346: 3.0 s, flips 69 (23.0/s), changes 69 (23.0/s), reads 70, distinct 69, spacing median 40 p90 79 max 103 ms (wanted 5..100/s)
    CHECK ok 42-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 43-flash-behind: the colour 00ffff in 140 of 192 cells (wanted yes)
    CHECK ok 45-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 47-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 49-launch: load done
    WAIT ok 50-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 52-line: [jihad-bs] emitGeometry contentSize=1024x1120 win=1024x686 mZoom=1.3333
    WAIT ok 53-settled: the card's scroll 0 0
    CHECK ok 55-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 56-flash-rate: content 421,41-646,339: 3.0 s, flips 61 (20.3/s), changes 61 (20.3/s), reads 63, distinct 62, spacing median 41 p90 92 max 291 ms (wanted 5..100/s)
    CHECK ok 57-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 58-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 60-flash-at: the movie reported down 30.65,29.35 for stage 30,30 (within 3)
    CHECK ok 62-flash-at: the movie reported down 370.6,269.3 for stage 370,270 (within 3)
    CHECK ok 63-plugin: plugin-container 18621: alive (state S, cpu ticks 2965 to 3029)
    WAIT ok 66-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x942 mZoom=0.7500
    WAIT ok 67-settled: the card's scroll 0 0
    CHECK ok 68-flash-rate: content 40,123-340,346: 3.0 s, flips 72 (24.0/s), changes 72 (24.0/s), reads 73, distinct 73, spacing median 39 p90 62 max 154 ms (wanted 5..100/s)
    CHECK ok 69-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 70-flash-behind: the colour 00ffff in 191 of 192 cells (wanted yes)
    CHECK ok 72-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 74-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    CHECK ok 75-plugin: plugin-container 18621: alive (state S, cpu ticks 4081 to 4150)

### mochi / flash-page-rotate — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&w=300&h=225&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +3 s, load done at +9 s, 5 content
    WAIT ok 16-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 17-flash-rate: content 40,119-340,342: 3.0 s, flips 61 (20.3/s), changes 58 (19.3/s), reads 62, distinct 59, spacing median 39 p90 112 max 184 ms (wanted 5..100/s)
    CHECK ok 18-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 19-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 21-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 23-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 25-line: [jihad-bs] emitGeometry contentSize=1024x1157 win=1024x690 mZoom=1.3333
    WAIT ok 26-settled: the card's scroll 0 0
    CHECK ok 28-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 29-flash-rate: content 118,684-343,982: 3.0 s, flips 70 (23.3/s), changes 70 (23.3/s), reads 71, distinct 71, spacing median 40 p90 65 max 104 ms (wanted 5..100/s)
    CHECK ok 30-flash-behind: the colour ff0000 in 141 of 192 cells (wanted yes)
    CHECK ok 31-flash-behind: the colour 00ffff in 147 of 192 cells (wanted yes)
    CHECK ok 33-flash-at: the movie reported down 32,32 for stage 30,30 (within 3)
    CHECK ok 35-flash-at: the movie reported down 371.95,271.95 for stage 370,270 (within 3)
    CHECK ok 36-plugin: plugin-container 26109: alive (state S, cpu ticks 1184 to 1247)
    WAIT ok 39-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x946 mZoom=0.7500
    WAIT ok 40-settled: the card's scroll 0 0
    CHECK ok 41-flash-rate: content 40,119-340,342: 3.0 s, flips 62 (20.7/s), changes 62 (20.7/s), reads 64, distinct 63, spacing median 40 p90 63 max 252 ms (wanted 5..100/s)
    CHECK ok 42-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 43-flash-behind: the colour 00ffff in 176 of 192 cells (wanted yes)
    CHECK ok 45-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 47-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 49-launch: load done
    WAIT ok 50-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 52-line: [jihad-bs] emitGeometry contentSize=1024x1157 win=1024x690 mZoom=1.3333
    WAIT ok 53-settled: the card's scroll 0 0
    CHECK ok 55-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 56-flash-rate: content 425,41-650,339: 3.0 s, flips 70 (23.3/s), changes 70 (23.3/s), reads 71, distinct 69, spacing median 40 p90 72 max 123 ms (wanted 5..100/s)
    CHECK ok 57-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 58-flash-behind: the colour 00ffff in 157 of 192 cells (wanted yes)
    CHECK ok 60-flash-at: the movie reported down 30.65,29.35 for stage 30,30 (within 3)
    CHECK ok 62-flash-at: the movie reported down 370.6,269.3 for stage 370,270 (within 3)
    CHECK ok 63-plugin: plugin-container 26109: alive (state R, cpu ticks 3037 to 3096)
    WAIT ok 66-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x946 mZoom=0.7500
    WAIT ok 67-settled: the card's scroll 0 0
    CHECK ok 68-flash-rate: content 40,119-340,342: 3.0 s, flips 68 (22.7/s), changes 68 (22.7/s), reads 69, distinct 69, spacing median 39 p90 63 max 169 ms (wanted 5..100/s)
    CHECK ok 69-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 70-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 72-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 74-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    CHECK ok 75-plugin: plugin-container 26109: alive (state S, cpu ticks 4141 to 4203)

### mojo / flash-page-rotate — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&w=300&h=225&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +7 s, 3 content 
    WAIT ok 16-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 17-flash-rate: content 40,114-340,337: 3.0 s, flips 66 (22.0/s), changes 65 (21.7/s), reads 68, distinct 65, spacing median 38 p90 80 max 240 ms (wanted 5..100/s)
    CHECK ok 18-flash-behind: the colour ff0000 in 139 of 192 cells (wanted yes)
    CHECK ok 19-flash-behind: the colour 00ffff in 137 of 192 cells (wanted yes)
    CHECK ok 21-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 23-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 25-line: [jihad-bs] emitGeometry contentSize=1024x1139 win=1024x740 mZoom=1.3333
    WAIT ok 26-settled: the card's scroll 0 0
    CHECK ok 28-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 29-flash-rate: content 113,684-338,982: 3.0 s, flips 70 (23.3/s), changes 70 (23.3/s), reads 71, distinct 71, spacing median 39 p90 67 max 134 ms (wanted 5..100/s)
    CHECK ok 30-flash-behind: the colour ff0000 in 178 of 192 cells (wanted yes)
    CHECK ok 31-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 33-flash-at: the movie reported down 32,32 for stage 30,30 (within 3)
    CHECK ok 35-flash-at: the movie reported down 371.95,271.95 for stage 370,270 (within 3)
    CHECK ok 36-plugin: plugin-container 1274: alive (state S, cpu ticks 1251 to 1315)
    WAIT ok 39-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x996 mZoom=0.7500
    WAIT ok 40-settled: the card's scroll 0 0
    CHECK ok 41-flash-rate: content 40,114-340,337: 3.0 s, flips 74 (24.7/s), changes 74 (24.7/s), reads 75, distinct 75, spacing median 39 p90 55 max 126 ms (wanted 5..100/s)
    CHECK ok 42-flash-behind: the colour ff0000 in 188 of 192 cells (wanted yes)
    CHECK ok 43-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 45-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 47-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 49-launch: load done
    WAIT ok 50-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 52-line: [jihad-bs] emitGeometry contentSize=1024x1156 win=1024x740 mZoom=1.0000
    WAIT ok 53-settled: the card's scroll 0 0
    CHECK ok 55-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 56-flash-rate: content 430,41-655,339: 3.0 s, flips 74 (24.7/s), changes 73 (24.3/s), reads 75, distinct 74, spacing median 40 p90 63 max 124 ms (wanted 5..100/s)
    CHECK ok 57-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 58-flash-behind: the colour 00ffff in 140 of 192 cells (wanted yes)
    CHECK ok 60-flash-at: the movie reported down 30.65,29.35 for stage 30,30 (within 3)
    CHECK ok 62-flash-at: the movie reported down 370.6,269.3 for stage 370,270 (within 3)
    CHECK ok 63-plugin: plugin-container 1274: alive (state S, cpu ticks 3152 to 3214)
    WAIT ok 66-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x996 mZoom=0.7500
    WAIT ok 67-settled: the card's scroll 0 0
    CHECK ok 68-flash-rate: content 40,114-340,337: 3.0 s, flips 76 (25.3/s), changes 76 (25.3/s), reads 77, distinct 77, spacing median 38 p90 57 max 127 ms (wanted 5..100/s)
    CHECK ok 69-flash-behind: the colour ff0000 in 167 of 192 cells (wanted yes)
    CHECK ok 70-flash-behind: the colour 00ffff in 151 of 192 cells (wanted yes)
    CHECK ok 72-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 74-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    CHECK ok 75-plugin: plugin-container 1274: alive (state S, cpu ticks 4344 to 4410)

