# Finger suite report — 2026-12-05T20:01:22

Shells: mochi. Scripts: 1. 140 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | legs-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 47.2 ms after it at the median, 87.0 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (548771/559012662) jihad (start) running, process 14302
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (548777/697703475) jihad-mochi (start) running, process 28090
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (548784/662890290) jihad-mojo (start) running, process 20184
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

### mochi / legs-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +10 s, 10 content frames at +10 s; the GPU path, frames 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 24926: alive (state S, cpu ticks 446 to 461)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796518923180 1796518926477 1796518929728 1796518932979 1796518936276 1796518939527 1796518942847 1796518946168 1796518949442 1796518952739 | tap at 1796518922838 ms: the first sound 342 ms after it | tap at 1796518926171 ms: the first sound 306 ms after it | tap at 1796518929411 ms: the first sound 317 ms after it | tap at 1796518932664 ms: the first sound 315 ms after it | tap at 1796518935930 ms: the first sound 346 ms after it | tap at 1796518939192 ms: the first sound 335 ms after it | tap at 1796518942480 ms: the first sound 367 ms after it | tap at 1796518945800 ms: the first sound 368 ms after it | tap at 1796518949107 ms: the first sound 335 ms after it | tap at 1796518952407 ms: the first sound 332 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796518921181.2 ms by the reads' lowest (1796518921425.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 343 reads, 329 flips | 10 of 10 events paired: the sound 47.5 ms after its picture at the median, from 11.1 to 91.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796518923935.9, 6.8), (1796518926496.8, 9.9), (1796518935688.4, 14.0), (1796518938198.5, 10.3), (1796518946309.0, 13.4), (1796518950436.7, 10.0), (1796518960069.6, 13.1), (1796518976996.2, 17.4)] | without the sink's latency: from 11.1 to 91.9 | a tap's first changed picture 47.2 ms after it at the median, 87.0 at most | {"tap": 1796518922838.0, "picture_wait": 87.0, "sound_wait": 98.1, "offset": 11.1, "offset_mixed": 11.1} | {"tap": 1796518926171.0, "picture_wait": 47.4, "sound_wait": 70.6, 
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound 11.1 ms against its picture without the sink's latency (11.1 with it), the median 47.5 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 91.9 ms after its picture, the median 47.5 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 47.2 ms after it at the median, 87.0 at most (at most 250)

