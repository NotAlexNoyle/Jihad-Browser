# Finger suite report — 2026-12-01T22:39:19

Shells: enyo. Scripts: 1. 147 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | legs-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 46-av-sync-late-max: the latest sound 167.7 ms after its picture, the median 43.9 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (212663/392895697) jihad (start) running, process 2132
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (212669/493112141) jihad-mochi (start) running, process 20968
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (212674/494748436) jihad-mojo (start) running, process 27367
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

### enyo / legs-keys — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 30927: alive (state S, cpu ticks 469 to 484)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796182803776 1796182808211 1796182813018 1796182817592 1796182822213 1796182826834 1796182831965 1796182836958 1796182842089 1796182847174 | tap at 1796182803276 ms: the first sound 500 ms after it | tap at 1796182807847 ms: the first sound 364 ms after it | tap at 1796182812694 ms: the first sound 324 ms after it | tap at 1796182817262 ms: the first sound 330 ms after it | tap at 1796182821884 ms: the first sound 329 ms after it | tap at 1796182826518 ms: the first sound 316 ms after it | tap at 1796182831617 ms: the first sound 348 ms after it | tap at 1796182836651 ms: the first sound 307 ms after it | tap at 1796182841724 ms: the first sound 365 ms after it | tap at 1796182846833 ms: the first sound 341 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796182800456.9 ms by the reads' lowest (1796182800688.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 375 reads, 340 flips | 10 of 10 events paired: the sound 43.9 ms after its picture at the median, from 22.4 to 167.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796182800711.4, 77.7), (1796182801006.0, 18.0), (1796182807824.3, 3.2), (1796182856263.0, 8.1), (1796182856452.2, 12.0), (1796182856483.0, 19.6)] | without the sink's latency: from 22.4 to 167.7 | a tap's first changed picture 55.8 ms after it at the median, 110.7 at most | {"tap": 1796182803276.0, "picture_wait": 101.9, "sound_wait": 269.6, "offset": 167.7, "offset_mixed": 167.7} | {"tap": 1796182807847.0, "picture_wait": 110.7, "sound_wait": 133.1, "offset": 22.4, "offset_mixed": 22.4} | {
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound 22.4 ms against its picture without the sink's latency (22.4 with it), the median 43.9 (at most 45 early)
    CHECK FAIL 46-av-sync-late-max: the latest sound 167.7 ms after its picture, the median 43.9 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 55.8 ms after it at the median, 110.7 at most (at most 250)

