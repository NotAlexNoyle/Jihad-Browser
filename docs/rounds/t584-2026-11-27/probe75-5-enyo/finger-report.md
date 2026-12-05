# Finger suite report — 2026-12-05T17:43:46

Shells: enyo. Scripts: 1. 112 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | h264-legs | **pass** | 10 ok, 0 failed | CHECK ok 29-av-sync-late-max: the latest sound 50.7 ms after its picture, the median 31.2 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (540491/860307007) jihad (start) running, process 16445
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (540496/156419302) jihad-mochi (start) running, process 10589
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (540501/149594263) jihad-mojo (start) running, process 4312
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

### enyo / h264-legs — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +10 s, 11 content fra
    WAIT ok 19-rect m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 23-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 30-plugin: plugin-container 14109: alive (state S, cpu ticks 2356 to 2372)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1796510671059 1796510672439 1796510674726 1796510676355 1796510679062 1796510680563 1796510682938 1796510684662 1796510687240 1796510688743 1796510691162
    CHECK ok 24-sound-onsets-min: 11 sounds begin (at least 8)
    CHECK ok 25-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796510668522.0 ms by the reads' lowest (1796510668549.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 674 reads, 669 flips | 11 of 11 events paired: the sound 31.2 ms after its picture at the median, from 14.1 to 50.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796510675762.8, 4.4), (1796510696187.3, 10.4), (1796510696378.9, 14.1)] | without the sink's latency: from 14.1 to 50.7 | {"picture": 1796510670990.4, "sound": 1796510671033.4, "offset": 43.0, "offset_mixed": 43.0} | {"picture": 1796510672362.1, "sound": 1796510672412.8, "offset": 50.7, "offset_mixed": 50.7} | {"picture": 1796510674658.0, "sound": 1796510674700.2, "offset": 42.2, "offset_mixed": 42.2} | {"picture": 1796510676303.1, "sound": 1796510676329.8, "offset": 26.7, "offset_mixed": 26.
    CHECK ok 27-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 28-av-sync-early-max: the earliest sound 14.1 ms against its picture without the sink's latency (14.1 with it), the median 31.2 (at most 45 early)
    CHECK ok 29-av-sync-late-max: the latest sound 50.7 ms after its picture, the median 31.2 (at most 125 late)

