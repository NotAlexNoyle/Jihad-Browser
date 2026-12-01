# Finger suite report — 2026-12-01T01:57:34

Shells: enyo. Scripts: 1. 119 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | cap120-flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 36-av-sync-late-max: the latest sound 137.6 ms after its picture, the median 84.7 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (138133/541327913) jihad (start) running, process 6423
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (138138/707706282) jihad-mochi (start) running, process 27288
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (138142/809186134) jihad-mojo (start) running, process 31221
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

### enyo / cap120-flash-sync-app-piano — fail

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 29-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 38-plugin: plugin-container 3231: alive (state S, cpu ticks 379 to 392)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796108304805 1796108309801 1796108314445 1796108319044 1796108323802 | tap at 1796108299255 ms: the first sound 5550 ms after it | tap at 1796108304655 ms: the first sound 150 ms after it | tap at 1796108309626 ms: the first sound 175 ms after it | tap at 1796108314237 ms: the first sound 208 ms after it | tap at 1796108318908 ms: the first sound 136 ms after it | tap at 1796108323649 ms: the first sound 153 ms after it
    CHECK ok 31-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 32-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 33-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796108296659.6 ms by the reads' lowest (1796108296676.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 270 reads, 252 flips | 5 of 6 events paired: the sound 84.7 ms after its picture at the median, from 69.4 to 137.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796108302340.9, 3.6), (1796108331670.3, 18.2), (1796108331698.7, 23.4)] | without the sink's latency: from 69.4 to 137.6 | a tap's first changed picture 55.0 ms after it at the median, 89.8 at most | {"tap": 1796108299255.0, "picture_wait": 89.8, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796108304655.0, "picture_wait": 56.4, "sound_wait": 133.5, "offset": 77.1, "offset_mixed": 77.1} | {"tap": 1796108309626.0, "picture_wait": 55.9, "sound_wait": 159.1, "offset": 103.2,
    CHECK ok 34-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 35-av-sync-early-max: the earliest sound 69.4 ms against its picture without the sink's latency (69.4 with it), the median 84.7 (at most 45 early)
    CHECK FAIL 36-av-sync-late-max: the latest sound 137.6 ms after its picture, the median 84.7 (at most 125 late)
    CHECK ok 37-av-sync-picture-wait-max: a tap's first changed picture 55.0 ms after it at the median, 89.8 at most (at most 250)

