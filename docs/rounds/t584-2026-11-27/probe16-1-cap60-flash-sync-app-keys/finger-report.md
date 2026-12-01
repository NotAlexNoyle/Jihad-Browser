# Finger suite report — 2026-12-01T02:08:35

Shells: enyo. Scripts: 1. 146 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | cap60-flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 45-av-sync-early-max: the earliest sound -50.3 ms against its picture without the sink's latency (-50.3 with it), the median 55.1 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (138820/454203928) jihad (start) running, process 8487
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (138825/279977112) jihad-mochi (start) running, process 27288
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (138830/316718296) jihad-mojo (start) running, process 31221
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

### enyo / cap60-flash-sync-app-keys — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 13 content frames at +9 s; the GPU path, frames off
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 4807: alive (state S, cpu ticks 410 to 424)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796108964712 1796108969611 1796108974836 1796108979851 1796108984635 1796108989697 1796108994596 1796108999403 1796109004465 1796109009944 | tap at 1796108964410 ms: the first sound 302 ms after it | tap at 1796108969270 ms: the first sound 341 ms after it | tap at 1796108974492 ms: the first sound 344 ms after it | tap at 1796108979537 ms: the first sound 314 ms after it | tap at 1796108984327 ms: the first sound 308 ms after it | tap at 1796108989377 ms: the first sound 320 ms after it | tap at 1796108994266 ms: the first sound 330 ms after it | tap at 1796108999071 ms: the first sound 332 ms after it | tap at 1796109004099 ms: the first sound 366 ms after it | tap at 1796109009572 ms: the first sound 372 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796108961031.9 ms by the reads' lowest (1796108961266.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 371 reads, 346 flips | 10 of 10 events paired: the sound 55.1 ms after its picture at the median, from -50.3 to 93.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796108961289.3, 83.6), (1796108961992.0, 18.8), (1796108962265.6, 12.6), (1796108962456.7, 9.5), (1796108963195.4, 5.5), (1796109016838.2, 8.8), (1796109017027.9, 12.7), (1796109017060.9, 22.5)] | without the sink's latency: from -50.3 to 93.7 | a tap's first changed picture 46.5 ms after it at the median, 118.1 at most | {"tap": 1796108964410.0, "picture_wait": 118.1, "sound_wait": 67.8, "offset": -50.3, "offset_mixed": -50.3} | {"tap": 1796108969270.0, "picture_wait": 50.4, "sound_wait": 1
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 45-av-sync-early-max: the earliest sound -50.3 ms against its picture without the sink's latency (-50.3 with it), the median 55.1 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 93.7 ms after its picture, the median 55.1 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 46.5 ms after it at the median, 118.1 at most (at most 250)

