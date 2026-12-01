# Finger suite report — 2026-12-01T02:38:21

Shells: enyo. Scripts: 1. 115 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-video-h264 | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -217.6 ms against its picture without the sink's latency (-217.6 with it), the median 22.6 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (140575/479875440) jihad (start) running, process 10829
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (140580/738728476) jihad-mochi (start) running, process 27288
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (140585/919609956) jihad-mojo (start) running, process 31221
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

### enyo / flash-sync-video-h264 — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +9 s, 6 content frame
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 7447: alive (state S, cpu ticks 2513 to 2530)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1796110743447 1796110744827 1796110747114 1796110748743 1796110751450 1796110752952 1796110755326 1796110757035 1796110759614 1796110761116 1796110763535
    CHECK ok 22-sound-onsets-min: 11 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796110741046.0 ms by the reads' lowest (1796110741064.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 786 reads, 777 flips | 11 of 11 events paired: the sound 22.6 ms after its picture at the median, from -217.6 to 70.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796110742911.3, 3.3), (1796110748475.0, 7.6), (1796110749882.9, 4.2), (1796110768928.3, 11.7), (1796110769089.4, 40.2)] | without the sink's latency: from -217.6 to 70.8 | {"picture": 1796110743408.3, "sound": 1796110743430.9, "offset": 22.6, "offset_mixed": 22.6} | {"picture": 1796110744739.3, "sound": 1796110744810.1, "offset": 70.8, "offset_mixed": 70.8} | {"picture": 1796110747062.0, "sound": 1796110747097.6, "offset": 35.6, "offset_mixed": 35.6} | {"picture": 1796110748727.4, "sound": 
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -217.6 ms against its picture without the sink's latency (-217.6 with it), the median 22.6 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 70.8 ms after its picture, the median 22.6 (at most 125 late)

