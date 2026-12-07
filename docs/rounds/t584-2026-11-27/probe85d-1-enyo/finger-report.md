# Finger suite report — 2026-12-06T07:30:01

Shells: enyo. Scripts: 1. 112 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | h264-sync-direct | **pass** | 10 ok, 0 failed | CHECK ok 29-av-sync-late-max: the latest sound 73.5 ms after its picture, the median 57.0 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (590062/828506885) jihad (start) running, process 32402
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (590068/211926143) jihad-mochi (start) running, process 20424
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (590074/264852661) jihad-mojo (start) running, process 26325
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

### enyo / h264-sync-direct — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-direct.mp4: connected at +2 s, load done at +8 s, 5 conten
    WAIT ok 19-rect m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 23-text vmeta = [vmeta codec=avc1 w=426 h=240 d=30.023219954648525]
    CHECK ok 30-plugin: plugin-container 30051: alive (state S, cpu ticks 2625 to 2649)
    SOUND sound: 28.0 s, peak 27247: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796560238322 1796560240030 1796560241405 1796560244239 1796560245614 1796560247905 1796560249530 1796560252239 1796560253739 1796560256114 1796560257822 1796560260405 1796560261905 1796560264322
    CHECK ok 24-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 25-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796560237727.1 ms by the reads' lowest (1796560237740.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1022 reads, 1021 flips | 13 of 13 events paired: the sound 57.0 ms after its picture at the median, from 18.6 to 73.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796560238739.2, 5.0), (1796560241619.4, 8.3), (1796560249904.9, 11.4), (1796560251116.1, 7.9), (1796560255878.5, 13.2), (1796560259040.9, 8.0), (1796560264286.6, 13.0), (1796560265566.1, 17.4)] | without the sink's latency: from 18.6 to 73.5 | {"picture": 1796560239955.5, "sound": 1796560240025.1, "offset": 69.6, "offset_mixed": 69.6} | {"picture": 1796560241326.8, "sound": 1796560241400.3, "offset": 73.5, "offset_mixed": 73.5} | {"picture": 1796560244206.2, "sound": 1796560244234.0, "offse
    CHECK ok 27-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 28-av-sync-early-max: the earliest sound 18.6 ms against its picture without the sink's latency (18.6 with it), the median 57.0 (at most 45 early)
    CHECK ok 29-av-sync-late-max: the latest sound 73.5 ms after its picture, the median 57.0 (at most 125 late)

