# Finger suite report — 2026-12-05T16:38:28

Shells: enyo. Scripts: 1. 110 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | h264-legs | **fail** | 9 ok, 1 failed | CHECK FAIL 28-av-sync-early-max: the earliest sound -63.5 ms against its picture without the sink's latency (-63.5 with it), the median 37.3 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (536570/990313545) jihad (start) running, process 22289
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (536575/757445543) jihad-mochi (start) running, process 16280
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (536580/874578135) jihad-mojo (start) running, process 12372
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

### enyo / h264-legs — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +9 s, 8 content frame
    WAIT ok 19-rect m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 23-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 30-plugin: plugin-container 19817: alive (state S, cpu ticks 2327 to 2343)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796506746942 1796506749771 1796506751150 1796506753438 1796506755067 1796506757774 1796506759275 1796506761650 1796506763359 1796506765937 1796506767440 1796506769859
    CHECK ok 24-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 25-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796506746764.7 ms by the reads' lowest (1796506746795.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 695 reads, 690 flips | 11 of 11 events paired: the sound 37.3 ms after its picture at the median, from -63.5 to 59.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796506755244.9, 4.3), (1796506774754.3, 9.6), (1796506774785.5, 17.5)] | without the sink's latency: from -63.5 to 59.2 | {"picture": 1796506749682.0, "sound": 1796506749741.2, "offset": 59.2, "offset_mixed": 59.2} | {"picture": 1796506751072.9, "sound": 1796506751120.6, "offset": 47.7, "offset_mixed": 47.7} | {"picture": 1796506753370.8, "sound": 1796506753408.1, "offset": 37.3, "offset_mixed": 37.3} | {"picture": 1796506755016.3, "sound": 1796506755037.3, "offset": 20.9, "offset_mixed": 20
    CHECK ok 27-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK FAIL 28-av-sync-early-max: the earliest sound -63.5 ms against its picture without the sink's latency (-63.5 with it), the median 37.3 (at most 45 early)
    CHECK ok 29-av-sync-late-max: the latest sound 59.2 ms after its picture, the median 37.3 (at most 125 late)

