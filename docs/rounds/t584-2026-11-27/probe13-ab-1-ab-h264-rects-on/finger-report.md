# Finger suite report — 2026-12-01T00:37:43

Shells: enyo. Scripts: 1. 109 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | ab-h264-rects-on | **fail** | 7 ok, 1 failed | CHECK FAIL 20-av-sync-early-max: the earliest sound -58.5 ms against its picture without the sink's latency (-58.5 with it), the median 27.1 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (133331/703594622) jihad (start) running, process 21209
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (133335/723057287) jihad-mochi (start) running, process 28715
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (133340/251481879) jihad-mojo (start) running, process 15435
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

### enyo / ab-h264-rects-on — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +9 s, 7 content frame
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 17-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 22-plugin: plugin-container 18831: alive (state S, cpu ticks 2617 to 2631)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796103500034 1796103501415 1796103504244 1796103505624 1796103507911 1796103509540 1796103512247 1796103513748 1796103516123 1796103517832 1796103520411 1796103521913 1796103524332
    CHECK ok 18-sound-onsets-min: 13 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796103499966.1 ms by the reads' lowest (1796103499982.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 1025 reads, 1017 flips | 11 of 11 events paired: the sound 27.1 ms after its picture at the median, from -58.5 to 109.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796103504215.4, 3.6), (1796103510241.7, 6.7), (1796103518622.3, 3.4), (1796103527988.9, 19.5)] | without the sink's latency: from -58.5 to 109.8 | {"picture": 1796103504217.3, "sound": 1796103504230.7, "offset": 13.3, "offset_mixed": 13.3} | {"picture": 1796103505508.0, "sound": 1796103505609.9, "offset": 101.9, "offset_mixed": 101.9} | {"picture": 1796103507840.5, "sound": 1796103507897.5, "offset": 57.0, "offset_mixed": 57.0} | {"picture": 1796103509582.9, "sound": 1796103509524.4, "off
    CHECK ok 19-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK FAIL 20-av-sync-early-max: the earliest sound -58.5 ms against its picture without the sink's latency (-58.5 with it), the median 27.1 (at most 45 early)
    CHECK ok 21-av-sync-late-max: the latest sound 109.8 ms after its picture, the median 27.1 (at most 125 late)

