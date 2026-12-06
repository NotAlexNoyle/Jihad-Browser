# Finger suite report — 2026-12-06T00:03:10

Shells: enyo. Scripts: 1. 111 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | h264-legs | **fail** | 9 ok, 1 failed | CHECK FAIL 29-av-sync-late-max: the latest sound 142.3 ms after its picture, the median 34.9 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (563254/241647486) jihad (start) running, process 9922
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (563258/663230448) jihad-mochi (start) running, process 29855
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (563263/585480224) jihad-mojo (start) running, process 3726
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
DEVICE ok overall: 4% of /tmp used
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

### enyo / h264-legs — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +3 s, load done at +9 s, 7 content frame
    WAIT ok 19-rect m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 23-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 30-plugin: plugin-container 7385: alive (state S, cpu ticks 2634 to 2660)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796533428140 1796533429845 1796533431225 1796533434054 1796533435433 1796533437721 1796533439350 1796533442057 1796533443558 1796533445933 1796533447642 1796533450220 1796533451723 1796533454142
    CHECK ok 24-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 25-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796533427549.9 ms by the reads' lowest (1796533427571.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1068 reads, 1066 flips | 13 of 13 events paired: the sound 34.9 ms after its picture at the median, from 15.9 to 142.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796533427747.9, 3.6), (1796533429402.2, 7.4), (1796533430812.3, 11.6), (1796533445747.3, 15.2), (1796533445865.9, 11.8), (1796533455040.6, 15.8), (1796533455531.8, 22.6), (1796533455582.9, 29.8)] | without the sink's latency: from 15.9 to 142.3 | {"picture": 1796533429711.3, "sound": 1796533429831.6, "offset": 120.3, "offset_mixed": 120.3} | {"picture": 1796533431082.1, "sound": 1796533431214.4, "offset": 132.3, "offset_mixed": 132.3} | {"picture": 1796533433919.3, "sound": 1796533434041.9
    CHECK ok 27-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 28-av-sync-early-max: the earliest sound 15.9 ms against its picture without the sink's latency (15.9 with it), the median 34.9 (at most 45 early)
    CHECK FAIL 29-av-sync-late-max: the latest sound 142.3 ms after its picture, the median 34.9 (at most 125 late)

