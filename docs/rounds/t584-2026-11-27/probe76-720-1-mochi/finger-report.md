# Finger suite report — 2026-12-05T19:54:34

Shells: mochi. Scripts: 1. 110 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | h264-sync-720 | **pass** | 10 ok, 0 failed | CHECK ok 28-av-sync-late-max: the latest sound 76.1 ms after its picture, the median 59.8 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (548336/618085931) jihad (start) running, process 28275
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (548341/678764003) jihad-mochi (start) running, process 8426
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (548347/242007114) jihad-mojo (start) running, process 1992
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

### mochi / h264-sync-720 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-720.flv: connected at +1 s, load done at +8 s, 7 content 
    WAIT ok 18-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 22-text vmeta = [vmeta codec=7 w=1280 h=720 d=30.025]
    CHECK ok 29-plugin: plugin-container 5856: alive (state S, cpu ticks 2766 to 2787)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796518510182 1796518511561 1796518514390 1796518515770 1796518518057 1796518519686 1796518522393 1796518523895 1796518526269 1796518527978 1796518530557 1796518532074 1796518534493
    CHECK ok 23-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 24-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 25-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796518509144.3 ms by the reads' lowest (1796518509147.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 663 reads, 657 flips | 12 of 12 events paired: the sound 59.8 ms after its picture at the median, from 13.5 to 76.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796518511619.5, 5.5), (1796518536329.1, 11.9), (1796518536840.5, 15.0), (1796518537171.4, 23.9)] | without the sink's latency: from 13.5 to 76.1 | {"picture": 1796518511503.2, "sound": 1796518511560.1, "offset": 56.9, "offset_mixed": 56.9} | {"picture": 1796518514328.7, "sound": 1796518514390.3, "offset": 61.6, "offset_mixed": 61.6} | {"picture": 1796518515694.7, "sound": 1796518515770.9, "offset": 76.1, "offset_mixed": 76.1} | {"picture": 1796518517987.5, "sound": 1796518518058.3, "offset": 
    CHECK ok 26-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 27-av-sync-early-max: the earliest sound 13.5 ms against its picture without the sink's latency (13.5 with it), the median 59.8 (at most 45 early)
    CHECK ok 28-av-sync-late-max: the latest sound 76.1 ms after its picture, the median 59.8 (at most 125 late)

