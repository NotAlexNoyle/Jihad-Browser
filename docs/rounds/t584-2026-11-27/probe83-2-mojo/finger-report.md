# Finger suite report — 2026-12-06T06:13:22

Shells: mojo. Scripts: 1. 141 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | legs-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 45-av-sync-early-max: the earliest sound -53.4 ms against its picture without the sink's latency (-53.4 with it), the median 57.7 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (585495/186975622) jihad (start) running, process 24597
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (585500/396495918) jihad-mochi (start) running, process 8812
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (585505/83894880) jihad-mojo (start) running, process 7015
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
DEVICE ok overall: 7% of /tmp used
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

### mojo / legs-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 3686: alive (state S, cpu ticks 427 to 440)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796555646725 1796555649674 1796555652948 1796555656245 1796555659496 1796555662816 1796555666067 1796555669411 1796555672708 1796555676168 | tap at 1796555646383 ms: the first sound 342 ms after it | tap at 1796555649343 ms: the first sound 331 ms after it | tap at 1796555652607 ms: the first sound 341 ms after it | tap at 1796555655905 ms: the first sound 340 ms after it | tap at 1796555659153 ms: the first sound 343 ms after it | tap at 1796555662459 ms: the first sound 357 ms after it | tap at 1796555665739 ms: the first sound 328 ms after it | tap at 1796555669037 ms: the first sound 374 ms after it | tap at 1796555672356 ms: the first sound 352 ms after it | tap at 1796555675804 ms: the first sound 364 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796555644688.2 ms by the reads' lowest (1796555644934.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 353 reads, 335 flips | 10 of 10 events paired: the sound 57.7 ms after its picture at the median, from -53.4 to 89.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796555647443.2, 7.0), (1796555649183.4, 10.1), (1796555658704.6, 13.7), (1796555700504.7, 17.1), (1796555700693.5, 22.0), (1796555700724.3, 29.6)] | without the sink's latency: from -53.4 to 89.5 | a tap's first changed picture 45.9 ms after it at the median, 149.5 at most | {"tap": 1796555646383.0, "picture_wait": 149.5, "sound_wait": 96.1, "offset": -53.4, "offset_mixed": -53.4} | {"tap": 1796555649343.0, "picture_wait": 44.0, "sound_wait": 95.2, "offset": 51.2, "offset_mixed": 51.2} | {"t
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 45-av-sync-early-max: the earliest sound -53.4 ms against its picture without the sink's latency (-53.4 with it), the median 57.7 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 89.5 ms after its picture, the median 57.7 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 45.9 ms after it at the median, 149.5 at most (at most 250)

