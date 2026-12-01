# Finger suite report — 2026-11-29T00:50:44

Shells: enyo. Scripts: 1. 170 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 44-av-sync-late-max: the latest sound 380.9 ms after its picture, the median 66.8 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (00259/288893879) jihad (start) running, process 10351
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (00269/34334174) jihad-mochi (start) running, process 3737
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (00281/596760837) jihad-mojo (start) running, process 3745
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
DEVICE ok overall: 1% of /tmp used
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

### enyo / flash-sync-app-keys — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +12 s, 8 content frames at +12 s; the GPU path, frames of
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 5797: alive (state S, cpu ticks 398 to 410)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1795931495877 1795931499313 1795931502843 1795931507046 1795931510761 1795931514847 1795931518841 1795931523207 1795931527711 1795931531844 | tap at 1795931495164 ms: the first sound 713 ms after it | tap at 1795931498948 ms: the first sound 365 ms after it | tap at 1795931502489 ms: the first sound 354 ms after it | tap at 1795931506719 ms: the first sound 327 ms after it | tap at 1795931510375 ms: the first sound 386 ms after it | tap at 1795931514480 ms: the first sound 367 ms after it | tap at 1795931518481 ms: the first sound 360 ms after it | tap at 1795931522856 ms: the first sound 351 ms after it | tap at 1795931527216 ms: the first sound 495 ms after it | tap at 1795931531517 ms: the first sound 327 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1795931491799.0 ms by the reads' lowest (1795931492041.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 390 reads, 342 flips | 10 of 10 events paired: the sound 66.8 ms after its picture at the median, from 38.7 to 380.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795931492064.9, 79.8), (1795931493105.8, 17.2), (1795931493156.4, 10.0), (1795931493317.5, 3.4), (1795931505807.8, 7.2), (1795931508807.3, 3.5), (1795931547338.6, 7.3), (1795931547827.2, 21.7)] | without the sink's latency: from 38.7 to 380.9 | a tap's first changed picture 53.8 ms after it at the median, 218.1 at most | {"tap": 1795931495164.0, "picture_wait": 89.8, "sound_wait": 470.7, "offset": 380.9, "offset_mixed": 380.9} | {"tap": 1795931498948.0, "picture_wait": 53.7, "sound_wait": 12
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 38.7 ms against its picture without the sink's latency (38.7 with it), the median 66.8 (at most 45 early)
    CHECK FAIL 44-av-sync-late-max: the latest sound 380.9 ms after its picture, the median 66.8 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 53.8 ms after it at the median, 218.1 at most (at most 250)

