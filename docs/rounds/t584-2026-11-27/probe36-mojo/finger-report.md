# Finger suite report — 2026-12-01T17:31:42

Shells: mojo. Scripts: 1. 144 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | first-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 54.7 ms after it at the median, 174.6 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (194204/454384756) jihad (start) running, process 27255
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (194210/45767866) jihad-mochi (start) running, process 7178
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (194214/147137494) jihad-mojo (start) running, process 16845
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
DEVICE ok overall: 5% of /tmp used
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

### mojo / first-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 13823: alive (state S, cpu ticks 423 to 438)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796164344315 1796164349122 1796164353766 1796164358828 1796164363588 1796164368394 1796164373526 1796164378332 1796164383510 1796164388572 | tap at 1796164343871 ms: the first sound 444 ms after it | tap at 1796164348792 ms: the first sound 330 ms after it | tap at 1796164353437 ms: the first sound 329 ms after it | tap at 1796164358438 ms: the first sound 390 ms after it | tap at 1796164363249 ms: the first sound 339 ms after it | tap at 1796164368043 ms: the first sound 351 ms after it | tap at 1796164373157 ms: the first sound 369 ms after it | tap at 1796164377997 ms: the first sound 335 ms after it | tap at 1796164383157 ms: the first sound 353 ms after it | tap at 1796164388262 ms: the first sound 310 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796164340758.8 ms by the reads' lowest (1796164340994.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 357 reads, 333 flips | 10 of 10 events paired: the sound 56.3 ms after its picture at the median, from 9.6 to 78.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796164341017.6, 79.4), (1796164341475.2, 15.6), (1796164341526.6, 10.6), (1796164341637.7, 4.0), (1796164396565.7, 7.9), (1796164396755.4, 13.3), (1796164396788.2, 22.9)] | without the sink's latency: from 9.6 to 78.3 | a tap's first changed picture 54.7 ms after it at the median, 174.6 at most | {"tap": 1796164343871.0, "picture_wait": 174.6, "sound_wait": 208.9, "offset": 34.3, "offset_mixed": 34.3} | {"tap": 1796164348792.0, "picture_wait": 45.6, "sound_wait": 94.7, "offset": 49.1, "offset_
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound 9.6 ms against its picture without the sink's latency (9.6 with it), the median 56.3 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 78.3 ms after its picture, the median 56.3 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 54.7 ms after it at the median, 174.6 at most (at most 250)

