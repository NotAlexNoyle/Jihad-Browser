# Finger suite report — 2026-12-01T03:40:21

Shells: enyo. Scripts: 1. 115 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | late-spark-a | **fail** | 7 ok, 1 failed | CHECK FAIL 19-av-sync-early-max: the earliest sound -122.9 ms against its picture without the sink's latency (-122.9 with it), the median 2.6 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (144295/444531164) jihad (start) running, process 3269
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (144299/956858570) jihad-mochi (start) running, process 5435
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (144304/556140496) jihad-mojo (start) running, process 6327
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

### enyo / late-spark-a — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +8 s, 10 content fra
    WAIT ok 12-rect m
    CHECK ok 14-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 16-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 21-plugin: plugin-container 32666: alive (state S, cpu ticks 755 to 768)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1796114464225 1796114465605 1796114467892 1796114469521 1796114472228 1796114473730 1796114476105 1796114477813 1796114480392 1796114481894 1796114484313
    CHECK ok 17-sound-onsets-min: 11 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796114461382.4 ms by the reads' lowest (1796114461408.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 591 reads, 582 flips | 10 of 10 events paired: the sound 2.6 ms after its picture at the median, from -122.9 to 9.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796114470712.3, 4.3), (1796114489429.2, 43.5)] | without the sink's latency: from -122.9 to 9.0 | {"picture": 1796114464209.3, "sound": 1796114464198.9, "offset": -10.4, "offset_mixed": -10.4} | {"picture": 1796114465595.8, "sound": 1796114465579.4, "offset": -16.4, "offset_mixed": -16.4} | {"picture": 1796114467873.8, "sound": 1796114467866.8, "offset": -7.0, "offset_mixed": -7.0} | {"picture": 1796114469490.8, "sound": 1796114469496.0, "offset": 5.2, "offset_mixed": 5.2}
    CHECK ok 18-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 19-av-sync-early-max: the earliest sound -122.9 ms against its picture without the sink's latency (-122.9 with it), the median 2.6 (at most 45 early)
    CHECK ok 20-av-sync-late-max: the latest sound 9.0 ms after its picture, the median 2.6 (at most 125 late)

