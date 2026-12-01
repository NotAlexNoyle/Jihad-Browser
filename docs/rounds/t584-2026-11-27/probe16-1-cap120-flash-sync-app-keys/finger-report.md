# Finger suite report — 2026-12-01T02:03:44

Shells: enyo. Scripts: 1. 145 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | cap120-flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 46-av-sync-late-max: the latest sound 142.1 ms after its picture, the median 58.2 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (138528/734648726) jihad (start) running, process 26393
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (138532/882443243) jihad-mochi (start) running, process 27288
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (138538/205666353) jihad-mojo (start) running, process 31221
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

### enyo / cap120-flash-sync-app-keys — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 23123: alive (state S, cpu ticks 435 to 448)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796108673177 1796108677751 1796108682535 1796108687341 1796108691892 1796108696699 1796108701854 1796108706381 1796108711025 1796108715902 | tap at 1796108672707 ms: the first sound 470 ms after it | tap at 1796108677371 ms: the first sound 380 ms after it | tap at 1796108682238 ms: the first sound 297 ms after it | tap at 1796108687016 ms: the first sound 325 ms after it | tap at 1796108691555 ms: the first sound 337 ms after it | tap at 1796108696358 ms: the first sound 341 ms after it | tap at 1796108701533 ms: the first sound 321 ms after it | tap at 1796108706072 ms: the first sound 309 ms after it | tap at 1796108710681 ms: the first sound 344 ms after it | tap at 1796108715555 ms: the first sound 347 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796108669498.1 ms by the reads' lowest (1796108669735.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 364 reads, 347 flips | 10 of 10 events paired: the sound 58.2 ms after its picture at the median, from 20.8 to 142.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796108669759.0, 80.9), (1796108670425.4, 28.1), (1796108670458.6, 15.9), (1796108675944.2, 3.4), (1796108725304.4, 6.8), (1796108725525.2, 20.5)] | without the sink's latency: from 20.8 to 142.1 | a tap's first changed picture 42.8 ms after it at the median, 91.8 at most | {"tap": 1796108672707.0, "picture_wait": 91.8, "sound_wait": 233.8, "offset": 142.1, "offset_mixed": 142.1} | {"tap": 1796108677371.0, "picture_wait": 55.1, "sound_wait": 143.4, "offset": 88.4, "offset_mixed": 88.4} | {"ta
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound 20.8 ms against its picture without the sink's latency (20.8 with it), the median 58.2 (at most 45 early)
    CHECK FAIL 46-av-sync-late-max: the latest sound 142.1 ms after its picture, the median 58.2 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 42.8 ms after it at the median, 91.8 at most (at most 250)

