# Finger suite report — 2026-11-25T00:45:21

Shells: enyo, mochi, mojo. Scripts: 2. 853 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-page-pan-control | **known** | 17 ok, 2 failed | the open defect T-567, T-567: CHECK FAIL 48-stream-stale: stale 27 (want at most 0) / CHECK FAIL 49-stream-uniform: uniform 83 (want at most 0) | cavekit-flash.md R11 |
| enyo | flash-page-pan | **known** | 20 ok, 2 failed | the open defect T-567, T-567: CHECK FAIL 57-stream-stale: stale 8 (want at most 0) / CHECK FAIL 58-stream-uniform: uniform 33 (want at most 0) | cavekit-flash.md R11 |
| mochi | flash-page-pan-control | **known** | 17 ok, 2 failed | the open defect T-567, T-567: CHECK FAIL 48-stream-stale: stale 11 (want at most 0) / CHECK FAIL 49-stream-uniform: uniform 37 (want at most 0) | cavekit-flash.md R11 |
| mochi | flash-page-pan | **known** | 20 ok, 2 failed | the open defect T-567, T-567: CHECK FAIL 57-stream-stale: stale 15 (want at most 0) / CHECK FAIL 58-stream-uniform: uniform 25 (want at most 0) | cavekit-flash.md R11 |
| mojo | flash-page-pan-control | **known** | 17 ok, 2 failed | the open defect T-567, T-567: CHECK FAIL 48-stream-stale: stale 12 (want at most 0) / CHECK FAIL 49-stream-uniform: uniform 55 (want at most 0) | cavekit-flash.md R11 |
| mojo | flash-page-pan | **known** | 20 ok, 2 failed | the open defect T-567, T-567: CHECK FAIL 57-stream-stale: stale 17 (want at most 0) / CHECK FAIL 58-stream-uniform: uniform 84 (want at most 0) | cavekit-flash.md R11 |

## The device at the end

