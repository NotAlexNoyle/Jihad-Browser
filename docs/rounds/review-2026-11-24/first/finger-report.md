# Finger suite report — 2026-11-24T22:51:36

First run 2026-11-24T22:48:54; runs marked (rerun) were run again by `--merge`, and the device-check below is the last run's.

Shells: enyo. Scripts: 8. 1429 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 50-plugin: plugin-container 2628: alive (state S, cpu ticks 2670 to 2799); frames: kept/enyo-flash-two-cards-second_.jpg, kept/enyo-flash-two-cards-cardview_-screen.jpg, kept/enyo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| enyo | flash-title-crimson-room (rerun) | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-page-pan-control (rerun) | **fail** | 13 ok, 3 failed | CHECK FAIL 39-zoom: zoom 1.8963 (want 1.0 within 0.05) / CHECK FAIL 41-stream-stale: stale 38 (want at most 0) / CHECK FAIL 42-stream-uniform: uniform 110 (want at most 0); frames: kept/enyo-flash-page-pan-control-39-zoom_.jpg | cavekit-flash.md R11 |
| enyo | flash-page-pan (rerun) | **fail** | 14 ok, 5 failed | CHECK FAIL 46-wait-zoom: no zoom mark within the bound / CHECK FAIL 47-zoom: zoom 1.8286 (want 1.0 within 0.05) / CHECK FAIL 52-flash-rate: content 73,485-756,1022: 3.0 s, flips 16 (5.3/s), changes 0 (0.0/s), reads 20, distinct 1, spacing median 192 p90 216 max 218 ms (wanted 5..100/s) / CHECK FAIL ; frames: kept/enyo-flash-page-pan-46-wait-zoom_.jpg, kept/enyo-flash-page-pan-47-zoom_.jpg, kept/enyo-flash-page-pan-52-flash-rate_.jpg | cavekit-flash.md R11 |
| enyo | flash-page-rotate (rerun) | **pass** | 29 ok, 0 failed | CHECK ok 57-plugin: plugin-container 25414: alive (state S, cpu ticks 2617 to 2628); frames: kept/enyo-flash-page-rotate-landscape-left_.jpg, kept/enyo-flash-page-rotate-landscape-right_.jpg | cavekit-flash.md R11 |
| enyo | flash-page-stack (rerun) | **pass** | 32 ok, 0 failed | CHECK ok 66-plugin: plugin-container 31450: alive (state S, cpu ticks 2022 to 2031) | cavekit-flash.md R11 |
| enyo | flash-page-verify (rerun) | **pass** | 9 ok, 0 failed | CHECK ok 29-plugin: plugin-container 4849: alive (state S, cpu ticks 1643 to 1711) | cavekit-flash.md R11 |
| enyo | flash-page-zoom (rerun) | **pass** | 22 ok, 0 failed | CHECK ok 42-plugin: plugin-container 9280: alive (state S, cpu ticks 2793 to 2867) | cavekit-flash.md R11 |
| enyo | flash-sound-read (rerun) | **pass** | 12 ok, 0 failed | CHECK ok 28-sound-cuts: cuts 0 in 10.008 s (at most 0) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (42541/102155466) jihad (start) running, process 16953
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (42546/246430576) jihad-mochi (start) running, process 14195
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (42551/551872945) jihad-mojo (start) running, process 31628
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

### enyo / flash-two-cards — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 10 content frames at +
    WAIT ok 16-rect sel:embed
    CHECK ok 17-flash-rate: content 40,123-440,421: 3.0 s, flips 67 (22.3/s), changes 66 (22.0/s), reads 68, distinct 66, spacing median 43 p90 75 max 152 ms (wanted 5..100/s)
    WAIT ok 18-card-second: load done
    WAIT ok 19-rect sel:embed
    CHECK ok 20-plugins: plugin-containers: 2628:S (at most 1)
    CHECK ok 21-flash-rate: content 40,123-440,421: 3.0 s, flips 34 (11.3/s), changes 34 (11.3/s), reads 38, distinct 35, spacing median 60 p90 157 max 258 ms (wanted 2..100/s)
    WAIT ok 23-text down = [down 101 100]
    WAIT ok 26-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 31-rect sel:embed
    WAIT ok 32-changed m
    CHECK ok 33-flash-rate: content 40,123-440,421: 3.0 s, flips 47 (15.7/s), changes 46 (15.3/s), reads 48, distinct 47, spacing median 54 p90 108 max 129 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 2628:S (at most 1)
    WAIT ok 40-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 44-rect sel:embed
    WAIT ok 45-changed m
    CHECK ok 46-flash-rate: content 40,123-440,421: 3.0 s, flips 17 (5.7/s), changes 16 (5.3/s), reads 21, distinct 17, spacing median 190 p90 271 max 288 ms (wanted 2..100/s)
    WAIT ok 48-text down = [down 201 150]
    CHECK ok 49-plugins: plugin-containers: 2628:S (at most 1)
    CHECK ok 50-plugin: plugin-container 2628: alive (state S, cpu ticks 2670 to 2799)

