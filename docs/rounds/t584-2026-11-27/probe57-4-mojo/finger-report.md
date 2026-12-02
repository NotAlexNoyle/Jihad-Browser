# Finger suite report — 2026-12-02T02:17:48

Shells: mojo. Scripts: 1. 142 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | focus-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 45-av-sync-early-max: the earliest sound -101.5 ms against its picture without the sink's latency (-101.5 with it), the median 60.1 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (225767/774136270) jihad (start) running, process 13429
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (225773/482039529) jihad-mochi (start) running, process 19827
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (225778/358201008) jihad-mojo (start) running, process 26627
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

### mojo / focus-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +9 s, 12 content frames at +9 s; the GPU path, frames off
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 23368: alive (state S, cpu ticks 419 to 437)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796195910500 1796195913820 1796195917094 1796195920415 1796195923735 1796195926893 1796195930214 1796195933580 1796195936971 1796195940338 | tap at 1796195910152 ms: the first sound 348 ms after it | tap at 1796195913481 ms: the first sound 339 ms after it | tap at 1796195916739 ms: the first sound 355 ms after it | tap at 1796195920078 ms: the first sound 337 ms after it | tap at 1796195923410 ms: the first sound 325 ms after it | tap at 1796195926540 ms: the first sound 353 ms after it | tap at 1796195929869 ms: the first sound 345 ms after it | tap at 1796195933227 ms: the first sound 353 ms after it | tap at 1796195936620 ms: the first sound 351 ms after it | tap at 1796195939973 ms: the first sound 365 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796195908501.3 ms by the reads' lowest (1796195908745.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 364 reads, 333 flips | 10 of 10 events paired: the sound 60.1 ms after its picture at the median, from -101.5 to 79.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796195911255.8, 8.1), (1796195919856.5, 12.1), (1796195964317.4, 18.6), (1796195964506.8, 22.2), (1796195964538.7, 30.9)] | without the sink's latency: from -101.5 to 79.6 | a tap's first changed picture 53.3 ms after it at the median, 205.6 at most | {"tap": 1796195910152.0, "picture_wait": 205.6, "sound_wait": 104.1, "offset": -101.5, "offset_mixed": -101.5} | {"tap": 1796195913481.0, "picture_wait": 50.3, "sound_wait": 105.5, "offset": 55.2, "offset_mixed": 55.2} | {"tap": 1796195916739.
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 45-av-sync-early-max: the earliest sound -101.5 ms against its picture without the sink's latency (-101.5 with it), the median 60.1 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 79.6 ms after its picture, the median 60.1 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 53.3 ms after it at the median, 205.6 at most (at most 250)

