# Finger suite report — 2026-12-05T15:57:11

Shells: enyo. Scripts: 1. 116 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | h264-gate-pause-seek | **fail** | 5 ok, 1 failed | CHECK FAIL 24-av-sync-late-max: the latest sound 133.8 ms after its picture, the median 27.5 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (534101/974148097) jihad (start) running, process 20695
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (534106/732965726) jihad-mochi (start) running, process 14708
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (534111/109500243) jihad-mojo (start) running, process 8425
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv%26seek=20: connected at +2 s, load done at +8 s, 4 con
    WAIT ok 12-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 14 s
    CHECK ok 25-plugin: plugin-container 18179: alive (state S, cpu ticks 2243 to 2265)
    SOUND sound: 38.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796504268075 1796504269454 1796504272298 1796504273677 1796504279605 1796504281234 1796504283941 1796504285442 1796504287817 1796504290369 1796504291871 1796504294291 | tap at 1796504274156 ms: the first sound 5449 ms after it | tap at 1796504278182 ms: the first sound 1423 ms after it | tap at 1796504287062 ms: the first sound 755 ms after it
    AVSYNC av-sync: first sample at 1796504266230.4 ms by the reads' lowest (1796504266403.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 716 reads, 702 flips | 10 of 11 events paired: the sound 27.5 ms after its picture at the median, from -30.0 to 133.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796504266426.8, 173.1), (1796504272280.3, 112.4), (1796504272367.2, 106.6), (1796504275744.6, 23.3), (1796504275861.4, 17.8), (1796504275957.0, 11.7), (1796504280352.8, 4.5), (1796504304125.6, 10.3)] | without the sink's latency: from -30.0 to 133.8 | {"picture": 1796504267947.2, "sound": 1796504268075.4, "offset": 128.2, "offset_mixed": 128.2} | {"picture": 1796504269321.3, "sound": 1796504269455.1, "offset": 133.8, "offset_mixed": 133.8} | {"picture": 1796504272233.3, "sound": 17965042722
    CHECK ok 22-av-sync-flashes-min: 10 of 11 events with a sound and a picture (at least 5)
    CHECK ok 23-av-sync-early-max: the earliest sound -30.0 ms against its picture without the sink's latency (-30.0 with it), the median 27.5 (at most 45 early)
    CHECK FAIL 24-av-sync-late-max: the latest sound 133.8 ms after its picture, the median 27.5 (at most 125 late)

