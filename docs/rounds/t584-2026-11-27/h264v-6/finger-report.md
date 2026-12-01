# Finger suite report — 2026-11-29T15:02:53

Shells: enyo. Scripts: 1. 141 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 44.6 ms after it at the median, 132.0 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (12476/252208846) jihad (start) running, process 27643
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (12480/754899658) jihad-mochi (start) running, process 14372
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (12485/495281139) jihad-mojo (start) running, process 20404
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

### enyo / flash-sync-app-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +10 s, 11 content frames at +10 s; the GPU path, frames o
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 23829: alive (state S, cpu ticks 397 to 408)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1795982618329 1795982622254 1795982625945 1795982629568 1795982633167 1795982636975 1795982640899 1795982644893 1795982648492 1795982652323 | tap at 1795982617978 ms: the first sound 351 ms after it | tap at 1795982621876 ms: the first sound 378 ms after it | tap at 1795982625581 ms: the first sound 364 ms after it | tap at 1795982629257 ms: the first sound 311 ms after it | tap at 1795982632856 ms: the first sound 311 ms after it | tap at 1795982636648 ms: the first sound 327 ms after it | tap at 1795982640546 ms: the first sound 353 ms after it | tap at 1795982644529 ms: the first sound 364 ms after it | tap at 1795982648114 ms: the first sound 378 ms after it | tap at 1795982651968 ms: the first sound 355 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1795982615763.7 ms by the reads' lowest (1795982616003.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 368 reads, 340 flips | 10 of 10 events paired: the sound 69.4 ms after its picture at the median, from -20.0 to 104.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795982616026.5, 7.2), (1795982626450.8, 3.7), (1795982671301.1, 7.2), (1795982671791.2, 21.0)] | without the sink's latency: from -20.0 to 104.0 | a tap's first changed picture 44.6 ms after it at the median, 132.0 at most | {"tap": 1795982617978.0, "picture_wait": 132.0, "sound_wait": 112.0, "offset": -20.0, "offset_mixed": -20.0} | {"tap": 1795982621876.0, "picture_wait": 46.7, "sound_wait": 140.7, "offset": 94.0, "offset_mixed": 94.0} | {"tap": 1795982625581.0, "picture_wait": 41.1, "sou
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -20.0 ms against its picture without the sink's latency (-20.0 with it), the median 69.4 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 104.0 ms after its picture, the median 69.4 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 44.6 ms after it at the median, 132.0 at most (at most 250)

