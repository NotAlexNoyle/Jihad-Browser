# Finger suite report — 2026-12-01T17:11:11

Shells: mojo. Scripts: 1. 144 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | first-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 45-av-sync-early-max: the earliest sound -55.6 ms against its picture without the sink's latency (-55.6 with it), the median 49.4 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (192973/615203660) jihad (start) running, process 17998
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (192977/940245289) jihad-mochi (start) running, process 25285
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (192984/46612843) jihad-mojo (start) running, process 31936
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

### mojo / first-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 28770: alive (state S, cpu ticks 417 to 435)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796163113799 1796163118327 1796163122901 1796163127452 1796163131864 1796163136252 1796163140594 1796163145308 1796163149929 1796163154294 | tap at 1796163113439 ms: the first sound 360 ms after it | tap at 1796163117996 ms: the first sound 331 ms after it | tap at 1796163122537 ms: the first sound 364 ms after it | tap at 1796163127096 ms: the first sound 356 ms after it | tap at 1796163131555 ms: the first sound 309 ms after it | tap at 1796163135907 ms: the first sound 345 ms after it | tap at 1796163140254 ms: the first sound 340 ms after it | tap at 1796163144979 ms: the first sound 329 ms after it | tap at 1796163149597 ms: the first sound 332 ms after it | tap at 1796163153969 ms: the first sound 325 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796163110554.1 ms by the reads' lowest (1796163110792.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 352 reads, 335 flips | 10 of 10 events paired: the sound 49.4 ms after its picture at the median, from -55.6 to 78.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796163110815.7, 81.8), (1796163111021.2, 38.9), (1796163111052.1, 18.0), (1796163115861.6, 3.3), (1796163159882.9, 7.4), (1796163166362.4, 10.8), (1796163166552.1, 14.7), (1796163166583.6, 23.0)] | without the sink's latency: from -55.6 to 78.6 | a tap's first changed picture 50.0 ms after it at the median, 177.3 at most | {"tap": 1796163113439.0, "picture_wait": 177.3, "sound_wait": 121.6, "offset": -55.6, "offset_mixed": -55.6} | {"tap": 1796163117996.0, "picture_wait": 46.1, "sound_wait":
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 45-av-sync-early-max: the earliest sound -55.6 ms against its picture without the sink's latency (-55.6 with it), the median 49.4 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 78.6 ms after its picture, the median 49.4 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 50.0 ms after it at the median, 177.3 at most (at most 250)

