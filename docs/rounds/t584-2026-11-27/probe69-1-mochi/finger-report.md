# Finger suite report — 2026-12-05T15:07:40

Shells: mochi. Scripts: 1. 119 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | h264-legs | **pass** | 10 ok, 0 failed | CHECK ok 29-av-sync-late-max: the latest sound 81.9 ms after its picture, the median 51.0 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (531129/887978153) jihad (start) running, process 32356
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (531134/634850745) jihad-mochi (start) running, process 5747
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (531141/739551485) jihad-mojo (start) running, process 1771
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

### mochi / h264-legs — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 9 content fram
    WAIT ok 19-rect m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 23-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 30-plugin: plugin-container 3364: alive (state S, cpu ticks 2201 to 2222)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796501300008 1796501301713 1796501303116 1796501305945 1796501307324 1796501309612 1796501311241 1796501313948 1796501315449 1796501317824 1796501319533 1796501322111 1796501323614 1796501326033
    CHECK ok 24-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 25-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796501299463.4 ms by the reads' lowest (1796501299481.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 749 reads, 744 flips | 12 of 12 events paired: the sound 51.0 ms after its picture at the median, from 18.4 to 81.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796501300848.1, 4.3), (1796501302441.9, 10.0), (1796501307017.6, 6.6), (1796501312060.2, 10.7), (1796501327129.0, 14.6), (1796501327463.1, 19.7), (1796501327502.4, 35.7)] | without the sink's latency: from 18.4 to 81.9 | {"picture": 1796501303024.0, "sound": 1796501303105.9, "offset": 81.9, "offset_mixed": 81.9} | {"picture": 1796501305887.0, "sound": 1796501305934.0, "offset": 47.1, "offset_mixed": 47.1} | {"picture": 1796501307243.1, "sound": 1796501307313.3, "offset": 70.1, "offset_mixed":
    CHECK ok 27-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 28-av-sync-early-max: the earliest sound 18.4 ms against its picture without the sink's latency (18.4 with it), the median 51.0 (at most 45 early)
    CHECK ok 29-av-sync-late-max: the latest sound 81.9 ms after its picture, the median 51.0 (at most 125 late)

