# Finger suite report — 2026-12-01T20:24:07

Shells: enyo. Scripts: 1. 152 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | off-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 49.2 ms after it at the median, 126.6 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (204556/758869712) jihad (start) running, process 16182
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (204562/310951489) jihad-mochi (start) running, process 2863
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (204567/276405266) jihad-mojo (start) running, process 9602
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

### enyo / off-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +4 s, load done at +12 s, 12 content frames at +12 s; the GPU path, frames o
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 13171: alive (state S, cpu ticks 436 to 453)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796174697418 1796174702851 1796174707774 1796174712372 1796174716946 1796174721543 1796174726605 1796174731435 1796174736126 1796174740909 | tap at 1796174697050 ms: the first sound 368 ms after it | tap at 1796174702502 ms: the first sound 349 ms after it | tap at 1796174707445 ms: the first sound 329 ms after it | tap at 1796174712046 ms: the first sound 326 ms after it | tap at 1796174716652 ms: the first sound 294 ms after it | tap at 1796174721215 ms: the first sound 328 ms after it | tap at 1796174726252 ms: the first sound 353 ms after it | tap at 1796174731073 ms: the first sound 362 ms after it | tap at 1796174735799 ms: the first sound 327 ms after it | tap at 1796174740554 ms: the first sound 355 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796174694013.5 ms by the reads' lowest (1796174694248.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 369 reads, 325 flips | 10 of 10 events paired: the sound 45.2 ms after its picture at the median, from 6.7 to 75.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796174694271.4, 79.4), (1796174694648.1, 57.2), (1796174694664.7, 38.3), (1796174694695.5, 19.0), (1796174694777.8, 15.6), (1796174694892.2, 7.4), (1796174703619.6, 3.1), (1796174749549.3, 6.7)] | without the sink's latency: from 6.7 to 75.9 | a tap's first changed picture 49.2 ms after it at the median, 126.6 at most | {"tap": 1796174697050.0, "picture_wait": 126.6, "sound_wait": 133.3, "offset": 6.7, "offset_mixed": 6.7} | {"tap": 1796174702502.0, "picture_wait": 78.2, "sound_wait": 116.7, "
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound 6.7 ms against its picture without the sink's latency (6.7 with it), the median 45.2 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 75.9 ms after its picture, the median 45.2 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 49.2 ms after it at the median, 126.6 at most (at most 250)

