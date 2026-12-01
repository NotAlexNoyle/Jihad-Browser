# Finger suite report — 2026-11-30T16:18:04

Shells: enyo. Scripts: 1. 114 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | late-h264-rects | **fail** | 7 ok, 1 failed | CHECK FAIL 21-av-sync-late-max: the latest sound 130.2 ms after its picture, the median 46.6 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (103360/49578204) jihad (start) running, process 2083
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (103364/637686944) jihad-mochi (start) running, process 9861
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (103368/597439388) jihad-mojo (start) running, process 10922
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

### enyo / late-h264-rects — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +9 s, 7 content frame
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 17-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 22-plugin: plugin-container 31928: alive (state S, cpu ticks 2593 to 2605)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1796073527292 1796073528671 1796073530959 1796073532588 1796073535295 1796073536796 1796073539171 1796073540880 1796073543458 1796073544961 1796073547380
    CHECK ok 18-sound-onsets-min: 11 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796073524783.2 ms by the reads' lowest (1796073524800.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 915 reads, 913 flips | 9 of 9 events paired: the sound 46.6 ms after its picture at the median, from 13.6 to 130.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796073527574.7, 3.1), (1796073552665.4, 11.6), (1796073552824.6, 38.1)] | without the sink's latency: from 13.6 to 130.2 | {"picture": 1796073530930.8, "sound": 1796073530944.4, "offset": 13.6, "offset_mixed": 13.6} | {"picture": 1796073532548.8, "sound": 1796073532573.6, "offset": 24.8, "offset_mixed": 24.8} | {"picture": 1796073535247.5, "sound": 1796073535281.6, "offset": 34.1, "offset_mixed": 34.1} | {"picture": 1796073536718.3, "sound": 1796073536782.0, "offset": 63.8, "offset_mixed": 63.
    CHECK ok 19-av-sync-events-min: 9 of 9 events with a sound and a picture (at least 8)
    CHECK ok 20-av-sync-early-max: the earliest sound 13.6 ms against its picture without the sink's latency (13.6 with it), the median 46.6 (at most 45 early)
    CHECK FAIL 21-av-sync-late-max: the latest sound 130.2 ms after its picture, the median 46.6 (at most 125 late)

