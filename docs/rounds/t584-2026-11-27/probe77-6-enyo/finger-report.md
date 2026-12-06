# Finger suite report — 2026-12-05T20:12:38

Shells: enyo. Scripts: 1. 138 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | legs-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 42.6 ms after it at the median, 84.8 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (549449/347555197) jihad (start) running, process 29459
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (549454/460434308) jihad-mochi (start) running, process 22522
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (549459/258250306) jihad-mojo (start) running, process 20184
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

### enyo / legs-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 26114: alive (state S, cpu ticks 451 to 471)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796519598604 1796519601576 1796519605662 1796519608890 1796519612094 1796519615299 1796519618619 1796519621661 1796519625051 1796519628302 | tap at 1796519598259 ms: the first sound 345 ms after it | tap at 1796519601274 ms: the first sound 302 ms after it | tap at 1796519605309 ms: the first sound 353 ms after it | tap at 1796519608523 ms: the first sound 367 ms after it | tap at 1796519611757 ms: the first sound 337 ms after it | tap at 1796519614993 ms: the first sound 306 ms after it | tap at 1796519618296 ms: the first sound 323 ms after it | tap at 1796519621334 ms: the first sound 327 ms after it | tap at 1796519624701 ms: the first sound 350 ms after it | tap at 1796519627989 ms: the first sound 313 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796519596526.8 ms by the reads' lowest (1796519596767.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 378 reads, 332 flips | 10 of 10 events paired: the sound 51.1 ms after its picture at the median, from 19.5 to 94.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796519598792.6, 4.4), (1796519601671.9, 8.0), (1796519651388.9, 11.6), (1796519652339.5, 15.2), (1796519652533.8, 23.7)] | without the sink's latency: from 19.5 to 94.0 | a tap's first changed picture 42.6 ms after it at the median, 84.8 at most | {"tap": 1796519598259.0, "picture_wait": 84.8, "sound_wait": 104.3, "offset": 19.5, "offset_mixed": 19.5} | {"tap": 1796519601274.0, "picture_wait": 41.5, "sound_wait": 68.6, "offset": 27.1, "offset_mixed": 27.1} | {"tap": 1796519605309.0, "picture_
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound 19.5 ms against its picture without the sink's latency (19.5 with it), the median 51.1 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 94.0 ms after its picture, the median 51.1 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 42.6 ms after it at the median, 84.8 at most (at most 250)

