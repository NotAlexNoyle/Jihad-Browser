# Finger suite report — 2026-11-30T16:57:19

Shells: mochi. Scripts: 1. 98 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | first-key-rects | **pass** | 7 ok, 0 failed | CHECK ok 24-av-sync-picture-wait-max: a tap's first changed picture 45.0 ms after it at the median, 89.0 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (105698/517946936) jihad (start) running, process 17226
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (105703/251135825) jihad-mochi (start) running, process 2883
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (105707/628546342) jihad-mojo (start) running, process 13090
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

### mochi / first-key-rects — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off
    WAIT ok 12-rect m
    WAIT ok 13-still m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 25-plugin: plugin-container 32670: alive (state S, cpu ticks 187 to 198)
    SOUND sound: 14.0 s, peak 19660: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 3 | onsets at ms: 1796075882809 1796075886780 1796075890820 | tap at 1796075882465 ms: the first sound 344 ms after it | tap at 1796075886451 ms: the first sound 329 ms after it | tap at 1796075890454 ms: the first sound 366 ms after it
    CHECK ok 22-sound-onsets-min: 3 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796075880293.1 ms by the reads' lowest (1796075880537.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 3 sounds, 96 reads, 85 flips | 3 of 3 events paired: the sound 47.0 ms after its picture at the median, from 11.0 to 87.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796075883049.1, 5.0), (1796075886094.1, 8.2), (1796075894307.6, 12.9)] | without the sink's latency: from 11.0 to 87.9 | a tap's first changed picture 45.0 ms after it at the median, 89.0 at most | {"tap": 1796075882465.0, "picture_wait": 89.0, "sound_wait": 100.0, "offset": 11.0, "offset_mixed": 11.0} | {"tap": 1796075886451.0, "picture_wait": 45.0, "sound_wait": 92.0, "offset": 47.0, "offset_mixed": 47.0} | {"tap": 1796075890454.0, "picture_wait": 42.4, "sound_wait": 130.3, "offset": 87.9, "offs
    CHECK ok 23-av-sync-events-min: 3 of 3 events with a sound and a picture (at least 3)
    CHECK ok 24-av-sync-picture-wait-max: a tap's first changed picture 45.0 ms after it at the median, 89.0 at most (at most 250)

