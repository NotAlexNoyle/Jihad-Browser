# Finger suite report — 2026-12-05T23:50:42

Shells: enyo. Scripts: 1. 122 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | piano-legs-held | **pass** | 11 ok, 0 failed | CHECK ok 37-av-sync-picture-wait-max: a tap's first changed picture 67.1 ms after it at the median, 94.7 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (562513/575588370) jihad (start) running, process 7045
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (562519/371661703) jihad-mochi (start) running, process 538
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (562525/807029701) jihad-mojo (start) running, process 19944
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

### enyo / piano-legs-held — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 29-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 38-plugin: plugin-container 4254: alive (state S, cpu ticks 393 to 408)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796532685874 1796532689338 1796532692774 1796532696096 1796532699460 | tap at 1796532682397 ms: the first sound 3477 ms after it | tap at 1796532685706 ms: the first sound 168 ms after it | tap at 1796532689164 ms: the first sound 174 ms after it | tap at 1796532692617 ms: the first sound 157 ms after it | tap at 1796532695925 ms: the first sound 171 ms after it | tap at 1796532699284 ms: the first sound 176 ms after it
    CHECK ok 31-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 32-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 33-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796532680900.6 ms by the reads' lowest (1796532680928.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 279 reads, 243 flips | 5 of 6 events paired: the sound 78.7 ms after its picture at the median, from 63.2 to 101.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796532690033.0, 4.1), (1796532715832.8, 9.4), (1796532715862.9, 16.2), (1796532715940.9, 24.6)] | without the sink's latency: from 63.2 to 101.0 | a tap's first changed picture 67.1 ms after it at the median, 94.7 at most | {"tap": 1796532682397.0, "picture_wait": 94.7, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796532685706.0, "picture_wait": 79.1, "sound_wait": 142.2, "offset": 63.2, "offset_mixed": 63.2} | {"tap": 1796532689164.0, "picture_wait": 70.4, "sound_wait":
    CHECK ok 34-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 35-av-sync-early-max: the earliest sound 63.2 ms against its picture without the sink's latency (63.2 with it), the median 78.7 (at most 45 early)
    CHECK ok 36-av-sync-late-max: the latest sound 101.0 ms after its picture, the median 78.7 (at most 125 late)
    CHECK ok 37-av-sync-picture-wait-max: a tap's first changed picture 67.1 ms after it at the median, 94.7 at most (at most 250)

