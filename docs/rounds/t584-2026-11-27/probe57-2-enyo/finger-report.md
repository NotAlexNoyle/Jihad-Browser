# Finger suite report — 2026-12-02T02:13:01

Shells: enyo. Scripts: 1. 141 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | focus-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 52.4 ms after it at the median, 122.9 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (225480/593891436) jihad (start) running, process 13429
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (225484/783417806) jihad-mochi (start) running, process 6922
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (225489/378964324) jihad-mojo (start) running, process 1693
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

### enyo / focus-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 10390: alive (state S, cpu ticks 408 to 426)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796195621359 1796195624656 1796195628000 1796195631251 1796195634362 1796195637451 1796195640817 1796195644207 1796195647667 1796195651011 | tap at 1796195620996 ms: the first sound 363 ms after it | tap at 1796195624340 ms: the first sound 316 ms after it | tap at 1796195627638 ms: the first sound 362 ms after it | tap at 1796195630919 ms: the first sound 332 ms after it | tap at 1796195633999 ms: the first sound 363 ms after it | tap at 1796195637122 ms: the first sound 329 ms after it | tap at 1796195640507 ms: the first sound 310 ms after it | tap at 1796195643869 ms: the first sound 338 ms after it | tap at 1796195647292 ms: the first sound 375 ms after it | tap at 1796195650657 ms: the first sound 354 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796195619337.1 ms by the reads' lowest (1796195619577.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 372 reads, 339 flips | 10 of 10 events paired: the sound 54.0 ms after its picture at the median, from 0.2 to 91.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796195622094.6, 4.8), (1796195625143.4, 8.2), (1796195674880.3, 12.0), (1796195675156.9, 19.4), (1796195675369.3, 25.7)] | without the sink's latency: from 0.2 to 91.0 | a tap's first changed picture 52.4 ms after it at the median, 122.9 at most | {"tap": 1796195620996.0, "picture_wait": 122.9, "sound_wait": 123.2, "offset": 0.2, "offset_mixed": 0.2} | {"tap": 1796195624340.0, "picture_wait": 51.7, "sound_wait": 84.1, "offset": 32.4, "offset_mixed": 32.4} | {"tap": 1796195627638.0, "picture_wa
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound 0.2 ms against its picture without the sink's latency (0.2 with it), the median 54.0 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 91.0 ms after its picture, the median 54.0 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 52.4 ms after it at the median, 122.9 at most (at most 250)

