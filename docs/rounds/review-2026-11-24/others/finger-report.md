# Finger suite report — 2026-11-24T23:25:24

Shells: mochi, mojo. Scripts: 7. 1910 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | flash-page-pan-control | **known** | 15 ok, 2 failed | the open defect T-567, T-567: CHECK FAIL 44-stream-stale: stale 20 (want at most 0) / CHECK FAIL 45-stream-uniform: uniform 82 (want at most 0) | cavekit-flash.md R11 |
| mochi | flash-page-pan | **fail** | 17 ok, 3 failed | CHECK FAIL 51-zoom: zoom 1.1207 (want 1.0 within 0.05) / CHECK FAIL 53-stream-stale: stale 11 (want at most 0) / CHECK FAIL 54-stream-uniform: uniform 54 (want at most 0); frames: kept/mochi-flash-page-pan-51-zoom_.jpg | cavekit-flash.md R11 |
| mochi | flash-page-rotate | **pass** | 29 ok, 0 failed | CHECK ok 57-plugin: plugin-container 25672: alive (state S, cpu ticks 2269 to 2330); frames: kept/mochi-flash-page-rotate-landscape-left_.jpg, kept/mochi-flash-page-rotate-landscape-right_.jpg | cavekit-flash.md R11 |
| mochi | flash-page-stack | **pass** | 32 ok, 0 failed | CHECK ok 66-plugin: plugin-container 31434: alive (state S, cpu ticks 1488 to 1498) | cavekit-flash.md R11 |
| mochi | flash-page-verify | **pass** | 9 ok, 0 failed | CHECK ok 29-plugin: plugin-container 4465: alive (state S, cpu ticks 1293 to 1361) | cavekit-flash.md R11 |
| mochi | flash-page-zoom | **pass** | 22 ok, 0 failed | CHECK ok 42-plugin: plugin-container 8822: alive (state R, cpu ticks 2069 to 2144) | cavekit-flash.md R11 |
| mochi | flash-sound-read | **pass** | 12 ok, 0 failed | CHECK ok 28-sound-cuts: cuts 0 in 10.008 s (at most 0) | cavekit-flash.md R14 |
| mojo | flash-page-pan-control | **known** | 15 ok, 2 failed | the open defect T-567, T-567: CHECK FAIL 44-stream-stale: stale 19 (want at most 0) / CHECK FAIL 45-stream-uniform: uniform 53 (want at most 0) | cavekit-flash.md R11 |
| mojo | flash-page-pan | **known** | 18 ok, 2 failed | the open defect T-567, T-567: CHECK FAIL 53-stream-stale: stale 2 (want at most 0) / CHECK FAIL 54-stream-uniform: uniform 10 (want at most 0) | cavekit-flash.md R11 |
| mojo | flash-page-rotate | **pass** | 29 ok, 0 failed | CHECK ok 57-plugin: plugin-container 27922: alive (state S, cpu ticks 2608 to 2621); frames: kept/mojo-flash-page-rotate-landscape-left_.jpg, kept/mojo-flash-page-rotate-landscape-right_.jpg | cavekit-flash.md R11 |
| mojo | flash-page-stack | **pass** | 32 ok, 0 failed | CHECK ok 66-plugin: plugin-container 1425: alive (state S, cpu ticks 1911 to 1921) | cavekit-flash.md R11 |
| mojo | flash-page-verify | **pass** | 9 ok, 0 failed | CHECK ok 29-plugin: plugin-container 6966: alive (state S, cpu ticks 1686 to 1753) | cavekit-flash.md R11 |
| mojo | flash-page-zoom | **pass** | 22 ok, 0 failed | CHECK ok 42-plugin: plugin-container 11611: alive (state S, cpu ticks 2577 to 2653) | cavekit-flash.md R11 |
| mojo | flash-sound-read | **pass** | 12 ok, 0 failed | CHECK ok 28-sound-cuts: cuts 0 in 10.008 s (at most 0) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (45213/382705764) jihad (start) running, process 12422
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (45217/562537762) jihad-mochi (start) running, process 16011
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (45221/932956576) jihad-mojo (start) running, process 18988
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

