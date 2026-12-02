# Finger suite report — 2026-12-01T22:34:32

Shells: mochi. Scripts: 1. 144 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | legs-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 51.5 ms after it at the median, 159.8 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (212374/781099012) jihad (start) running, process 28670
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (212379/171465678) jihad-mochi (start) running, process 20968
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (212384/478232048) jihad-mojo (start) running, process 14273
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

### mochi / legs-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 17665: alive (state S, cpu ticks 431 to 447)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796182514290 1796182518794 1796182523531 1796182527989 1796182532494 1796182537092 1796182541689 1796182546728 1796182551720 1796182556736 | tap at 1796182513924 ms: the first sound 366 ms after it | tap at 1796182518436 ms: the first sound 358 ms after it | tap at 1796182523174 ms: the first sound 357 ms after it | tap at 1796182527623 ms: the first sound 366 ms after it | tap at 1796182532167 ms: the first sound 327 ms after it | tap at 1796182536752 ms: the first sound 340 ms after it | tap at 1796182541354 ms: the first sound 335 ms after it | tap at 1796182546417 ms: the first sound 311 ms after it | tap at 1796182551400 ms: the first sound 320 ms after it | tap at 1796182556366 ms: the first sound 370 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796182510912.3 ms by the reads' lowest (1796182511147.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 349 reads, 322 flips | 10 of 10 events paired: the sound 49.8 ms after its picture at the median, from -28.8 to 88.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796182511170.6, 79.9), (1796182511515.2, 8.7), (1796182520949.6, 3.5), (1796182566720.2, 10.3), (1796182566910.3, 14.7), (1796182566939.8, 20.9)] | without the sink's latency: from -28.8 to 88.6 | a tap's first changed picture 51.5 ms after it at the median, 159.8 at most | {"tap": 1796182513924.0, "picture_wait": 159.8, "sound_wait": 130.9, "offset": -28.8, "offset_mixed": -28.8} | {"tap": 1796182518436.0, "picture_wait": 62.0, "sound_wait": 125.7, "offset": 63.7, "offset_mixed": 63.7} | {"
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound -28.8 ms against its picture without the sink's latency (-28.8 with it), the median 49.8 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 88.6 ms after its picture, the median 49.8 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 51.5 ms after it at the median, 159.8 at most (at most 250)

