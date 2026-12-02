# Finger suite report — 2026-12-01T23:15:51

Shells: enyo, mochi, mojo. Scripts: 4. 1113 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | drag-and-pinch-page | **pass** | 7 ok, 0 failed | CHECK ok 18-zoom: zoom 1.0000 (want 1.0 within 0.15) | cavekit-input-bridging.md R3 |
| enyo | flash-page-zoom | **pass** | 22 ok, 0 failed | CHECK ok 42-plugin: plugin-container 28613: alive (state R, cpu ticks 1820 to 1898) | cavekit-flash.md R11 |
| enyo | pan-long-flick | **known** | 2 ok, 3 failed | the open defect T-567, T-567, T-656: CHECK FAIL 16-stream-stale: stale 5 (want at most 0) / CHECK FAIL 17-stream-uniform: uniform 24 (want at most 0) / CHECK FAIL 20-stream-gap-p90: gap-p90 82 (want at most 50) | cavekit-gpu-rendering.md R3 |
| enyo | zoom-dtap-column | **pass** | 6 ok, 0 failed | CHECK ok 14-content: region 0,100-756,700: colours 438 hash 2976668a rows 600 uniform 0 light 100-699 blue none; sel:#col on the screen at 18,-194-750,2000 | cavekit-input-bridging.md R5 |
| mochi | drag-and-pinch-page | **pass** | 7 ok, 0 failed | CHECK ok 18-zoom: zoom 1.0000 (want 1.0 within 0.15) | cavekit-input-bridging.md R3 |
| mochi | flash-page-zoom | **pass** | 22 ok, 0 failed | CHECK ok 42-plugin: plugin-container 12954: alive (state S, cpu ticks 1908 to 1987) | cavekit-flash.md R11 |
| mochi | pan-long-flick | **known** | 1 ok, 4 failed | the open defect T-567, T-567, T-656, T-656: CHECK FAIL 16-stream-stale: stale 4 (want at most 0) / CHECK FAIL 17-stream-uniform: uniform 52 (want at most 0) / CHECK FAIL 19-stream-gap-median: gap-median 36.0 (want at most 34) / CHECK FAIL 20-stream-gap-p90: gap-p90 65 (want at most 50) | cavekit-gpu-rendering.md R3 |
| mochi | zoom-dtap-column | **pass** | 6 ok, 0 failed | CHECK ok 14-content: region 0,100-756,700: colours 402 hash 6c6a1b91 rows 600 uniform 0 light 100-699 blue none; sel:#col on the screen at 18,-196-750,1998 | cavekit-input-bridging.md R5 |
| mojo | drag-and-pinch-page | **pass** | 7 ok, 0 failed | CHECK ok 18-zoom: zoom 1.0000 (want 1.0 within 0.15) | cavekit-input-bridging.md R3 |
| mojo | flash-page-zoom | **pass** | 22 ok, 0 failed | CHECK ok 42-plugin: plugin-container 29224: alive (state S, cpu ticks 2175 to 2253) | cavekit-flash.md R11 |
| mojo | pan-long-flick | **known** | 1 ok, 4 failed | the open defect T-567, T-567, T-656, T-656: CHECK FAIL 16-stream-stale: stale 1 (want at most 0) / CHECK FAIL 17-stream-uniform: uniform 32 (want at most 0) / CHECK FAIL 19-stream-gap-median: gap-median 36 (want at most 34) / CHECK FAIL 20-stream-gap-p90: gap-p90 69 (want at most 50) | cavekit-gpu-rendering.md R3 |
| mojo | zoom-dtap-column | **pass** | 6 ok, 0 failed | CHECK ok 14-content: region 0,100-756,700: colours 426 hash e4b60fe1 rows 600 uniform 0 light 100-699 blue none; sel:#col on the screen at 18,-212-750,1982 | cavekit-input-bridging.md R5 |

## The device at the end

