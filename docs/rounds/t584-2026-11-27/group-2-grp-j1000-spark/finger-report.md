# Finger suite report — 2026-11-30T15:30:32

Shells: enyo. Scripts: 1. 111 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | grp-j1000-spark | **fail** | 7 ok, 1 failed | CHECK FAIL 18-av-sync-early-max: the earliest sound -180.8 ms against its picture without the sink's latency (-180.8 with it), the median -2.6 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (100501/698646017) jihad (start) running, process 15507
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (100506/655051201) jihad-mochi (start) running, process 19617
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (100512/734232979) jihad-mojo (start) running, process 32052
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

### enyo / grp-j1000-spark — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +8 s, 8 content fram
    WAIT ok 11-rect m
    CHECK ok 13-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 15-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 20-plugin: plugin-container 12700: alive (state S, cpu ticks 775 to 787)
    SOUND sound: 28.0 s, peak 26375: dropouts 1, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | dropout at 1796070679051 ms, 43.3 ms long | onsets at ms: 1796070668143 1796070670972 1796070672351 1796070674638 1796070676268 1796070678981 1796070680525 1796070682900 1796070684609 1796070687187 1796070688689 1796070691109
    CHECK ok 16-sound-onsets-min: 12 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796070667454.0 ms by the reads' lowest (1796070667475.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 603 reads, 600 flips | 11 of 11 events paired: the sound -2.6 ms after its picture at the median, from -180.8 to 4.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796070667498.4, 4.5), (1796070695280.3, 8.8), (1796070695449.9, 15.8), (1796070695498.5, 41.2)] | without the sink's latency: from -180.8 to 4.8 | {"picture": 1796070670958.5, "sound": 1796070670950.7, "offset": -7.8, "offset_mixed": -7.8} | {"picture": 1796070672327.5, "sound": 1796070672330.0, "offset": 2.4, "offset_mixed": 2.4} | {"picture": 1796070674618.3, "sound": 1796070674617.4, "offset": -0.8, "offset_mixed": -0.8} | {"picture": 1796070676242.4, "sound": 1796070676247.2, "offset": 4
    CHECK ok 17-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK FAIL 18-av-sync-early-max: the earliest sound -180.8 ms against its picture without the sink's latency (-180.8 with it), the median -2.6 (at most 45 early)
    CHECK ok 19-av-sync-late-max: the latest sound 4.8 ms after its picture, the median -2.6 (at most 125 late)

