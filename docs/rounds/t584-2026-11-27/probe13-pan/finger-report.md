# Finger suite report — 2026-12-01T00:29:06

Shells: mochi. Scripts: 1. 165 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | flash-page-pan | **known** | 20 ok, 2 failed | the open defect T-567, T-567: CHECK FAIL 57-stream-stale: stale 20 (want at most 0) / CHECK FAIL 58-stream-uniform: uniform 90 (want at most 0) | cavekit-flash.md R11 |

## The device at the end

```
DEVICE ok job-enyo: (132870/29805525) jihad (start) running, process 21321
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (132875/835327006) jihad-mochi (start) running, process 28715
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (132881/658046412) jihad-mojo (start) running, process 15435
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

### mochi / flash-page-pan — known

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low&tall=80&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at 
    WAIT ok 20-rect sel:embed
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 97 landed on document y 19)
    CHECK ok 22-flash-rate: content 40,599-440,897: 3.0 s, flips 72 (24.0/s), changes 72 (24.0/s), reads 73, distinct 73, spacing median 40 p90 51 max 106 ms (wanted 5..100/s)
    CHECK ok 25-flash-drawn: drawn: region 40,461-440,759: colours 4096 hash e5b3cb94 rows 298 uniform 0 light none blue none
    CHECK ok 28-flash-drawn: drawn: region 40,299-440,597: colours 4096 hash 7bac24f3 rows 298 uniform 0 light none blue 306-323
    WAIT ok 30-zoom
    CHECK ok 31-zoom-min: zoom 1.5616 (at least 1.3)
    CHECK ok 33-flash-drawn: drawn: region 62,423-687,889: colours 4096 hash 2e36d14a rows 466 uniform 0 light none blue 513-543
    WAIT ok 36-zoom
    WAIT ok 38-still 460,100,756,700
    WAIT ok 40-still 460,100,756,700
    CHECK ok 41-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 44-zoom
    CHECK ok 45-zoom-min: zoom 1.8286 (at least 1.3)
    CHECK ok 47-flash-drawn: drawn: region 73,481-756,1022: colours 4096 hash 06dbf535 rows 541 uniform 0 light none blue 729-760
    WAIT ok 50-zoom
    WAIT ok 52-still 460,100,756,700
    WAIT ok 54-still 460,100,756,700
    CHECK ok 55-zoom: zoom 1.0000 (want 1.0 within 0.05)
    CHECK ok 60-flash-rate: content 40,299-440,597: 3.0 s, flips 72 (24.0/s), changes 72 (24.0/s), reads 73, distinct 73, spacing median 40 p90 53 max 120 ms (wanted 5..100/s)
    CHECK ok 61-plugin: plugin-container 24753: alive (state S, cpu ticks 2195 to 2268)
    STREAM fs-mochi-flash-page-pan.fbs: 669 samples (14.9/s asked 15, read median 2.49 ms max 69.68 ms, mmap stride 8, re-read 53, torn 0), 864 flips, cpu 7.2% of a core, polls 533/s | shown frames while moving: 857 gaps, median 41 ms, p90 64 ms, max 289 ms | shown scroll: 970 rows over the stream (40 samples with the shift unknown); stale bands 20, uniform bands 90, still rows moved 40; the columns outside 0-756 changed in 72 samples | tracking (finger down, 78 samples): error median -2.0 px, max 75 px; lag median 319.5 ms, max 1014 ms |   gesture at 1796102995872: the finger travelled 140 rows, the pag
    CHECK FAIL 57-stream-stale: stale 20 (want at most 0)
    CHECK FAIL 58-stream-uniform: uniform 90 (want at most 0)

