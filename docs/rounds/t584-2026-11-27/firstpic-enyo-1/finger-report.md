# Finger suite report — 2026-11-30T15:03:38

Shells: enyo. Scripts: 1. 100 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | first-key | **pass** | 7 ok, 0 failed | CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 45.1 ms after it at the median, 166.4 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (98874/768652555) jihad (start) running, process 25673
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (98881/918273145) jihad-mochi (start) running, process 19617
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (98887/554188255) jihad-mojo (start) running, process 3082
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

### enyo / first-key — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +3 s, load done at +10 s, 11 content frames at +10 s; the GPU path, frames o
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 24-plugin: plugin-container 23195: alive (state S, cpu ticks 216 to 227)
    SOUND sound: 14.0 s, peak 19660: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 3 | onsets at ms: 1796069061583 1796069066553 1796069071429 | tap at 1796069061226 ms: the first sound 357 ms after it | tap at 1796069066202 ms: the first sound 351 ms after it | tap at 1796069071100 ms: the first sound 329 ms after it
    CHECK ok 21-sound-onsets-min: 3 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796069058100.4 ms by the reads' lowest (1796069058332.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 3 sounds, 116 reads, 108 flips | 3 of 3 events paired: the sound 55.6 ms after its picture at the median, from -40.6 to 79.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796069058356.0, 79.0), (1796069058808.1, 3.8), (1796069071948.7, 7.8)] | without the sink's latency: from -40.6 to 79.0 | a tap's first changed picture 45.1 ms after it at the median, 166.4 at most | {"tap": 1796069061226.0, "picture_wait": 166.4, "sound_wait": 125.8, "offset": -40.6, "offset_mixed": -40.6} | {"tap": 1796069066202.0, "picture_wait": 41.9, "sound_wait": 120.9, "offset": 79.0, "offset_mixed": 79.0} | {"tap": 1796069071100.0, "picture_wait": 45.1, "sound_wait": 100.8, "offset": 55
    CHECK ok 22-av-sync-events-min: 3 of 3 events with a sound and a picture (at least 3)
    CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 45.1 ms after it at the median, 166.4 at most (at most 250)

