# Finger suite report — 2026-12-01T15:32:40

Shells: enyo. Scripts: 1. 151 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | gap-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 53.5 ms after it at the median, 129.8 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (187066/167098731) jihad (start) running, process 2445
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (187072/59212359) jihad-mochi (start) running, process 19544
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (187077/936396654) jihad-mojo (start) running, process 27370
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

### enyo / gap-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 31681: alive (state S, cpu ticks 429 to 445)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796157204797 1796157209534 1796157213992 1796157218148 1796157222792 1796157227413 1796157231686 1796157236306 1796157240950 1796157245292 | tap at 1796157204447 ms: the first sound 350 ms after it | tap at 1796157209187 ms: the first sound 347 ms after it | tap at 1796157213645 ms: the first sound 347 ms after it | tap at 1796157217805 ms: the first sound 343 ms after it | tap at 1796157222457 ms: the first sound 335 ms after it | tap at 1796157227037 ms: the first sound 376 ms after it | tap at 1796157231364 ms: the first sound 322 ms after it | tap at 1796157235963 ms: the first sound 343 ms after it | tap at 1796157240621 ms: the first sound 329 ms after it | tap at 1796157244953 ms: the first sound 339 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796157202040.9 ms by the reads' lowest (1796157202280.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 372 reads, 340 flips | 10 of 10 events paired: the sound 51.4 ms after its picture at the median, from -19.1 to 97.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796157204801.3, 3.2), (1796157209414.9, 6.3), (1796157234283.0, 10.1), (1796157234421.8, 6.1), (1796157257361.4, 9.4), (1796157258041.0, 16.7), (1796157258072.9, 25.5)] | without the sink's latency: from -19.1 to 97.4 | a tap's first changed picture 53.5 ms after it at the median, 129.8 at most | {"tap": 1796157204447.0, "picture_wait": 129.8, "sound_wait": 110.7, "offset": -19.1, "offset_mixed": -19.1} | {"tap": 1796157209187.0, "picture_wait": 46.0, "sound_wait": 112.4, "offset": 66.5, "of
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound -19.1 ms against its picture without the sink's latency (-19.1 with it), the median 51.4 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 97.4 ms after its picture, the median 51.4 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 53.5 ms after it at the median, 129.8 at most (at most 250)

