# Finger suite report — 2026-12-05T16:18:44

Shells: enyo. Scripts: 1. 118 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | h264-legs | **pass** | 10 ok, 0 failed | CHECK ok 29-av-sync-late-max: the latest sound 73.7 ms after its picture, the median 36.5 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (535393/884804736) jihad (start) running, process 13572
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (535399/469588289) jihad-mochi (start) running, process 7710
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (535405/573295548) jihad-mojo (start) running, process 1757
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +9 s, 8 content frame
    WAIT ok 19-rect m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 23-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 30-plugin: plugin-container 11159: alive (state S, cpu ticks 2194 to 2212)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1796505565765 1796505567144 1796505569431 1796505571061 1796505573768 1796505575269 1796505577644 1796505579353 1796505581931 1796505583433 1796505585853
    CHECK ok 24-sound-onsets-min: 11 sounds begin (at least 8)
    CHECK ok 25-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796505562942.2 ms by the reads' lowest (1796505562972.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 713 reads, 704 flips | 11 of 11 events paired: the sound 36.5 ms after its picture at the median, from -19.2 to 73.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796505568133.3, 4.4), (1796505570215.9, 7.5), (1796505570971.7, 4.0), (1796505590635.9, 8.1), (1796505590934.9, 12.7), (1796505590964.0, 18.6)] | without the sink's latency: from -19.2 to 73.7 | {"picture": 1796505565708.1, "sound": 1796505565734.9, "offset": 26.9, "offset_mixed": 26.9} | {"picture": 1796505567049.7, "sound": 1796505567114.2, "offset": 64.5, "offset_mixed": 64.5} | {"picture": 1796505569369.0, "sound": 1796505569403.4, "offset": 34.5, "offset_mixed": 34.5} | {"picture": 1796
    CHECK ok 27-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 28-av-sync-early-max: the earliest sound -19.2 ms against its picture without the sink's latency (-19.2 with it), the median 36.5 (at most 45 early)
    CHECK ok 29-av-sync-late-max: the latest sound 73.7 ms after its picture, the median 36.5 (at most 125 late)

