# Finger suite report — 2026-12-05T16:59:54

Shells: mochi. Scripts: 1. 122 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | h264-gate-pause-seek | **fail** | 5 ok, 1 failed | CHECK FAIL 24-av-sync-late-max: the latest sound 362.9 ms after its picture, the median 260.6 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (537870/627643514) jihad (start) running, process 11733
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (537874/733085144) jihad-mochi (start) running, process 23833
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (537879/783592847) jihad-mojo (start) running, process 17641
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

### mochi / h264-gate-pause-seek — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv%26seek=20: connected at +1 s, load done at +10 s, 9 c
    WAIT ok 12-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 14 s
    CHECK ok 25-plugin: plugin-container 21394: alive (state S, cpu ticks 1674 to 1696)
    SOUND sound: 38.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1796508036985 1796508038690 1796508040070 1796508042899 1796508048069 1796508050357 1796508051986 1796508054693 1796508058624 1796508060127 1796508062546 | tap at 1796508042553 ms: the first sound 346 ms after it | tap at 1796508046468 ms: the first sound 1601 ms after it | tap at 1796508055195 ms: the first sound 3429 ms after it
    AVSYNC av-sync: first sample at 1796508035684.6 ms by the reads' lowest (1796508035887.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 697 reads, 681 flips | 6 of 12 events paired: the sound 260.6 ms after its picture at the median, from 51.1 to 362.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796508035910.4, 165.4), (1796508037650.4, 169.9), (1796508039771.5, 174.8), (1796508040427.1, 128.0), (1796508040483.7, 108.0), (1796508040644.9, 96.4), (1796508043210.1, 105.4), (1796508044002.9, 88.7)] | without the sink's latency: from 51.1 to 362.9 | {"picture": 1796508036594.8, "sound": 1796508036948.4, "offset": 353.6, "offset_mixed": 353.6} | {"picture": 1796508038164.4, "sound": null, "offset": null, "offset_mixed": null} | {"picture": 1796508039526.8, "sound": null, "offset": null, 
    CHECK ok 22-av-sync-flashes-min: 6 of 12 events with a sound and a picture (at least 5)
    CHECK ok 23-av-sync-early-max: the earliest sound 51.1 ms against its picture without the sink's latency (51.1 with it), the median 260.6 (at most 45 early)
    CHECK FAIL 24-av-sync-late-max: the latest sound 362.9 ms after its picture, the median 260.6 (at most 125 late)