### mochi / flash-page-pan-control — known

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?nomovie=1&layout=low&tall=80: connected at +3 s, load done at +8 s, 3 content frames at +8 s; the GPU path, frames off the main thread (t
    WAIT ok 12-rect m
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 97 landed on document y 19)
    CHECK ok 16-flash-drawn: drawn: region 40,459-440,757: colours 348 hash 334d23ea rows 298 uniform 0 light none blue 459-637
    CHECK ok 19-flash-drawn: drawn: region 40,299-440,597: colours 348 hash 334d23ea rows 298 uniform 0 light none blue 299-477
    WAIT ok 21-zoom
    CHECK ok 22-zoom-min: zoom 1.5513 (at least 1.3)
    CHECK ok 24-flash-drawn: drawn: region 62,420-683,884: colours 408 hash 4e2a7bef rows 464 uniform 0 light none blue 420-698
    WAIT ok 27-zoom
    WAIT ok 29-still 460,100,756,700
    CHECK ok 30-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 33-zoom
    CHECK ok 34-zoom-min: zoom 1.8286 (at least 1.3)
    CHECK ok 36-flash-drawn: drawn: region 73,481-756,1022: colours 408 hash 0a419007 rows 541 uniform 0 light none blue 481-832
    WAIT ok 39-zoom
    WAIT ok 41-still 460,100,756,700
    CHECK ok 42-zoom: zoom 1.0000 (want 1.0 within 0.05)
    STREAM fs-mochi-flash-page-pan-control.fbs: 620 samples (14.8/s asked 15, read median 2.21 ms max 67.57 ms, mmap stride 8, re-read 19, torn 1), 381 flips, cpu 6.4% of a core, polls 703/s | shown frames while moving: 364 gaps, median 37.0 ms, p90 54 ms, max 232 ms | shown scroll: 307 rows over the stream (57 samples with the shift unknown); stale bands 20, uniform bands 82, still rows moved 22; the columns outside 0-756 changed in 52 samples | tracking (finger down, 76 samples): error median -1.0 px, max 94 px; lag median 262.5 ms, max 947 ms |   gesture at 1795580766501: the finger travelled 140 rows
    CHECK FAIL 44-stream-stale: stale 20 (want at most 0)
    CHECK FAIL 45-stream-uniform: uniform 82 (want at most 0)

