# Finger suite report — 2026-12-01T13:34:31

Shells: enyo. Scripts: 1. 116 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | gap-spark | **pass** | 8 ok, 0 failed | CHECK ok 21-av-sync-late-max: the latest sound 22.0 ms after its picture, the median -2.8 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (179943/707338777) jihad (start) running, process 11327
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (179949/563433591) jihad-mochi (start) running, process 30079
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (179954/757929441) jihad-mojo (start) running, process 5308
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

### enyo / gap-spark — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +9 s, 11 content fra
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 17-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 22-plugin: plugin-container 8834: alive (state S, cpu ticks 801 to 816)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796150111556 1796150114385 1796150115764 1796150118051 1796150119681 1796150122388 1796150123889 1796150126264 1796150127973 1796150130551 1796150132053 1796150134473
    CHECK ok 18-sound-onsets-min: 12 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796150110210.9 ms by the reads' lowest (1796150110235.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 658 reads, 652 flips | 12 of 12 events paired: the sound -2.8 ms after its picture at the median, from -7.4 to 22.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796150113308.1, 4.1), (1796150131049.9, 8.4), (1796150133415.9, 3.9), (1796150138177.2, 9.5), (1796150138206.8, 15.9), (1796150138240.0, 25.8)] | without the sink's latency: from -7.4 to 22.0 | {"picture": 1796150111511.1, "sound": 1796150111533.1, "offset": 22.0, "offset_mixed": 22.0} | {"picture": 1796150114370.9, "sound": 1796150114364.8, "offset": -6.1, "offset_mixed": -6.1} | {"picture": 1796150115740.9, "sound": 1796150115745.4, "offset": 4.5, "offset_mixed": 4.5} | {"picture": 17961501
    CHECK ok 19-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 20-av-sync-early-max: the earliest sound -7.4 ms against its picture without the sink's latency (-7.4 with it), the median -2.8 (at most 45 early)
    CHECK ok 21-av-sync-late-max: the latest sound 22.0 ms after its picture, the median -2.8 (at most 125 late)

