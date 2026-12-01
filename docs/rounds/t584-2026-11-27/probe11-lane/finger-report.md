# Finger suite report — 2026-11-30T18:32:39

Shells: enyo, mochi, mojo. Scripts: 16. 5662 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| enyo | flash-input-cover | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-at: the movie reported down 201,150 for stage 200,150 (within 3) | cavekit-flash.md R5 |
| enyo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,284: 3.0 s, flips 45 (15.0/s), changes 0 (0.0/s), reads 45, distinct 1, spacing median 65 p90 96 max 183 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| enyo | flash-layout | **pass** | 17 ok, 0 failed | CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3) | cavekit-flash.md R4 |
| enyo | flash-page-pan-control | **known** | 17 ok, 2 failed | the open defect T-567, T-567: CHECK FAIL 48-stream-stale: stale 44 (want at most 0) / CHECK FAIL 49-stream-uniform: uniform 148 (want at most 0) | cavekit-flash.md R11 |
| enyo | flash-page-pan | **known** | 20 ok, 2 failed | the open defect T-567, T-567: CHECK FAIL 57-stream-stale: stale 17 (want at most 0) / CHECK FAIL 58-stream-uniform: uniform 95 (want at most 0) | cavekit-flash.md R11 |
| enyo | flash-page-rotate | **pass** | 41 ok, 0 failed | CHECK ok 75-plugin: plugin-container 18371: alive (state S, cpu ticks 4046 to 4121); frames: kept/enyo-flash-page-rotate-landscape-left_.jpg, kept/enyo-flash-page-rotate-landscape-right_.jpg | cavekit-flash.md R11 |
| enyo | flash-page-stack | **pass** | 32 ok, 0 failed | CHECK ok 66-plugin: plugin-container 25746: alive (state S, cpu ticks 1672 to 1682) | cavekit-flash.md R11 |
| enyo | flash-page-verify | **pass** | 9 ok, 0 failed | CHECK ok 29-plugin: plugin-container 31376: alive (state S, cpu ticks 1425 to 1496) | cavekit-flash.md R11 |
| enyo | flash-page-zoom | **pass** | 22 ok, 0 failed | CHECK ok 42-plugin: plugin-container 3681: alive (state S, cpu ticks 2564 to 2644) | cavekit-flash.md R11 |
| enyo | flash-sync-video-h264 | **fail** | 8 ok, 2 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -49.7 ms against its picture without the sink's latency (-49.7 with it), the median 49.3 (at most 45 early) / CHECK FAIL 27-av-sync-late-max: the latest sound 143.4 ms after its picture, the median 49.3 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 7.0 ms after its picture, the median -10.1 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-text | **pass** | 8 ok, 0 failed | CHECK ok 22-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused) | cavekit-flash.md R7 |
| enyo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 20943: alive (state R, cpu ticks 3347 to 3471); frames: kept/enyo-flash-two-cards-second_.jpg, kept/enyo-flash-two-cards-cardview_-screen.jpg, kept/enyo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| enyo | flash-video-controls | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 25928: alive (state S, cpu ticks 2793 to 2806) | cavekit-flash.md R8 |
| enyo | flash-wmode | **pass** | 19 ok, 0 failed | CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3) | cavekit-flash.md R4 |
| mochi | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| mochi | flash-input-cover | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-at: the movie reported down 201,150 for stage 200,150 (within 3) | cavekit-flash.md R5 |
| mochi | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,278: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 67 p90 148 max 184 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mochi | flash-layout | **pass** | 17 ok, 0 failed | CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3) | cavekit-flash.md R4 |
| mochi | flash-page-pan-control | **known** | 17 ok, 2 failed | the open defect T-567, T-567: CHECK FAIL 48-stream-stale: stale 2 (want at most 0) / CHECK FAIL 49-stream-uniform: uniform 23 (want at most 0) | cavekit-flash.md R11 |
| mochi | flash-page-pan | **fail** | 19 ok, 3 failed | CHECK FAIL 60-flash-rate: content 40,299-440,597: 3.0 s, flips 16 (5.3/s), changes 0 (0.0/s), reads 19, distinct 1, spacing median 182 p90 191 max 206 ms (wanted 5..100/s) / CHECK FAIL 57-stream-stale: stale 14 (want at most 0) / CHECK FAIL 58-stream-uniform: uniform 42 (want at most 0); frames: kept/mochi-flash-page-pan-60-flash-rate_.jpg | cavekit-flash.md R11 |
| mochi | flash-page-rotate | **pass** | 41 ok, 0 failed | CHECK ok 75-plugin: plugin-container 31910: alive (state S, cpu ticks 2582 to 2652); frames: kept/mochi-flash-page-rotate-landscape-left_.jpg, kept/mochi-flash-page-rotate-landscape-right_.jpg | cavekit-flash.md R11 |
| mochi | flash-page-stack | **pass** | 32 ok, 0 failed | CHECK ok 66-plugin: plugin-container 6649: alive (state S, cpu ticks 961 to 974) | cavekit-flash.md R11 |
| mochi | flash-page-verify | **pass** | 9 ok, 0 failed | CHECK ok 29-plugin: plugin-container 12086: alive (state S, cpu ticks 938 to 1009) | cavekit-flash.md R11 |
| mochi | flash-page-zoom | **pass** | 22 ok, 0 failed | CHECK ok 42-plugin: plugin-container 16454: alive (state S, cpu ticks 1573 to 1649) | cavekit-flash.md R11 |
| mochi | flash-sync-video-h264 | **fail** | 9 ok, 1 failed | CHECK FAIL 27-av-sync-late-max: the latest sound 182.4 ms after its picture, the median 50.8 (at most 125 late) | cavekit-flash.md R14 |
| mochi | flash-sync-video-spark | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -79.7 ms against its picture without the sink's latency (-79.7 with it), the median -2.0 (at most 45 early) | cavekit-flash.md R14 |
| mochi | flash-text | **pass** | 8 ok, 0 failed | CHECK ok 22-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused) | cavekit-flash.md R7 |
| mochi | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 803: alive (state S, cpu ticks 2301 to 2428); frames: kept/mochi-flash-two-cards-second_.jpg, kept/mochi-flash-two-cards-cardview_-screen.jpg, kept/mochi-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mochi | flash-video-controls | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 5833: alive (state S, cpu ticks 2416 to 2429) | cavekit-flash.md R8 |
| mochi | flash-wmode | **pass** | 19 ok, 0 failed | CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3) | cavekit-flash.md R4 |
| mojo | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| mojo | flash-input-cover | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-at: the movie reported down 201,150 for stage 200,150 (within 3) | cavekit-flash.md R5 |
| mojo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,275: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 45, distinct 1, spacing median 66 p90 114 max 213 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mojo | flash-layout | **pass** | 17 ok, 0 failed | CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3) | cavekit-flash.md R4 |
| mojo | flash-page-pan-control | **known** | 17 ok, 2 failed | the open defect T-567, T-567: CHECK FAIL 48-stream-stale: stale 31 (want at most 0) / CHECK FAIL 49-stream-uniform: uniform 99 (want at most 0) | cavekit-flash.md R11 |
| mojo | flash-page-pan | **known** | 20 ok, 2 failed | the open defect T-567, T-567: CHECK FAIL 57-stream-stale: stale 11 (want at most 0) / CHECK FAIL 58-stream-uniform: uniform 68 (want at most 0) | cavekit-flash.md R11 |
| mojo | flash-page-rotate | **pass** | 41 ok, 0 failed | CHECK ok 75-plugin: plugin-container 11453: alive (state S, cpu ticks 3915 to 3985); frames: kept/mojo-flash-page-rotate-landscape-left_.jpg, kept/mojo-flash-page-rotate-landscape-right_.jpg | cavekit-flash.md R11 |
| mojo | flash-page-stack | **pass** | 32 ok, 0 failed | CHECK ok 66-plugin: plugin-container 18780: alive (state S, cpu ticks 1554 to 1563) | cavekit-flash.md R11 |
| mojo | flash-page-verify | **pass** | 9 ok, 0 failed | CHECK ok 29-plugin: plugin-container 24253: alive (state R, cpu ticks 1439 to 1513) | cavekit-flash.md R11 |
| mojo | flash-page-zoom | **pass** | 22 ok, 0 failed | CHECK ok 42-plugin: plugin-container 28954: alive (state S, cpu ticks 2248 to 2326) | cavekit-flash.md R11 |
| mojo | flash-sync-video-h264 | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -122.2 ms against its picture without the sink's latency (-122.2 with it), the median 31.9 (at most 45 early) | cavekit-flash.md R14 |
| mojo | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 3.4 ms after its picture, the median -4.5 (at most 125 late) | cavekit-flash.md R14 |
| mojo | flash-text | **pass** | 8 ok, 0 failed | CHECK ok 22-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused) | cavekit-flash.md R7 |
| mojo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 13883: alive (state S, cpu ticks 2986 to 3114); frames: kept/mojo-flash-two-cards-second_.jpg, kept/mojo-flash-two-cards-cardview_-screen.jpg, kept/mojo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mojo | flash-video-controls | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 18741: alive (state S, cpu ticks 2521 to 2534) | cavekit-flash.md R8 |
| mojo | flash-wmode | **pass** | 19 ok, 0 failed | CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3) | cavekit-flash.md R4 |

