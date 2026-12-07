# Finger suite report — 2026-12-06T06:55:51

Shells: mojo. Scripts: 1. 176 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | legs-keys-pretap30 | **fail** | 10 ok, 1 failed | CHECK FAIL 50-av-sync-early-max: the earliest sound -66.4 ms against its picture without the sink's latency (-66.4 with it), the median 61.7 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (588078/168892158) jihad (start) running, process 7405
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (588083/405072603) jihad-mochi (start) running, process 18960
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (588088/133944305) jihad-mojo (start) running, process 24054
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
DEVICE ok overall: 9% of /tmp used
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

### mojo / legs-keys-pretap30 — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +11 s, 8 content frames at +11 s; the GPU path, frames of
    WAIT ok 20-rect m
    WAIT ok 21-still m
    CHECK ok 44-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 53-plugin: plugin-container 32721: alive (state S, cpu ticks 502 to 518)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796558228077 1796558231506 1796558234942 1796558238402 1796558241955 1796558245507 1796558249013 1796558252566 1796558256165 1796558259787 | tap at 1796558227690 ms: the first sound 387 ms after it | tap at 1796558231140 ms: the first sound 366 ms after it | tap at 1796558234599 ms: the first sound 343 ms after it | tap at 1796558238043 ms: the first sound 359 ms after it | tap at 1796558241614 ms: the first sound 341 ms after it | tap at 1796558245151 ms: the first sound 356 ms after it | tap at 1796558248673 ms: the first sound 340 ms after it | tap at 1796558252244 ms: the first sound 322 ms after it | tap at 1796558255811 ms: the first sound 354 ms after it | tap at 1796558259453 ms: the first sound 334 ms after it
    CHECK ok 46-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 47-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 48-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796558225898.3 ms by the reads' lowest (1796558226141.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 376 reads, 303 flips | 10 of 10 events paired: the sound 61.7 ms after its picture at the median, from -66.4 to 85.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796558228163.5, 4.5), (1796558228653.8, 7.8), (1796558232623.7, 10.9), (1796558281714.0, 15.9), (1796558281901.3, 19.8), (1796558281931.7, 26.9)] | without the sink's latency: from -66.4 to 85.3 | a tap's first changed picture 53.6 ms after it at the median, 209.6 at most | {"tap": 1796558227690.0, "picture_wait": 209.6, "sound_wait": 143.2, "offset": -66.4, "offset_mixed": -66.4} | {"tap": 1796558231140.0, "picture_wait": 46.5, "sound_wait": 131.8, "offset": 85.3, "offset_mixed": 85.3} | {"
    CHECK ok 49-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 50-av-sync-early-max: the earliest sound -66.4 ms against its picture without the sink's latency (-66.4 with it), the median 61.7 (at most 45 early)
    CHECK ok 51-av-sync-late-max: the latest sound 85.3 ms after its picture, the median 61.7 (at most 125 late)
    CHECK ok 52-av-sync-picture-wait-max: a tap's first changed picture 53.6 ms after it at the median, 209.6 at most (at most 250)

