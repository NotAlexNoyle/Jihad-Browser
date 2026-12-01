# Finger suite report — 2026-11-30T14:49:31

Shells: enyo. Scripts: 1. 114 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | late-spark-a | **pass** | 8 ok, 0 failed | CHECK ok 20-av-sync-late-max: the latest sound 23.5 ms after its picture, the median 1.0 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (98042/897619679) jihad (start) running, process 12592
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (98048/977852418) jihad-mochi (start) running, process 24060
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (98054/326334342) jihad-mojo (start) running, process 28277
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

### enyo / late-spark-a — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +3 s, load done at +10 s, 10 content fr
    WAIT ok 12-rect m
    CHECK ok 14-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 16-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 21-plugin: plugin-container 9905: alive (state S, cpu ticks 774 to 787)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796068212165 1796068213545 1796068216374 1796068217753 1796068220041 1796068221670 1796068224377 1796068225878 1796068228253 1796068229962 1796068232540 1796068234043 1796068236462
    CHECK ok 17-sound-onsets-min: 13 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796068212061.0 ms by the reads' lowest (1796068212061.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 622 reads, 615 flips | 12 of 12 events paired: the sound 1.0 ms after its picture at the median, from -5.5 to 23.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796068216433.1, 3.5), (1796068238474.7, 7.6), (1796068239783.6, 11.1), (1796068240080.5, 16.2)] | without the sink's latency: from -5.5 to 23.5 | {"picture": 1796068213522.0, "sound": 1796068213545.5, "offset": 23.5, "offset_mixed": 23.5} | {"picture": 1796068216378.0, "sound": 1796068216374.7, "offset": -3.4, "offset_mixed": -3.4} | {"picture": 1796068217750.7, "sound": 1796068217754.8, "offset": 4.1, "offset_mixed": 4.1} | {"picture": 1796068220043.2, "sound": 1796068220042.3, "offset": -0.9
    CHECK ok 18-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 19-av-sync-early-max: the earliest sound -5.5 ms against its picture without the sink's latency (-5.5 with it), the median 1.0 (at most 45 early)
    CHECK ok 20-av-sync-late-max: the latest sound 23.5 ms after its picture, the median 1.0 (at most 125 late)

