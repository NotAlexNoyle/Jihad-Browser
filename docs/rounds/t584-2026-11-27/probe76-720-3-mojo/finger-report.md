# Finger suite report — 2026-12-05T19:58:19

Shells: mojo. Scripts: 1. 107 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | h264-sync-720 | **fail** | 8 ok, 2 failed | CHECK FAIL 27-av-sync-early-max: the earliest sound -121.2 ms against its picture without the sink's latency (-121.2 with it), the median 41.1 (at most 45 early) / CHECK FAIL 28-av-sync-late-max: the latest sound 137.8 ms after its picture, the median 41.1 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (548560/741540851) jihad (start) running, process 14302
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (548565/196936554) jihad-mochi (start) running, process 8426
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (548570/151876850) jihad-mojo (start) running, process 20184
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
DEVICE ok overall: 4% of /tmp used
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

### mojo / h264-sync-720 — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-720.flv: connected at +2 s, load done at +9 s, 7 content f
    WAIT ok 18-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 22-text vmeta = [vmeta codec=7 w=1280 h=720 d=30.025]
    CHECK ok 29-plugin: plugin-container 17773: alive (state S, cpu ticks 2722 to 2748)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796518735507 1796518737212 1796518738592 1796518741421 1796518742800 1796518745088 1796518746717 1796518749424 1796518750925 1796518753300 1796518755009 1796518757587 1796518759090 1796518761509
    CHECK ok 23-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 24-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 25-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796518735195.5 ms by the reads' lowest (1796518735210.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 674 reads, 663 flips | 12 of 12 events paired: the sound 41.1 ms after its picture at the median, from -121.2 to 137.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796518735393.4, 6.4), (1796518737157.5, 11.0), (1796518739417.0, 14.6), (1796518750823.2, 11.2), (1796518755877.8, 14.9), (1796518761603.7, 18.8), (1796518763201.2, 25.7), (1796518763229.6, 30.9)] | without the sink's latency: from -121.2 to 137.8 | {"picture": 1796518738710.7, "sound": 1796518738589.5, "offset": -121.2, "offset_mixed": -121.2} | {"picture": 1796518741311.0, "sound": 1796518741420.5, "offset": 109.5, "offset_mixed": 109.5} | {"picture": 1796518742661.4, "sound": 1796518742
    CHECK ok 26-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK FAIL 27-av-sync-early-max: the earliest sound -121.2 ms against its picture without the sink's latency (-121.2 with it), the median 41.1 (at most 45 early)
    CHECK FAIL 28-av-sync-late-max: the latest sound 137.8 ms after its picture, the median 41.1 (at most 125 late)