```
DEVICE ok job-enyo: (215820/930619531) jihad (start) running, process 7858
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (215827/304874047) jihad-mochi (start) running, process 23786
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (215832/272381454) jihad-mojo (start) running, process 8959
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
grep: invalid option -- 'x'
BusyBox v1.17.3 () multi-call binary.

Usage: grep [-HhnlLoqvsriwFE] [-m N] [-A/B/C N] PATTERN/-e PATTERN.../-f FILE [FILE]...

Search for PATTERN in FILEs (or stdin)

Options:
	-H	Add 'filename:' prefix
	-h	Do not add 'filename:' prefix
	-n	Add 'line_no:' prefix
	-l	Show only names of files that match
	-L	Show only names of files that don't match
	-c	Show only count of matching lines
	-o	Show only the matching part of line
	-q	Quiet. Return 0 if PATTERN is found, 1 otherwise
	-v	Select non-matching lines
	-s	Suppress open and read errors
	-r	Recurse
	-i	Ignore case
	-w	Match whole words only
	-F	PATTERN is a literal (not regexp)
	-E	PATTERN is an extended regexp
	-m N	Match up to N times per file
	-A N	Print N lines of trailing context
	-B N	Print N lines of leading context
	-C N	Same as '-A N -B N'
	-e PTRN	Pattern to match
	-f FILE	Read pattern from file
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### enyo / drag-and-pinch-page — pass

    enyo card on http://192.168.1.245:8077/jihad-long-static.html: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 182 landed on document y 100)
    CHECK ok 9-card-scroll-min: the card's scroll y 639 (at least 400)
    WAIT ok 11-zoom
    CHECK ok 12-zoom-min: zoom 2.6242 (at least 1.5)
    CHECK ok 13-content: region 0,150-756,600: colours 757 hash 3d36601a rows 450 uniform 211 light 150-599 blue 176-176; sel:body on the screen at -625,-2272-1380,51493
    WAIT ok 15-zoom
    WAIT ok 17-zoom
    CHECK ok 18-zoom: zoom 1.0000 (want 1.0 within 0.15)

### enyo / flash-page-zoom — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&w=300&h=225&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 13 content
    WAIT ok 13-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 14-flash-rate: content 40,123-340,346: 3.0 s, flips 64 (21.3/s), changes 64 (21.3/s), reads 65, distinct 65, spacing median 40 p90 79 max 200 ms (wanted 5..100/s)
    CHECK ok 15-flash-behind: the colour ff0000 in 145 of 192 cells (wanted yes)
    CHECK ok 16-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 18-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 20-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 22-zoom
    CHECK ok 23-zoom: zoom 1.9210 (want 1.92 within 0.3)
    CHECK ok 25-flash-rate: content 77,160-653,590: 3.0 s, flips 43 (14.3/s), changes 42 (14.0/s), reads 45, distinct 43, spacing median 52 p90 99 max 230 ms (wanted 5..100/s)
    CHECK ok 26-flash-behind: the colour ff0000 in 183 of 192 cells (wanted yes)
    CHECK ok 27-flash-behind: the colour 00ffff in 133 of 192 cells (wanted yes)
    CHECK ok 29-flash-at: the movie reported down 29.35,29.35 for stage 30,30 (within 3)
    CHECK ok 31-flash-at: the movie reported down 370.6,269.3 for stage 370,270 (within 3)
    WAIT ok 32-launch: load done
    WAIT ok 33-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 34-zoom-max: zoom 0.7837 (at most 0.9)
    CHECK ok 35-flash-rate: content 31,114-266,289: 3.0 s, flips 52 (17.3/s), changes 50 (16.7/s), reads 53, distinct 51, spacing median 45 p90 93 max 146 ms (wanted 5..100/s)
    CHECK ok 36-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 37-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 39-flash-at: the movie reported down 30.65,29.35 for stage 30,30 (within 3)
    CHECK ok 41-flash-at: the movie reported down 369.25,269.3 for stage 370,270 (within 3)
    CHECK ok 42-plugin: plugin-container 28613: alive (state R, cpu ticks 1820 to 1898)

### enyo / pan-long-flick — known

    enyo card on http://192.168.1.245:8077/jihad-long-static.html: connected at +2 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 182 landed on document y 100)
    CHECK ok 21-card-scroll-min: the card's scroll y 3300 (at least 300)
    STREAM fs-enyo-pan-long-flick.fbs: 168 samples (13.4/s asked 15, read median 2.34 ms max 140.23 ms, mmap stride 8, re-read 12, torn 0), 95 flips, cpu 7.9% of a core, polls 622/s | shown frames while moving: 90 gaps, median 32.0 ms, p90 82 ms, max 223 ms | shown scroll: 844 rows over the stream (2 samples with the shift unknown); stale bands 5, uniform bands 24, still rows moved 0; the columns outside 0-756 changed in 36 samples | tracking (finger down, 25 samples): error median 0 px, max 187 px; lag median 130 ms, max 843 ms |   gesture at 1796185198260: the finger travelled 600 rows, the page showed
    CHECK FAIL 16-stream-stale: stale 5 (want at most 0)
    CHECK FAIL 17-stream-uniform: uniform 24 (want at most 0)
    CHECK ok 19-stream-gap-median: gap-median 32.0 (at most 34)
    CHECK FAIL 20-stream-gap-p90: gap-p90 82 (want at most 50)

### enyo / zoom-dtap-column — pass

    enyo card on http://192.168.1.245:8077/jihad-dtap.html: connected at +2 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 7-rect sel:#col
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 114 landed on document y 50)
    WAIT ok 10-zoom
    WAIT ok 11-settled: the card's scroll 590 272
    CHECK ok 12-zoom-min: zoom 1.8286 (at least 1.5)
    CHECK ok 13-element-at: sel:#col on the screen at 18,-194-750,2000 holds 384,420
    CHECK ok 14-content: region 0,100-756,700: colours 438 hash 2976668a rows 600 uniform 0 light 100-699 blue none; sel:#col on the screen at 18,-194-750,2000

### mochi / drag-and-pinch-page — pass

    mochi card on http://192.168.1.245:8077/jihad-long-static.html: connected at +1 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 178 landed on document y 100)
    CHECK ok 9-card-scroll-min: the card's scroll y 650 (at least 400)
    WAIT ok 11-zoom
    CHECK ok 12-zoom-min: zoom 2.6581 (at least 1.5)
    CHECK ok 13-content: region 0,150-756,600: colours 651 hash 6cf17b13 rows 450 uniform 201 light 171-599 blue none; sel:body on the screen at 0,-571-2031,53889
    WAIT ok 15-zoom
    WAIT ok 17-zoom
    CHECK ok 18-zoom: zoom 1.0000 (want 1.0 within 0.15)

### mochi / flash-page-zoom — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&w=300&h=225&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 5 content
    WAIT ok 13-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 14-flash-rate: content 40,119-340,342: 3.0 s, flips 63 (21.0/s), changes 61 (20.3/s), reads 64, distinct 62, spacing median 40 p90 78 max 186 ms (wanted 5..100/s)
    CHECK ok 15-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 16-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 18-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 20-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 22-zoom
    CHECK ok 23-zoom: zoom 1.9271 (want 1.92 within 0.3)
    CHECK ok 25-flash-rate: content 77,156-655,588: 3.0 s, flips 47 (15.7/s), changes 44 (14.7/s), reads 48, distinct 45, spacing median 52 p90 111 max 189 ms (wanted 5..100/s)
    CHECK ok 26-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 27-flash-behind: the colour 00ffff in 180 of 192 cells (wanted yes)
    CHECK ok 29-flash-at: the movie reported down 29.35,29.35 for stage 30,30 (within 3)
    CHECK ok 31-flash-at: the movie reported down 370.6,269.3 for stage 370,270 (within 3)
    WAIT ok 32-launch: load done
    WAIT ok 33-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 34-zoom-max: zoom 0.7837 (at most 0.9)
    CHECK ok 35-flash-rate: content 31,110-266,285: 3.0 s, flips 55 (18.3/s), changes 53 (17.7/s), reads 57, distinct 54, spacing median 42 p90 93 max 207 ms (wanted 5..100/s)
    CHECK ok 36-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 37-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 39-flash-at: the movie reported down 30.65,29.35 for stage 30,30 (within 3)
    CHECK ok 41-flash-at: the movie reported down 369.25,269.3 for stage 370,270 (within 3)
    CHECK ok 42-plugin: plugin-container 12954: alive (state S, cpu ticks 1908 to 1987)

### mochi / pan-long-flick — known

    mochi card on http://192.168.1.245:8077/jihad-long-static.html: connected at +2 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 178 landed on document y 100)
    CHECK ok 21-card-scroll-min: the card's scroll y 3337 (at least 300)
    STREAM fs-mochi-pan-long-flick.fbs: 170 samples (13.4/s asked 15, read median 2.21 ms max 160.85 ms, mmap stride 8, re-read 5, torn 0), 80 flips, cpu 6.9% of a core, polls 612/s | shown frames while moving: 76 gaps, median 36.0 ms, p90 65 ms, max 262 ms | shown scroll: 1620 rows over the stream (2 samples with the shift unknown); stale bands 4, uniform bands 52, still rows moved 26; the columns outside 0-756 changed in 38 samples | tracking (finger down, 19 samples): error median 30 px, max 337 px; lag median 141 ms, max 916 ms |   gesture at 1796185543383: the finger travelled 600 rows, the page sho
    CHECK FAIL 16-stream-stale: stale 4 (want at most 0)
    CHECK FAIL 17-stream-uniform: uniform 52 (want at most 0)
    CHECK FAIL 19-stream-gap-median: gap-median 36.0 (want at most 34)
    CHECK FAIL 20-stream-gap-p90: gap-p90 65 (want at most 50)

### mochi / zoom-dtap-column — pass

    mochi card on http://192.168.1.245:8077/jihad-dtap.html: connected at +2 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 7-rect sel:#col
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 110 landed on document y 50)
    WAIT ok 10-zoom
    WAIT ok 11-settled: the card's scroll 590 271
    CHECK ok 12-zoom-min: zoom 1.8286 (at least 1.5)
    CHECK ok 13-element-at: sel:#col on the screen at 18,-196-750,1998 holds 384,420
    CHECK ok 14-content: region 0,100-756,700: colours 402 hash 6c6a1b91 rows 600 uniform 0 light 100-699 blue none; sel:#col on the screen at 18,-196-750,1998

### mojo / drag-and-pinch-page — pass

    mojo card on http://192.168.1.245:8077/jihad-long-static.html: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 173 landed on document y 100)
    CHECK ok 9-card-scroll-min: the card's scroll y 594 (at least 400)
    WAIT ok 11-zoom
    CHECK ok 12-zoom-min: zoom 2.6277 (at least 1.5)
    CHECK ok 13-content: region 0,150-756,600: colours 502 hash 3b72ea03 rows 450 uniform 225 light 175-599 blue none; sel:body on the screen at -628,-2298-1380,51539
    WAIT ok 15-zoom
    WAIT ok 17-zoom
    CHECK ok 18-zoom: zoom 1.0000 (want 1.0 within 0.15)

### mojo / flash-page-zoom — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&w=300&h=225&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 10 content
    WAIT ok 13-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 14-flash-rate: content 40,114-340,337: 3.0 s, flips 72 (24.0/s), changes 71 (23.7/s), reads 73, distinct 72, spacing median 39 p90 68 max 106 ms (wanted 5..100/s)
    CHECK ok 15-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 16-flash-behind: the colour 00ffff in 151 of 192 cells (wanted yes)
    CHECK ok 18-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 20-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 22-zoom
    CHECK ok 23-zoom: zoom 1.9371 (want 1.92 within 0.3)
    CHECK ok 25-flash-rate: content 77,106-659,540: 3.0 s, flips 42 (14.0/s), changes 39 (13.0/s), reads 45, distinct 40, spacing median 56 p90 116 max 314 ms (wanted 5..100/s)
    CHECK ok 26-flash-behind: the colour ff0000 in 183 of 192 cells (wanted yes)
    CHECK ok 27-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 29-flash-at: the movie reported down 29.35,29.35 for stage 30,30 (within 3)
    CHECK ok 31-flash-at: the movie reported down 370.6,269.3 for stage 370,270 (within 3)
    WAIT ok 32-launch: load done
    WAIT ok 33-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 34-zoom-max: zoom 0.7837 (at most 0.9)
    CHECK ok 35-flash-rate: content 31,105-266,280: 3.0 s, flips 52 (17.3/s), changes 50 (16.7/s), reads 54, distinct 51, spacing median 46 p90 86 max 218 ms (wanted 5..100/s)
    CHECK ok 36-flash-behind: the colour ff0000 in 146 of 192 cells (wanted yes)
    CHECK ok 37-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 39-flash-at: the movie reported down 30.65,29.35 for stage 30,30 (within 3)
    CHECK ok 41-flash-at: the movie reported down 369.25,269.3 for stage 370,270 (within 3)
    CHECK ok 42-plugin: plugin-container 29224: alive (state S, cpu ticks 2175 to 2253)

### mojo / pan-long-flick — known

    mojo card on http://192.168.1.245:8077/jihad-long-static.html: connected at +2 s, load done at +7 s, 2 content frames at +37 s; the GPU path, frames off the main thread (the express lane) (the job's J
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 173 landed on document y 100)
    CHECK ok 21-card-scroll-min: the card's scroll y 3340 (at least 300)
    STREAM fs-mojo-pan-long-flick.fbs: 218 samples (13.6/s asked 15, read median 2.19 ms max 109.95 ms, mmap stride 8, re-read 10, torn 3), 96 flips, cpu 7.9% of a core, polls 656/s | shown frames while moving: 91 gaps, median 36 ms, p90 69 ms, max 197 ms | shown scroll: 937 rows over the stream (0 samples with the shift unknown); stale bands 1, uniform bands 32, still rows moved 0; the columns outside 0-756 changed in 35 samples | tracking (finger down, 25 samples): error median 20 px, max 187 px; lag median 188 ms, max 981 ms |   gesture at 1796185941234: the finger travelled 600 rows, the page showed 
    CHECK FAIL 16-stream-stale: stale 1 (want at most 0)
    CHECK FAIL 17-stream-uniform: uniform 32 (want at most 0)
    CHECK FAIL 19-stream-gap-median: gap-median 36 (want at most 34)
    CHECK FAIL 20-stream-gap-p90: gap-p90 69 (want at most 50)

### mojo / zoom-dtap-column — pass

    mojo card on http://192.168.1.245:8077/jihad-dtap.html: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 7-rect sel:#col
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 105 landed on document y 50)
    WAIT ok 10-zoom
    WAIT ok 11-settled: the card's scroll 590 277
    CHECK ok 12-zoom-min: zoom 1.8286 (at least 1.5)
    CHECK ok 13-element-at: sel:#col on the screen at 18,-212-750,1982 holds 384,420
    CHECK ok 14-content: region 0,100-756,700: colours 426 hash e4b60fe1 rows 600 uniform 0 light 100-699 blue none; sel:#col on the screen at 18,-212-750,1982

