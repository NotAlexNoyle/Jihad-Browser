# Finger suite report — 2026-12-01T00:27:33

Shells: enyo. Scripts: 1. 92 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | piano-first-up-off | **fail** | 4 ok, 2 failed | CHECK FAIL 21-sound-onsets-min: 2 sounds begin (at least 3) / CHECK FAIL 22-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (132704/776978594) jihad (start) running, process 21321
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (132710/8465111) jihad-mochi (start) running, process 11406
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (132714/723429111) jihad-mojo (start) running, process 15435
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

### enyo / piano-first-up-off — fail

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 23-plugin: plugin-container 18829: alive (state S, cpu ticks 246 to 259)
    SOUND sound: 14.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 2 | onsets at ms: 1796102898393 1796102902558 | tap at 1796102893827 ms: the first sound 4566 ms after it | tap at 1796102898238 ms: the first sound 155 ms after it | tap at 1796102902351 ms: the first sound 207 ms after it
    CHECK FAIL 21-sound-onsets-min: 2 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796102891647.8 ms by the reads' lowest (1796102891668.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 2 sounds, 127 reads, 119 flips | 2 of 3 events paired: the sound 105.4 ms after its picture at the median, from 71.2 to 139.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796102897189.8, 4.5), (1796102905411.0, 15.5), (1796102905598.8, 19.1), (1796102905650.0, 23.8), (1796102905680.8, 31.4)] | without the sink's latency: from 71.2 to 139.6 | a tap's first changed picture 66.2 ms after it at the median, 86.0 at most | {"tap": 1796102893827.0, "picture_wait": 86.0, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796102898238.0, "picture_wait": 66.2, "sound_wait": 137.3, "offset": 71.2, "offset_mixed": 71.2} | {"tap": 1796102902351.0, "picture
    CHECK FAIL 22-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3)

