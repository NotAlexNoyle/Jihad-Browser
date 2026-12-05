# Finger suite report — 2026-12-05T17:47:48

Shells: mochi. Scripts: 1. 123 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | h264-gate-pause-seek | **fail** | 5 ok, 1 failed | CHECK FAIL 23-av-sync-early-max: the earliest sound -190.5 ms against its picture without the sink's latency (-190.5 with it), the median -10.3 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (540741/919534662) jihad (start) running, process 16445
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (540746/829950513) jihad-mochi (start) running, process 28664
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (540753/158773623) jihad-mojo (start) running, process 22230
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

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv%26seek=20: connected at +1 s, load done at +8 s, 4 co
    WAIT ok 12-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 14 s
    CHECK ok 25-plugin: plugin-container 26177: alive (state S, cpu ticks 1939 to 1961)
    SOUND sound: 38.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1796510906714 1796510908419 1796510909799 1796510912628 1796510917955 1796510920242 1796510921872 1796510924579 1796510928510 1796510930012 1796510932432 | tap at 1796510912374 ms: the first sound 254 ms after it | tap at 1796510916393 ms: the first sound 1562 ms after it | tap at 1796510924911 ms: the first sound 3599 ms after it
    AVSYNC av-sync: first sample at 1796510904998.9 ms by the reads' lowest (1796510905235.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 698 reads, 685 flips | 11 of 11 events paired: the sound -10.3 ms after its picture at the median, from -190.5 to 55.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796510905258.5, 166.5), (1796510907618.0, 171.8), (1796510910007.2, 176.4), (1796510910178.6, 116.2), (1796510910256.8, 109.9), (1796510910526.8, 106.5), (1796510913975.0, 12.1), (1796510914262.7, 8.6)] | without the sink's latency: from -190.5 to 55.1 | {"picture": 1796510906662.4, "sound": 1796510906644.7, "offset": -17.8, "offset_mixed": -17.8} | {"picture": 1796510908446.7, "sound": 1796510908289.7, "offset": -157.0, "offset_mixed": -157.0} | {"picture": 1796510909710.1, "sound": 17965
    CHECK ok 22-av-sync-flashes-min: 11 of 11 events with a sound and a picture (at least 5)
    CHECK FAIL 23-av-sync-early-max: the earliest sound -190.5 ms against its picture without the sink's latency (-190.5 with it), the median -10.3 (at most 45 early)
    CHECK ok 24-av-sync-late-max: the latest sound 55.1 ms after its picture, the median -10.3 (at most 125 late)

