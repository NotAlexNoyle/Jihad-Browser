# Finger suite report — 2026-11-29T13:43:32

Shells: mojo. Scripts: 1. 121 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | flash-sync-video-h264 | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 62.7 ms after its picture, the median 23.8 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (07692/772639105) jihad (start) running, process 7018
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (07699/903345622) jihad-mochi (start) running, process 461
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (07704/127081918) jihad-mojo (start) running, process 26906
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

### mojo / flash-sync-video-h264 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 8 content frame
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 24266: alive (state S, cpu ticks 2596 to 2612)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1795977852298 1795977853677 1795977855965 1795977857594 1795977860301 1795977861802 1795977864177 1795977865886 1795977868464 1795977869967 1795977872386
    CHECK ok 22-sound-onsets-min: 11 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795977851742.3 ms by the reads' lowest (1795977851765.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 739 reads, 726 flips | 8 of 8 events paired: the sound 23.8 ms after its picture at the median, from 14.4 to 62.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795977864848.2, 4.0), (1795977879763.1, 17.5)] | without the sink's latency: from 14.4 to 62.7 | {"picture": 1795977857553.4, "sound": 1795977857573.3, "offset": 20.0, "offset_mixed": 20.0} | {"picture": 1795977860242.8, "sound": 1795977860280.1, "offset": 37.3, "offset_mixed": 37.3} | {"picture": 1795977861766.9, "sound": 1795977861781.3, "offset": 14.4, "offset_mixed": 14.4} | {"picture": 1795977864111.2, "sound": 1795977864156.2, "offset": 45.0, "offset_mixed": 45.0}
    CHECK ok 25-av-sync-events-min: 8 of 8 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound 14.4 ms against its picture without the sink's latency (14.4 with it), the median 23.8 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 62.7 ms after its picture, the median 23.8 (at most 125 late)

