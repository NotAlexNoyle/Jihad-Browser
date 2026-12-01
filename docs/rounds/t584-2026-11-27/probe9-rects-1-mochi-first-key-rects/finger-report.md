# Finger suite report — 2026-11-30T16:37:31

Shells: mochi. Scripts: 1. 106 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | first-key-rects | **fail** | 4 ok, 3 failed | CHECK FAIL 22-sound-onsets-min: 2 sounds begin (at least 3) / CHECK FAIL 23-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3) / CHECK FAIL 24-av-sync-picture-wait-max: a tap's first changed picture 60.2 ms after it at the median, 395.4 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (104515/984893980) jihad (start) running, process 2438
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (104520/941428795) jihad-mochi (start) running, process 8502
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (104526/976497682) jihad-mojo (start) running, process 13355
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

### mochi / first-key-rects — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames of
    WAIT ok 12-rect m
    WAIT ok 13-still m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 25-plugin: plugin-container 5851: alive (state S, cpu ticks 220 to 231)
    SOUND sound: 14.0 s, peak 19660: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 2 | onsets at ms: 1796074699917 1796074705165 | tap at 1796074699526 ms: the first sound 391 ms after it | tap at 1796074704798 ms: the first sound 367 ms after it | tap at 1796074710296 ms: no sound begins after it
    CHECK FAIL 22-sound-onsets-min: 2 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796074696278.9 ms by the reads' lowest (1796074696517.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 2 sounds, 98 reads, 86 flips | 2 of 3 events paired: the sound -75.1 ms after its picture at the median, from -242.1 to 91.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796074696540.2, 79.7), (1796074697147.3, 23.7), (1796074697205.8, 9.7), (1796074702076.0, 3.9)] | without the sink's latency: from -242.1 to 91.9 | a tap's first changed picture 60.2 ms after it at the median, 395.4 at most | {"tap": 1796074699526.0, "picture_wait": 395.4, "sound_wait": 153.3, "offset": -242.1, "offset_mixed": -242.1} | {"tap": 1796074704798.0, "picture_wait": 39.9, "sound_wait": 131.9, "offset": 91.9, "offset_mixed": 91.9} | {"tap": 1796074710296.0, "picture_wait": 60.2, "soun
    CHECK FAIL 23-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3)
    CHECK FAIL 24-av-sync-picture-wait-max: a tap's first changed picture 60.2 ms after it at the median, 395.4 at most (at most 250)

