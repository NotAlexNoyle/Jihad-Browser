# Finger suite report — 2026-11-30T16:14:20

Shells: enyo. Scripts: 1. 108 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | late-spark-rects | **pass** | 8 ok, 0 failed | CHECK ok 21-av-sync-late-max: the latest sound 6.9 ms after its picture, the median -4.7 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (103127/109768322) jihad (start) running, process 22127
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (103131/389679730) jihad-mochi (start) running, process 9861
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (103137/56818543) jihad-mojo (start) running, process 10922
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

### enyo / late-spark-rects — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +9 s, 6 content fram
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 17-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 22-plugin: plugin-container 19446: alive (state S, cpu ticks 751 to 764)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796073297776 1796073300605 1796073301985 1796073304272 1796073305901 1796073308608 1796073310110 1796073312484 1796073314193 1796073316772 1796073318274 1796073320693
    CHECK ok 18-sound-onsets-min: 12 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796073297004.0 ms by the reads' lowest (1796073297027.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 607 reads, 599 flips | 11 of 11 events paired: the sound -4.7 ms after its picture at the median, from -27.7 to 6.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796073304937.6, 3.4), (1796073324688.8, 6.6), (1796073324718.7, 11.8)] | without the sink's latency: from -27.7 to 6.9 | {"picture": 1796073300611.2, "sound": 1796073300583.5, "offset": -27.7, "offset_mixed": -27.7} | {"picture": 1796073301968.5, "sound": 1796073301963.8, "offset": -4.7, "offset_mixed": -4.7} | {"picture": 1796073304248.3, "sound": 1796073304251.1, "offset": 2.9, "offset_mixed": 2.9} | {"picture": 1796073305878.6, "sound": 1796073305878.9, "offset": 0.3, "offset_mixed": 0.3}
    CHECK ok 19-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 20-av-sync-early-max: the earliest sound -27.7 ms against its picture without the sink's latency (-27.7 with it), the median -4.7 (at most 45 early)
    CHECK ok 21-av-sync-late-max: the latest sound 6.9 ms after its picture, the median -4.7 (at most 125 late)