### enyo / flash-title-crimson-room — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 6.4/s; the bar 5.4 (nine tenths of the lower of 24 authored and the stock's 6.0)
    CHECK ok spacing: shown frames' p90 63 ms (at most 83, twice the authored period, or within a tenth of the stock's 72)
    CHECK ok baseline: content 6.4/s against this shell's stored 6.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 63 ms against this shell's stored 67 (more than twice it fails)
    CHECK ok drawn: 152 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-page-pan-control — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?nomovie=1&layout=low&tall=80: connected at +2 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (th
    WAIT ok 12-rect m
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 101 landed on document y 19)
    CHECK ok 16-flash-drawn: drawn: region 40,465-440,763: colours 278 hash 7b1227ba rows 298 uniform 0 light none blue 465-642
    CHECK ok 19-flash-drawn: drawn: region 40,303-440,601: colours 278 hash 7b1227ba rows 298 uniform 0 light none blue 303-480
    WAIT ok 21-zoom
    CHECK ok 22-zoom-min: zoom 1.5561 (at least 1.3)
    CHECK ok 24-flash-drawn: drawn: region 62,425-685,890: colours 499 hash 3c9e8710 rows 465 uniform 0 light none blue 425-702
    WAIT ok 27-zoom
    WAIT ok 29-still 460,100,756,700
    CHECK ok 30-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 33-zoom
    CHECK ok 34-zoom-min: zoom 1.8286 (at least 1.3)
    CHECK ok 36-flash-drawn: drawn: region 73,485-756,1022: colours 319 hash 832748e6 rows 537 uniform 0 light none blue 485-835
    WAIT ok 38-zoom
    CHECK FAIL 39-zoom: zoom 1.8963 (want 1.0 within 0.05)
    STREAM fs-enyo-flash-page-pan-control.fbs: 672 samples (14.9/s asked 15, read median 2.18 ms max 26.92 ms, mmap stride 8, re-read 17, torn 0), 286 flips, cpu 6.4% of a core, polls 773/s | shown frames while moving: 275 gaps, median 36 ms, p90 50 ms, max 254 ms | shown scroll: 517 rows over the stream (21 samples with the shift unknown); stale bands 38, uniform bands 110, still rows moved 0; the columns outside 0-756 changed in 50 samples | tracking (finger down, 55 samples): error median -9 px, max 94 px; lag median 186 ms, max 841 ms |   gesture at 1795578950609: the finger travelled 140 rows, the p
    CHECK FAIL 41-stream-stale: stale 38 (want at most 0)
    CHECK FAIL 42-stream-uniform: uniform 110 (want at most 0)

