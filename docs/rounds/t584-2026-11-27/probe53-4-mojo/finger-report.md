# Finger suite report — 2026-12-02T00:54:21

Shells: mojo. Scripts: 1. 136 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | legs-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 45-av-sync-early-max: the earliest sound -96.8 ms against its picture without the sink's latency (-96.8 with it), the median 52.0 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (220754/422304945) jihad (start) running, process 14801
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (220759/359469833) jihad-mochi (start) running, process 21435
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (220765/247221387) jihad-mojo (start) running, process 28258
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

### mojo / legs-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 25005: alive (state S, cpu ticks 440 to 462)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796190900670 1796190903944 1796190907264 1796190910538 1796190913859 1796190917179 1796190920499 1796190923750 1796190926931 1796190930182 | tap at 1796190900327 ms: the first sound 343 ms after it | tap at 1796190903638 ms: the first sound 306 ms after it | tap at 1796190906899 ms: the first sound 365 ms after it | tap at 1796190910201 ms: the first sound 337 ms after it | tap at 1796190913524 ms: the first sound 335 ms after it | tap at 1796190916836 ms: the first sound 343 ms after it | tap at 1796190920166 ms: the first sound 333 ms after it | tap at 1796190923434 ms: the first sound 316 ms after it | tap at 1796190926546 ms: the first sound 385 ms after it | tap at 1796190929834 ms: the first sound 348 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796190898454.3 ms by the reads' lowest (1796190898697.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 364 reads, 324 flips | 10 of 10 events paired: the sound 52.0 ms after its picture at the median, from -96.8 to 86.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796190901208.9, 6.1), (1796190902678.3, 9.1), (1796190912469.8, 13.4), (1796190933209.8, 9.5), (1796190952852.2, 14.2), (1796190954458.3, 20.7), (1796190954488.0, 27.1)] | without the sink's latency: from -96.8 to 86.1 | a tap's first changed picture 56.0 ms after it at the median, 196.7 at most | {"tap": 1796190900327.0, "picture_wait": 196.7, "sound_wait": 99.9, "offset": -96.8, "offset_mixed": -96.8} | {"tap": 1796190903638.0, "picture_wait": 48.3, "sound_wait": 71.6, "offset": 23.3, "off
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 45-av-sync-early-max: the earliest sound -96.8 ms against its picture without the sink's latency (-96.8 with it), the median 52.0 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 86.1 ms after its picture, the median 52.0 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 56.0 ms after it at the median, 196.7 at most (at most 250)

