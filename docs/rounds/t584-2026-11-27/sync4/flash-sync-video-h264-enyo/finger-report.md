# Finger suite report — 2026-11-29T13:26:38

Shells: enyo. Scripts: 1. 111 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-video-h264 | **fail** | 9 ok, 1 failed | CHECK FAIL 27-av-sync-late-max: the latest sound 205.3 ms after its picture, the median 51.0 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (06670/627618414) jihad (start) running, process 7018
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (06675/536781969) jihad-mochi (start) running, process 13886
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (06680/84772041) jihad-mojo (start) running, process 14814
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

### enyo / flash-sync-video-h264 — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +8 s, 7 content frame
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 4453: alive (state S, cpu ticks 2393 to 2409)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1795976836297 1795976837676 1795976840505 1795976841885 1795976844172 1795976845801 1795976848508 1795976850010 1795976852384 1795976854093 1795976856672 1795976858174 1795976860593
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795976836162.4 ms by the reads' lowest (1795976836190.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 955 reads, 947 flips | 11 of 11 events paired: the sound 51.0 ms after its picture at the median, from -13.1 to 205.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795976837840.7, 3.9), (1795976840073.1, 7.1), (1795976847049.5, 3.9), (1795976851014.9, 7.1), (1795976864019.8, 10.7), (1795976864180.7, 15.0)] | without the sink's latency: from -13.1 to 205.3 | {"picture": 1795976840462.6, "sound": 1795976840484.8, "offset": 22.2, "offset_mixed": 22.2} | {"picture": 1795976841839.6, "sound": 1795976841864.3, "offset": 24.7, "offset_mixed": 24.7} | {"picture": 1795976844098.2, "sound": 1795976844149.2, "offset": 51.0, "offset_mixed": 51.0} | {"picture": 17
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -13.1 ms against its picture without the sink's latency (-13.1 with it), the median 51.0 (at most 45 early)
    CHECK FAIL 27-av-sync-late-max: the latest sound 205.3 ms after its picture, the median 51.0 (at most 125 late)