### mochi / flash-page-pan — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low&tall=80&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at 
    WAIT ok 20-rect sel:embed
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 97 landed on document y 19)
    CHECK ok 22-flash-rate: content 40,599-440,897: 3.0 s, flips 71 (23.7/s), changes 71 (23.7/s), reads 72, distinct 72, spacing median 41 p90 55 max 89 ms (wanted 5..100/s)
    CHECK ok 25-flash-drawn: drawn: region 40,464-440,762: colours 4096 hash 6472e3a0 rows 298 uniform 0 light none blue none
    CHECK ok 28-flash-drawn: drawn: region 40,299-440,597: colours 4096 hash ac4b7a07 rows 298 uniform 0 light none blue none
    WAIT ok 30-zoom
    CHECK ok 31-zoom-min: zoom 1.5668 (at least 1.3)
    CHECK ok 33-flash-drawn: drawn: region 63,424-689,892: colours 4096 hash 27a7ec06 rows 468 uniform 0 light none blue none
    WAIT ok 36-zoom
    WAIT ok 38-still 460,100,756,700
    CHECK ok 39-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 42-zoom
    CHECK ok 43-zoom-min: zoom 1.8286 (at least 1.3)
    CHECK ok 45-flash-drawn: drawn: region 73,481-756,1022: colours 4096 hash c50a769b rows 541 uniform 0 light none blue none
    WAIT ok 48-zoom
    WAIT ok 50-still 460,100,756,700
    CHECK FAIL 51-zoom: zoom 1.1207 (want 1.0 within 0.05)
    CHECK ok 56-flash-rate: content 40,299-440,597: 3.0 s, flips 67 (22.3/s), changes 67 (22.3/s), reads 69, distinct 68, spacing median 41 p90 55 max 240 ms (wanted 5..100/s)
    CHECK ok 57-plugin: plugin-container 20614: alive (state S, cpu ticks 2164 to 2231)
    STREAM fs-mochi-flash-page-pan.fbs: 668 samples (14.8/s asked 15, read median 2.5 ms max 118.66 ms, mmap stride 8, re-read 52, torn 2), 810 flips, cpu 7.1% of a core, polls 512/s | shown frames while moving: 804 gaps, median 42.0 ms, p90 74 ms, max 263 ms | shown scroll: 1001 rows over the stream (37 samples with the shift unknown); stale bands 11, uniform bands 54, still rows moved 54; the columns outside 0-756 changed in 40 samples | tracking (finger down, 62 samples): error median -3.0 px, max 75 px; lag median 232.0 ms, max 926 ms |   gesture at 1795580875408: the finger travelled 140 rows, the p
    CHECK FAIL 53-stream-stale: stale 11 (want at most 0)
    CHECK FAIL 54-stream-uniform: uniform 54 (want at most 0)

### mochi / flash-page-rotate — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&w=300&h=225&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +7 s, 11 conten
    WAIT ok 15-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 16-flash-rate: content 40,119-340,342: 3.0 s, flips 65 (21.7/s), changes 65 (21.7/s), reads 67, distinct 66, spacing median 39 p90 61 max 209 ms (wanted 5..100/s)
    CHECK ok 17-flash-behind: the colour ff0000 in 151 of 192 cells (wanted yes)
    CHECK ok 18-flash-behind: the colour 00ffff in 137 of 192 cells (wanted yes)
    CHECK ok 20-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 22-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 24-line: [jihad-bs] emitGeometry contentSize=1024x1139 win=1024x690 mZoom=1.3333
    WAIT ok 25-settled: the card's scroll 0 0
    CHECK ok 27-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 28-plugin: plugin-container 25672: alive (state S, cpu ticks 690 to 751)
    WAIT ok 31-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x946 mZoom=0.7500
    WAIT ok 32-settled: the card's scroll 0 0
    CHECK ok 33-flash-rate: content 40,119-340,342: 3.0 s, flips 70 (23.3/s), changes 70 (23.3/s), reads 72, distinct 71, spacing median 41 p90 54 max 214 ms (wanted 5..100/s)
    CHECK ok 34-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 35-flash-behind: the colour 00ffff in 135 of 192 cells (wanted yes)
    CHECK ok 37-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 39-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 41-line: [jihad-bs] emitGeometry contentSize=1024x1139 win=1024x690 mZoom=1.3333
    WAIT ok 42-settled: the card's scroll 0 0
    CHECK ok 44-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 45-plugin: plugin-container 25672: alive (state S, cpu ticks 1467 to 1529)
    WAIT ok 48-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x946 mZoom=0.7500
    WAIT ok 49-settled: the card's scroll 0 0
    CHECK ok 50-flash-rate: content 40,119-340,342: 3.0 s, flips 66 (22.0/s), changes 66 (22.0/s), reads 68, distinct 67, spacing median 41 p90 58 max 237 ms (wanted 5..100/s)
    CHECK ok 51-flash-behind: the colour ff0000 in 138 of 192 cells (wanted yes)
    CHECK ok 52-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 54-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 56-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    CHECK ok 57-plugin: plugin-container 25672: alive (state S, cpu ticks 2269 to 2330)

