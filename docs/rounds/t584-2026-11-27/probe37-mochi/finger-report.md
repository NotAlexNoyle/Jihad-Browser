# Finger suite report — 2026-12-01T17:37:57

Shells: mochi. Scripts: 1. 151 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | first-keys | **fail** | 9 ok, 2 failed | CHECK FAIL 45-av-sync-early-max: the earliest sound -153.1 ms against its picture without the sink's latency (-153.1 with it), the median 60.5 (at most 45 early) / CHECK FAIL 47-av-sync-picture-wait-max: a tap's first changed picture 52.4 ms after it at the median, 270.5 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (194584/716242904) jihad (start) running, process 26830
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (194589/447763199) jihad-mochi (start) running, process 5126
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (194595/162933124) jihad-mojo (start) running, process 16845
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

### mochi / first-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +10 s, 7 content frames at +10 s; the GPU path, frames o
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 1903: alive (state S, cpu ticks 411 to 426)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796164723661 1796164728700 1796164733761 1796164738823 1796164744048 1796164748878 1796164753731 1796164758746 1796164763924 1796164768940 | tap at 1796164723309 ms: the first sound 352 ms after it | tap at 1796164728360 ms: the first sound 340 ms after it | tap at 1796164733418 ms: the first sound 343 ms after it | tap at 1796164738474 ms: the first sound 349 ms after it | tap at 1796164743677 ms: the first sound 371 ms after it | tap at 1796164748533 ms: the first sound 345 ms after it | tap at 1796164753400 ms: the first sound 331 ms after it | tap at 1796164758377 ms: the first sound 369 ms after it | tap at 1796164763580 ms: the first sound 344 ms after it | tap at 1796164768629 ms: the first sound 311 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796164719839.6 ms by the reads' lowest (1796164720074.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 356 reads, 326 flips | 10 of 10 events paired: the sound 60.5 ms after its picture at the median, from -153.1 to 89.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796164720097.9, 86.3), (1796164720901.1, 6.8), (1796164736897.8, 3.6), (1796164775379.6, 6.9), (1796164775647.1, 10.0), (1796164775676.2, 13.5), (1796164775867.9, 21.8)] | without the sink's latency: from -153.1 to 89.0 | a tap's first changed picture 52.4 ms after it at the median, 270.5 at most | {"tap": 1796164723309.0, "picture_wait": 270.5, "sound_wait": 117.4, "offset": -153.1, "offset_mixed": -153.1} | {"tap": 1796164728360.0, "picture_wait": 50.3, "sound_wait": 107.8, "offset": 57.5
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 45-av-sync-early-max: the earliest sound -153.1 ms against its picture without the sink's latency (-153.1 with it), the median 60.5 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 89.0 ms after its picture, the median 60.5 (at most 125 late)
    CHECK FAIL 47-av-sync-picture-wait-max: a tap's first changed picture 52.4 ms after it at the median, 270.5 at most (at most 250)

