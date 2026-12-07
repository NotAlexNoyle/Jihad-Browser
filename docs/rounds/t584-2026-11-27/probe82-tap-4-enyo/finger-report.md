# Finger suite report — 2026-12-06T04:23:55

Shells: enyo. Scripts: 1. 137 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | legs-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 42.1 ms after it at the median, 100.9 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (578924/404993191) jihad (start) running, process 1032
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (578928/833853783) jihad-mochi (start) running, process 19492
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (578934/54645931) jihad-mojo (start) running, process 26714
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

### enyo / legs-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 5 content frames at +9 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 30149: alive (state S, cpu ticks 447 to 462)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796549075792 1796549079113 1796549082294 1796549085568 1796549088819 1796549092092 1796549095367 1796549098640 1796549101938 1796549105235 | tap at 1796549075455 ms: the first sound 337 ms after it | tap at 1796549078769 ms: the first sound 344 ms after it | tap at 1796549081978 ms: the first sound 316 ms after it | tap at 1796549085252 ms: the first sound 316 ms after it | tap at 1796549088492 ms: the first sound 327 ms after it | tap at 1796549091749 ms: the first sound 343 ms after it | tap at 1796549095017 ms: the first sound 350 ms after it | tap at 1796549098309 ms: the first sound 331 ms after it | tap at 1796549101593 ms: the first sound 345 ms after it | tap at 1796549104870 ms: the first sound 365 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796549073867.4 ms by the reads' lowest (1796549074109.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 362 reads, 348 flips | 10 of 10 events paired: the sound 61.2 ms after its picture at the median, from -6.4 to 91.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796549076133.0, 3.8), (1796549076622.7, 8.3), (1796549079183.5, 11.3), (1796549087883.6, 14.5), (1796549100404.9, 11.4), (1796549122717.1, 14.5), (1796549129685.2, 20.0), (1796549129905.4, 31.4)] | without the sink's latency: from -6.4 to 91.9 | a tap's first changed picture 42.1 ms after it at the median, 100.9 at most | {"tap": 1796549075455.0, "picture_wait": 100.9, "sound_wait": 94.5, "offset": -6.4, "offset_mixed": -6.4} | {"tap": 1796549078769.0, "picture_wait": 40.8, "sound_wait": 110.
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound -6.4 ms against its picture without the sink's latency (-6.4 with it), the median 61.2 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 91.9 ms after its picture, the median 61.2 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 42.1 ms after it at the median, 100.9 at most (at most 250)

