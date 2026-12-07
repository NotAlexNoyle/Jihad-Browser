# Finger suite report — 2026-12-06T07:33:49

Shells: mojo. Scripts: 1. 112 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | h264-sync-direct | **pass** | 10 ok, 0 failed | CHECK ok 29-av-sync-late-max: the latest sound 76.7 ms after its picture, the median 62.7 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (590293/299348322) jihad (start) running, process 32402
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (590297/707518988) jihad-mochi (start) running, process 6056
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (590303/313204025) jihad-mojo (start) running, process 12165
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

### mojo / h264-sync-direct — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-direct.mp4: connected at +2 s, load done at +9 s, 4 conten
    WAIT ok 19-rect m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 23-text vmeta = [vmeta codec=avc1 w=426 h=240 d=30.023219954648525]
    CHECK ok 30-plugin: plugin-container 9717: alive (state S, cpu ticks 2604 to 2628)
    SOUND sound: 28.0 s, peak 27247: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796560470136 1796560471511 1796560474345 1796560475720 1796560478011 1796560479636 1796560482345 1796560483845 1796560486220 1796560487928 1796560490511 1796560492011 1796560494428
    CHECK ok 24-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 25-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796560469564.1 ms by the reads' lowest (1796560469588.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 953 reads, 951 flips | 12 of 12 events paired: the sound 62.7 ms after its picture at the median, from 32.0 to 76.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796560470769.2, 3.4), (1796560477451.0, 6.7), (1796560477571.6, 3.6), (1796560485506.2, 8.6), (1796560488665.3, 4.1), (1796560491653.6, 7.3), (1796560492942.0, 3.9), (1796560497205.6, 9.7)] | without the sink's latency: from 32.0 to 76.7 | {"picture": 1796560471457.1, "sound": 1796560471489.1, "offset": 32.0, "offset_mixed": 32.0} | {"picture": 1796560474271.6, "sound": 1796560474323.7, "offset": 52.2, "offset_mixed": 52.2} | {"picture": 1796560475622.6, "sound": 1796560475699.4, "offset": 76
    CHECK ok 27-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 28-av-sync-early-max: the earliest sound 32.0 ms against its picture without the sink's latency (32.0 with it), the median 62.7 (at most 45 early)
    CHECK ok 29-av-sync-late-max: the latest sound 76.7 ms after its picture, the median 62.7 (at most 125 late)

