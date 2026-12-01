# Finger suite report — 2026-11-29T13:20:14

Shells: enyo. Scripts: 1. 143 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 43.5 ms after it at the median, 109.3 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (06318/30964112) jihad (start) running, process 20164
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (06323/499771519) jihad-mochi (start) running, process 13886
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (06328/707466184) jihad-mojo (start) running, process 14814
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +10 s, 5 content frames at +10 s; the GPU path, frames of
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 16579: alive (state S, cpu ticks 387 to 399)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1795976459346 1795976463092 1795976467086 1795976470615 1795976474400 1795976478162 1795976481761 1795976485522 1795976489446 1795976493208 | tap at 1795976458904 ms: the first sound 442 ms after it | tap at 1795976462784 ms: the first sound 308 ms after it | tap at 1795976466729 ms: the first sound 357 ms after it | tap at 1795976470288 ms: the first sound 327 ms after it | tap at 1795976474083 ms: the first sound 317 ms after it | tap at 1795976477813 ms: the first sound 349 ms after it | tap at 1795976481432 ms: the first sound 329 ms after it | tap at 1795976485189 ms: the first sound 333 ms after it | tap at 1795976489117 ms: the first sound 329 ms after it | tap at 1795976492873 ms: the first sound 335 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1795976457138.5 ms by the reads' lowest (1795976457380.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 361 reads, 334 flips | 10 of 10 events paired: the sound 55.3 ms after its picture at the median, from 31.0 to 91.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795976459890.6, 4.8), (1795976465602.4, 8.0), (1795976512951.5, 13.8), (1795976513171.1, 26.0)] | without the sink's latency: from 31.0 to 91.4 | a tap's first changed picture 43.5 ms after it at the median, 109.3 at most | {"tap": 1795976458904.0, "picture_wait": 109.3, "sound_wait": 200.6, "offset": 91.4, "offset_mixed": 91.4} | {"tap": 1795976462784.0, "picture_wait": 42.7, "sound_wait": 73.7, "offset": 31.0, "offset_mixed": 31.0} | {"tap": 1795976466729.0, "picture_wait": 60.0, "sound_wai
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 31.0 ms against its picture without the sink's latency (31.0 with it), the median 55.3 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 91.4 ms after its picture, the median 55.3 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 43.5 ms after it at the median, 109.3 at most (at most 250)