### enyo / flash-page-pan — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low&tall=80&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +
    WAIT ok 19-rect sel:embed
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 101 landed on document y 19)
    CHECK ok 21-flash-rate: content 40,603-440,901: 3.0 s, flips 71 (23.7/s), changes 71 (23.7/s), reads 72, distinct 72, spacing median 39 p90 52 max 158 ms (wanted 5..100/s)
    CHECK ok 24-flash-drawn: drawn: region 40,468-440,766: colours 4096 hash 3890e915 rows 298 uniform 0 light none blue 545-562
    CHECK ok 27-flash-drawn: drawn: region 40,303-440,601: colours 4096 hash bb5be6e9 rows 298 uniform 0 light none blue 475-492
    WAIT ok 29-zoom
    CHECK ok 30-zoom-min: zoom 1.5671 (at least 1.3)
    CHECK ok 32-flash-drawn: drawn: region 63,428-690,896: colours 4096 hash 077988e9 rows 468 uniform 0 light none blue 752-780
    WAIT ok 35-zoom
    WAIT ok 37-still 460,100,756,700
    CHECK ok 38-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 41-zoom
    CHECK ok 42-zoom-min: zoom 1.8286 (at least 1.3)
    CHECK ok 44-flash-drawn: drawn: region 73,485-756,1022: colours 4096 hash 723f9fa5 rows 537 uniform 0 light none blue none
    CHECK FAIL 46-wait-zoom: no zoom mark within the bound
    CHECK FAIL 47-zoom: zoom 1.8286 (want 1.0 within 0.05)
    CHECK FAIL 52-flash-rate: content 73,485-756,1022: 3.0 s, flips 16 (5.3/s), changes 0 (0.0/s), reads 20, distinct 1, spacing median 192 p90 216 max 218 ms (wanted 5..100/s)
    CHECK ok 53-plugin: plugin-container 19739: alive (state S, cpu ticks 2989 to 3002)
    STREAM fs-enyo-flash-page-pan.fbs: 661 samples (14.7/s asked 15, read median 2.49 ms max 66.81 ms, mmap stride 8, re-read 54, torn 0), 785 flips, cpu 7.0% of a core, polls 515/s | shown frames while moving: 778 gaps, median 42.0 ms, p90 76 ms, max 278 ms | shown scroll: 1065 rows over the stream (24 samples with the shift unknown); stale bands 14, uniform bands 95, still rows moved 0; the columns outside 0-756 changed in 50 samples | tracking (finger down, 62 samples): error median -3.0 px, max 112 px; lag median 233.0 ms, max 1001 ms |   gesture at 1795579066952: the finger travelled 140 rows, the p
    CHECK FAIL 49-stream-stale: stale 14 (want at most 0)
    CHECK FAIL 50-stream-uniform: uniform 95 (want at most 0)

### enyo / flash-page-rotate — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&w=300&h=225&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s, 8 content 
    WAIT ok 15-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 16-flash-rate: content 40,123-340,346: 3.0 s, flips 66 (22.0/s), changes 66 (22.0/s), reads 68, distinct 67, spacing median 41 p90 60 max 205 ms (wanted 5..100/s)
    CHECK ok 17-flash-behind: the colour ff0000 in 136 of 192 cells (wanted yes)
    CHECK ok 18-flash-behind: the colour 00ffff in 137 of 192 cells (wanted yes)
    CHECK ok 20-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 22-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 24-line: [jihad-bs] emitGeometry contentSize=1024x1156 win=1024x686 mZoom=1.0000
    WAIT ok 25-settled: the card's scroll 0 0
    CHECK ok 27-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 28-plugin: plugin-container 25414: alive (state R, cpu ticks 883 to 942)
    WAIT ok 31-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x942 mZoom=0.7500
    WAIT ok 32-settled: the card's scroll 0 0
    CHECK ok 33-flash-rate: content 40,123-340,346: 3.0 s, flips 71 (23.7/s), changes 71 (23.7/s), reads 72, distinct 72, spacing median 39 p90 67 max 132 ms (wanted 5..100/s)
    CHECK ok 34-flash-behind: the colour ff0000 in 141 of 192 cells (wanted yes)
    CHECK ok 35-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 37-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 39-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 41-line: [jihad-bs] emitGeometry contentSize=1024x1156 win=1024x686 mZoom=1.3333
    WAIT ok 42-settled: the card's scroll 0 0
    CHECK ok 44-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 45-plugin: plugin-container 25414: alive (state S, cpu ticks 1922 to 1981)
    WAIT ok 48-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x942 mZoom=0.7500
    WAIT ok 49-settled: the card's scroll 0 0
    CHECK ok 50-flash-rate: content 40,123-340,346: 3.0 s, flips 67 (22.3/s), changes 67 (22.3/s), reads 68, distinct 68, spacing median 37 p90 56 max 167 ms (wanted 5..100/s)
    CHECK ok 51-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 52-flash-behind: the colour 00ffff in 136 of 192 cells (wanted yes)
    CHECK ok 54-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 56-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    CHECK ok 57-plugin: plugin-container 25414: alive (state S, cpu ticks 2617 to 2628)

