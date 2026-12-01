# Finger suite report — 2026-12-01T02:06:10

Shells: enyo. Scripts: 1. 143 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | cap80-flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 44.5 ms after it at the median, 145.8 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (138671/408676401) jihad (start) running, process 994
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (138676/837743363) jihad-mochi (start) running, process 27288
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (138681/710626474) jihad-mojo (start) running, process 31221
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

### enyo / cap80-flash-sync-app-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 29939: alive (state S, cpu ticks 411 to 427)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796108816827 1796108821448 1796108826347 1796108830782 1796108835403 1796108840256 1796108845225 1796108850055 1796108854792 1796108859807 | tap at 1796108816482 ms: the first sound 345 ms after it | tap at 1796108821113 ms: the first sound 335 ms after it | tap at 1796108825967 ms: the first sound 380 ms after it | tap at 1796108830431 ms: the first sound 351 ms after it | tap at 1796108835093 ms: the first sound 310 ms after it | tap at 1796108839921 ms: the first sound 335 ms after it | tap at 1796108844849 ms: the first sound 376 ms after it | tap at 1796108849723 ms: the first sound 332 ms after it | tap at 1796108854476 ms: the first sound 316 ms after it | tap at 1796108859485 ms: the first sound 322 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796108813218.3 ms by the reads' lowest (1796108813458.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 365 reads, 348 flips | 10 of 10 events paired: the sound 48.6 ms after its picture at the median, from -40.4 to 99.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796108813481.8, 79.2), (1796108814055.1, 32.5), (1796108814085.3, 3.6), (1796108867612.0, 7.3), (1796108869026.5, 10.7), (1796108869054.8, 15.7), (1796108869245.1, 20.3)] | without the sink's latency: from -40.4 to 99.5 | a tap's first changed picture 44.5 ms after it at the median, 145.8 at most | {"tap": 1796108816482.0, "picture_wait": 145.8, "sound_wait": 105.4, "offset": -40.4, "offset_mixed": -40.4} | {"tap": 1796108821113.0, "picture_wait": 65.2, "sound_wait": 96.8, "offset": 31.6, "o
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound -40.4 ms against its picture without the sink's latency (-40.4 with it), the median 48.6 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 99.5 ms after its picture, the median 48.6 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 44.5 ms after it at the median, 145.8 at most (at most 250)

