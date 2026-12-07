# Finger suite report — 2026-12-06T06:49:05

Shells: mojo. Scripts: 1. 193 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | legs-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 46-av-sync-late-max: the latest sound 306.9 ms after its picture, the median 50.8 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (587681/98767941) jihad (start) running, process 7405
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (587689/688714013) jihad-mochi (start) running, process 18960
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (587697/450579196) jihad-mojo (start) running, process 12449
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
DEVICE ok overall: 12% of /tmp used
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

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +25 s, 9 content frames at +25 s; the GPU path, frames of
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 17349: alive (state S, cpu ticks 409 to 422)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796557817319 1796557820802 1796557824610 1796557828580 1796557832504 1796557836475 1796557840562 1796557844857 1796557848735 1796557852868 | tap at 1796557816653 ms: the first sound 666 ms after it | tap at 1796557820473 ms: the first sound 329 ms after it | tap at 1796557824240 ms: the first sound 370 ms after it | tap at 1796557828274 ms: the first sound 306 ms after it | tap at 1796557832153 ms: the first sound 351 ms after it | tap at 1796557836097 ms: the first sound 378 ms after it | tap at 1796557840180 ms: the first sound 382 ms after it | tap at 1796557844390 ms: the first sound 467 ms after it | tap at 1796557848384 ms: the first sound 351 ms after it | tap at 1796557852469 ms: the first sound 399 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796557814553.9 ms by the reads' lowest (1796557814793.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 382 reads, 282 flips | 10 of 10 events paired: the sound 50.8 ms after its picture at the median, from -14.7 to 306.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796557817307.0, 4.1), (1796557818286.2, 8.6), (1796557832217.3, 11.7), (1796557870529.4, 15.4), (1796557870556.9, 19.8), (1796557870588.3, 27.9)] | without the sink's latency: from -14.7 to 306.9 | a tap's first changed picture 100.7 ms after it at the median, 246.7 at most | {"tap": 1796557816653.0, "picture_wait": 119.5, "sound_wait": 426.4, "offset": 306.9, "offset_mixed": 306.9} | {"tap": 1796557820473.0, "picture_wait": 47.0, "sound_wait": 99.8, "offset": 52.8, "offset_mixed": 52.8} | 
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound -14.7 ms against its picture without the sink's latency (-14.7 with it), the median 50.8 (at most 45 early)
    CHECK FAIL 46-av-sync-late-max: the latest sound 306.9 ms after its picture, the median 50.8 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 100.7 ms after it at the median, 246.7 at most (at most 250)

