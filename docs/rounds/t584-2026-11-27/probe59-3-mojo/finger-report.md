# Finger suite report — 2026-12-05T13:05:04

Shells: mojo. Scripts: 1. 115 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | h264-legs | **fail** | 9 ok, 1 failed | CHECK FAIL 29-av-sync-late-max: the latest sound 153.1 ms after its picture, the median 63.3 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (523771/203779876) jihad (start) running, process 2066
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (523777/360472023) jihad-mochi (start) running, process 28439
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (523781/848658688) jihad-mojo (start) running, process 8334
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

### mojo / h264-legs — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +9 s, 8 content frame
    WAIT ok 19-rect m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 23-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 30-plugin: plugin-container 5677: alive (state S, cpu ticks 2323 to 2339)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796493944533 1796493947362 1796493948741 1796493951029 1796493952658 1796493955365 1796493956866 1796493959241 1796493960950 1796493963528 1796493965031 1796493967450
    CHECK ok 24-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 25-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796493943749.7 ms by the reads' lowest (1796493943781.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 736 reads, 730 flips | 11 of 11 events paired: the sound 63.3 ms after its picture at the median, from 16.8 to 153.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796493944634.9, 5.0), (1796493959560.6, 8.2), (1796493962523.6, 3.7), (1796493971714.9, 8.4), (1796493971743.3, 13.6), (1796493971774.6, 21.7)] | without the sink's latency: from 16.8 to 153.1 | {"picture": 1796493947316.3, "sound": 1796493947333.4, "offset": 17.1, "offset_mixed": 17.1} | {"picture": 1796493948654.1, "sound": 1796493948712.6, "offset": 58.6, "offset_mixed": 58.6} | {"picture": 1796493950877.1, "sound": 1796493951001.0, "offset": 123.9, "offset_mixed": 123.9} | {"picture": 17
    CHECK ok 27-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 28-av-sync-early-max: the earliest sound 16.8 ms against its picture without the sink's latency (16.8 with it), the median 63.3 (at most 45 early)
    CHECK FAIL 29-av-sync-late-max: the latest sound 153.1 ms after its picture, the median 63.3 (at most 125 late)

