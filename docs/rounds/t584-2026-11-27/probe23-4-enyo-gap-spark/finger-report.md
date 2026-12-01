# Finger suite report — 2026-12-01T07:18:08

Shells: enyo. Scripts: 1. 123 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | gap-spark | **fail** | 7 ok, 1 failed | CHECK FAIL 20-av-sync-early-max: the earliest sound -73.7 ms against its picture without the sink's latency (-73.7 with it), the median -3.8 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (157369/997234558) jihad (start) running, process 21874
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (157375/766384630) jihad-mochi (start) running, process 31777
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (157379/984228038) jihad-mojo (start) running, process 32714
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

### enyo / gap-spark — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +10 s, 11 content fr
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 17-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 22-plugin: plugin-container 19473: alive (state S, cpu ticks 752 to 769)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1796127536441 1796127537820 1796127540108 1796127541737 1796127544444 1796127545945 1796127548320 1796127550029 1796127552607 1796127554110 1796127556529
    CHECK ok 18-sound-onsets-min: 11 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796127533978.5 ms by the reads' lowest (1796127533978.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 601 reads, 594 flips | 11 of 11 events paired: the sound -3.8 ms after its picture at the median, from -73.7 to 4.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796127542491.2, 3.1), (1796127561812.5, 14.6), (1796127562003.2, 21.5)] | without the sink's latency: from -73.7 to 4.5 | {"picture": 1796127536515.7, "sound": 1796127536442.0, "offset": -73.7, "offset_mixed": -73.7} | {"picture": 1796127537839.4, "sound": 1796127537821.2, "offset": -18.2, "offset_mixed": -18.2} | {"picture": 1796127540118.4, "sound": 1796127540110.4, "offset": -7.9, "offset_mixed": -7.9} | {"picture": 1796127541739.2, "sound": 1796127541738.3, "offset": -0.9, "offset_mixed":
    CHECK ok 19-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK FAIL 20-av-sync-early-max: the earliest sound -73.7 ms against its picture without the sink's latency (-73.7 with it), the median -3.8 (at most 45 early)
    CHECK ok 21-av-sync-late-max: the latest sound 4.5 ms after its picture, the median -3.8 (at most 125 late)

