# Finger suite report — 2026-11-30T15:13:08

Shells: enyo. Scripts: 1. 120 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | grp-j1000-h264 | **fail** | 6 ok, 2 failed | CHECK FAIL 18-av-sync-early-max: the earliest sound -61.2 ms against its picture without the sink's latency (-61.2 with it), the median 90.6 (at most 45 early) / CHECK FAIL 19-av-sync-late-max: the latest sound 245.8 ms after its picture, the median 90.6 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (99467/137527698) jihad (start) running, process 25076
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (99472/404737476) jihad-mochi (start) running, process 19617
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (99478/150051696) jihad-mojo (start) running, process 32052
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

### enyo / grp-j1000-h264 — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +9 s, 7 content frame
    WAIT ok 11-rect m
    CHECK ok 13-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 15-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 20-plugin: plugin-container 22408: alive (state S, cpu ticks 2217 to 2233)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796069629190 1796069630569 1796069633398 1796069634778 1796069637065 1796069638694 1796069641401 1796069642903 1796069645277 1796069646986 1796069649565 1796069651067 1796069653486
    CHECK ok 16-sound-onsets-min: 13 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796069628539.9 ms by the reads' lowest (1796069628565.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 714 reads, 708 flips | 9 of 9 events paired: the sound 90.6 ms after its picture at the median, from -61.2 to 245.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796069629269.2, 3.5), (1796069634387.5, 7.7), (1796069640050.7, 3.8), (1796069642595.8, 7.7), (1796069650498.8, 4.6), (1796069655934.5, 8.2), (1796069656427.3, 19.8), (1796069656587.8, 44.6)] | without the sink's latency: from -61.2 to 245.8 | {"picture": 1796069636954.8, "sound": 1796069637045.4, "offset": 90.6, "offset_mixed": 90.6} | {"picture": 1796069638549.2, "sound": 1796069638672.0, "offset": 122.8, "offset_mixed": 122.8} | {"picture": 1796069641317.9, "sound": 1796069641379.1, "offse
    CHECK ok 17-av-sync-events-min: 9 of 9 events with a sound and a picture (at least 8)
    CHECK FAIL 18-av-sync-early-max: the earliest sound -61.2 ms against its picture without the sink's latency (-61.2 with it), the median 90.6 (at most 45 early)
    CHECK FAIL 19-av-sync-late-max: the latest sound 245.8 ms after its picture, the median 90.6 (at most 125 late)

