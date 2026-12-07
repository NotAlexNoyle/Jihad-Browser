# Finger suite report — 2026-12-06T02:14:45

Shells: enyo. Scripts: 1. 154 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | legs-keys-pretap | **pass** | 11 ok, 0 failed | CHECK ok 51-av-sync-picture-wait-max: a tap's first changed picture 42.2 ms after it at the median, 66.3 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (571192/828581651) jihad (start) running, process 32554
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (571197/852171873) jihad-mochi (start) running, process 18487
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (571202/377255576) jihad-mojo (start) running, process 25455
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

### enyo / legs-keys-pretap — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +3 s, load done at +10 s, 11 content frames at +10 s; the GPU path, frames o
    WAIT ok 19-rect m
    WAIT ok 20-still m
    CHECK ok 43-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 52-plugin: plugin-container 28816: alive (state S, cpu ticks 457 to 472)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796541332628 1796541335717 1796541338967 1796541342218 1796541345330 1796541348604 1796541351924 1796541355245 1796541358565 1796541361862 | tap at 1796541332311 ms: the first sound 317 ms after it | tap at 1796541335386 ms: the first sound 331 ms after it | tap at 1796541338646 ms: the first sound 321 ms after it | tap at 1796541341907 ms: the first sound 311 ms after it | tap at 1796541344992 ms: the first sound 338 ms after it | tap at 1796541348256 ms: the first sound 348 ms after it | tap at 1796541351575 ms: the first sound 349 ms after it | tap at 1796541354890 ms: the first sound 355 ms after it | tap at 1796541358248 ms: the first sound 317 ms after it | tap at 1796541361569 ms: the first sound 293 ms after it
    CHECK ok 45-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 46-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 47-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796541330646.5 ms by the reads' lowest (1796541330892.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 362 reads, 347 flips | 10 of 10 events paired: the sound 48.8 ms after its picture at the median, from 5.7 to 78.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796541332911.8, 3.5), (1796541333402.2, 9.2), (1796541342008.8, 12.7), (1796541386463.7, 16.2), (1796541386652.0, 22.2), (1796541386682.9, 29.9)] | without the sink's latency: from 5.7 to 78.6 | a tap's first changed picture 42.2 ms after it at the median, 66.3 at most | {"tap": 1796541332311.0, "picture_wait": 66.3, "sound_wait": 72.0, "offset": 5.7, "offset_mixed": 5.7} | {"tap": 1796541335386.0, "picture_wait": 44.0, "sound_wait": 95.9, "offset": 51.9, "offset_mixed": 51.9} | {"tap": 179654
    CHECK ok 48-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 49-av-sync-early-max: the earliest sound 5.7 ms against its picture without the sink's latency (5.7 with it), the median 48.8 (at most 45 early)
    CHECK ok 50-av-sync-late-max: the latest sound 78.6 ms after its picture, the median 48.8 (at most 125 late)
    CHECK ok 51-av-sync-picture-wait-max: a tap's first changed picture 42.2 ms after it at the median, 66.3 at most (at most 250)