### mochi / flash-page-stack — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1&fixed=1&tall=40&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s
    WAIT ok 19-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 20-flash-rate: content 40,169-440,467: 3.0 s, flips 65 (21.7/s), changes 65 (21.7/s), reads 67, distinct 66, spacing median 38 p90 62 max 264 ms (wanted 5..100/s)
    WAIT ok 22-painted
    WAIT ok 23-still m
    CHECK ok 24-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    WAIT ok 26-text n-over = [1]
    CHECK ok 27-number: n-down = 0 (wanted 0..0)
    WAIT ok 29-painted
    CHECK ok 30-flash-behind: the colour ff0000 in 17 of 192 cells (wanted no)
    CHECK ok 32-flash-behind: the colour 003366 in 162 of 192 cells (wanted yes)
    WAIT ok 36-text n-fixed = [1]
    CHECK ok 37-number: n-down = 0 (wanted 0..0)
    CHECK ok 38-card-scroll: the card's scroll y 150 (want 150 within 10); the engine's 150
    CHECK ok 40-flash-at: the movie reported down 201,251 for stage 200,250 (within 3)
    CHECK ok 41-number: n-down = 1 (wanted 1..1)
    WAIT ok 42-launch: load done
    WAIT ok 43-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 44-flash-behind: the colour 00ff00 in 188 of 192 cells (wanted yes)
    WAIT ok 46-painted
    WAIT ok 47-still m
    CHECK ok 48-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    WAIT ok 50-text n-over = [1]
    CHECK ok 51-number: n-down = 0 (wanted 0..0)
    WAIT ok 53-painted
    CHECK ok 54-flash-behind: the colour ff0000 in 0 of 192 cells (wanted no)
    CHECK ok 56-flash-behind: the colour 003366 in 162 of 192 cells (wanted yes)
    WAIT ok 60-text n-fixed = [1]
    CHECK ok 61-number: n-down = 0 (wanted 0..0)
    CHECK ok 62-card-scroll: the card's scroll y 150 (want 150 within 10); the engine's 150
    CHECK ok 64-flash-at: the movie reported down 201,251 for stage 200,250 (within 3)
    CHECK ok 65-number: n-down = 1 (wanted 1..1)
    CHECK ok 66-plugin: plugin-container 31434: alive (state S, cpu ticks 1488 to 1498)

### mochi / flash-page-verify — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low&tall=80&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at 
    WAIT ok 14-rect sel:embed
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 97 landed on document y 19)
    CHECK ok 16-flash-rate: content 40,599-440,897: 3.0 s, flips 72 (24.0/s), changes 72 (24.0/s), reads 73, distinct 73, spacing median 40 p90 51 max 56 ms (wanted 5..100/s)
    CHECK ok 19-verify-outside: 4 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 21-verify-outside: 8 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 23-verify-outside: 13 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 25-verify-outside: 37 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 27-flash-rate: content 40,299-440,597: 3.0 s, flips 70 (23.3/s), changes 70 (23.3/s), reads 71, distinct 71, spacing median 40 p90 51 max 133 ms (wanted 5..100/s)
    CHECK ok 28-verify-outside: 43 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 29-plugin: plugin-container 4465: alive (state S, cpu ticks 1293 to 1361)

