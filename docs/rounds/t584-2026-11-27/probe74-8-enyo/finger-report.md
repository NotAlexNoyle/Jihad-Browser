# Finger suite report — 2026-12-05T17:23:12

Shells: enyo. Scripts: 1. 111 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | h264-legs | **pass** | 10 ok, 0 failed | CHECK ok 29-av-sync-late-max: the latest sound 74.5 ms after its picture, the median 30.0 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (539256/603368580) jihad (start) running, process 23064
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (539260/757910801) jihad-mochi (start) running, process 16934
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (539265/559886948) jihad-mojo (start) running, process 11071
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

### enyo / h264-legs — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +9 s, 6 content frame
    WAIT ok 19-rect m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 23-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 30-plugin: plugin-container 20608: alive (state S, cpu ticks 2132 to 2151)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796509433853 1796509436682 1796509438062 1796509440349 1796509441978 1796509444685 1796509446187 1796509448561 1796509450270 1796509452849 1796509454351 1796509456770
    CHECK ok 24-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 25-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796509433158.0 ms by the reads' lowest (1796509433181.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 715 reads, 709 flips | 11 of 11 events paired: the sound 30.0 ms after its picture at the median, from -1.6 to 74.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796509435492.9, 4.0), (1796509461124.3, 9.5), (1796509461153.4, 15.3)] | without the sink's latency: from -1.6 to 74.5 | {"picture": 1796509436611.8, "sound": 1796509436661.4, "offset": 49.6, "offset_mixed": 49.6} | {"picture": 1796509438025.7, "sound": 1796509438040.7, "offset": 15.0, "offset_mixed": 15.0} | {"picture": 1796509440317.2, "sound": 1796509440328.8, "offset": 11.5, "offset_mixed": 11.5} | {"picture": 1796509441902.5, "sound": 1796509441957.9, "offset": 55.4, "offset_mixed": 55.4
    CHECK ok 27-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 28-av-sync-early-max: the earliest sound -1.6 ms against its picture without the sink's latency (-1.6 with it), the median 30.0 (at most 45 early)
    CHECK ok 29-av-sync-late-max: the latest sound 74.5 ms after its picture, the median 30.0 (at most 125 late)

