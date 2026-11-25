# Finger suite report — 2026-11-25T02:57:05

Shells: enyo. Scripts: 3. 458 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-input-tap | **pass** | 12 ok, 0 failed | CHECK ok 23-number: n-up = 1 (wanted 1..1) | cavekit-flash.md R5 |
| enyo | flash-page-rotate | **fail** | 38 ok, 1 failed | CHECK FAIL 65-flash-rate: content 40,123-340,346: 3.0 s, flips 17 (5.7/s), changes 4 (1.3/s), reads 22, distinct 2, spacing median 179 p90 243 max 245 ms (wanted 5..100/s); frames: kept/enyo-flash-page-rotate-landscape-left_.jpg, kept/enyo-flash-page-rotate-landscape-right_.jpg, kept/enyo-flash-page-rotate-65-flash-rate_.jpg | cavekit-flash.md R11 |
| enyo | flash-page-zoom | **pass** | 22 ok, 0 failed | CHECK ok 42-plugin: plugin-container 11479: alive (state S, cpu ticks 2171 to 2244) | cavekit-flash.md R11 |

## The device at the end

```
DEVICE ok job-enyo: (56461/921068325) jihad (start) running, process 15204
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (56466/674957065) jihad-mochi (start) running, process 1840
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (56471/6767582) jihad-mojo (start) running, process 28496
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

### enyo / flash-input-tap — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +2 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (t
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

### enyo / flash-page-rotate — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&w=300&h=225&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s, 12 content
    WAIT ok 16-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 17-flash-rate: content 40,123-340,346: 3.0 s, flips 69 (23.0/s), changes 69 (23.0/s), reads 70, distinct 70, spacing median 39 p90 62 max 200 ms (wanted 5..100/s)
    CHECK ok 18-flash-behind: the colour ff0000 in 153 of 192 cells (wanted yes)
    CHECK ok 19-flash-behind: the colour 00ffff in 151 of 192 cells (wanted yes)
    CHECK ok 21-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 23-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 25-line: [jihad-bs] emitGeometry contentSize=1024x1139 win=1024x686 mZoom=1.3333
    WAIT ok 26-settled: the card's scroll 0 0
    CHECK ok 28-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 29-flash-rate: content 122,684-347,982: 3.0 s, flips 72 (24.0/s), changes 72 (24.0/s), reads 73, distinct 73, spacing median 40 p90 55 max 102 ms (wanted 5..100/s)
    CHECK ok 30-flash-behind: the colour ff0000 in 180 of 192 cells (wanted yes)
    CHECK ok 31-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 33-flash-at: the movie reported down 32,32 for stage 30,30 (within 3)
    CHECK ok 35-flash-at: the movie reported down 371.95,271.95 for stage 370,270 (within 3)
    CHECK ok 36-plugin: plugin-container 4086: alive (state S, cpu ticks 1140 to 1204)
    WAIT ok 39-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x686 mZoom=0.7500
    WAIT ok 40-settled: the card's scroll 0 0
    CHECK ok 41-flash-rate: content 40,123-340,346: 3.0 s, flips 58 (19.3/s), changes 58 (19.3/s), reads 61, distinct 59, spacing median 39 p90 71 max 314 ms (wanted 5..100/s)
    CHECK ok 42-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 43-flash-behind: the colour 00ffff in 143 of 192 cells (wanted yes)
    CHECK ok 45-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 47-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 49-line: [jihad-bs] emitGeometry contentSize=1024x1156 win=1024x686 mZoom=1.3333
    WAIT ok 50-settled: the card's scroll 0 0
    CHECK ok 52-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 53-flash-rate: content 421,41-646,339: 3.0 s, flips 69 (23.0/s), changes 69 (23.0/s), reads 70, distinct 70, spacing median 40 p90 61 max 167 ms (wanted 5..100/s)
    CHECK ok 54-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 55-flash-behind: the colour 00ffff in 140 of 192 cells (wanted yes)
    CHECK ok 57-flash-at: the movie reported down 30.65,29.35 for stage 30,30 (within 3)
    CHECK ok 59-flash-at: the movie reported down 370.6,269.3 for stage 370,270 (within 3)
    CHECK ok 60-plugin: plugin-container 4086: alive (state S, cpu ticks 2601 to 2612)
    WAIT ok 63-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x686 mZoom=0.7500
    WAIT ok 64-settled: the card's scroll 0 0
    CHECK FAIL 65-flash-rate: content 40,123-340,346: 3.0 s, flips 17 (5.7/s), changes 4 (1.3/s), reads 22, distinct 2, spacing median 179 p90 243 max 245 ms (wanted 5..100/s)
    CHECK ok 66-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 67-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 69-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 71-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    CHECK ok 72-plugin: plugin-container 4086: alive (state S, cpu ticks 2748 to 2759)

### enyo / flash-page-zoom — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&w=300&h=225&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +3 s, load done at +9 s, 9 content 
    WAIT ok 13-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 14-flash-rate: content 40,123-340,346: 3.0 s, flips 40 (13.3/s), changes 38 (12.7/s), reads 46, distinct 39, spacing median 40 p90 91 max 202 ms (wanted 5..100/s)
    CHECK ok 15-flash-behind: the colour ff0000 in 141 of 192 cells (wanted yes)
    CHECK ok 16-flash-behind: the colour 00ffff in 141 of 192 cells (wanted yes)
    CHECK ok 18-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 20-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 22-zoom
    CHECK ok 23-zoom: zoom 1.9290 (want 1.92 within 0.3)
    CHECK ok 25-flash-rate: content 77,160-656,592: 3.0 s, flips 49 (16.3/s), changes 47 (15.7/s), reads 50, distinct 48, spacing median 50 p90 92 max 179 ms (wanted 5..100/s)
    CHECK ok 26-flash-behind: the colour ff0000 in 156 of 192 cells (wanted yes)
    CHECK ok 27-flash-behind: the colour 00ffff in 170 of 192 cells (wanted yes)
    CHECK ok 29-flash-at: the movie reported down 30.65,29.35 for stage 30,30 (within 3)
    CHECK ok 31-flash-at: the movie reported down 369.25,269.3 for stage 370,270 (within 3)
    WAIT ok 32-launch: load done
    WAIT ok 33-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 34-zoom-max: zoom 0.7837 (at most 0.9)
    CHECK ok 35-flash-rate: content 31,114-266,289: 3.0 s, flips 56 (18.7/s), changes 53 (17.7/s), reads 57, distinct 54, spacing median 44 p90 90 max 134 ms (wanted 5..100/s)
    CHECK ok 36-flash-behind: the colour ff0000 in 168 of 192 cells (wanted yes)
    CHECK ok 37-flash-behind: the colour 00ffff in 143 of 192 cells (wanted yes)
    CHECK ok 39-flash-at: the movie reported down 30.65,29.35 for stage 30,30 (within 3)
    CHECK ok 41-flash-at: the movie reported down 369.25,269.3 for stage 370,270 (within 3)
    CHECK ok 42-plugin: plugin-container 11479: alive (state S, cpu ticks 2171 to 2244)