### mochi / flash-page-zoom — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&w=300&h=225&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +7 s, 7 content
    WAIT ok 13-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 14-flash-rate: content 40,119-340,342: 3.0 s, flips 63 (21.0/s), changes 62 (20.7/s), reads 64, distinct 63, spacing median 40 p90 63 max 189 ms (wanted 5..100/s)
    CHECK ok 15-flash-behind: the colour ff0000 in 186 of 192 cells (wanted yes)
    CHECK ok 16-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 18-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 20-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 22-zoom
    CHECK ok 23-zoom: zoom 1.9216 (want 1.92 within 0.3)
    CHECK ok 25-flash-rate: content 77,156-653,586: 3.0 s, flips 52 (17.3/s), changes 50 (16.7/s), reads 53, distinct 51, spacing median 46 p90 79 max 198 ms (wanted 5..100/s)
    CHECK ok 26-flash-behind: the colour ff0000 in 152 of 192 cells (wanted yes)
    CHECK ok 27-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 29-flash-at: the movie reported down 29.35,29.35 for stage 30,30 (within 3)
    CHECK ok 31-flash-at: the movie reported down 369.25,269.3 for stage 370,270 (within 3)
    WAIT ok 32-launch: load done
    WAIT ok 33-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 34-zoom-max: zoom 0.7837 (at most 0.9)
    CHECK ok 35-flash-rate: content 31,110-266,285: 3.0 s, flips 56 (18.7/s), changes 52 (17.3/s), reads 57, distinct 53, spacing median 43 p90 85 max 148 ms (wanted 5..100/s)
    CHECK ok 36-flash-behind: the colour ff0000 in 155 of 192 cells (wanted yes)
    CHECK ok 37-flash-behind: the colour 00ffff in 134 of 192 cells (wanted yes)
    CHECK ok 39-flash-at: the movie reported down 30.65,29.35 for stage 30,30 (within 3)
    CHECK ok 41-flash-at: the movie reported down 369.25,269.3 for stage 370,270 (within 3)
    CHECK ok 42-plugin: plugin-container 8822: alive (state R, cpu ticks 2069 to 2144)

### mochi / flash-sound-read — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    WAIT ok 18-launch: load done
    WAIT ok 19-rect sel:embed
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 22-quiet: no line FATAL SIGNAL for 11 s
    CHECK ok 29-plugin: plugin-container 14010: alive (state S, cpu ticks 433 to 480)
    SOUND sound: 10.0 s, peak 31144: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 0
    CHECK ok 24-sound-seconds-min: 10.008 s recorded, peak 31144 (at least 9.5)
    CHECK ok 25-sound-peak-min: peak 31144 (at least 500)
    CHECK ok 26-sound-dropouts: dropouts 0 in 10.008 s (at most 0)
    CHECK ok 27-sound-clicks: clicks 0 in 10.008 s (at most 0)
    CHECK ok 28-sound-cuts: cuts 0 in 10.008 s (at most 0)

### mojo / flash-page-pan-control — known

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?nomovie=1&layout=low&tall=80: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (th
    WAIT ok 12-rect m
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 92 landed on document y 19)
    CHECK ok 16-flash-drawn: drawn: region 40,454-440,752: colours 278 hash 7b1227ba rows 298 uniform 0 light none blue 454-631
    CHECK ok 19-flash-drawn: drawn: region 40,249-440,547: colours 278 hash 7b1227ba rows 298 uniform 0 light none blue 249-426
    WAIT ok 21-zoom
    CHECK ok 22-zoom-min: zoom 1.5658 (at least 1.3)
    CHECK ok 24-flash-drawn: drawn: region 63,373-689,841: colours 325 hash 295648b3 rows 468 uniform 0 light none blue 373-651
    WAIT ok 27-zoom
    WAIT ok 29-still 460,100,756,700
    CHECK ok 30-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 33-zoom
    CHECK ok 34-zoom-min: zoom 1.9692 (at least 1.3)
    CHECK ok 36-flash-drawn: drawn: region 79,462-756,1022: colours 2487 hash a8e06330 rows 560 uniform 0 light none blue 462-867
    WAIT ok 39-zoom
    WAIT ok 41-still 460,100,756,700
    CHECK ok 42-zoom: zoom 1.0000 (want 1.0 within 0.05)
    STREAM fs-mojo-flash-page-pan-control.fbs: 674 samples (15.0/s asked 15, read median 2.22 ms max 36.09 ms, mmap stride 8, re-read 10, torn 0), 291 flips, cpu 6.4% of a core, polls 767/s | shown frames while moving: 279 gaps, median 35 ms, p90 47 ms, max 227 ms | shown scroll: 837 rows over the stream (27 samples with the shift unknown); stale bands 19, uniform bands 53, still rows moved 0; the columns outside 0-756 changed in 44 samples | tracking (finger down, 54 samples): error median -2.0 px, max 112 px; lag median 214.0 ms, max 961 ms |   gesture at 1795581646396: the finger travelled 140 rows, t
    CHECK FAIL 44-stream-stale: stale 19 (want at most 0)
    CHECK FAIL 45-stream-uniform: uniform 53 (want at most 0)

