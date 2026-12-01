# Finger suite report — 2026-11-30T14:45:45

Shells: enyo. Scripts: 1. 114 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | late-h264-a | **fail** | 6 ok, 2 failed | CHECK FAIL 19-av-sync-early-max: the earliest sound -78.7 ms against its picture without the sink's latency (-78.7 with it), the median 52.0 (at most 45 early) / CHECK FAIL 20-av-sync-late-max: the latest sound 163.5 ms after its picture, the median 52.0 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (97816/882037056) jihad (start) running, process 32700
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (97823/146029647) jihad-mochi (start) running, process 24060
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (97828/157788461) jihad-mojo (start) running, process 28277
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

### enyo / late-h264-a — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +9 s, 9 content frame
    WAIT ok 12-rect m
    CHECK ok 14-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 16-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 21-plugin: plugin-container 30213: alive (state S, cpu ticks 2452 to 2464)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796067985330 1796067986709 1796067989538 1796067990918 1796067993205 1796067994834 1796067997541 1796067999043 1796068001417 1796068003126 1796068005705 1796068007207 1796068009626
    CHECK ok 17-sound-onsets-min: 13 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796067984026.9 ms by the reads' lowest (1796067984052.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 976 reads, 970 flips | 12 of 12 events paired: the sound 52.0 ms after its picture at the median, from -78.7 to 163.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796067986197.7, 3.6), (1796068002680.0, 6.9), (1796068011892.5, 17.2), (1796068012054.3, 26.8)] | without the sink's latency: from -78.7 to 163.5 | {"picture": 1796067986765.1, "sound": 1796067986686.4, "offset": -78.7, "offset_mixed": -78.7} | {"picture": 1796067989504.0, "sound": 1796067989515.1, "offset": 11.1, "offset_mixed": 11.1} | {"picture": 1796067990807.6, "sound": 1796067990894.4, "offset": 86.8, "offset_mixed": 86.8} | {"picture": 1796067993015.8, "sound": 1796067993179.3, "offs
    CHECK ok 18-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK FAIL 19-av-sync-early-max: the earliest sound -78.7 ms against its picture without the sink's latency (-78.7 with it), the median 52.0 (at most 45 early)
    CHECK FAIL 20-av-sync-late-max: the latest sound 163.5 ms after its picture, the median 52.0 (at most 125 late)

