# Finger suite report — 2026-12-01T08:33:16

Shells: enyo. Scripts: 1. 121 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | gap-h264 | **pass** | 8 ok, 0 failed | CHECK ok 21-av-sync-late-max: the latest sound 73.9 ms after its picture, the median 41.0 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (161874/805419759) jihad (start) running, process 5219
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (161881/383798573) jihad-mochi (start) running, process 2988
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (161886/259514868) jihad-mojo (start) running, process 3953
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

### enyo / gap-h264 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +8 s, 3 content frame
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 17-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 22-plugin: plugin-container 2807: alive (state S, cpu ticks 2472 to 2490)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1796132039706 1796132041085 1796132043373 1796132045002 1796132047709 1796132049210 1796132051585 1796132053294 1796132055872 1796132057375 1796132059794
    CHECK ok 18-sound-onsets-min: 11 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796132038031.1 ms by the reads' lowest (1796132038057.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 743 reads, 738 flips | 9 of 9 events paired: the sound 41.0 ms after its picture at the median, from 21.0 to 73.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796132038080.5, 3.1), (1796132065999.5, 9.6), (1796132066049.5, 15.1)] | without the sink's latency: from 21.0 to 73.9 | {"picture": 1796132043323.6, "sound": 1796132043348.5, "offset": 25.0, "offset_mixed": 25.0} | {"picture": 1796132044928.6, "sound": 1796132044977.7, "offset": 49.2, "offset_mixed": 49.2} | {"picture": 1796132047641.7, "sound": 1796132047684.6, "offset": 42.9, "offset_mixed": 42.9} | {"picture": 1796132049145.0, "sound": 1796132049185.8, "offset": 40.8, "offset_mixed": 40.8}
    CHECK ok 19-av-sync-events-min: 9 of 9 events with a sound and a picture (at least 8)
    CHECK ok 20-av-sync-early-max: the earliest sound 21.0 ms against its picture without the sink's latency (21.0 with it), the median 41.0 (at most 45 early)
    CHECK ok 21-av-sync-late-max: the latest sound 73.9 ms after its picture, the median 41.0 (at most 125 late)

