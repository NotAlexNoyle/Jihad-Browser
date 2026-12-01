# Finger suite report — 2026-11-30T15:07:19

Shells: enyo. Scripts: 1. 111 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | grp-base-spark | **fail** | 7 ok, 1 failed | CHECK FAIL 18-av-sync-early-max: the earliest sound -62.2 ms against its picture without the sink's latency (-62.2 with it), the median -5.0 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (99110/50501546) jihad (start) running, process 6220
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (99114/565929100) jihad-mochi (start) running, process 19617
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (99119/839205988) jihad-mojo (start) running, process 32052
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

### enyo / grp-base-spark — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +9 s, 21 content fra
    WAIT ok 11-rect m
    CHECK ok 13-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 15-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 20-plugin: plugin-container 3308: alive (state S, cpu ticks 748 to 762)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1796069278967 1796069280346 1796069282634 1796069284263 1796069286970 1796069288471 1796069290846 1796069292555 1796069295133 1796069296635 1796069299055
    CHECK ok 16-sound-onsets-min: 11 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796069276595.9 ms by the reads' lowest (1796069276613.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 554 reads, 542 flips | 10 of 10 events paired: the sound -5.0 ms after its picture at the median, from -62.2 to 9.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796069277158.2, 3.9), (1796069304478.7, 12.5), (1796069304615.5, 16.3)] | without the sink's latency: from -62.2 to 9.4 | {"picture": 1796069279014.0, "sound": 1796069278951.8, "offset": -62.2, "offset_mixed": -62.2} | {"picture": 1796069280329.4, "sound": 1796069280331.0, "offset": 1.6, "offset_mixed": 1.6} | {"picture": 1796069282621.5, "sound": 1796069282619.2, "offset": -2.3, "offset_mixed": -2.3} | {"picture": 1796069284261.0, "sound": 1796069284248.4, "offset": -12.6, "offset_mixed": -1
    CHECK ok 17-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 18-av-sync-early-max: the earliest sound -62.2 ms against its picture without the sink's latency (-62.2 with it), the median -5.0 (at most 45 early)
    CHECK ok 19-av-sync-late-max: the latest sound 9.4 ms after its picture, the median -5.0 (at most 125 late)