### mojo / flash-page-pan — known

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low&tall=80&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +
    WAIT ok 20-rect sel:embed
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 92 landed on document y 19)
    CHECK ok 22-flash-rate: content 40,594-440,892: 3.0 s, flips 70 (23.3/s), changes 70 (23.3/s), reads 71, distinct 71, spacing median 40 p90 54 max 116 ms (wanted 5..100/s)
    CHECK ok 25-flash-drawn: drawn: region 40,456-440,754: colours 4096 hash c2629fda rows 298 uniform 0 light none blue none
    CHECK ok 28-flash-drawn: drawn: region 40,249-440,547: colours 4096 hash 979006de rows 298 uniform 0 light none blue none
    WAIT ok 30-zoom
    CHECK ok 31-zoom-min: zoom 1.5616 (at least 1.3)
    CHECK ok 33-flash-drawn: drawn: region 62,373-687,839: colours 4096 hash 6d3de00c rows 466 uniform 0 light none blue none
    WAIT ok 36-zoom
    WAIT ok 38-still 460,100,756,700
    CHECK ok 39-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 42-zoom
    CHECK ok 43-zoom-min: zoom 1.9692 (at least 1.3)
    CHECK ok 45-flash-drawn: drawn: region 79,462-756,1022: colours 4096 hash 7bdd33fd rows 560 uniform 0 light none blue none
    WAIT ok 48-zoom
    WAIT ok 50-still 460,100,756,700
    CHECK ok 51-zoom: zoom 1.0000 (want 1.0 within 0.05)
    CHECK ok 56-flash-rate: content 40,249-440,547: 3.0 s, flips 54 (18.0/s), changes 54 (18.0/s), reads 56, distinct 55, spacing median 42 p90 102 max 259 ms (wanted 5..100/s)
    CHECK ok 57-plugin: plugin-container 22544: alive (state S, cpu ticks 2755 to 2819)
    STREAM fs-mojo-flash-page-pan.fbs: 672 samples (14.9/s asked 15, read median 2.47 ms max 98.92 ms, mmap stride 8, re-read 37, torn 2), 793 flips, cpu 7.0% of a core, polls 547/s | shown frames while moving: 787 gaps, median 42 ms, p90 81 ms, max 275 ms | shown scroll: 1050 rows over the stream (25 samples with the shift unknown); stale bands 2, uniform bands 10, still rows moved 0; the columns outside 0-756 changed in 44 samples | tracking (finger down, 48 samples): error median -4.5 px, max 94 px; lag median 240.5 ms, max 1109 ms |   gesture at 1795581776725: the finger travelled 140 rows, the page 
    CHECK FAIL 53-stream-stale: stale 2 (want at most 0)
    CHECK FAIL 54-stream-uniform: uniform 10 (want at most 0)

