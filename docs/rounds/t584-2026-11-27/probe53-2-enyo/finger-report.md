# Finger suite report — 2026-12-02T00:49:33

Shells: enyo. Scripts: 1. 141 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | legs-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 51.8 ms after it at the median, 92.4 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (220471/295722926) jihad (start) running, process 14801
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (220475/448562036) jihad-mochi (start) running, process 8256
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (220480/697400257) jihad-mojo (start) running, process 3260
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
    CHECK ok 48-plugin: plugin-container 11689: alive (state S, cpu ticks 484 to 504)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796190612690 1796190615686 1796190618959 1796190622210 1796190625415 1796190628526 1796190631777 1796190634912 1796190638255 1796190641645 | tap at 1796190612280 ms: the first sound 410 ms after it | tap at 1796190615334 ms: the first sound 352 ms after it | tap at 1796190618582 ms: the first sound 377 ms after it | tap at 1796190621848 ms: the first sound 362 ms after it | tap at 1796190625103 ms: the first sound 312 ms after it | tap at 1796190628187 ms: the first sound 339 ms after it | tap at 1796190631469 ms: the first sound 308 ms after it | tap at 1796190634552 ms: the first sound 360 ms after it | tap at 1796190637930 ms: the first sound 325 ms after it | tap at 1796190641275 ms: the first sound 370 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796190610677.4 ms by the reads' lowest (1796190610920.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 359 reads, 345 flips | 10 of 10 events paired: the sound 67.3 ms after its picture at the median, from 28.1 to 88.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796190613432.6, 4.6), (1796190615991.3, 9.1), (1796190624260.9, 12.4), (1796190625022.1, 8.8), (1796190655771.0, 11.9), (1796190656971.9, 8.2), (1796190659521.3, 12.1), (1796190662570.9, 8.7)] | without the sink's latency: from 28.1 to 88.9 | a tap's first changed picture 51.8 ms after it at the median, 92.4 at most | {"tap": 1796190612280.0, "picture_wait": 92.4, "sound_wait": 167.5, "offset": 75.1, "offset_mixed": 75.1} | {"tap": 1796190615334.0, "picture_wait": 46.9, "sound_wait": 116.5, "
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound 28.1 ms against its picture without the sink's latency (28.1 with it), the median 67.3 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 88.9 ms after its picture, the median 67.3 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 51.8 ms after it at the median, 92.4 at most (at most 250)

