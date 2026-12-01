# Finger suite report — 2026-11-29T08:10:34

Shells: enyo. Scripts: 1. 141 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 44.0 ms after it at the median, 245.8 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (26636/925242547) jihad (start) running, process 32680
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (26642/313755138) jihad-mochi (start) running, process 32340
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (26647/186570989) jihad-mojo (start) running, process 16801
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
DEVICE ok overall: 2% of /tmp used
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

### enyo / flash-sync-app-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 29079: alive (state S, cpu ticks 356 to 367)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1795957877821 1795957882302 1795957886458 1795957890940 1795957895259 1795957899555 1795957903943 1795957908262 1795957912511 1795957916784 | tap at 1795957877311 ms: the first sound 510 ms after it | tap at 1795957881936 ms: the first sound 366 ms after it | tap at 1795957886110 ms: the first sound 348 ms after it | tap at 1795957890584 ms: the first sound 356 ms after it | tap at 1795957894881 ms: the first sound 378 ms after it | tap at 1795957899198 ms: the first sound 357 ms after it | tap at 1795957903596 ms: the first sound 347 ms after it | tap at 1795957907904 ms: the first sound 358 ms after it | tap at 1795957912147 ms: the first sound 364 ms after it | tap at 1795957916436 ms: the first sound 348 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1795957874905.8 ms by the reads' lowest (1795957875155.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 370 reads, 349 flips | 10 of 10 events paired: the sound 67.0 ms after its picture at the median, from 14.6 to 85.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795957877659.8, 3.4), (1795957880218.0, 7.3), (1795957918688.7, 11.2), (1795957930720.4, 15.0), (1795957930938.8, 26.5)] | without the sink's latency: from 14.6 to 85.1 | a tap's first changed picture 44.0 ms after it at the median, 245.8 at most | {"tap": 1795957877311.0, "picture_wait": 245.8, "sound_wait": 260.4, "offset": 14.6, "offset_mixed": 14.6} | {"tap": 1795957881936.0, "picture_wait": 44.0, "sound_wait": 123.5, "offset": 79.5, "offset_mixed": 79.5} | {"tap": 1795957886110.0, "pictu
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 14.6 ms against its picture without the sink's latency (14.6 with it), the median 67.0 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 85.1 ms after its picture, the median 67.0 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 44.0 ms after it at the median, 245.8 at most (at most 250)

