# Finger suite report — 2026-11-29T08:18:00

Shells: enyo. Scripts: 1. 138 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 42.0 ms after it at the median, 92.0 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (27083/461215942) jihad (start) running, process 17658
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (27087/696190755) jihad-mochi (start) running, process 32340
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (27092/38968086) jihad-mojo (start) running, process 16801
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 13912: alive (state S, cpu ticks 367 to 378)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1795958325109 1795958329683 1795958334165 1795958338785 1795958343313 1795958348004 1795958352625 1795958357083 1795958361402 1795958365674 | tap at 1795958324746 ms: the first sound 363 ms after it | tap at 1795958329344 ms: the first sound 339 ms after it | tap at 1795958333758 ms: the first sound 407 ms after it | tap at 1795958338448 ms: the first sound 337 ms after it | tap at 1795958342971 ms: the first sound 342 ms after it | tap at 1795958347644 ms: the first sound 360 ms after it | tap at 1795958352287 ms: the first sound 338 ms after it | tap at 1795958356735 ms: the first sound 348 ms after it | tap at 1795958361027 ms: the first sound 375 ms after it | tap at 1795958365314 ms: the first sound 360 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1795958321697.0 ms by the reads' lowest (1795958321939.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 372 reads, 352 flips | 10 of 10 events paired: the sound 60.2 ms after its picture at the median, from 28.8 to 121.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795958321962.5, 78.0), (1795958322325.3, 14.2), (1795958322452.6, 10.7), (1795958334622.3, 3.2), (1795958377505.6, 11.0), (1795958377723.0, 19.5)] | without the sink's latency: from 28.8 to 121.1 | a tap's first changed picture 42.0 ms after it at the median, 92.0 at most | {"tap": 1795958324746.0, "picture_wait": 92.0, "sound_wait": 120.8, "offset": 28.8, "offset_mixed": 28.8} | {"tap": 1795958329344.0, "picture_wait": 41.3, "sound_wait": 98.8, "offset": 57.5, "offset_mixed": 57.5} | {"tap"
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 28.8 ms against its picture without the sink's latency (28.8 with it), the median 60.2 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 121.1 ms after its picture, the median 60.2 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 42.0 ms after it at the median, 92.0 at most (at most 250)

