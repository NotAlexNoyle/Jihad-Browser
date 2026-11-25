# Finger suite report — 2026-11-24T23:16:18

Shells: enyo. Scripts: 2. 229 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-page-pan-control | **known** | 15 ok, 2 failed | the open defect T-567, T-567: CHECK FAIL 44-stream-stale: stale 28 (want at most 0) / CHECK FAIL 45-stream-uniform: uniform 170 (want at most 0) | cavekit-flash.md R11 |
| enyo | flash-page-pan | **known** | 18 ok, 2 failed | the open defect T-567, T-567: CHECK FAIL 53-stream-stale: stale 50 (want at most 0) / CHECK FAIL 54-stream-uniform: uniform 135 (want at most 0) | cavekit-flash.md R11 |

## The device at the end

```
DEVICE ok job-enyo: (42983/112901602) jihad (start) running, process 30295
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (42989/154061305) jihad-mochi (start) running, process 14195
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (42993/743624118) jihad-mojo (start) running, process 31628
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?nomovie=1&layout=low&tall=80: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (th
    WAIT ok 12-rect m
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 101 landed on document y 19)
    CHECK ok 16-flash-drawn: drawn: region 40,465-440,763: colours 278 hash 7b1227ba rows 298 uniform 0 light none blue 465-642
    CHECK ok 19-flash-drawn: drawn: region 40,303-440,601: colours 278 hash 7b1227ba rows 298 uniform 0 light none blue 303-480
    WAIT ok 21-zoom
    CHECK ok 22-zoom-min: zoom 1.5581 (at least 1.3)
    CHECK ok 24-flash-drawn: drawn: region 62,426-686,891: colours 341 hash 7c9cac32 rows 465 uniform 0 light none blue 426-703
    WAIT ok 27-zoom
    WAIT ok 29-still 460,100,756,700
    CHECK ok 30-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 33-zoom
    CHECK ok 34-zoom-min: zoom 1.8286 (at least 1.3)
    CHECK ok 36-flash-drawn: drawn: region 73,485-756,1022: colours 319 hash 832748e6 rows 537 uniform 0 light none blue 485-835
    WAIT ok 39-zoom
    WAIT ok 41-still 460,100,756,700
    CHECK ok 42-zoom: zoom 1.0000 (want 1.0 within 0.05)
    STREAM fs-enyo-flash-page-pan-control.fbs: 484 samples (14.9/s asked 15, read median 2.24 ms max 113.5 ms, mmap stride 8, re-read 23, torn 0), 398 flips, cpu 6.8% of a core, polls 663/s | shown frames while moving: 382 gaps, median 36.0 ms, p90 50 ms, max 298 ms | shown scroll: 580 rows over the stream (32 samples with the shift unknown); stale bands 28, uniform bands 170, still rows moved 0; the columns outside 0-756 changed in 65 samples | tracking (finger down, 77 samples): error median -4 px, max 113 px; lag median 228 ms, max 759 ms |   gesture at 1795580216785: the finger travelled 140 rows, th
    CHECK FAIL 44-stream-stale: stale 28 (want at most 0)
    CHECK FAIL 45-stream-uniform: uniform 170 (want at most 0)

### enyo / flash-page-pan — known

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low&tall=80&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +
    WAIT ok 20-rect sel:embed
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 101 landed on document y 19)
    CHECK ok 22-flash-rate: content 40,603-440,901: 3.0 s, flips 72 (24.0/s), changes 72 (24.0/s), reads 73, distinct 73, spacing median 40 p90 52 max 111 ms (wanted 5..100/s)
    CHECK ok 25-flash-drawn: drawn: region 40,468-440,766: colours 4096 hash 52c99520 rows 298 uniform 0 light none blue 575-594
    CHECK ok 28-flash-drawn: drawn: region 40,303-440,601: colours 4096 hash 29692517 rows 298 uniform 0 light none blue none
    WAIT ok 30-zoom
    CHECK ok 31-zoom-min: zoom 1.5616 (at least 1.3)
    CHECK ok 33-flash-drawn: drawn: region 62,427-687,893: colours 4096 hash 2161c18f rows 466 uniform 0 light none blue none
    WAIT ok 36-zoom
    WAIT ok 38-still 460,100,756,700
    CHECK ok 39-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 42-zoom
    CHECK ok 43-zoom-min: zoom 1.8286 (at least 1.3)
    CHECK ok 45-flash-drawn: drawn: region 73,485-756,1022: colours 4096 hash a2ea7b0b rows 537 uniform 0 light none blue 532-558
    WAIT ok 48-zoom
    WAIT ok 50-still 460,100,756,700
    CHECK ok 51-zoom: zoom 1.0000 (want 1.0 within 0.05)
    CHECK ok 56-flash-rate: content 40,303-440,601: 3.0 s, flips 72 (24.0/s), changes 72 (24.0/s), reads 73, distinct 73, spacing median 41 p90 52 max 135 ms (wanted 5..100/s)
    CHECK ok 57-plugin: plugin-container 26450: alive (state R, cpu ticks 1644 to 1712)
    STREAM fs-enyo-flash-page-pan.fbs: 665 samples (14.8/s asked 15, read median 2.51 ms max 171.37 ms, mmap stride 8, re-read 50, torn 3), 806 flips, cpu 7.2% of a core, polls 500/s | shown frames while moving: 797 gaps, median 41 ms, p90 81 ms, max 257 ms | shown scroll: 583 rows over the stream (42 samples with the shift unknown); stale bands 50, uniform bands 135, still rows moved 0; the columns outside 0-756 changed in 108 samples | tracking (finger down, 76 samples): error median -3.0 px, max 75 px; lag median 257.0 ms, max 1018 ms |   gesture at 1795580306323: the finger travelled 140 rows, the pa
    CHECK FAIL 53-stream-stale: stale 50 (want at most 0)
    CHECK FAIL 54-stream-uniform: uniform 135 (want at most 0)

