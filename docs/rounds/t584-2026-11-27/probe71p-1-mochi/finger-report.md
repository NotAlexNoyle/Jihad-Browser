# Finger suite report — 2026-12-05T15:55:02

Shells: mochi. Scripts: 1. 126 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | h264-gate-pause-seek | **fail** | 5 ok, 1 failed | CHECK FAIL 24-av-sync-late-max: the latest sound 130.2 ms after its picture, the median 33.1 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (533978/528093898) jihad (start) running, process 2600
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (533983/674016120) jihad-mochi (start) running, process 14708
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (533990/209173156) jihad-mojo (start) running, process 8425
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

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv%26seek=20: connected at +1 s, load done at +8 s, 7 co
    WAIT ok 12-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 14 s
    CHECK ok 25-plugin: plugin-container 12313: alive (state S, cpu ticks 2255 to 2279)
    SOUND sound: 38.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796504140889 1796504142594 1796504143973 1796504146803 1796504148182 1796504154401 1796504156030 1796504158737 1796504160238 1796504164724 1796504166226 1796504168645 | tap at 1796504148135 ms: the first sound 47 ms after it | tap at 1796504152156 ms: the first sound 2245 ms after it | tap at 1796504161482 ms: the first sound 3242 ms after it
    AVSYNC av-sync: first sample at 1796504139171.8 ms by the reads' lowest (1796504139422.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 718 reads, 710 flips | 12 of 12 events paired: the sound 33.1 ms after its picture at the median, from -43.3 to 130.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796504139446.1, 167.3), (1796504140209.4, 170.6), (1796504144351.7, 176.5), (1796504145983.3, 110.5), (1796504146149.8, 106.8), (1796504149698.2, 40.1), (1796504149718.2, 13.8), (1796504150160.3, 9.7)] | without the sink's latency: from -43.3 to 130.2 | {"picture": 1796504140784.8, "sound": 1796504140811.1, "offset": 26.3, "offset_mixed": 26.3} | {"picture": 1796504142385.7, "sound": 1796504142516.0, "offset": 130.2, "offset_mixed": 130.2} | {"picture": 1796504143775.6, "sound": 17965041438
    CHECK ok 22-av-sync-flashes-min: 12 of 12 events with a sound and a picture (at least 5)
    CHECK ok 23-av-sync-early-max: the earliest sound -43.3 ms against its picture without the sink's latency (-43.3 with it), the median 33.1 (at most 45 early)
    CHECK FAIL 24-av-sync-late-max: the latest sound 130.2 ms after its picture, the median 33.1 (at most 125 late)

