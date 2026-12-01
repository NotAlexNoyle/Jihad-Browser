# Finger suite report — 2026-12-01T00:47:18

Shells: enyo. Scripts: 1. 117 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | ab-spark-rects-off | **fail** | 7 ok, 1 failed | CHECK FAIL 20-av-sync-early-max: the earliest sound -46.7 ms against its picture without the sink's latency (-46.7 with it), the median -3.4 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (133913/54882212) jihad (start) running, process 20315
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (133918/602350656) jihad-mochi (start) running, process 28715
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (133923/873475395) jihad-mojo (start) running, process 15435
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

### enyo / ab-spark-rects-off — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +9 s, 9 content fram
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 17-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 22-plugin: plugin-container 17457: alive (state S, cpu ticks 742 to 756)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796104079609 1796104082439 1796104083818 1796104086105 1796104087734 1796104090442 1796104091943 1796104094318 1796104096026 1796104098605 1796104100107 1796104102526
    CHECK ok 18-sound-onsets-min: 12 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796104078291.5 ms by the reads' lowest (1796104078316.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 628 reads, 620 flips | 11 of 11 events paired: the sound -3.4 ms after its picture at the median, from -46.7 to 1.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796104080600.0, 3.3), (1796104090609.1, 6.4), (1796104106121.1, 12.1), (1796104106178.3, 16.9), (1796104106341.6, 46.8)] | without the sink's latency: from -46.7 to 1.4 | {"picture": 1796104082420.8, "sound": 1796104082417.4, "offset": -3.4, "offset_mixed": -3.4} | {"picture": 1796104083799.4, "sound": 1796104083798.7, "offset": -0.7, "offset_mixed": -0.7} | {"picture": 1796104086120.5, "sound": 1796104086085.6, "offset": -34.9, "offset_mixed": -34.9} | {"picture": 1796104087716.2, "sound": 1
    CHECK ok 19-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK FAIL 20-av-sync-early-max: the earliest sound -46.7 ms against its picture without the sink's latency (-46.7 with it), the median -3.4 (at most 45 early)
    CHECK ok 21-av-sync-late-max: the latest sound 1.4 ms after its picture, the median -3.4 (at most 125 late)

