# Finger suite report — 2026-11-30T16:54:00

Shells: mochi. Scripts: 1. 97 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | first-key-rects | **pass** | 7 ok, 0 failed | CHECK ok 24-av-sync-picture-wait-max: a tap's first changed picture 56.3 ms after it at the median, 240.3 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (105496/468277345) jihad (start) running, process 17226
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (105501/530606382) jihad-mochi (start) running, process 23215
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (105506/988201343) jihad-mojo (start) running, process 13090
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

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off
    WAIT ok 12-rect m
    WAIT ok 13-still m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 25-plugin: plugin-container 20771: alive (state S, cpu ticks 185 to 196)
    SOUND sound: 14.0 s, peak 19660: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 3 | onsets at ms: 1796075678896 1796075682658 1796075686350 | tap at 1796075678562 ms: the first sound 334 ms after it | tap at 1796075682314 ms: the first sound 344 ms after it | tap at 1796075685966 ms: the first sound 384 ms after it
    CHECK ok 22-sound-onsets-min: 3 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796075676844.2 ms by the reads' lowest (1796075677087.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.5 ms; 3 sounds, 100 reads, 86 flips | 3 of 3 events paired: the sound 54.6 ms after its picture at the median, from -148.8 to 96.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796075679600.0, 6.9), (1796075682158.1, 10.1), (1796075690699.3, 14.0)] | without the sink's latency: from -148.8 to 96.7 | a tap's first changed picture 56.3 ms after it at the median, 240.3 at most | {"tap": 1796075678562.0, "picture_wait": 240.3, "sound_wait": 91.5, "offset": -148.8, "offset_mixed": -148.8} | {"tap": 1796075682314.0, "picture_wait": 56.3, "sound_wait": 110.9, "offset": 54.6, "offset_mixed": 54.6} | {"tap": 1796075685966.0, "picture_wait": 54.4, "sound_wait": 151.0, "offset":
    CHECK ok 23-av-sync-events-min: 3 of 3 events with a sound and a picture (at least 3)
    CHECK ok 24-av-sync-picture-wait-max: a tap's first changed picture 56.3 ms after it at the median, 240.3 at most (at most 250)

