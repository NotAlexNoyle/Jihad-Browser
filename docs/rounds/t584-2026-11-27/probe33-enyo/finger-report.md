# Finger suite report — 2026-12-01T17:00:29

Shells: enyo. Scripts: 1. 143 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | first-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 46.9 ms after it at the median, 98.2 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (192331/137366748) jihad (start) running, process 13185
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (192335/958445858) jihad-mochi (start) running, process 32266
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (192341/25679635) jihad-mojo (start) running, process 6620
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

### enyo / first-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 10191: alive (state R, cpu ticks 450 to 467)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796162471936 1796162476069 1796162480481 1796162484614 1796162488956 1796162493043 1796162497501 1796162501797 1796162506092 1796162510342 | tap at 1796162471531 ms: the first sound 405 ms after it | tap at 1796162475738 ms: the first sound 331 ms after it | tap at 1796162480141 ms: the first sound 340 ms after it | tap at 1796162484277 ms: the first sound 337 ms after it | tap at 1796162488650 ms: the first sound 306 ms after it | tap at 1796162492713 ms: the first sound 330 ms after it | tap at 1796162497160 ms: the first sound 341 ms after it | tap at 1796162501474 ms: the first sound 323 ms after it | tap at 1796162505741 ms: the first sound 351 ms after it | tap at 1796162509988 ms: the first sound 354 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796162468722.4 ms by the reads' lowest (1796162468959.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 363 reads, 341 flips | 10 of 10 events paired: the sound 54.2 ms after its picture at the median, from 17.2 to 76.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796162468982.6, 81.0), (1796162469111.0, 16.7), (1796162469135.2, 7.2), (1796162474032.1, 3.7), (1796162482571.9, 6.9), (1796162485782.0, 3.6), (1796162491173.0, 7.0), (1796162524722.4, 16.7)] | without the sink's latency: from 17.2 to 76.3 | a tap's first changed picture 46.9 ms after it at the median, 98.2 at most | {"tap": 1796162471531.0, "picture_wait": 98.2, "sound_wait": 168.1, "offset": 69.9, "offset_mixed": 69.9} | {"tap": 1796162475738.0, "picture_wait": 81.8, "sound_wait": 99.0, "o
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound 17.2 ms against its picture without the sink's latency (17.2 with it), the median 54.2 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 76.3 ms after its picture, the median 54.2 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 46.9 ms after it at the median, 98.2 at most (at most 250)