### mojo / flash-page-rotate — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&w=300&h=225&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +7 s, 11 content
    WAIT ok 15-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 16-flash-rate: content 40,114-340,337: 3.0 s, flips 61 (20.3/s), changes 60 (20.0/s), reads 62, distinct 61, spacing median 39 p90 94 max 166 ms (wanted 5..100/s)
    CHECK ok 17-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 18-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 20-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 22-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 24-line: [jihad-bs] emitGeometry contentSize=1024x1139 win=1024x740 mZoom=1.3333
    WAIT ok 25-settled: the card's scroll 0 0
    CHECK ok 27-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 28-plugin: plugin-container 27922: alive (state S, cpu ticks 823 to 883)
    WAIT ok 31-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x996 mZoom=0.7500
    WAIT ok 32-settled: the card's scroll 0 0
    CHECK ok 33-flash-rate: content 40,114-340,337: 3.0 s, flips 61 (20.3/s), changes 61 (20.3/s), reads 63, distinct 62, spacing median 40 p90 65 max 346 ms (wanted 5..100/s)
    CHECK ok 34-flash-behind: the colour ff0000 in 146 of 192 cells (wanted yes)
    CHECK ok 35-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 37-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 39-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 41-line: [jihad-bs] emitGeometry contentSize=1024x1157 win=1024x740 mZoom=1.0000
    WAIT ok 42-settled: the card's scroll 0 0
    CHECK ok 44-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 45-plugin: plugin-container 27922: alive (state S, cpu ticks 1793 to 1852)
    WAIT ok 48-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x996 mZoom=0.7500
    WAIT ok 49-settled: the card's scroll 0 0
    CHECK ok 50-flash-rate: content 40,114-340,337: 3.0 s, flips 67 (22.3/s), changes 66 (22.0/s), reads 67, distinct 67, spacing median 40 p90 70 max 201 ms (wanted 5..100/s)
    CHECK ok 51-flash-behind: the colour ff0000 in 189 of 192 cells (wanted yes)
    CHECK ok 52-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 54-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 56-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    CHECK ok 57-plugin: plugin-container 27922: alive (state S, cpu ticks 2608 to 2621)

### mojo / flash-page-stack — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1&fixed=1&tall=40&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +7 s,
    WAIT ok 19-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 20-flash-rate: content 40,164-440,462: 3.0 s, flips 73 (24.3/s), changes 73 (24.3/s), reads 74, distinct 74, spacing median 40 p90 60 max 110 ms (wanted 5..100/s)
    WAIT ok 22-painted
    WAIT ok 23-still m
    CHECK ok 24-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    WAIT ok 26-text n-over = [1]
    CHECK ok 27-number: n-down = 0 (wanted 0..0)
    WAIT ok 29-painted
    CHECK ok 30-flash-behind: the colour ff0000 in 20 of 192 cells (wanted no)
    CHECK ok 32-flash-behind: the colour 003366 in 162 of 192 cells (wanted yes)
    WAIT ok 36-text n-fixed = [1]
    CHECK ok 37-number: n-down = 0 (wanted 0..0)
    CHECK ok 38-card-scroll: the card's scroll y 150 (want 150 within 10); the engine's 150
    CHECK ok 40-flash-at: the movie reported down 201,251 for stage 200,250 (within 3)
    CHECK ok 41-number: n-down = 1 (wanted 1..1)
    WAIT ok 42-launch: load done
    WAIT ok 43-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 44-flash-behind: the colour 00ff00 in 188 of 192 cells (wanted yes)
    WAIT ok 46-painted
    WAIT ok 47-still m
    CHECK ok 48-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    WAIT ok 50-text n-over = [1]
    CHECK ok 51-number: n-down = 0 (wanted 0..0)
    WAIT ok 53-painted
    CHECK ok 54-flash-behind: the colour ff0000 in 0 of 192 cells (wanted no)
    CHECK ok 56-flash-behind: the colour 003366 in 162 of 192 cells (wanted yes)
    WAIT ok 60-text n-fixed = [1]
    CHECK ok 61-number: n-down = 0 (wanted 0..0)
    CHECK ok 62-card-scroll: the card's scroll y 150 (want 150 within 10); the engine's 150
    CHECK ok 64-flash-at: the movie reported down 201,251 for stage 200,250 (within 3)
    CHECK ok 65-number: n-down = 1 (wanted 1..1)
    CHECK ok 66-plugin: plugin-container 1425: alive (state S, cpu ticks 1911 to 1921)

