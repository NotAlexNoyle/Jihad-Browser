# Finger suite report — 2026-12-01T02:35:02

Shells: enyo. Scripts: 1. 107 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | cap60-flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 29-av-sync-late-max: the latest sound 36.4 ms after its picture, the median 3.4 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (140368/375111184) jihad (start) running, process 29352
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (140373/183135775) jihad-mochi (start) running, process 27288
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (140378/732930294) jihad-mojo (start) running, process 31221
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

### enyo / cap60-flash-sync-video-spark — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +9 s, 12 content fra
    WAIT ok 19-rect m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 23-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 30-plugin: plugin-container 26784: alive (state S, cpu ticks 779 to 796)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796110539813 1796110542642 1796110544021 1796110546309 1796110547938 1796110550645 1796110552146 1796110554521 1796110556230 1796110558808 1796110560311 1796110562730
    CHECK ok 24-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 25-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796110538560.8 ms by the reads' lowest (1796110538590.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 653 reads, 645 flips | 12 of 12 events paired: the sound 3.4 ms after its picture at the median, from -11.5 to 36.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796110540388.4, 3.2), (1796110551511.1, 7.2), (1796110552937.4, 4.2), (1796110566365.9, 10.8), (1796110566583.4, 19.4)] | without the sink's latency: from -11.5 to 36.4 | {"picture": 1796110539749.1, "sound": 1796110539785.4, "offset": 36.4, "offset_mixed": 36.4} | {"picture": 1796110542627.1, "sound": 1796110542615.5, "offset": -11.5, "offset_mixed": -11.5} | {"picture": 1796110543989.1, "sound": 1796110543994.8, "offset": 5.7, "offset_mixed": 5.7} | {"picture": 1796110546288.0, "sound": 179
    CHECK ok 27-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 28-av-sync-early-max: the earliest sound -11.5 ms against its picture without the sink's latency (-11.5 with it), the median 3.4 (at most 45 early)
    CHECK ok 29-av-sync-late-max: the latest sound 36.4 ms after its picture, the median 3.4 (at most 125 late)

