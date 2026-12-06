# Finger suite report — 2026-12-05T23:39:53

Shells: mochi. Scripts: 1. 121 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | piano-legs-held | **fail** | 10 ok, 1 failed | CHECK FAIL 37-av-sync-picture-wait-max: a tap's first changed picture 58.9 ms after it at the median, 267.0 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (561865/984639458) jihad (start) running, process 19181
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (561871/523412346) jihad-mochi (start) running, process 7229
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (561876/756725086) jihad-mojo (start) running, process 25552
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

### mochi / piano-legs-held — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 29-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 38-plugin: plugin-container 4397: alive (state S, cpu ticks 401 to 419)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796532038337 1796532041685 1796532044982 1796532048374 1796532051460 | tap at 1796532034961 ms: the first sound 3376 ms after it | tap at 1796532038214 ms: the first sound 123 ms after it | tap at 1796532041532 ms: the first sound 153 ms after it | tap at 1796532044844 ms: the first sound 138 ms after it | tap at 1796532048239 ms: the first sound 135 ms after it | tap at 1796532051323 ms: the first sound 137 ms after it
    CHECK ok 31-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 32-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 33-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796532033404.1 ms by the reads' lowest (1796532033425.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 252 reads, 243 flips | 5 of 6 events paired: the sound 61.4 ms after its picture at the median, from 41.1 to 81.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796532039818.8, 3.3), (1796532068010.0, 8.2), (1796532068230.0, 11.8), (1796532068367.7, 16.1), (1796532068417.0, 20.5), (1796532068446.8, 27.0)] | without the sink's latency: from 41.1 to 81.0 | a tap's first changed picture 58.9 ms after it at the median, 267.0 at most | {"tap": 1796532034961.0, "picture_wait": 267.0, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796532038214.0, "picture_wait": 63.6, "sound_wait": 104.6, "offset": 41.1, "offset_mixed": 41.1} | {"tap": 17
    CHECK ok 34-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 35-av-sync-early-max: the earliest sound 41.1 ms against its picture without the sink's latency (41.1 with it), the median 61.4 (at most 45 early)
    CHECK ok 36-av-sync-late-max: the latest sound 81.0 ms after its picture, the median 61.4 (at most 125 late)
    CHECK FAIL 37-av-sync-picture-wait-max: a tap's first changed picture 58.9 ms after it at the median, 267.0 at most (at most 250)

