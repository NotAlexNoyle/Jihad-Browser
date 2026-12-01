# Finger suite report — 2026-12-01T00:39:34

Shells: enyo. Scripts: 1. 109 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | ab-spark-rects-off | **pass** | 8 ok, 0 failed | CHECK ok 21-av-sync-late-max: the latest sound 6.3 ms after its picture, the median -2.2 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (133442/727894896) jihad (start) running, process 27448
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (133447/108355635) jihad-mochi (start) running, process 28715
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (133452/739125116) jihad-mojo (start) running, process 15435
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

### enyo / ab-spark-rects-off — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +9 s, 8 content fram
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 17-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 22-plugin: plugin-container 24634: alive (state S, cpu ticks 770 to 781)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796103611611 1796103614440 1796103615820 1796103618107 1796103619736 1796103622443 1796103623945 1796103626319 1796103628028 1796103630607 1796103632109 1796103634528
    CHECK ok 18-sound-onsets-min: 12 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796103610708.0 ms by the reads' lowest (1796103610726.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 626 reads, 620 flips | 10 of 10 events paired: the sound -2.2 ms after its picture at the median, from -30.8 to 6.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796103611919.0, 3.6), (1796103638590.5, 12.7), (1796103638751.2, 39.9)] | without the sink's latency: from -30.8 to 6.3 | {"picture": 1796103614429.0, "sound": 1796103614425.6, "offset": -3.4, "offset_mixed": -3.4} | {"picture": 1796103615808.0, "sound": 1796103615804.8, "offset": -3.2, "offset_mixed": -3.2} | {"picture": 1796103618090.7, "sound": 1796103618089.9, "offset": -0.8, "offset_mixed": -0.8} | {"picture": 1796103619716.0, "sound": 1796103619719.1, "offset": 3.1, "offset_mixed": 3.1}
    CHECK ok 19-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 20-av-sync-early-max: the earliest sound -30.8 ms against its picture without the sink's latency (-30.8 with it), the median -2.2 (at most 45 early)
    CHECK ok 21-av-sync-late-max: the latest sound 6.3 ms after its picture, the median -2.2 (at most 125 late)

