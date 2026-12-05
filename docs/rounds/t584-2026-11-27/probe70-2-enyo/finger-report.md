# Finger suite report — 2026-12-05T15:29:05

Shells: enyo. Scripts: 1. 149 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | h264-gate-pause-seek | **fail** | 5 ok, 4 failed | CHECK FAIL 15-flash-tap: the movie reported nothing after the tap / CHECK FAIL 17-flash-tap: the movie reported nothing after the tap / CHECK FAIL 19-flash-tap: the movie reported nothing after the tap / CHECK FAIL 22-av-sync-events-min: 1 of 3 events with a sound and a picture (at least 5); frames: kept/enyo-h264-gate-pause-seek-15-flash-tap_.jpg, kept/enyo-h264-gate-pause-seek-17-flash-tap_.jpg, kept/enyo-h264-gate-pause-seek-19-flash-tap_.jpg | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (532449/490716120) jihad (start) running, process 5922
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (532453/991589601) jihad-mochi (start) running, process 30905
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (532457/949015971) jihad-mojo (start) running, process 25954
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

### enyo / h264-gate-pause-seek — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv%26seek=20: connected at +2 s, load done at +9 s, 7 con
    WAIT ok 12-rect m
    CHECK FAIL 15-flash-tap: the movie reported nothing after the tap
    CHECK FAIL 17-flash-tap: the movie reported nothing after the tap
    CHECK FAIL 19-flash-tap: the movie reported nothing after the tap
    CHECK ok 20-quiet: no line FATAL SIGNAL for 14 s
    CHECK ok 25-plugin: plugin-container 2015: alive (state S, cpu ticks 2971 to 2990)
    SOUND sound: 38.0 s, peak 26375: dropouts 1, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | dropout at 1796502616747 ms, 74.6 ms long | onsets at ms: 1796502585981 1796502588810 1796502590189 1796502592477 1796502605855 1796502608562 1796502610063 1796502612438 1796502614147 1796502616725 1796502616821 1796502618302 1796502620721 | tap at 1796502592957 ms: the first sound 12898 ms after it | tap at 1796502604809 ms: the first sound 1046 ms after it | tap at 1796502625177 ms: no sound begins after it
    AVSYNC av-sync: first sample at 1796502585033.7 ms by the reads' lowest (1796502585245.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 796 reads, 781 flips | 1 of 3 events paired: the sound 69.8 ms after its picture at the median, from 69.8 to 69.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796502585268.3, 175.8), (1796502590832.6, 109.6), (1796502591630.1, 106.3), (1796502602390.8, 37.4), (1796502602467.7, 30.2), (1796502602548.8, 15.4), (1796502606456.0, 4.2), (1796502623081.4, 36.5)] | without the sink's latency: from 69.8 to 69.8 | taps whose picture was not timed: 1 moving (the picture changed by itself just before), 1 unread | a tap's first changed picture 764.9 ms after it at the median, 764.9 at most | {"tap": 1796502592957.0, "picture_wait": null, "sound_wait": null, "not
    CHECK FAIL 22-av-sync-events-min: 1 of 3 events with a sound and a picture (at least 5)
    CHECK ok 23-av-sync-early-max: the earliest sound 69.8 ms against its picture without the sink's latency (69.8 with it), the median 69.8 (at most 45 early)
    CHECK ok 24-av-sync-late-max: the latest sound 69.8 ms after its picture, the median 69.8 (at most 125 late)

