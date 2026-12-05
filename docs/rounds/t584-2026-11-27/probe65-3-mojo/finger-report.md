# Finger suite report — 2026-12-05T14:16:15

Shells: mojo. Scripts: 1. 113 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | h264-legs | **fail** | 9 ok, 1 failed | CHECK FAIL 29-av-sync-late-max: the latest sound 132.3 ms after its picture, the median 107.3 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (528040/281499641) jihad (start) running, process 23248
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (528046/265325714) jihad-mochi (start) running, process 17211
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (528051/133563639) jihad-mojo (start) running, process 29307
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

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +8 s, 6 content frame
    WAIT ok 19-rect m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 23-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 30-plugin: plugin-container 26822: alive (state S, cpu ticks 2364 to 2384)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796498212769 1796498214474 1796498215854 1796498218683 1796498220062 1796498222350 1796498223979 1796498226686 1796498228187 1796498230562 1796498232271 1796498234849 1796498236351 1796498238771
    CHECK ok 24-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 25-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796498212748.9 ms by the reads' lowest (1796498212753.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 737 reads, 731 flips | 13 of 13 events paired: the sound 107.3 ms after its picture at the median, from 88.2 to 132.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796498213131.6, 5.3), (1796498214427.3, 10.1), (1796498221563.1, 13.8), (1796498222350.4, 9.5), (1796498230432.6, 12.6), (1796498240722.0, 16.3), (1796498240751.2, 21.1)] | without the sink's latency: from 88.2 to 132.3 | {"picture": 1796498214379.3, "sound": 1796498214478.5, "offset": 99.2, "offset_mixed": 99.2} | {"picture": 1796498215736.2, "sound": 1796498215858.1, "offset": 121.9, "offset_mixed": 121.9} | {"picture": 1796498218584.5, "sound": 1796498218688.9, "offset": 104.4, "offset_m
    CHECK ok 27-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 28-av-sync-early-max: the earliest sound 88.2 ms against its picture without the sink's latency (88.2 with it), the median 107.3 (at most 45 early)
    CHECK FAIL 29-av-sync-late-max: the latest sound 132.3 ms after its picture, the median 107.3 (at most 125 late)

