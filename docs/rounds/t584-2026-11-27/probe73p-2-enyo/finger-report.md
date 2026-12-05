# Finger suite report — 2026-12-05T17:02:01

Shells: enyo. Scripts: 1. 118 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | h264-gate-pause-seek | **fail** | 4 ok, 2 failed | CHECK FAIL 23-av-sync-early-max: the earliest sound -114.7 ms against its picture without the sink's latency (-114.7 with it), the median 0.9 (at most 45 early) / CHECK FAIL 24-av-sync-late-max: the latest sound 231.8 ms after its picture, the median 0.9 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (537992/797928232) jihad (start) running, process 29880
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (537998/119224971) jihad-mochi (start) running, process 23833
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (538002/539527785) jihad-mojo (start) running, process 17641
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

### enyo / h264-gate-pause-seek — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv%26seek=20: connected at +2 s, load done at +9 s, 6 con
    WAIT ok 12-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 14 s
    CHECK ok 25-plugin: plugin-container 27340: alive (state S, cpu ticks 2280 to 2305)
    SOUND sound: 38.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796508158637 1796508160017 1796508162846 1796508164225 1796508170001 1796508171630 1796508174337 1796508175838 1796508178213 1796508181217 1796508182720 1796508185139 | tap at 1796508165494 ms: the first sound 4507 ms after it | tap at 1796508169194 ms: the first sound 807 ms after it | tap at 1796508177860 ms: the first sound 353 ms after it
    AVSYNC av-sync: first sample at 1796508157258.6 ms by the reads' lowest (1796508157430.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 719 reads, 703 flips | 10 of 11 events paired: the sound 0.9 ms after its picture at the median, from -114.7 to 231.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796508157453.7, 171.9), (1796508160393.4, 175.0), (1796508163084.3, 179.1), (1796508163234.5, 175.8), (1796508163420.5, 94.7), (1796508163887.6, 82.4), (1796508166422.4, 106.5), (1796508166750.0, 26.6)] | without the sink's latency: from -114.7 to 231.8 | {"picture": 1796508159924.2, "sound": 1796508160020.2, "offset": 96.1, "offset_mixed": 96.1} | {"picture": 1796508162847.0, "sound": 1796508162757.1, "offset": -90.0, "offset_mixed": -90.0} | {"picture": 1796508164251.0, "sound": 179650816
    CHECK ok 22-av-sync-flashes-min: 10 of 11 events with a sound and a picture (at least 5)
    CHECK FAIL 23-av-sync-early-max: the earliest sound -114.7 ms against its picture without the sink's latency (-114.7 with it), the median 0.9 (at most 45 early)
    CHECK FAIL 24-av-sync-late-max: the latest sound 231.8 ms after its picture, the median 0.9 (at most 125 late)

