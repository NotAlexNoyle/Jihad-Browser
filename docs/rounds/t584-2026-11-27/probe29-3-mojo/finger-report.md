# Finger suite report — 2026-12-01T15:37:40

Shells: mojo. Scripts: 1. 158 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | gap-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 55.3 ms after it at the median, 169.8 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (187372/224383413) jihad (start) running, process 2445
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (187377/266367856) jihad-mochi (start) running, process 9117
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (187384/998360446) jihad-mojo (start) running, process 15699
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

### mojo / gap-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 12745: alive (state S, cpu ticks 423 to 440)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796157510679 1796157514836 1796157519085 1796157523404 1796157528094 1796157532761 1796157537498 1796157541956 1796157546879 1796157551616 | tap at 1796157510252 ms: the first sound 427 ms after it | tap at 1796157514500 ms: the first sound 336 ms after it | tap at 1796157518771 ms: the first sound 314 ms after it | tap at 1796157523083 ms: the first sound 321 ms after it | tap at 1796157527731 ms: the first sound 363 ms after it | tap at 1796157532407 ms: the first sound 354 ms after it | tap at 1796157537146 ms: the first sound 352 ms after it | tap at 1796157541622 ms: the first sound 334 ms after it | tap at 1796157546504 ms: the first sound 375 ms after it | tap at 1796157551239 ms: the first sound 377 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796157507636.5 ms by the reads' lowest (1796157507875.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 364 reads, 332 flips | 10 of 10 events paired: the sound 58.5 ms after its picture at the median, from 20.2 to 93.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796157511196.2, 3.4), (1796157526114.7, 6.7), (1796157553931.3, 3.1), (1796157561595.2, 6.5), (1796157563446.0, 10.6), (1796157563635.2, 15.3), (1796157563674.2, 31.1)] | without the sink's latency: from 20.2 to 93.2 | a tap's first changed picture 55.3 ms after it at the median, 169.8 at most | {"tap": 1796157510252.0, "picture_wait": 169.8, "sound_wait": 189.9, "offset": 20.2, "offset_mixed": 20.2} | {"tap": 1796157514500.0, "picture_wait": 47.8, "sound_wait": 100.0, "offset": 52.2, "offset
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound 20.2 ms against its picture without the sink's latency (20.2 with it), the median 58.5 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 93.2 ms after its picture, the median 58.5 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 55.3 ms after it at the median, 169.8 at most (at most 250)

