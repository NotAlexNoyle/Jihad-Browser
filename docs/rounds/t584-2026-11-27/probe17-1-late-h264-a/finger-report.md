# Finger suite report — 2026-12-01T03:34:28

Shells: enyo. Scripts: 1. 117 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | late-h264-a | **pass** | 8 ok, 0 failed | CHECK ok 20-av-sync-late-max: the latest sound 60.7 ms after its picture, the median 32.5 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (143940/856677899) jihad (start) running, process 16689
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (143947/129168711) jihad-mochi (start) running, process 5435
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (143952/943673156) jihad-mojo (start) running, process 6327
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

### enyo / late-h264-a — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +9 s, 6 content frame
    WAIT ok 12-rect m
    CHECK ok 14-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 16-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 21-plugin: plugin-container 14420: alive (state S, cpu ticks 2519 to 2534)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1796114110581 1796114111961 1796114114248 1796114115877 1796114118584 1796114120086 1796114122460 1796114124169 1796114126748 1796114128250 1796114130669
    CHECK ok 17-sound-onsets-min: 11 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796114108557.0 ms by the reads' lowest (1796114108579.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 898 reads, 894 flips | 10 of 10 events paired: the sound 32.5 ms after its picture at the median, from 0.8 to 60.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796114112490.8, 5.4), (1796114136439.2, 12.5), (1796114136600.2, 39.9)] | without the sink's latency: from 0.8 to 60.7 | {"picture": 1796114111913.0, "sound": 1796114111941.3, "offset": 28.3, "offset_mixed": 28.3} | {"picture": 1796114114189.6, "sound": 1796114114231.0, "offset": 41.5, "offset_mixed": 41.5} | {"picture": 1796114115812.5, "sound": 1796114115856.4, "offset": 43.9, "offset_mixed": 43.9} | {"picture": 1796114118538.8, "sound": 1796114118563.2, "offset": 24.4, "offset_mixed": 24.4}
    CHECK ok 18-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 19-av-sync-early-max: the earliest sound 0.8 ms against its picture without the sink's latency (0.8 with it), the median 32.5 (at most 45 early)
    CHECK ok 20-av-sync-late-max: the latest sound 60.7 ms after its picture, the median 32.5 (at most 125 late)

