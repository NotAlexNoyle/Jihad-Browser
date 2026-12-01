# Finger suite report — 2026-11-30T15:40:16

Shells: enyo. Scripts: 1. 128 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | grp-j5000-h264 | **fail** | 7 ok, 1 failed | CHECK FAIL 17-av-sync-events-min: 7 of 7 events with a sound and a picture (at least 8) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (101103/564879086) jihad (start) running, process 14869
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (101107/458005603) jihad-mochi (start) running, process 19617
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (101113/975638047) jihad-mojo (start) running, process 32052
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

### enyo / grp-j5000-h264 — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +8 s, 6 content frame
    WAIT ok 11-rect m
    CHECK ok 13-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 15-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 20-plugin: plugin-container 12192: alive (state S, cpu ticks 2456 to 2469)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796071262464 1796071264752 1796071266381 1796071269088 1796071270589 1796071272964 1796071274673 1796071277251 1796071278753 1796071281173
    CHECK ok 16-sound-onsets-min: 10 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796071261078.3 ms by the reads' lowest (1796071261112.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 626 reads, 617 flips | 7 of 7 events paired: the sound 76.9 ms after its picture at the median, from 5.9 to 112.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796071262779.2, 4.4), (1796071288799.6, 10.5), (1796071289096.7, 15.2)] | without the sink's latency: from 5.9 to 112.4 | {"picture": 1796071269019.6, "sound": 1796071269054.1, "offset": 34.4, "offset_mixed": 34.4} | {"picture": 1796071270549.4, "sound": 1796071270555.3, "offset": 5.9, "offset_mixed": 5.9} | {"picture": 1796071272887.1, "sound": 1796071272930.6, "offset": 43.5, "offset_mixed": 43.5} | {"picture": 1796071274526.9, "sound": 1796071274639.3, "offset": 112.4, "offset_mixed": 112.4}
    CHECK FAIL 17-av-sync-events-min: 7 of 7 events with a sound and a picture (at least 8)
    CHECK ok 18-av-sync-early-max: the earliest sound 5.9 ms against its picture without the sink's latency (5.9 with it), the median 76.9 (at most 45 early)
    CHECK ok 19-av-sync-late-max: the latest sound 112.4 ms after its picture, the median 76.9 (at most 125 late)

