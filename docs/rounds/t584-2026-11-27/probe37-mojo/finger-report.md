# Finger suite report — 2026-12-01T17:43:52

Shells: mojo. Scripts: 1. 146 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | first-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 45-av-sync-early-max: the earliest sound -96.7 ms against its picture without the sink's latency (-96.7 with it), the median 54.3 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (194934/638575428) jihad (start) running, process 26830
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (194940/946269205) jihad-mochi (start) running, process 5126
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (194946/451254093) jihad-mojo (start) running, process 15951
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
DEVICE ok overall: 5% of /tmp used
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

### mojo / first-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 12890: alive (state S, cpu ticks 430 to 448)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796165076119 1796165080996 1796165086104 1796165091282 1796165096553 1796165101801 1796165106747 1796165111715 1796165116638 1796165122095 | tap at 1796165075745 ms: the first sound 374 ms after it | tap at 1796165080646 ms: the first sound 350 ms after it | tap at 1796165085759 ms: the first sound 345 ms after it | tap at 1796165090974 ms: the first sound 308 ms after it | tap at 1796165096230 ms: the first sound 323 ms after it | tap at 1796165101432 ms: the first sound 369 ms after it | tap at 1796165106366 ms: the first sound 381 ms after it | tap at 1796165111351 ms: the first sound 364 ms after it | tap at 1796165116304 ms: the first sound 334 ms after it | tap at 1796165121756 ms: the first sound 339 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796165072528.4 ms by the reads' lowest (1796165072759.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 360 reads, 339 flips | 10 of 10 events paired: the sound 54.3 ms after its picture at the median, from -96.7 to 87.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796165072782.8, 82.4), (1796165073360.2, 34.3), (1796165073411.1, 14.0), (1796165073556.5, 4.7), (1796165128333.9, 8.0), (1796165128524.0, 12.3), (1796165128553.7, 18.8)] | without the sink's latency: from -96.7 to 87.4 | a tap's first changed picture 53.8 ms after it at the median, 247.8 at most | {"tap": 1796165075745.0, "picture_wait": 133.2, "sound_wait": 143.7, "offset": 10.5, "offset_mixed": 10.5} | {"tap": 1796165080646.0, "picture_wait": 61.4, "sound_wait": 121.2, "offset": 59.7, "of
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 45-av-sync-early-max: the earliest sound -96.7 ms against its picture without the sink's latency (-96.7 with it), the median 54.3 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 87.4 ms after its picture, the median 54.3 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 53.8 ms after it at the median, 247.8 at most (at most 250)

