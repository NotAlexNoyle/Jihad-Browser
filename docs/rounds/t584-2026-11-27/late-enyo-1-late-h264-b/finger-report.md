# Finger suite report — 2026-11-30T14:47:40

Shells: enyo. Scripts: 1. 109 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | late-h264-b | **fail** | 7 ok, 1 failed | CHECK FAIL 19-av-sync-early-max: the earliest sound -68.0 ms against its picture without the sink's latency (-68.0 with it), the median 40.0 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (97930/170727405) jihad (start) running, process 6391
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (97934/543417922) jihad-mochi (start) running, process 24060
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (97939/479363847) jihad-mojo (start) running, process 28277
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

### enyo / late-h264-b — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 7 content frame
    WAIT ok 12-rect m
    CHECK ok 14-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 16-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 21-plugin: plugin-container 3925: alive (state S, cpu ticks 2541 to 2555)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796068097848 1796068099227 1796068102056 1796068103436 1796068105723 1796068107352 1796068110059 1796068111561 1796068113936 1796068115644 1796068118223 1796068119725 1796068122144
    CHECK ok 17-sound-onsets-min: 13 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796068097443.2 ms by the reads' lowest (1796068097469.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 953 reads, 948 flips | 11 of 11 events paired: the sound 40.0 ms after its picture at the median, from -68.0 to 88.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796068099640.4, 4.3), (1796068125486.4, 40.0)] | without the sink's latency: from -68.0 to 88.4 | {"picture": 1796068102100.7, "sound": 1796068102032.7, "offset": -68.0, "offset_mixed": -68.0} | {"picture": 1796068103403.4, "sound": 1796068103411.4, "offset": 8.0, "offset_mixed": 8.0} | {"picture": 1796068105610.4, "sound": 1796068105698.9, "offset": 88.4, "offset_mixed": 88.4} | {"picture": 1796068107290.4, "sound": 1796068107330.9, "offset": 40.5, "offset_mixed": 40.5}
    CHECK ok 18-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK FAIL 19-av-sync-early-max: the earliest sound -68.0 ms against its picture without the sink's latency (-68.0 with it), the median 40.0 (at most 45 early)
    CHECK ok 20-av-sync-late-max: the latest sound 88.4 ms after its picture, the median 40.0 (at most 125 late)