```
DEVICE ok job-enyo: (48952/82816299) jihad (start) running, process 6720
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (48956/132740297) jihad-mochi (start) running, process 17449
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (48961/919915555) jihad-mojo (start) running, process 27899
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

### enyo / flash-page-pan-control — known

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?nomovie=1&layout=low&tall=80: connected at +2 s, load done at +7 s, 9 content frames at +7 s; the GPU path, frames off the main thread (th
    WAIT ok 12-rect m
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 101 landed on document y 19)
    CHECK ok 16-flash-drawn: drawn: region 40,465-440,763: colours 278 hash 7b1227ba rows 298 uniform 0 light none blue 465-642
    CHECK ok 19-flash-drawn: drawn: region 40,303-440,601: colours 278 hash 7b1227ba rows 298 uniform 0 light none blue 303-480
    WAIT ok 21-zoom
    CHECK ok 22-zoom-min: zoom 1.5668 (at least 1.3)
    CHECK ok 24-flash-drawn: drawn: region 63,428-689,896: colours 318 hash 7bf6e6fe rows 468 uniform 0 light none blue 428-705
    WAIT ok 27-zoom
    WAIT ok 29-still 460,100,756,700
    WAIT ok 31-still 460,100,756,700
    CHECK ok 32-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 35-zoom
    CHECK ok 36-zoom-min: zoom 1.8286 (at least 1.3)
    CHECK ok 38-flash-drawn: drawn: region 73,485-756,1022: colours 319 hash 832748e6 rows 537 uniform 0 light none blue 485-835
    WAIT ok 41-zoom
    WAIT ok 43-still 460,100,756,700
    WAIT ok 45-still 460,100,756,700
    CHECK ok 46-zoom: zoom 1.0000 (want 1.0 within 0.05)
    STREAM fs-enyo-flash-page-pan-control.fbs: 674 samples (15.0/s asked 15, read median 2.22 ms max 99.61 ms, mmap stride 8, re-read 24, torn 0), 320 flips, cpu 6.3% of a core, polls 760/s | shown frames while moving: 305 gaps, median 36 ms, p90 48 ms, max 206 ms | shown scroll: 1003 rows over the stream (27 samples with the shift unknown); stale bands 27, uniform bands 83, still rows moved 0; the columns outside 0-756 changed in 52 samples | tracking (finger down, 62 samples): error median -1.5 px, max 75 px; lag median 250.5 ms, max 804 ms |   gesture at 1795585565401: the finger travelled 140 rows, t
    CHECK FAIL 48-stream-stale: stale 27 (want at most 0)
    CHECK FAIL 49-stream-uniform: uniform 83 (want at most 0)

### enyo / flash-page-pan — known

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low&tall=80&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +
    WAIT ok 20-rect sel:embed
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 101 landed on document y 19)
    CHECK ok 22-flash-rate: content 40,603-440,901: 3.0 s, flips 73 (24.3/s), changes 73 (24.3/s), reads 74, distinct 74, spacing median 41 p90 52 max 70 ms (wanted 5..100/s)
    CHECK ok 25-flash-drawn: drawn: region 40,463-440,761: colours 4096 hash aaea1afb rows 298 uniform 0 light none blue none
    CHECK ok 28-flash-drawn: drawn: region 40,303-440,601: colours 4096 hash 990f651b rows 298 uniform 0 light none blue none
    WAIT ok 30-zoom
    CHECK ok 31-zoom-min: zoom 1.5668 (at least 1.3)
    CHECK ok 33-flash-drawn: drawn: region 63,428-689,896: colours 4096 hash ec60b07d rows 468 uniform 0 light none blue none
    WAIT ok 36-zoom
    WAIT ok 38-still 460,100,756,700
    WAIT ok 40-still 460,100,756,700
    CHECK ok 41-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 44-zoom
    CHECK ok 45-zoom-min: zoom 1.8286 (at least 1.3)
    CHECK ok 47-flash-drawn: drawn: region 73,485-756,1022: colours 4096 hash 050cf6b7 rows 537 uniform 0 light none blue none
    WAIT ok 50-zoom
    WAIT ok 52-still 460,100,756,700
    WAIT ok 54-still 460,100,756,700
    CHECK ok 55-zoom: zoom 1.0000 (want 1.0 within 0.05)
    CHECK ok 60-flash-rate: content 40,303-440,601: 3.0 s, flips 32 (10.7/s), changes 24 (8.0/s), reads 36, distinct 24, spacing median 46 p90 180 max 454 ms (wanted 5..100/s)
    CHECK ok 61-plugin: plugin-container 2663: alive (state S, cpu ticks 2925 to 2937)
    STREAM fs-enyo-flash-page-pan.fbs: 668 samples (14.8/s asked 15, read median 2.47 ms max 180.89 ms, mmap stride 8, re-read 52, torn 0), 761 flips, cpu 6.8% of a core, polls 509/s | shown frames while moving: 755 gaps, median 43 ms, p90 82 ms, max 262 ms | shown scroll: 1126 rows over the stream (23 samples with the shift unknown); stale bands 8, uniform bands 33, still rows moved 0; the columns outside 0-756 changed in 46 samples | tracking (finger down, 44 samples): error median -7.0 px, max 94 px; lag median 188.5 ms, max 997 ms |   gesture at 1795585696016: the finger travelled 140 rows, the page 
    CHECK FAIL 57-stream-stale: stale 8 (want at most 0)
    CHECK FAIL 58-stream-uniform: uniform 33 (want at most 0)

### mochi / flash-page-pan-control — known

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?nomovie=1&layout=low&tall=80: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (t
    WAIT ok 12-rect m
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 97 landed on document y 19)
    CHECK ok 16-flash-drawn: drawn: region 40,461-440,759: colours 348 hash 334d23ea rows 298 uniform 0 light none blue 461-639
    CHECK ok 19-flash-drawn: drawn: region 40,299-440,597: colours 348 hash 334d23ea rows 298 uniform 0 light none blue 299-477
    WAIT ok 21-zoom
    CHECK ok 22-zoom-min: zoom 1.5513 (at least 1.3)
    CHECK ok 24-flash-drawn: drawn: region 62,420-683,884: colours 408 hash 4e2a7bef rows 464 uniform 0 light none blue 420-698
    WAIT ok 27-zoom
    WAIT ok 29-still 460,100,756,700
    WAIT ok 31-still 460,100,756,700
    CHECK ok 32-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 35-zoom
    CHECK ok 36-zoom-min: zoom 1.8286 (at least 1.3)
    CHECK ok 38-flash-drawn: drawn: region 73,481-756,1022: colours 408 hash 0a419007 rows 541 uniform 0 light none blue 481-832
    WAIT ok 41-zoom
    WAIT ok 43-still 460,100,756,700
    WAIT ok 45-still 460,100,756,700
    CHECK ok 46-zoom: zoom 1.0000 (want 1.0 within 0.05)
    STREAM fs-mochi-flash-page-pan-control.fbs: 669 samples (14.9/s asked 15, read median 2.18 ms max 105.76 ms, mmap stride 8, re-read 15, torn 1), 261 flips, cpu 7.6% of a core, polls 755/s | shown frames while moving: 251 gaps, median 37 ms, p90 53 ms, max 289 ms | shown scroll: 1097 rows over the stream (31 samples with the shift unknown); stale bands 11, uniform bands 37, still rows moved 26; the columns outside 0-756 changed in 52 samples | tracking (finger down, 67 samples): error median -1 px, max 38 px; lag median 202 ms, max 832 ms |   gesture at 1795585869243: the finger travelled 140 rows, th
    CHECK FAIL 48-stream-stale: stale 11 (want at most 0)
    CHECK FAIL 49-stream-uniform: uniform 37 (want at most 0)

### mochi / flash-page-pan — known

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low&tall=80&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at 
    WAIT ok 20-rect sel:embed
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 97 landed on document y 19)
    CHECK ok 22-flash-rate: content 40,599-440,897: 3.0 s, flips 73 (24.3/s), changes 73 (24.3/s), reads 74, distinct 74, spacing median 41 p90 49 max 55 ms (wanted 5..100/s)
    CHECK ok 25-flash-drawn: drawn: region 40,461-440,759: colours 4096 hash 465cef5e rows 298 uniform 0 light none blue none
    CHECK ok 28-flash-drawn: drawn: region 40,299-440,597: colours 4096 hash 719f1b70 rows 298 uniform 0 light none blue none
    WAIT ok 30-zoom
    CHECK ok 31-zoom-min: zoom 1.5671 (at least 1.3)
    CHECK ok 33-flash-drawn: drawn: region 63,424-690,892: colours 4096 hash 0aa28eeb rows 468 uniform 0 light none blue none
    WAIT ok 36-zoom
    WAIT ok 38-still 460,100,756,700
    WAIT ok 40-still 460,100,756,700
    CHECK ok 41-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 44-zoom
    CHECK ok 45-zoom-min: zoom 1.8286 (at least 1.3)
    CHECK ok 47-flash-drawn: drawn: region 73,481-756,1022: colours 4096 hash 7f80eb3f rows 541 uniform 0 light none blue none
    WAIT ok 50-zoom
    WAIT ok 52-still 460,100,756,700
    WAIT ok 54-still 460,100,756,700
    CHECK ok 55-zoom: zoom 1.0000 (want 1.0 within 0.05)
    CHECK ok 60-flash-rate: content 40,299-440,597: 3.0 s, flips 71 (23.7/s), changes 71 (23.7/s), reads 72, distinct 72, spacing median 39 p90 57 max 111 ms (wanted 5..100/s)
    CHECK ok 61-plugin: plugin-container 13510: alive (state S, cpu ticks 2619 to 2691)
    STREAM fs-mochi-flash-page-pan.fbs: 666 samples (14.8/s asked 15, read median 2.51 ms max 100.66 ms, mmap stride 8, re-read 41, torn 1), 731 flips, cpu 6.8% of a core, polls 550/s | shown frames while moving: 724 gaps, median 43.5 ms, p90 78 ms, max 233 ms | shown scroll: 749 rows over the stream (14 samples with the shift unknown); stale bands 15, uniform bands 25, still rows moved 46; the columns outside 0-756 changed in 37 samples | tracking (finger down, 33 samples): error median -9 px, max 94 px; lag median 88 ms, max 867 ms |   gesture at 1795586009519: the finger travelled 140 rows, the page s
    CHECK FAIL 57-stream-stale: stale 15 (want at most 0)
    CHECK FAIL 58-stream-uniform: uniform 25 (want at most 0)

### mojo / flash-page-pan-control — known

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?nomovie=1&layout=low&tall=80: connected at +1 s, load done at +6 s, 6 content frames at +6 s; the GPU path, frames off the main thread (th
    WAIT ok 12-rect m
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 92 landed on document y 19)
    CHECK ok 16-flash-drawn: drawn: region 40,456-440,754: colours 278 hash 7b1227ba rows 298 uniform 0 light none blue 456-633
    CHECK ok 19-flash-drawn: drawn: region 40,249-440,547: colours 278 hash 7b1227ba rows 298 uniform 0 light none blue 249-426
    WAIT ok 21-zoom
    CHECK ok 22-zoom-min: zoom 1.5671 (at least 1.3)
    CHECK ok 24-flash-drawn: drawn: region 63,374-690,842: colours 482 hash 8288143b rows 468 uniform 0 light none blue 374-654
    WAIT ok 27-zoom
    WAIT ok 29-still 460,100,756,700
    WAIT ok 31-still 460,100,756,700
    CHECK ok 32-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 35-zoom
    CHECK ok 36-zoom-min: zoom 1.9692 (at least 1.3)
    CHECK ok 38-flash-drawn: drawn: region 79,462-756,1022: colours 2487 hash a8e06330 rows 560 uniform 0 light none blue 462-867
    WAIT ok 41-zoom
    WAIT ok 43-still 460,100,756,700
    WAIT ok 45-still 460,100,756,700
    CHECK ok 46-zoom: zoom 1.0000 (want 1.0 within 0.05)
    STREAM fs-mojo-flash-page-pan-control.fbs: 569 samples (14.8/s asked 15, read median 2.29 ms max 72.67 ms, mmap stride 8, re-read 21, torn 0), 450 flips, cpu 6.7% of a core, polls 658/s | shown frames while moving: 432 gaps, median 37.0 ms, p90 51 ms, max 243 ms | shown scroll: 1013 rows over the stream (47 samples with the shift unknown); stale bands 12, uniform bands 55, still rows moved 0; the columns outside 0-756 changed in 70 samples | tracking (finger down, 102 samples): error median -0.5 px, max 131 px; lag median 311.5 ms, max 873 ms |   gesture at 1795586160909: the finger travelled 140 row
    CHECK FAIL 48-stream-stale: stale 12 (want at most 0)
    CHECK FAIL 49-stream-uniform: uniform 55 (want at most 0)

### mojo / flash-page-pan — known

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low&tall=80&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +
    WAIT ok 20-rect sel:embed
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 92 landed on document y 19)
    CHECK ok 22-flash-rate: content 40,594-440,892: 3.0 s, flips 71 (23.7/s), changes 71 (23.7/s), reads 72, distinct 72, spacing median 40 p90 64 max 113 ms (wanted 5..100/s)
    CHECK ok 25-flash-drawn: drawn: region 40,456-440,754: colours 4096 hash 9ab3aa71 rows 298 uniform 0 light none blue none
    CHECK ok 28-flash-drawn: drawn: region 40,249-440,547: colours 4096 hash 2b98963c rows 298 uniform 0 light none blue none
    WAIT ok 30-zoom
    CHECK ok 31-zoom-min: zoom 1.5681 (at least 1.3)
    CHECK ok 33-flash-drawn: drawn: region 63,374-690,842: colours 4096 hash aadd23ed rows 468 uniform 0 light none blue 485-511
    WAIT ok 36-zoom
    WAIT ok 38-still 460,100,756,700
    WAIT ok 40-still 460,100,756,700
    CHECK ok 41-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 44-zoom
    CHECK ok 45-zoom-min: zoom 1.9692 (at least 1.3)
    CHECK ok 47-flash-drawn: drawn: region 79,462-756,1022: colours 4096 hash e0fd5f9a rows 560 uniform 0 light none blue 533-534
    WAIT ok 50-zoom
    WAIT ok 52-still 460,100,756,700
    WAIT ok 54-still 460,100,756,700
    CHECK ok 55-zoom: zoom 1.0000 (want 1.0 within 0.05)
    CHECK ok 60-flash-rate: content 40,249-440,547: 3.0 s, flips 72 (24.0/s), changes 72 (24.0/s), reads 73, distinct 73, spacing median 38 p90 64 max 112 ms (wanted 5..100/s)
    CHECK ok 61-plugin: plugin-container 23787: alive (state S, cpu ticks 2105 to 2178)
    STREAM fs-mojo-flash-page-pan.fbs: 664 samples (14.7/s asked 15, read median 2.62 ms max 86.19 ms, mmap stride 8, re-read 45, torn 1), 851 flips, cpu 7.2% of a core, polls 490/s | shown frames while moving: 842 gaps, median 41.0 ms, p90 77 ms, max 256 ms | shown scroll: 1070 rows over the stream (32 samples with the shift unknown); stale bands 17, uniform bands 84, still rows moved 0; the columns outside 0-756 changed in 91 samples | tracking (finger down, 73 samples): error median -5 px, max 113 px; lag median 294 ms, max 987 ms |   gesture at 1795586261228: the finger travelled 140 rows, the page s
    CHECK FAIL 57-stream-stale: stale 17 (want at most 0)
    CHECK FAIL 58-stream-uniform: uniform 84 (want at most 0)

