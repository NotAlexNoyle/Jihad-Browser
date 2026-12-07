# Finger suite report — 2026-12-06T10:48:11

Shells: mojo. Scripts: 1. 142 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | legs-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 43.6 ms after it at the median, 116.3 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (601987/197910501) jihad (start) running, process 7242
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (601991/678889612) jihad-mochi (start) running, process 14213
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (601996/239855981) jihad-mojo (start) running, process 16748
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

### mojo / legs-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +10 s, 8 content frames at +10 s; the GPU path, frames of
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 11755: alive (state S, cpu ticks 421 to 434)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796572136262 1796572139490 1796572142717 1796572145991 1796572149242 1796572152516 1796572155836 1796572159203 1796572162361 1796572165751 | tap at 1796572135898 ms: the first sound 364 ms after it | tap at 1796572139156 ms: the first sound 334 ms after it | tap at 1796572142370 ms: the first sound 347 ms after it | tap at 1796572145663 ms: the first sound 328 ms after it | tap at 1796572148929 ms: the first sound 313 ms after it | tap at 1796572152190 ms: the first sound 326 ms after it | tap at 1796572155506 ms: the first sound 330 ms after it | tap at 1796572158841 ms: the first sound 362 ms after it | tap at 1796572162032 ms: the first sound 329 ms after it | tap at 1796572165393 ms: the first sound 358 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796572134283.3 ms by the reads' lowest (1796572134524.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 357 reads, 341 flips | 10 of 10 events paired: the sound 58.0 ms after its picture at the median, from 6.0 to 85.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796572136549.0, 5.3), (1796572138939.5, 9.7), (1796572141662.1, 13.0), (1796572190101.1, 16.6), (1796572190289.0, 22.3), (1796572190321.7, 31.8)] | without the sink's latency: from 6.0 to 85.5 | a tap's first changed picture 43.6 ms after it at the median, 116.3 at most | {"tap": 1796572135898.0, "picture_wait": 116.3, "sound_wait": 122.3, "offset": 6.0, "offset_mixed": 6.0} | {"tap": 1796572139156.0, "picture_wait": 44.5, "sound_wait": 101.6, "offset": 57.1, "offset_mixed": 57.1} | {"tap": 17
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound 6.0 ms against its picture without the sink's latency (6.0 with it), the median 58.0 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 85.5 ms after its picture, the median 58.0 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 43.6 ms after it at the median, 116.3 at most (at most 250)