### mojo / flash-page-verify — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low&tall=80&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +
    WAIT ok 14-rect sel:embed
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 92 landed on document y 19)
    CHECK ok 16-flash-rate: content 40,594-440,892: 3.0 s, flips 72 (24.0/s), changes 72 (24.0/s), reads 73, distinct 73, spacing median 41 p90 50 max 111 ms (wanted 5..100/s)
    CHECK ok 19-verify-outside: 2 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 21-verify-outside: 6 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 23-verify-outside: 11 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 25-verify-outside: 31 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 27-flash-rate: content 40,249-440,547: 3.0 s, flips 72 (24.0/s), changes 72 (24.0/s), reads 73, distinct 73, spacing median 41 p90 51 max 103 ms (wanted 5..100/s)
    CHECK ok 28-verify-outside: 38 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 29-plugin: plugin-container 6966: alive (state S, cpu ticks 1686 to 1753)

### mojo / flash-page-zoom — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&w=300&h=225&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +7 s, 6 content 
    WAIT ok 13-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 14-flash-rate: content 40,114-340,337: 3.0 s, flips 59 (19.7/s), changes 59 (19.7/s), reads 62, distinct 60, spacing median 40 p90 58 max 478 ms (wanted 5..100/s)
    CHECK ok 15-flash-behind: the colour ff0000 in 181 of 192 cells (wanted yes)
    CHECK ok 16-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 18-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 20-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 22-zoom
    CHECK ok 23-zoom: zoom 1.9435 (want 1.92 within 0.3)
    CHECK ok 25-flash-rate: content 78,107-661,542: 3.0 s, flips 49 (16.3/s), changes 44 (14.7/s), reads 53, distinct 45, spacing median 46 p90 91 max 260 ms (wanted 5..100/s)
    CHECK ok 26-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 27-flash-behind: the colour 00ffff in 186 of 192 cells (wanted yes)
    CHECK ok 29-flash-at: the movie reported down 30.65,29.35 for stage 30,30 (within 3)
    CHECK ok 31-flash-at: the movie reported down 369.25,269.3 for stage 370,270 (within 3)
    WAIT ok 32-launch: load done
    WAIT ok 33-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 34-zoom-max: zoom 0.7837 (at most 0.9)
    CHECK ok 35-flash-rate: content 31,105-266,280: 3.0 s, flips 47 (15.7/s), changes 46 (15.3/s), reads 48, distinct 47, spacing median 47 p90 110 max 136 ms (wanted 5..100/s)
    CHECK ok 36-flash-behind: the colour ff0000 in 138 of 192 cells (wanted yes)
    CHECK ok 37-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 39-flash-at: the movie reported down 30.65,29.35 for stage 30,30 (within 3)
    CHECK ok 41-flash-at: the movie reported down 369.25,269.3 for stage 370,270 (within 3)
    CHECK ok 42-plugin: plugin-container 11611: alive (state S, cpu ticks 2577 to 2653)

### mojo / flash-sound-read — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +8 s, 15 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    WAIT ok 18-launch: load done
    WAIT ok 19-rect sel:embed
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 22-quiet: no line FATAL SIGNAL for 11 s
    CHECK ok 29-plugin: plugin-container 16964: alive (state S, cpu ticks 468 to 517)
    SOUND sound: 10.0 s, peak 31144: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 0
    CHECK ok 24-sound-seconds-min: 10.008 s recorded, peak 31144 (at least 9.5)
    CHECK ok 25-sound-peak-min: peak 31144 (at least 500)
    CHECK ok 26-sound-dropouts: dropouts 0 in 10.008 s (at most 0)
    CHECK ok 27-sound-clicks: clicks 0 in 10.008 s (at most 0)
    CHECK ok 28-sound-cuts: cuts 0 in 10.008 s (at most 0)

