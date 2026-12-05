# Finger suite report — 2026-12-05T13:54:25

Shells: mochi. Scripts: 1. 113 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | h264-legs | **fail** | 9 ok, 1 failed | CHECK FAIL 29-av-sync-late-max: the latest sound 247.5 ms after its picture, the median 209.7 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (526728/807080340) jihad (start) running, process 26504
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (526733/776759154) jihad-mochi (start) running, process 5931
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (526739/344549967) jihad-mojo (start) running, process 32432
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

### mochi / h264-legs — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +9 s, 6 content fram
    WAIT ok 19-rect m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 23-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 30-plugin: plugin-container 3474: alive (state S, cpu ticks 2369 to 2393)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796496901148 1796496902853 1796496904233 1796496907062 1796496908441 1796496910729 1796496912358 1796496915065 1796496916566 1796496918941 1796496920650 1796496923228 1796496924730 1796496927150
    CHECK ok 24-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 25-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796496900461.8 ms by the reads' lowest (1796496900473.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 751 reads, 745 flips | 13 of 13 events paired: the sound 209.7 ms after its picture at the median, from 144.1 to 247.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796496900659.9, 3.8), (1796496900996.6, 8.5), (1796496904660.8, 12.8), (1796496927974.9, 19.7), (1796496928496.9, 31.9)] | without the sink's latency: from 144.1 to 247.5 | {"picture": 1796496902661.3, "sound": 1796496902850.5, "offset": 189.2, "offset_mixed": 189.2} | {"picture": 1796496903993.5, "sound": 1796496904230.1, "offset": 236.5, "offset_mixed": 236.5} | {"picture": 1796496906849.4, "sound": 1796496907062.4, "offset": 212.9, "offset_mixed": 212.9} | {"picture": 1796496908283.9, "
    CHECK ok 27-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 28-av-sync-early-max: the earliest sound 144.1 ms against its picture without the sink's latency (144.1 with it), the median 209.7 (at most 45 early)
    CHECK FAIL 29-av-sync-late-max: the latest sound 247.5 ms after its picture, the median 209.7 (at most 125 late)

