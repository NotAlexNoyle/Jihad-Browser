# Finger suite report — 2026-11-30T15:44:21

Shells: enyo. Scripts: 1. 116 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | grp-app-h264 | **pass** | 8 ok, 0 failed | CHECK ok 19-av-sync-late-max: the latest sound 89.5 ms after its picture, the median 53.9 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (101336/810900078) jihad (start) running, process 26963
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (101342/666666002) jihad-mochi (start) running, process 19617
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (101347/576668224) jihad-mojo (start) running, process 32052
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

### enyo / grp-app-h264 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 6 content frame
    WAIT ok 11-rect m
    CHECK ok 13-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 15-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 20-plugin: plugin-container 24575: alive (state S, cpu ticks 2479 to 2492)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796071499704 1796071501084 1796071503913 1796071505292 1796071507580 1796071509209 1796071511916 1796071513417 1796071515792 1796071517501 1796071520079 1796071521582 1796071524001
    CHECK ok 16-sound-onsets-min: 13 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796071499353.1 ms by the reads' lowest (1796071499353.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 762 reads, 756 flips | 11 of 11 events paired: the sound 53.9 ms after its picture at the median, from -5.2 to 89.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796071501225.7, 4.0), (1796071507265.0, 8.4), (1796071510297.4, 4.2), (1796071517718.9, 8.7), (1796071523386.4, 5.0), (1796071526415.4, 8.5), (1796071527080.7, 13.7), (1796071527374.4, 18.0)] | without the sink's latency: from -5.2 to 89.5 | {"picture": 1796071503840.3, "sound": 1796071503918.0, "offset": 77.7, "offset_mixed": 77.7} | {"picture": 1796071505268.5, "sound": 1796071505297.2, "offset": 28.7, "offset_mixed": 28.7} | {"picture": 1796071507515.5, "sound": 1796071507586.2, "offset": 
    CHECK ok 17-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 18-av-sync-early-max: the earliest sound -5.2 ms against its picture without the sink's latency (-5.2 with it), the median 53.9 (at most 45 early)
    CHECK ok 19-av-sync-late-max: the latest sound 89.5 ms after its picture, the median 53.9 (at most 125 late)