### enyo / flash-page-stack — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1&fixed=1&tall=40&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s,
    WAIT ok 19-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 20-flash-rate: content 40,173-440,471: 3.0 s, flips 68 (22.7/s), changes 68 (22.7/s), reads 69, distinct 69, spacing median 39 p90 62 max 145 ms (wanted 5..100/s)
    WAIT ok 22-painted
    WAIT ok 23-still m
    CHECK ok 24-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    WAIT ok 26-text n-over = [1]
    CHECK ok 27-number: n-down = 0 (wanted 0..0)
    WAIT ok 29-painted
    CHECK ok 30-flash-behind: the colour ff0000 in 16 of 192 cells (wanted no)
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
    CHECK ok 66-plugin: plugin-container 31450: alive (state S, cpu ticks 2022 to 2031)

### enyo / flash-page-verify — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low&tall=80&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +
    WAIT ok 14-rect sel:embed
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 101 landed on document y 19)
    CHECK ok 16-flash-rate: content 40,603-440,901: 3.0 s, flips 72 (24.0/s), changes 72 (24.0/s), reads 73, distinct 73, spacing median 40 p90 52 max 61 ms (wanted 5..100/s)
    CHECK ok 19-verify-outside: 3 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 21-verify-outside: 5 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 23-verify-outside: 11 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 25-verify-outside: 40 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 27-flash-rate: content 40,303-440,601: 3.0 s, flips 71 (23.7/s), changes 71 (23.7/s), reads 72, distinct 72, spacing median 40 p90 53 max 121 ms (wanted 5..100/s)
    CHECK ok 28-verify-outside: 48 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 29-plugin: plugin-container 4849: alive (state S, cpu ticks 1643 to 1711)

### enyo / flash-page-zoom — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&w=300&h=225&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +7 s, 9 content 
    WAIT ok 13-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 14-flash-rate: content 40,123-340,346: 3.0 s, flips 70 (23.3/s), changes 70 (23.3/s), reads 71, distinct 71, spacing median 39 p90 56 max 126 ms (wanted 5..100/s)
    CHECK ok 15-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 16-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 18-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 20-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 22-zoom
    CHECK ok 23-zoom: zoom 1.9319 (want 1.92 within 0.3)
    CHECK ok 25-flash-rate: content 77,160-657,593: 3.0 s, flips 52 (17.3/s), changes 47 (15.7/s), reads 53, distinct 48, spacing median 50 p90 78 max 128 ms (wanted 5..100/s)
    CHECK ok 26-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 27-flash-behind: the colour 00ffff in 186 of 192 cells (wanted yes)
    CHECK ok 29-flash-at: the movie reported down 30.65,29.35 for stage 30,30 (within 3)
    CHECK ok 31-flash-at: the movie reported down 370.6,269.3 for stage 370,270 (within 3)
    WAIT ok 32-launch: load done
    WAIT ok 33-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 34-zoom-max: zoom 0.7837 (at most 0.9)
    CHECK ok 35-flash-rate: content 31,114-266,289: 3.0 s, flips 61 (20.3/s), changes 55 (18.3/s), reads 62, distinct 56, spacing median 43 p90 82 max 107 ms (wanted 5..100/s)
    CHECK ok 36-flash-behind: the colour ff0000 in 145 of 192 cells (wanted yes)
    CHECK ok 37-flash-behind: the colour 00ffff in 171 of 192 cells (wanted yes)
    CHECK ok 39-flash-at: the movie reported down 30.65,29.35 for stage 30,30 (within 3)
    CHECK ok 41-flash-at: the movie reported down 369.25,269.3 for stage 370,270 (within 3)
    CHECK ok 42-plugin: plugin-container 9280: alive (state S, cpu ticks 2793 to 2867)

### enyo / flash-sound-read — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +8 s, 16 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    WAIT ok 18-launch: load done
    WAIT ok 19-rect sel:embed
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 22-quiet: no line FATAL SIGNAL for 11 s
    CHECK ok 29-plugin: plugin-container 14917: alive (state S, cpu ticks 466 to 512)
    SOUND sound: 10.0 s, peak 31144: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 0
    CHECK ok 24-sound-seconds-min: 10.008 s recorded, peak 31144 (at least 9.5)
    CHECK ok 25-sound-peak-min: peak 31144 (at least 500)
    CHECK ok 26-sound-dropouts: dropouts 0 in 10.008 s (at most 0)
    CHECK ok 27-sound-clicks: clicks 0 in 10.008 s (at most 0)
    CHECK ok 28-sound-cuts: cuts 0 in 10.008 s (at most 0)

