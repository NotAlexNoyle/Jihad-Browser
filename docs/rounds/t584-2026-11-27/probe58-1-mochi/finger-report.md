# Finger suite report — 2026-12-02T02:57:46

Shells: mochi. Scripts: 1. 117 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | h264-legs | **fail** | 9 ok, 1 failed | CHECK FAIL 28-av-sync-early-max: the earliest sound -51.9 ms against its picture without the sink's latency (-51.9 with it), the median 19.1 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (228139/32451811) jihad (start) running, process 29625
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (228144/341064255) jihad-mochi (start) running, process 3117
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (228150/315928104) jihad-mojo (start) running, process 31428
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

### mochi / h264-legs — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +9 s, 5 content fram
    WAIT ok 19-rect m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 23-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 30-plugin: plugin-container 587: alive (state S, cpu ticks 2295 to 2314)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796198307162 1796198308867 1796198310247 1796198313076 1796198314455 1796198316743 1796198318372 1796198321079 1796198322580 1796198324955 1796198326664 1796198329242 1796198330744 1796198333164
    CHECK ok 24-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 25-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796198306536.9 ms by the reads' lowest (1796198306556.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 791 reads, 787 flips | 13 of 13 events paired: the sound 19.1 ms after its picture at the median, from -51.9 to 119.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796198307055.1, 5.2), (1796198310600.4, 9.4), (1796198316826.7, 12.6), (1796198318023.6, 8.2), (1796198320576.7, 15.0), (1796198321192.0, 10.2), (1796198321993.1, 6.7), (1796198324552.1, 10.5)] | without the sink's latency: from -51.9 to 119.8 | {"picture": 1796198308733.4, "sound": 1796198308853.2, "offset": 119.8, "offset_mixed": 119.8} | {"picture": 1796198310163.0, "sound": 1796198310232.8, "offset": 69.8, "offset_mixed": 69.8} | {"picture": 1796198313002.3, "sound": 1796198313066.7, "o
    CHECK ok 27-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK FAIL 28-av-sync-early-max: the earliest sound -51.9 ms against its picture without the sink's latency (-51.9 with it), the median 19.1 (at most 45 early)
    CHECK ok 29-av-sync-late-max: the latest sound 119.8 ms after its picture, the median 19.1 (at most 125 late)

