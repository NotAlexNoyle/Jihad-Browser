# Finger suite report — 2026-11-29T08:20:20

Shells: enyo. Scripts: 1. 143 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 41.6 ms after it at the median, 99.5 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (27226/587263913) jihad (start) running, process 24689
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (27230/948015468) jihad-mochi (start) running, process 32340
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (27236/735082282) jihad-mojo (start) running, process 16801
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 21173: alive (state S, cpu ticks 352 to 363)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1795958465422 1795958470553 1795958475104 1795958479911 1795958484392 1795958489315 1795958493750 1795958498510 1795958503270 1795958508100 | tap at 1795958465040 ms: the first sound 382 ms after it | tap at 1795958470202 ms: the first sound 351 ms after it | tap at 1795958474779 ms: the first sound 325 ms after it | tap at 1795958479584 ms: the first sound 327 ms after it | tap at 1795958484011 ms: the first sound 381 ms after it | tap at 1795958488939 ms: the first sound 376 ms after it | tap at 1795958493402 ms: the first sound 348 ms after it | tap at 1795958498140 ms: the first sound 370 ms after it | tap at 1795958502917 ms: the first sound 353 ms after it | tap at 1795958507793 ms: the first sound 307 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1795958461757.0 ms by the reads' lowest (1795958461994.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 372 reads, 348 flips | 10 of 10 events paired: the sound 69.7 ms after its picture at the median, from 32.8 to 106.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795958462017.7, 81.1), (1795958462626.0, 23.8), (1795958467065.7, 3.2), (1795958475766.0, 6.3), (1795958508051.9, 3.2), (1795958510597.4, 7.8), (1795958513646.0, 4.3), (1795958516636.3, 8.4)] | without the sink's latency: from 32.8 to 106.1 | a tap's first changed picture 41.6 ms after it at the median, 99.5 at most | {"tap": 1795958465040.0, "picture_wait": 99.5, "sound_wait": 144.5, "offset": 45.0, "offset_mixed": 45.0} | {"tap": 1795958470202.0, "picture_wait": 52.0, "sound_wait": 118.2, 
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 32.8 ms against its picture without the sink's latency (32.8 with it), the median 69.7 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 106.1 ms after its picture, the median 69.7 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 41.6 ms after it at the median, 99.5 at most (at most 250)