## The device at the end

```
DEVICE ok job-enyo: (116967/660951717) jihad (start) running, process 2390
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (116973/489735715) jihad-mochi (start) running, process 14143
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (116984/941464749) jihad-mojo (start) running, process 27215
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

### enyo / flash-background-card — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 5 content frames at +9
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,123-440,421: 3.0 s, flips 64 (21.3/s), changes 63 (21.0/s), reads 65, distinct 64, spacing median 38 p90 88 max 192 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,123-440,421: 2.0 s, flips 48 (24.0/s), changes 48 (24.0/s), reads 49, distinct 49, spacing median 39 p90 73 max 115 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### enyo / flash-input-cover — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off the main thread (the expre
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 13-line: [jihad-bs] js-console (no source):0:0 page: the movie moved 229 px up for the keyboard, the page at 229
    WAIT ok 14-settled: the card's scroll 0 229
    CHECK ok 16-above-keyboard: m on the screen at 40,373-440,673, above the keyboard
    CHECK ok 18-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)

### enyo / flash-lane — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +2 s, load done at +8 s, 10 content frames at +8 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,123-440,421: 3.0 s, flips 43 (14.3/s), changes 42 (14.0/s), reads 44, distinct 43, spacing median 69 p90 131 max 157 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,123-440,421: 3.0 s, flips 38 (12.7/s), changes 0 (0.0/s), reads 41, distinct 1, spacing median 66 p90 143 max 232 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,123-440,421: 3.0 s, flips 43 (14.3/s), changes 40 (13.3/s), reads 45, distinct 41, spacing median 67 p90 100 max 246 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 138
    CHECK ok 16-flash-rate: content 40,1-440,284: 3.0 s, flips 42 (14.0/s), changes 26 (8.7/s), reads 44, distinct 27, spacing median 65 p90 133 max 237 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,284: 3.0 s, flips 45 (15.0/s), changes 0 (0.0/s), reads 45, distinct 1, spacing median 65 p90 96 max 183 ms (wanted 0..4/s)

### enyo / flash-layout — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=percent: connected at +3 s, load done at +10 s, 8 content frames at +10 s; the GPU path, frames off the main thread (the
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-flash-at: the movie reported down 201,150.75 for stage 200,150 (within 4)
    WAIT ok 10-launch: load done
    WAIT ok 11-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 13-flash-at: the movie reported down 101,100 for stage 100,100 (within 3)
    CHECK ok 15-flash-at: the movie reported down 301,200 for stage 300,200 (within 3)
    WAIT ok 16-launch: load done
    WAIT ok 17-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 19-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 20-launch: load done
    WAIT ok 21-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 23-settled: the card's scroll 0 1400
    CHECK ok 25-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 26-launch: load done
    WAIT ok 27-rect show
    WAIT ok 29-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)

### enyo / flash-page-pan-control — known

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?nomovie=1&layout=low&tall=80: connected at +2 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (th
    WAIT ok 12-rect m
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 101 landed on document y 19)
    CHECK ok 16-flash-drawn: drawn: region 40,468-440,766: colours 278 hash 7b1227ba rows 298 uniform 0 light none blue 468-645
    CHECK ok 19-flash-drawn: drawn: region 40,303-440,601: colours 278 hash 7b1227ba rows 298 uniform 0 light none blue 303-480
    WAIT ok 21-zoom
    CHECK ok 22-zoom-min: zoom 1.5606 (at least 1.3)
    CHECK ok 24-flash-drawn: drawn: region 62,426-687,893: colours 484 hash 6d37d421 rows 467 uniform 0 light none blue 426-705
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
    STREAM fs-enyo-flash-page-pan-control.fbs: 674 samples (15.0/s asked 15, read median 2.21 ms max 78.14 ms, mmap stride 8, re-read 27, torn 0), 339 flips, cpu 8.2% of a core, polls 756/s | shown frames while moving: 325 gaps, median 34 ms, p90 48 ms, max 204 ms | shown scroll: 568 rows over the stream (23 samples with the shift unknown); stale bands 44, uniform bands 148, still rows moved 0; the columns outside 0-756 changed in 61 samples | tracking (finger down, 68 samples): error median -2.0 px, max 75 px; lag median 253.5 ms, max 1049 ms |   gesture at 1796081949877: the finger travelled 140 rows, 
    CHECK FAIL 48-stream-stale: stale 44 (want at most 0)
    CHECK FAIL 49-stream-uniform: uniform 148 (want at most 0)

### enyo / flash-page-pan — known

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low&tall=80&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +
    WAIT ok 20-rect sel:embed
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 101 landed on document y 19)
    CHECK ok 22-flash-rate: content 40,603-440,901: 3.0 s, flips 71 (23.7/s), changes 71 (23.7/s), reads 72, distinct 72, spacing median 41 p90 55 max 125 ms (wanted 5..100/s)
    CHECK ok 25-flash-drawn: drawn: region 40,463-440,761: colours 4096 hash adba7f48 rows 298 uniform 0 light none blue none
    CHECK ok 28-flash-drawn: drawn: region 40,303-440,601: colours 4096 hash 249831d3 rows 298 uniform 0 light none blue none
    WAIT ok 30-zoom
    CHECK ok 31-zoom-min: zoom 1.5690 (at least 1.3)
    CHECK ok 33-flash-drawn: drawn: region 63,428-690,897: colours 4096 hash 54db6036 rows 469 uniform 0 light none blue none
    WAIT ok 36-zoom
    WAIT ok 38-still 460,100,756,700
    WAIT ok 40-still 460,100,756,700
    CHECK ok 41-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 44-zoom
    CHECK ok 45-zoom-min: zoom 1.8286 (at least 1.3)
    CHECK ok 47-flash-drawn: drawn: region 73,485-756,1022: colours 4096 hash 2cd5ff3d rows 537 uniform 0 light none blue none
    WAIT ok 50-zoom
    WAIT ok 52-still 460,100,756,700
    WAIT ok 54-still 460,100,756,700
    CHECK ok 55-zoom: zoom 1.0000 (want 1.0 within 0.05)
    CHECK ok 60-flash-rate: content 40,303-440,601: 3.0 s, flips 72 (24.0/s), changes 72 (24.0/s), reads 73, distinct 73, spacing median 39 p90 54 max 110 ms (wanted 5..100/s)
    CHECK ok 61-plugin: plugin-container 12981: alive (state S, cpu ticks 2480 to 2552)
    STREAM fs-enyo-flash-page-pan.fbs: 671 samples (14.9/s asked 15, read median 2.57 ms max 66.75 ms, mmap stride 8, re-read 59, torn 0), 926 flips, cpu 7.4% of a core, polls 541/s | shown frames while moving: 922 gaps, median 41.0 ms, p90 66 ms, max 250 ms | shown scroll: 1068 rows over the stream (26 samples with the shift unknown); stale bands 17, uniform bands 95, still rows moved 0; the columns outside 0-756 changed in 57 samples | tracking (finger down, 72 samples): error median -1.0 px, max 75 px; lag median 293.5 ms, max 1015 ms |   gesture at 1796082073503: the finger travelled 140 rows, the pa
    CHECK FAIL 57-stream-stale: stale 17 (want at most 0)
    CHECK FAIL 58-stream-uniform: uniform 95 (want at most 0)

### enyo / flash-page-rotate — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&w=300&h=225&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 5 content 
    WAIT ok 16-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 17-flash-rate: content 40,123-340,346: 3.0 s, flips 69 (23.0/s), changes 69 (23.0/s), reads 70, distinct 69, spacing median 40 p90 69 max 165 ms (wanted 5..100/s)
    CHECK ok 18-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 19-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 21-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 23-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 25-line: [jihad-bs] emitGeometry contentSize=1024x1156 win=1024x686 mZoom=1.3333
    WAIT ok 26-settled: the card's scroll 0 0
    CHECK ok 28-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 29-flash-rate: content 122,684-347,982: 3.0 s, flips 67 (22.3/s), changes 67 (22.3/s), reads 68, distinct 68, spacing median 40 p90 64 max 164 ms (wanted 5..100/s)
    CHECK ok 30-flash-behind: the colour ff0000 in 132 of 192 cells (wanted yes)
    CHECK ok 31-flash-behind: the colour 00ffff in 182 of 192 cells (wanted yes)
    CHECK ok 33-flash-at: the movie reported down 32,32 for stage 30,30 (within 3)
    CHECK ok 35-flash-at: the movie reported down 371.95,271.95 for stage 370,270 (within 3)
    CHECK ok 36-plugin: plugin-container 18371: alive (state S, cpu ticks 1230 to 1300)
    WAIT ok 39-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x686 mZoom=0.7500
    WAIT ok 40-settled: the card's scroll 0 0
    CHECK ok 41-flash-rate: content 40,123-340,346: 3.0 s, flips 72 (24.0/s), changes 72 (24.0/s), reads 73, distinct 73, spacing median 38 p90 59 max 143 ms (wanted 5..100/s)
    CHECK ok 42-flash-behind: the colour ff0000 in 147 of 192 cells (wanted yes)
    CHECK ok 43-flash-behind: the colour 00ffff in 140 of 192 cells (wanted yes)
    CHECK ok 45-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 47-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 49-launch: load done
    WAIT ok 50-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 52-line: [jihad-bs] emitGeometry contentSize=1024x1138 win=1024x686 mZoom=1.3333
    WAIT ok 53-settled: the card's scroll 0 0
    CHECK ok 55-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 56-flash-rate: content 420,41-645,339: 3.0 s, flips 64 (21.3/s), changes 64 (21.3/s), reads 66, distinct 65, spacing median 39 p90 58 max 280 ms (wanted 5..100/s)
    CHECK ok 57-flash-behind: the colour ff0000 in 144 of 192 cells (wanted yes)
    CHECK ok 58-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 60-flash-at: the movie reported down 30.65,30.65 for stage 30,30 (within 3)
    CHECK ok 62-flash-at: the movie reported down 370.6,270.6 for stage 370,270 (within 3)
    CHECK ok 63-plugin: plugin-container 18371: alive (state S, cpu ticks 2953 to 3020)
    WAIT ok 66-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x942 mZoom=0.7500
    WAIT ok 67-settled: the card's scroll 0 0
    CHECK ok 68-flash-rate: content 40,123-340,346: 3.0 s, flips 66 (22.0/s), changes 66 (22.0/s), reads 67, distinct 67, spacing median 38 p90 98 max 195 ms (wanted 5..100/s)
    CHECK ok 69-flash-behind: the colour ff0000 in 180 of 192 cells (wanted yes)
    CHECK ok 70-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 72-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 74-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    CHECK ok 75-plugin: plugin-container 18371: alive (state S, cpu ticks 4046 to 4121)

### enyo / flash-page-stack — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1&fixed=1&tall=40&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s,
    WAIT ok 19-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 20-flash-rate: content 40,173-440,471: 3.0 s, flips 62 (20.7/s), changes 61 (20.3/s), reads 64, distinct 62, spacing median 41 p90 83 max 207 ms (wanted 5..100/s)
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
    CHECK ok 66-plugin: plugin-container 25746: alive (state S, cpu ticks 1672 to 1682)

### enyo / flash-page-verify — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low&tall=80&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +
    WAIT ok 14-rect sel:embed
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 101 landed on document y 19)
    CHECK ok 16-flash-rate: content 40,603-440,901: 3.0 s, flips 71 (23.7/s), changes 71 (23.7/s), reads 72, distinct 72, spacing median 41 p90 51 max 72 ms (wanted 5..100/s)
    CHECK ok 19-verify-outside: 5 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 21-verify-outside: 11 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 23-verify-outside: 16 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 25-verify-outside: 36 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 27-flash-rate: content 40,303-440,601: 3.0 s, flips 71 (23.7/s), changes 71 (23.7/s), reads 72, distinct 72, spacing median 40 p90 52 max 121 ms (wanted 5..100/s)
    CHECK ok 28-verify-outside: 45 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 29-plugin: plugin-container 31376: alive (state S, cpu ticks 1425 to 1496)

### enyo / flash-page-zoom — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&w=300&h=225&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s, 6 content 
    WAIT ok 13-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 14-flash-rate: content 40,123-340,346: 3.0 s, flips 72 (24.0/s), changes 72 (24.0/s), reads 73, distinct 73, spacing median 39 p90 58 max 143 ms (wanted 5..100/s)
    CHECK ok 15-flash-behind: the colour ff0000 in 184 of 192 cells (wanted yes)
    CHECK ok 16-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 18-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 20-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 22-zoom
    CHECK ok 23-zoom: zoom 1.9423 (want 1.92 within 0.3)
    CHECK ok 25-flash-rate: content 78,161-660,596: 3.0 s, flips 49 (16.3/s), changes 49 (16.3/s), reads 51, distinct 50, spacing median 48 p90 88 max 257 ms (wanted 5..100/s)
    CHECK ok 26-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 27-flash-behind: the colour 00ffff in 132 of 192 cells (wanted yes)
    CHECK ok 29-flash-at: the movie reported down 30.65,29.35 for stage 30,30 (within 3)
    CHECK ok 31-flash-at: the movie reported down 369.25,269.3 for stage 370,270 (within 3)
    WAIT ok 32-launch: load done
    WAIT ok 33-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 34-zoom-max: zoom 0.7837 (at most 0.9)
    CHECK ok 35-flash-rate: content 31,114-266,289: 3.0 s, flips 64 (21.3/s), changes 63 (21.0/s), reads 66, distinct 64, spacing median 39 p90 70 max 212 ms (wanted 5..100/s)
    CHECK ok 36-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 37-flash-behind: the colour 00ffff in 140 of 192 cells (wanted yes)
    CHECK ok 39-flash-at: the movie reported down 30.65,29.35 for stage 30,30 (within 3)
    CHECK ok 41-flash-at: the movie reported down 369.25,269.3 for stage 370,270 (within 3)
    CHECK ok 42-plugin: plugin-container 3681: alive (state S, cpu ticks 2564 to 2644)

### enyo / flash-sync-video-h264 — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +3 s, load done at +10 s, 6 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 9176: alive (state S, cpu ticks 2637 to 2650)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1796082872974 1796082874353 1796082876640 1796082878270 1796082880977 1796082882478 1796082884853 1796082886562 1796082889140 1796082890642 1796082893062
    CHECK ok 22-sound-onsets-min: 11 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796082870657.2 ms by the reads' lowest (1796082870672.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 951 reads, 943 flips | 11 of 12 events paired: the sound 49.3 ms after its picture at the median, from -49.7 to 143.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796082876169.7, 5.2), (1796082891254.9, 8.4), (1796082892038.3, 4.9), (1796082898649.1, 11.8)] | without the sink's latency: from -49.7 to 143.4 | {"picture": 1796082873009.1, "sound": 1796082872959.4, "offset": -49.7, "offset_mixed": -49.7} | {"picture": 1796082874274.0, "sound": 1796082874338.6, "offset": 64.6, "offset_mixed": 64.6} | {"picture": 1796082876626.9, "sound": 1796082876628.5, "offset": 1.6, "offset_mixed": 1.6} | {"picture": 1796082878215.9, "sound": 1796082878257.7, "offset"
    CHECK ok 25-av-sync-events-min: 11 of 12 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -49.7 ms against its picture without the sink's latency (-49.7 with it), the median 49.3 (at most 45 early)
    CHECK FAIL 27-av-sync-late-max: the latest sound 143.4 ms after its picture, the median 49.3 (at most 125 late)

### enyo / flash-sync-video-spark — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +9 s, 21 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 13014: alive (state S, cpu ticks 757 to 773)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796082958036 1796082960866 1796082962245 1796082964532 1796082966162 1796082968869 1796082970370 1796082972745 1796082974453 1796082977032 1796082978534 1796082980953
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796082958005.2 ms by the reads' lowest (1796082958022.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 615 reads, 609 flips | 11 of 11 events paired: the sound -10.1 ms after its picture at the median, from -43.1 to 7.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796082964336.9, 3.9), (1796082985886.1, 12.5), (1796082986026.1, 17.7)] | without the sink's latency: from -43.1 to 7.0 | {"picture": 1796082960864.2, "sound": 1796082960848.9, "offset": -15.3, "offset_mixed": -15.3} | {"picture": 1796082962271.2, "sound": 1796082962228.1, "offset": -43.1, "offset_mixed": -43.1} | {"picture": 1796082964526.7, "sound": 1796082964515.5, "offset": -11.2, "offset_mixed": -11.2} | {"picture": 1796082966158.3, "sound": 1796082966144.7, "offset": -13.5, "offset_mix
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -43.1 ms against its picture without the sink's latency (-43.1 with it), the median -10.1 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 7.0 ms after its picture, the median -10.1 (at most 125 late)

### enyo / flash-text — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=text: connected at +2 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 7-text ready = [ready text ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 9-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 15-text text = [text Hello]
    WAIT ok 17-text text = [text Hello World 123]
    WAIT ok 19-text text = [text Hello World x9]
    CHECK ok 20-card-scroll: the card's scroll y 0 (want 0 within 5); the engine's 0
    CHECK ok 22-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)

### enyo / flash-two-cards — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +3 s, load done at +9 s, 7 content frames at +9
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,123-440,421: 3.0 s, flips 70 (23.3/s), changes 70 (23.3/s), reads 71, distinct 71, spacing median 40 p90 58 max 160 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 20943:S (at most 1)
    CHECK ok 23-flash-rate: content 40,123-440,421: 3.0 s, flips 41 (13.7/s), changes 40 (13.3/s), reads 44, distinct 41, spacing median 53 p90 122 max 291 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,123-440,421: 3.0 s, flips 48 (16.0/s), changes 47 (15.7/s), reads 49, distinct 48, spacing median 46 p90 111 max 179 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 20943:R (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,123-440,421: 3.0 s, flips 46 (15.3/s), changes 42 (14.0/s), reads 48, distinct 43, spacing median 50 p90 92 max 223 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 20943:S (at most 1)
    CHECK ok 52-plugin: plugin-container 20943: alive (state R, cpu ticks 3347 to 3471)

### enyo / flash-video-controls — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +2 s, load done at +9 s, 10 content 
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=4.466 dropped=23 fps=24]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 4875 rms 1080 frames 45056 hz 536 env 4875,3165,3991,3508,4115,3601, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=12.512]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=12.512]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 3507 rms 878 frames 45056 hz 683 env 3507,3254,3300,3274,2907,2453, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=27.611]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=45.688 dropped=58 fps=24.960998439937597]
    CHECK ok 34-number: vseekms = 558 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 40.62 (wanted 37..46)
    CHECK ok 36-number: vtime = 50.666 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.282 dropped=108 fps=25.039123630672925 900 ms before]
    CHECK ok 38-number: vendtime = 86.282 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 25928: alive (state S, cpu ticks 2793 to 2806)

### enyo / flash-wmode — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm1&bg=00ff00&wmode=window: connected at +3 s, load done at +10 s, 11 content frames at +10 s; the GPU path, frames off the main th
    WAIT ok 8-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 9-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 11-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 12-launch: load done
    WAIT ok 13-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 14-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 16-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 17-launch: load done
    WAIT ok 18-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 19-flash-behind: the colour 00ff00 in 188 of 192 cells (wanted yes)
    CHECK ok 21-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 22-launch: load done
    WAIT ok 23-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 24-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 26-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 27-launch: load done
    WAIT ok 28-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 29-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)

### mochi / flash-background-card — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +10 s, 8 content frames at 
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,119-440,417: 3.0 s, flips 69 (23.0/s), changes 69 (23.0/s), reads 70, distinct 70, spacing median 41 p90 61 max 109 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,119-440,417: 2.0 s, flips 45 (22.5/s), changes 45 (22.5/s), reads 47, distinct 46, spacing median 41 p90 56 max 210 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### mochi / flash-input-cover — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off the main thread (the expr
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 13-line: [jihad-bs] js-console (no source):0:0 page: the movie moved 225 px up for the keyboard, the page at 225
    WAIT ok 14-settled: the card's scroll 0 225
    CHECK ok 16-above-keyboard: m on the screen at 40,373-440,673, above the keyboard
    CHECK ok 18-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)

### mochi / flash-lane — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,119-440,417: 3.0 s, flips 43 (14.3/s), changes 42 (14.0/s), reads 44, distinct 43, spacing median 66 p90 130 max 180 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,119-440,417: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 68 p90 134 max 219 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,119-440,417: 3.0 s, flips 42 (14.0/s), changes 42 (14.0/s), reads 44, distinct 43, spacing median 65 p90 145 max 237 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 140
    CHECK ok 16-flash-rate: content 40,1-440,278: 3.0 s, flips 42 (14.0/s), changes 27 (9.0/s), reads 43, distinct 28, spacing median 66 p90 103 max 153 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,278: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 67 p90 148 max 184 ms (wanted 0..4/s)

### mochi / flash-layout — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=percent: connected at +1 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-flash-at: the movie reported down 201,150.75 for stage 200,150 (within 4)
    WAIT ok 10-launch: load done
    WAIT ok 11-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 13-flash-at: the movie reported down 101,100 for stage 100,100 (within 3)
    CHECK ok 15-flash-at: the movie reported down 301,200 for stage 300,200 (within 3)
    WAIT ok 16-launch: load done
    WAIT ok 17-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 19-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 20-launch: load done
    WAIT ok 21-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 23-settled: the card's scroll 0 1400
    CHECK ok 25-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 26-launch: load done
    WAIT ok 27-rect show
    WAIT ok 29-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)

### mochi / flash-page-pan-control — known

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?nomovie=1&layout=low&tall=80: connected at +1 s, load done at +10 s, 7 content frames at +10 s; the GPU path, frames off the main thread 
    WAIT ok 12-rect m
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 97 landed on document y 19)
    CHECK ok 16-flash-drawn: drawn: region 40,464-440,762: colours 348 hash 334d23ea rows 298 uniform 0 light none blue 464-642
    CHECK ok 19-flash-drawn: drawn: region 40,299-440,597: colours 348 hash 334d23ea rows 298 uniform 0 light none blue 299-477
    WAIT ok 21-zoom
    CHECK ok 22-zoom-min: zoom 1.5668 (at least 1.3)
    CHECK ok 24-flash-drawn: drawn: region 63,424-689,892: colours 434 hash ab262d80 rows 468 uniform 0 light none blue 424-703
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
    STREAM fs-mochi-flash-page-pan-control.fbs: 670 samples (14.9/s asked 15, read median 2.19 ms max 72.2 ms, mmap stride 8, re-read 18, torn 1), 271 flips, cpu 8.5% of a core, polls 768/s | shown frames while moving: 262 gaps, median 34.0 ms, p90 47 ms, max 282 ms | shown scroll: 1286 rows over the stream (33 samples with the shift unknown); stale bands 2, uniform bands 23, still rows moved 18; the columns outside 0-756 changed in 46 samples | tracking (finger down, 67 samples): error median -1 px, max 75 px; lag median 226 ms, max 883 ms |   gesture at 1796083962579: the finger travelled 140 rows, the
    CHECK FAIL 48-stream-stale: stale 2 (want at most 0)
    CHECK FAIL 49-stream-uniform: uniform 23 (want at most 0)

### mochi / flash-page-pan — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low&tall=80&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at 
    WAIT ok 20-rect sel:embed
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 97 landed on document y 19)
    CHECK ok 22-flash-rate: content 40,599-440,897: 3.0 s, flips 72 (24.0/s), changes 72 (24.0/s), reads 73, distinct 73, spacing median 40 p90 53 max 56 ms (wanted 5..100/s)
    CHECK ok 25-flash-drawn: drawn: region 40,461-440,759: colours 4096 hash 44082f20 rows 298 uniform 0 light none blue none
    CHECK ok 28-flash-drawn: drawn: region 40,299-440,597: colours 4096 hash 951b9231 rows 298 uniform 0 light none blue none
    WAIT ok 30-zoom
    CHECK ok 31-zoom-min: zoom 1.5668 (at least 1.3)
    CHECK ok 33-flash-drawn: drawn: region 63,424-689,892: colours 4096 hash e7469ac6 rows 468 uniform 0 light none blue none
    WAIT ok 36-zoom
    WAIT ok 38-still 460,100,756,700
    WAIT ok 40-still 460,100,756,700
    CHECK ok 41-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 44-zoom
    CHECK ok 45-zoom-min: zoom 1.8286 (at least 1.3)
    CHECK ok 47-flash-drawn: drawn: region 73,481-756,1022: colours 4096 hash 2d878b82 rows 541 uniform 0 light none blue none
    WAIT ok 50-zoom
    WAIT ok 52-still 460,100,756,700
    WAIT ok 54-still 460,100,756,700
    CHECK ok 55-zoom: zoom 1.0000 (want 1.0 within 0.05)
    CHECK FAIL 60-flash-rate: content 40,299-440,597: 3.0 s, flips 16 (5.3/s), changes 0 (0.0/s), reads 19, distinct 1, spacing median 182 p90 191 max 206 ms (wanted 5..100/s)
    CHECK ok 61-plugin: plugin-container 26361: alive (state S, cpu ticks 3054 to 3069)
    STREAM fs-mochi-flash-page-pan.fbs: 667 samples (14.8/s asked 15, read median 2.46 ms max 95.1 ms, mmap stride 8, re-read 40, torn 1), 782 flips, cpu 6.9% of a core, polls 558/s | shown frames while moving: 777 gaps, median 43 ms, p90 78 ms, max 299 ms | shown scroll: 1106 rows over the stream (16 samples with the shift unknown); stale bands 14, uniform bands 42, still rows moved 58; the columns outside 0-756 changed in 46 samples | tracking (finger down, 38 samples): error median -5.0 px, max 75 px; lag median 83.0 ms, max 705 ms |   gesture at 1796084110653: the finger travelled 140 rows, the page 
    CHECK FAIL 57-stream-stale: stale 14 (want at most 0)
    CHECK FAIL 58-stream-uniform: uniform 42 (want at most 0)

### mochi / flash-page-rotate — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&w=300&h=225&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 9 content
    WAIT ok 16-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 17-flash-rate: content 40,119-340,342: 3.0 s, flips 61 (20.3/s), changes 60 (20.0/s), reads 63, distinct 61, spacing median 37 p90 94 max 217 ms (wanted 5..100/s)
    CHECK ok 18-flash-behind: the colour ff0000 in 190 of 192 cells (wanted yes)
    CHECK ok 19-flash-behind: the colour 00ffff in 134 of 192 cells (wanted yes)
    CHECK ok 21-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 23-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 25-line: [jihad-bs] emitGeometry contentSize=1024x1157 win=1024x690 mZoom=1.3333
    WAIT ok 26-settled: the card's scroll 0 0
    CHECK ok 28-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 29-flash-rate: content 118,684-343,982: 3.0 s, flips 63 (21.0/s), changes 63 (21.0/s), reads 65, distinct 64, spacing median 41 p90 62 max 337 ms (wanted 5..100/s)
    CHECK ok 30-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 31-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 33-flash-at: the movie reported down 32,32 for stage 30,30 (within 3)
    CHECK ok 35-flash-at: the movie reported down 371.95,271.95 for stage 370,270 (within 3)
    CHECK ok 36-plugin: plugin-container 31910: alive (state S, cpu ticks 785 to 854)
    WAIT ok 39-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x946 mZoom=0.7500
    WAIT ok 40-settled: the card's scroll 0 0
    CHECK ok 41-flash-rate: content 40,119-340,342: 3.0 s, flips 73 (24.3/s), changes 73 (24.3/s), reads 74, distinct 74, spacing median 37 p90 75 max 106 ms (wanted 5..100/s)
    CHECK ok 42-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 43-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 45-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 47-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 49-launch: load done
    WAIT ok 50-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 52-line: [jihad-bs] emitGeometry contentSize=1024x1121 win=1024x690 mZoom=1.0000
    WAIT ok 53-settled: the card's scroll 0 0
    CHECK ok 55-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 56-flash-rate: content 424,41-649,339: 3.0 s, flips 61 (20.3/s), changes 61 (20.3/s), reads 63, distinct 62, spacing median 40 p90 80 max 258 ms (wanted 5..100/s)
    CHECK ok 57-flash-behind: the colour ff0000 in 147 of 192 cells (wanted yes)
    CHECK ok 58-flash-behind: the colour 00ffff in 141 of 192 cells (wanted yes)
    CHECK ok 60-flash-at: the movie reported down 30.65,30.65 for stage 30,30 (within 3)
    CHECK ok 62-flash-at: the movie reported down 370.6,270.6 for stage 370,270 (within 3)
    CHECK ok 63-plugin: plugin-container 31910: alive (state S, cpu ticks 1885 to 1955)
    WAIT ok 66-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x946 mZoom=0.7500
    WAIT ok 67-settled: the card's scroll 0 0
    CHECK ok 68-flash-rate: content 40,119-340,342: 3.0 s, flips 67 (22.3/s), changes 67 (22.3/s), reads 68, distinct 68, spacing median 39 p90 73 max 131 ms (wanted 5..100/s)
    CHECK ok 69-flash-behind: the colour ff0000 in 135 of 192 cells (wanted yes)
    CHECK ok 70-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 72-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 74-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    CHECK ok 75-plugin: plugin-container 31910: alive (state S, cpu ticks 2582 to 2652)

### mochi / flash-page-stack — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1&fixed=1&tall=40&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s
    WAIT ok 19-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 20-flash-rate: content 40,169-440,467: 3.0 s, flips 61 (20.3/s), changes 60 (20.0/s), reads 62, distinct 61, spacing median 37 p90 107 max 175 ms (wanted 5..100/s)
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
    CHECK ok 66-plugin: plugin-container 6649: alive (state S, cpu ticks 961 to 974)

### mochi / flash-page-verify — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low&tall=80&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at 
    WAIT ok 14-rect sel:embed
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 97 landed on document y 19)
    CHECK ok 16-flash-rate: content 40,599-440,897: 3.0 s, flips 70 (23.3/s), changes 70 (23.3/s), reads 71, distinct 71, spacing median 40 p90 64 max 138 ms (wanted 5..100/s)
    CHECK ok 19-verify-outside: 1 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 21-verify-outside: 7 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 23-verify-outside: 12 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 25-verify-outside: 22 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 27-flash-rate: content 40,299-440,597: 3.0 s, flips 72 (24.0/s), changes 72 (24.0/s), reads 73, distinct 73, spacing median 40 p90 53 max 66 ms (wanted 5..100/s)
    CHECK ok 28-verify-outside: 25 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 29-plugin: plugin-container 12086: alive (state S, cpu ticks 938 to 1009)

### mochi / flash-page-zoom — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&w=300&h=225&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 8 content
    WAIT ok 13-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 14-flash-rate: content 40,119-340,342: 3.0 s, flips 69 (23.0/s), changes 68 (22.7/s), reads 70, distinct 69, spacing median 39 p90 73 max 159 ms (wanted 5..100/s)
    CHECK ok 15-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 16-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 18-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 20-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 22-zoom
    CHECK ok 23-zoom: zoom 1.8948 (want 1.92 within 0.3)
    CHECK ok 25-flash-rate: content 76,155-644,579: 3.0 s, flips 53 (17.7/s), changes 50 (16.7/s), reads 55, distinct 51, spacing median 46 p90 78 max 212 ms (wanted 5..100/s)
    CHECK ok 26-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 27-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 29-flash-at: the movie reported down 30.65,29.35 for stage 30,30 (within 3)
    CHECK ok 31-flash-at: the movie reported down 369.25,269.3 for stage 370,270 (within 3)
    WAIT ok 32-launch: load done
    WAIT ok 33-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 34-zoom-max: zoom 0.7837 (at most 0.9)
    CHECK ok 35-flash-rate: content 31,110-266,285: 3.0 s, flips 49 (16.3/s), changes 49 (16.3/s), reads 50, distinct 50, spacing median 51 p90 95 max 171 ms (wanted 5..100/s)
    CHECK ok 36-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 37-flash-behind: the colour 00ffff in 190 of 192 cells (wanted yes)
    CHECK ok 39-flash-at: the movie reported down 30.65,29.35 for stage 30,30 (within 3)
    CHECK ok 41-flash-at: the movie reported down 369.25,269.3 for stage 370,270 (within 3)
    CHECK ok 42-plugin: plugin-container 16454: alive (state S, cpu ticks 1573 to 1649)

### mochi / flash-sync-video-h264 — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 7 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 21657: alive (state S, cpu ticks 2625 to 2638)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796084760489 1796084762194 1796084763574 1796084766403 1796084767782 1796084770070 1796084771699 1796084774406 1796084775907 1796084778282 1796084779991 1796084782569 1796084784072 1796084786491
    CHECK ok 22-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796084760173.8 ms by the reads' lowest (1796084760183.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1106 reads, 1103 flips | 13 of 13 events paired: the sound 50.8 ms after its picture at the median, from -16.7 to 182.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796084761187.5, 7.9), (1796084761516.8, 12.5), (1796084765045.3, 17.0), (1796084787257.6, 21.6), (1796084788191.3, 29.0)] | without the sink's latency: from -16.7 to 182.4 | {"picture": 1796084762016.2, "sound": 1796084762198.5, "offset": 182.4, "offset_mixed": 182.4} | {"picture": 1796084763461.9, "sound": 1796084763578.2, "offset": 116.3, "offset_mixed": 116.3} | {"picture": 1796084766360.2, "sound": 1796084766410.9, "offset": 50.8, "offset_mixed": 50.8} | {"picture": 1796084767775.4, "
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -16.7 ms against its picture without the sink's latency (-16.7 with it), the median 50.8 (at most 45 early)
    CHECK FAIL 27-av-sync-late-max: the latest sound 182.4 ms after its picture, the median 50.8 (at most 125 late)

### mochi / flash-sync-video-spark — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +8 s, 6 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 25375: alive (state S, cpu ticks 761 to 775)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796084850777 1796084852157 1796084854986 1796084856365 1796084858653 1796084860282 1796084862989 1796084864490 1796084866865 1796084868574 1796084871152 1796084872655 1796084875074
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796084849653.1 ms by the reads' lowest (1796084849655.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 667 reads, 661 flips | 13 of 13 events paired: the sound -2.0 ms after its picture at the median, from -79.7 to 32.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796084849898.2, 5.0), (1796084850708.6, 8.5), (1796084855009.3, 13.7), (1796084864652.1, 9.8), (1796084871008.1, 13.1), (1796084877707.4, 51.0)] | without the sink's latency: from -79.7 to 32.0 | {"picture": 1796084850751.8, "sound": 1796084850783.8, "offset": 32.0, "offset_mixed": 32.0} | {"picture": 1796084852142.9, "sound": 1796084852164.7, "offset": 21.8, "offset_mixed": 21.8} | {"picture": 1796084855004.4, "sound": 1796084854995.6, "offset": -8.8, "offset_mixed": -8.8} | {"picture": 179
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -79.7 ms against its picture without the sink's latency (-79.7 with it), the median -2.0 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 32.0 ms after its picture, the median -2.0 (at most 125 late)

### mochi / flash-text — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=text: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (
    WAIT ok 7-text ready = [ready text ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 9-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 15-text text = [text Hello]
    WAIT ok 17-text text = [text Hello World 123]
    WAIT ok 19-text text = [text Hello World x9]
    CHECK ok 20-card-scroll: the card's scroll y 0 (want 0 within 5); the engine's 0
    CHECK ok 22-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)

### mochi / flash-two-cards — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 6 content frames at +
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,119-440,417: 3.0 s, flips 61 (20.3/s), changes 61 (20.3/s), reads 63, distinct 62, spacing median 39 p90 83 max 219 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 803:S (at most 1)
    CHECK ok 23-flash-rate: content 40,119-440,417: 3.0 s, flips 14 (4.7/s), changes 10 (3.3/s), reads 23, distinct 11, spacing median 105 p90 182 max 271 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,119-440,417: 3.0 s, flips 48 (16.0/s), changes 45 (15.0/s), reads 49, distinct 46, spacing median 49 p90 111 max 193 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 803:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,119-440,417: 3.0 s, flips 49 (16.3/s), changes 49 (16.3/s), reads 50, distinct 50, spacing median 50 p90 103 max 179 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 803:S (at most 1)
    CHECK ok 52-plugin: plugin-container 803: alive (state S, cpu ticks 2301 to 2428)

### mochi / flash-video-controls — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +2 s, load done at +9 s, 9 content 
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=3.208 dropped=13 fps=24.67105263157895]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 2795 rms 610 frames 45056 hz 170 env 1132,1489,2083,2795,2029,2406, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=8.751]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=8.751]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 4286 rms 1058 frames 45056 hz 497 env 4286,3494,3539,3465,3928,2705, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=17.319]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=42.736 dropped=38 fps=24.883359253499222]
    CHECK ok 34-number: vseekms = 560 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 40.542 (wanted 37..46)
    CHECK ok 36-number: vtime = 44.721 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.413 dropped=67 fps=23.923444976076556 566 ms before]
    CHECK ok 38-number: vendtime = 86.413 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 5833: alive (state S, cpu ticks 2416 to 2429)

### mochi / flash-wmode — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm1&bg=00ff00&wmode=window: connected at +2 s, load done at +9 s, 5 content frames at +9 s; the GPU path, frames off the main thre
    WAIT ok 8-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 9-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 11-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 12-launch: load done
    WAIT ok 13-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 14-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 16-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 17-launch: load done
    WAIT ok 18-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 19-flash-behind: the colour 00ff00 in 188 of 192 cells (wanted yes)
    CHECK ok 21-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 22-launch: load done
    WAIT ok 23-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 24-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 26-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 27-launch: load done
    WAIT ok 28-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 29-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)

### mojo / flash-background-card — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +3 s, load done at +11 s, 8 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,114-440,412: 3.0 s, flips 59 (19.7/s), changes 59 (19.7/s), reads 61, distinct 60, spacing median 43 p90 85 max 315 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,114-440,412: 2.0 s, flips 46 (23.0/s), changes 46 (23.0/s), reads 47, distinct 47, spacing median 40 p90 64 max 163 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### mojo / flash-input-cover — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the expre
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 13-line: [jihad-bs] js-console (no source):0:0 page: the movie moved 175 px up for the keyboard, the page at 175
    WAIT ok 14-settled: the card's scroll 0 175
    CHECK ok 16-above-keyboard: m on the screen at 40,373-440,673, above the keyboard
    CHECK ok 18-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)

### mojo / flash-lane — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +8 s, 13 content frames at +8 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,114-440,412: 3.0 s, flips 45 (15.0/s), changes 44 (14.7/s), reads 46, distinct 45, spacing median 68 p90 129 max 152 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,114-440,412: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 68 p90 100 max 202 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,114-440,412: 3.0 s, flips 42 (14.0/s), changes 42 (14.0/s), reads 43, distinct 43, spacing median 65 p90 136 max 150 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 93
    CHECK ok 16-flash-rate: content 40,1-440,275: 3.0 s, flips 44 (14.7/s), changes 42 (14.0/s), reads 44, distinct 43, spacing median 66 p90 128 max 204 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,275: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 45, distinct 1, spacing median 66 p90 114 max 213 ms (wanted 0..4/s)

### mojo / flash-layout — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=percent: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the e
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-flash-at: the movie reported down 201,150.75 for stage 200,150 (within 4)
    WAIT ok 10-launch: load done
    WAIT ok 11-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 13-flash-at: the movie reported down 101,100 for stage 100,100 (within 3)
    CHECK ok 15-flash-at: the movie reported down 301,200 for stage 300,200 (within 3)
    WAIT ok 16-launch: load done
    WAIT ok 17-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 19-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 20-launch: load done
    WAIT ok 21-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 23-settled: the card's scroll 0 1400
    CHECK ok 25-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 26-launch: load done
    WAIT ok 27-rect show
    WAIT ok 29-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)

### mojo / flash-page-pan-control — known

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?nomovie=1&layout=low&tall=80: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (th
    WAIT ok 12-rect m
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 92 landed on document y 19)
    CHECK ok 16-flash-drawn: drawn: region 40,459-440,757: colours 278 hash 7b1227ba rows 298 uniform 0 light none blue 459-636
    CHECK ok 19-flash-drawn: drawn: region 40,249-440,547: colours 278 hash 7b1227ba rows 298 uniform 0 light none blue 249-426
    WAIT ok 21-zoom
    CHECK ok 22-zoom-min: zoom 1.5616 (at least 1.3)
    CHECK ok 24-flash-drawn: drawn: region 62,373-687,839: colours 502 hash 18d668bd rows 466 uniform 0 light none blue 373-651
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
    STREAM fs-mojo-flash-page-pan-control.fbs: 673 samples (14.9/s asked 15, read median 2.23 ms max 87.19 ms, mmap stride 8, re-read 24, torn 2), 343 flips, cpu 9.4% of a core, polls 732/s | shown frames while moving: 329 gaps, median 36 ms, p90 49 ms, max 253 ms | shown scroll: 406 rows over the stream (29 samples with the shift unknown); stale bands 31, uniform bands 99, still rows moved 0; the columns outside 0-756 changed in 59 samples | tracking (finger down, 76 samples): error median -2.0 px, max 113 px; lag median 302.5 ms, max 1158 ms |   gesture at 1796085696329: the finger travelled 140 rows, 
    CHECK FAIL 48-stream-stale: stale 31 (want at most 0)
    CHECK FAIL 49-stream-uniform: uniform 99 (want at most 0)

### mojo / flash-page-pan — known

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low&tall=80&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +
    WAIT ok 20-rect sel:embed
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 92 landed on document y 19)
    CHECK ok 22-flash-rate: content 40,594-440,892: 3.0 s, flips 70 (23.3/s), changes 70 (23.3/s), reads 71, distinct 71, spacing median 40 p90 56 max 154 ms (wanted 5..100/s)
    CHECK ok 25-flash-drawn: drawn: region 40,459-440,757: colours 4096 hash cfb44f2a rows 298 uniform 0 light none blue 646-665
    CHECK ok 28-flash-drawn: drawn: region 40,249-440,547: colours 4096 hash ef53f56b rows 298 uniform 0 light none blue none
    WAIT ok 30-zoom
    CHECK ok 31-zoom-min: zoom 1.5661 (at least 1.3)
    CHECK ok 33-flash-drawn: drawn: region 63,374-689,841: colours 4096 hash a0417638 rows 467 uniform 0 light none blue none
    WAIT ok 36-zoom
    WAIT ok 38-still 460,100,756,700
    WAIT ok 40-still 460,100,756,700
    CHECK ok 41-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 44-zoom
    CHECK ok 45-zoom-min: zoom 1.9692 (at least 1.3)
    CHECK ok 47-flash-drawn: drawn: region 79,462-756,1022: colours 4096 hash 442191d5 rows 560 uniform 0 light none blue 592-629
    WAIT ok 50-zoom
    WAIT ok 52-still 460,100,756,700
    WAIT ok 54-still 460,100,756,700
    CHECK ok 55-zoom: zoom 1.0000 (want 1.0 within 0.05)
    CHECK ok 60-flash-rate: content 40,249-440,547: 3.0 s, flips 73 (24.3/s), changes 73 (24.3/s), reads 74, distinct 74, spacing median 41 p90 55 max 131 ms (wanted 5..100/s)
    CHECK ok 61-plugin: plugin-container 5639: alive (state S, cpu ticks 2784 to 2858)
    STREAM fs-mojo-flash-page-pan.fbs: 667 samples (14.8/s asked 15, read median 2.51 ms max 57.98 ms, mmap stride 8, re-read 48, torn 0), 909 flips, cpu 7.3% of a core, polls 535/s | shown frames while moving: 905 gaps, median 41 ms, p90 69 ms, max 288 ms | shown scroll: 1061 rows over the stream (28 samples with the shift unknown); stale bands 11, uniform bands 68, still rows moved 0; the columns outside 0-756 changed in 59 samples | tracking (finger down, 72 samples): error median -5.0 px, max 112 px; lag median 311.5 ms, max 1067 ms |   gesture at 1796085827691: the finger travelled 140 rows, the pag
    CHECK FAIL 57-stream-stale: stale 11 (want at most 0)
    CHECK FAIL 58-stream-uniform: uniform 68 (want at most 0)

### mojo / flash-page-rotate — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&w=300&h=225&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 8 content 
    WAIT ok 16-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 17-flash-rate: content 40,114-340,337: 3.0 s, flips 67 (22.3/s), changes 66 (22.0/s), reads 68, distinct 67, spacing median 39 p90 80 max 152 ms (wanted 5..100/s)
    CHECK ok 18-flash-behind: the colour ff0000 in 139 of 192 cells (wanted yes)
    CHECK ok 19-flash-behind: the colour 00ffff in 141 of 192 cells (wanted yes)
    CHECK ok 21-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 23-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 25-line: [jihad-bs] emitGeometry contentSize=1024x1139 win=1024x740 mZoom=1.3333
    WAIT ok 26-settled: the card's scroll 0 0
    CHECK ok 28-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 29-flash-rate: content 113,684-338,982: 3.0 s, flips 70 (23.3/s), changes 70 (23.3/s), reads 71, distinct 71, spacing median 40 p90 72 max 161 ms (wanted 5..100/s)
    CHECK ok 30-flash-behind: the colour ff0000 in 142 of 192 cells (wanted yes)
    CHECK ok 31-flash-behind: the colour 00ffff in 157 of 192 cells (wanted yes)
    CHECK ok 33-flash-at: the movie reported down 32,32 for stage 30,30 (within 3)
    CHECK ok 35-flash-at: the movie reported down 371.95,271.95 for stage 370,270 (within 3)
    CHECK ok 36-plugin: plugin-container 11453: alive (state S, cpu ticks 1138 to 1203)
    WAIT ok 39-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x996 mZoom=0.7500
    WAIT ok 40-settled: the card's scroll 0 0
    CHECK ok 41-flash-rate: content 40,114-340,337: 3.0 s, flips 72 (24.0/s), changes 72 (24.0/s), reads 73, distinct 73, spacing median 38 p90 59 max 110 ms (wanted 5..100/s)
    CHECK ok 42-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 43-flash-behind: the colour 00ffff in 192 of 192 cells (wanted yes)
    CHECK ok 45-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 47-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 49-launch: load done
    WAIT ok 50-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 52-line: [jihad-bs] emitGeometry contentSize=1024x1139 win=1024x740 mZoom=1.3333
    WAIT ok 53-settled: the card's scroll 0 0
    CHECK ok 55-probe-has: the probe's answer holds [300x225 win 1024]
    CHECK ok 56-flash-rate: content 429,41-654,339: 3.0 s, flips 61 (20.3/s), changes 61 (20.3/s), reads 63, distinct 62, spacing median 40 p90 73 max 336 ms (wanted 5..100/s)
    CHECK ok 57-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 58-flash-behind: the colour 00ffff in 141 of 192 cells (wanted yes)
    CHECK ok 60-flash-at: the movie reported down 30.65,30.65 for stage 30,30 (within 3)
    CHECK ok 62-flash-at: the movie reported down 370.6,270.6 for stage 370,270 (within 3)
    CHECK ok 63-plugin: plugin-container 11453: alive (state S, cpu ticks 2810 to 2884)
    WAIT ok 66-line: [jihad-bs] emitGeometry contentSize=768x1175 win=768x996 mZoom=0.7500
    WAIT ok 67-settled: the card's scroll 0 0
    CHECK ok 68-flash-rate: content 40,114-340,337: 3.0 s, flips 64 (21.3/s), changes 64 (21.3/s), reads 66, distinct 65, spacing median 38 p90 80 max 309 ms (wanted 5..100/s)
    CHECK ok 69-flash-behind: the colour ff0000 in 136 of 192 cells (wanted yes)
    CHECK ok 70-flash-behind: the colour 00ffff in 141 of 192 cells (wanted yes)
    CHECK ok 72-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 74-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    CHECK ok 75-plugin: plugin-container 11453: alive (state S, cpu ticks 3915 to 3985)

### mojo / flash-page-stack — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1&fixed=1&tall=40&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s,
    WAIT ok 19-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 20-flash-rate: content 40,164-440,462: 3.0 s, flips 60 (20.0/s), changes 60 (20.0/s), reads 62, distinct 61, spacing median 40 p90 104 max 284 ms (wanted 5..100/s)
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
    CHECK ok 66-plugin: plugin-container 18780: alive (state S, cpu ticks 1554 to 1563)

### mojo / flash-page-verify — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low&tall=80&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +
    WAIT ok 14-rect sel:embed
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 92 landed on document y 19)
    CHECK ok 16-flash-rate: content 40,594-440,892: 3.0 s, flips 68 (22.7/s), changes 68 (22.7/s), reads 69, distinct 69, spacing median 41 p90 55 max 127 ms (wanted 5..100/s)
    CHECK ok 19-verify-outside: 4 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 21-verify-outside: 6 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 23-verify-outside: 11 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 25-verify-outside: 23 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 27-flash-rate: content 40,249-440,547: 3.0 s, flips 72 (24.0/s), changes 72 (24.0/s), reads 73, distinct 73, spacing median 40 p90 53 max 66 ms (wanted 5..100/s)
    CHECK ok 28-verify-outside: 33 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 29-plugin: plugin-container 24253: alive (state R, cpu ticks 1439 to 1513)

### mojo / flash-page-zoom — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&w=300&h=225&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 3 content 
    WAIT ok 13-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 14-flash-rate: content 40,114-340,337: 3.0 s, flips 67 (22.3/s), changes 66 (22.0/s), reads 68, distinct 67, spacing median 38 p90 74 max 170 ms (wanted 5..100/s)
    CHECK ok 15-flash-behind: the colour ff0000 in 163 of 192 cells (wanted yes)
    CHECK ok 16-flash-behind: the colour 00ffff in 137 of 192 cells (wanted yes)
    CHECK ok 18-flash-at: the movie reported down 32,30.65 for stage 30,30 (within 3)
    CHECK ok 20-flash-at: the movie reported down 371.95,270.6 for stage 370,270 (within 3)
    WAIT ok 22-zoom
    CHECK ok 23-zoom: zoom 1.9374 (want 1.92 within 0.3)
    CHECK ok 25-flash-rate: content 77,106-659,540: 3.0 s, flips 56 (18.7/s), changes 55 (18.3/s), reads 57, distinct 56, spacing median 43 p90 68 max 201 ms (wanted 5..100/s)
    CHECK ok 26-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 27-flash-behind: the colour 00ffff in 188 of 192 cells (wanted yes)
    CHECK ok 29-flash-at: the movie reported down 29.35,29.35 for stage 30,30 (within 3)
    CHECK ok 31-flash-at: the movie reported down 369.25,269.3 for stage 370,270 (within 3)
    WAIT ok 32-launch: load done
    WAIT ok 33-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 34-zoom-max: zoom 0.7837 (at most 0.9)
    CHECK ok 35-flash-rate: content 31,105-266,280: 3.0 s, flips 61 (20.3/s), changes 57 (19.0/s), reads 62, distinct 58, spacing median 38 p90 86 max 189 ms (wanted 5..100/s)
    CHECK ok 36-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    CHECK ok 37-flash-behind: the colour 00ffff in 134 of 192 cells (wanted yes)
    CHECK ok 39-flash-at: the movie reported down 30.65,29.35 for stage 30,30 (within 3)
    CHECK ok 41-flash-at: the movie reported down 369.25,269.3 for stage 370,270 (within 3)
    CHECK ok 42-plugin: plugin-container 28954: alive (state S, cpu ticks 2248 to 2326)

### mojo / flash-sync-video-h264 — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 5 content frame
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 2041: alive (state S, cpu ticks 2599 to 2617)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796086589407 1796086592237 1796086593616 1796086595903 1796086597533 1796086600240 1796086601741 1796086604116 1796086605824 1796086608403 1796086609905 1796086612324
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796086588257.3 ms by the reads' lowest (1796086588274.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 988 reads, 979 flips | 11 of 11 events paired: the sound 31.9 ms after its picture at the median, from -122.2 to 85.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796086597226.8, 3.0), (1796086606099.6, 6.1), (1796086616277.3, 16.8)] | without the sink's latency: from -122.2 to 85.5 | {"picture": 1796086592179.6, "sound": 1796086592220.4, "offset": 40.8, "offset_mixed": 40.8} | {"picture": 1796086593514.1, "sound": 1796086593599.6, "offset": 85.5, "offset_mixed": 85.5} | {"picture": 1796086595855.2, "sound": 1796086595887.1, "offset": 31.9, "offset_mixed": 31.9} | {"picture": 1796086597506.3, "sound": 1796086597515.8, "offset": 9.5, "offset_mixed": 9
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -122.2 ms against its picture without the sink's latency (-122.2 with it), the median 31.9 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 85.5 ms after its picture, the median 31.9 (at most 125 late)

### mojo / flash-sync-video-spark — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +8 s, 11 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 6014: alive (state S, cpu ticks 775 to 789)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796086680509 1796086683339 1796086684718 1796086687005 1796086688635 1796086691342 1796086692843 1796086695218 1796086696926 1796086699505 1796086701007 1796086703426
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796086679438.0 ms by the reads' lowest (1796086679461.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 631 reads, 624 flips | 11 of 11 events paired: the sound -4.5 ms after its picture at the median, from -17.8 to 3.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796086686365.0, 3.7), (1796086707425.8, 7.7), (1796086707483.2, 41.9)] | without the sink's latency: from -17.8 to 3.4 | {"picture": 1796086683328.3, "sound": 1796086683317.1, "offset": -11.2, "offset_mixed": -11.2} | {"picture": 1796086684700.4, "sound": 1796086684697.4, "offset": -3.0, "offset_mixed": -3.0} | {"picture": 1796086686989.6, "sound": 1796086686985.1, "offset": -4.5, "offset_mixed": -4.5} | {"picture": 1796086688632.1, "sound": 1796086688614.3, "offset": -17.8, "offset_mixed": -
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -17.8 ms against its picture without the sink's latency (-17.8 with it), the median -4.5 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 3.4 ms after its picture, the median -4.5 (at most 125 late)

### mojo / flash-text — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=text: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 7-text ready = [ready text ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 9-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 15-text text = [text Hello]
    WAIT ok 17-text text = [text Hello World 123]
    WAIT ok 19-text text = [text Hello World x9]
    CHECK ok 20-card-scroll: the card's scroll y 0 (want 0 within 5); the engine's 0
    CHECK ok 22-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)

### mojo / flash-two-cards — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 9 content frames at +8
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,114-440,412: 3.0 s, flips 74 (24.7/s), changes 74 (24.7/s), reads 75, distinct 75, spacing median 38 p90 56 max 120 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 13883:R (at most 1)
    CHECK ok 23-flash-rate: content 40,114-440,412: 3.0 s, flips 40 (13.3/s), changes 37 (12.3/s), reads 42, distinct 38, spacing median 59 p90 143 max 367 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,114-440,412: 3.0 s, flips 45 (15.0/s), changes 45 (15.0/s), reads 46, distinct 46, spacing median 54 p90 115 max 160 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 13883:R (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,114-440,412: 3.0 s, flips 46 (15.3/s), changes 45 (15.0/s), reads 47, distinct 46, spacing median 53 p90 95 max 162 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 13883:S (at most 1)
    CHECK ok 52-plugin: plugin-container 13883: alive (state S, cpu ticks 2986 to 3114)

### mojo / flash-video-controls — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +1 s, load done at +8 s, 9 content f
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=2.847 dropped=18 fps=24.8062015503876]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 1583 rms 345 frames 45056 hz 167 env 870,735,1292,1132,1489,1583, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=9.221]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=9.221]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 2089 rms 563 frames 45056 hz 477 env 1815,2060,2020,1956,2089,1331, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=20.584]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=44.747 dropped=48 fps=24.232633279483036]
    CHECK ok 34-number: vseekms = 640 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 40.698 (wanted 37..46)
    CHECK ok 36-number: vtime = 47.777 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.413 dropped=101 fps=24.883359253499222 688 ms before]
    CHECK ok 38-number: vendtime = 86.413 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 18741: alive (state S, cpu ticks 2521 to 2534)

### mojo / flash-wmode — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm1&bg=00ff00&wmode=window: connected at +1 s, load done at +9 s, 12 content frames at +9 s; the GPU path, frames off the main thre
    WAIT ok 8-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 9-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 11-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 12-launch: load done
    WAIT ok 13-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 14-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 16-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 17-launch: load done
    WAIT ok 18-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 19-flash-behind: the colour 00ff00 in 188 of 192 cells (wanted yes)
    CHECK ok 21-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 22-launch: load done
    WAIT ok 23-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 24-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 26-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 27-launch: load done
    WAIT ok 28-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 29-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)

