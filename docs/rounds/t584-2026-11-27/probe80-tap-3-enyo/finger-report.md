# Finger suite report — 2026-12-06T00:31:48

Shells: enyo. Scripts: 1. 141 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | legs-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 43.2 ms after it at the median, 88.6 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (565001/213695148) jihad (start) running, process 23130
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (565006/686391740) jihad-mochi (start) running, process 16493
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (565011/539108775) jihad-mojo (start) running, process 23270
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 19969: alive (state S, cpu ticks 416 to 432)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796535148758 1796535152009 1796535155260 1796535158534 1796535161738 1796535164989 1796535168217 1796535171560 1796535174811 1796535178132 | tap at 1796535148426 ms: the first sound 332 ms after it | tap at 1796535151680 ms: the first sound 329 ms after it | tap at 1796535154915 ms: the first sound 345 ms after it | tap at 1796535158175 ms: the first sound 359 ms after it | tap at 1796535161426 ms: the first sound 312 ms after it | tap at 1796535164640 ms: the first sound 349 ms after it | tap at 1796535167893 ms: the first sound 324 ms after it | tap at 1796535171183 ms: the first sound 377 ms after it | tap at 1796535174469 ms: the first sound 342 ms after it | tap at 1796535177786 ms: the first sound 346 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796535146780.5 ms by the reads' lowest (1796535147022.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 362 reads, 354 flips | 10 of 10 events paired: the sound 69.4 ms after its picture at the median, from 2.3 to 98.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796535149536.5, 7.8), (1796535152096.8, 11.3), (1796535201178.0, 16.4), (1796535202785.9, 22.1), (1796535202817.9, 30.9)] | without the sink's latency: from 2.3 to 98.5 | a tap's first changed picture 43.2 ms after it at the median, 88.6 at most | {"tap": 1796535148426.0, "picture_wait": 88.6, "sound_wait": 91.0, "offset": 2.3, "offset_mixed": 2.3} | {"tap": 1796535151680.0, "picture_wait": 44.3, "sound_wait": 96.2, "offset": 51.9, "offset_mixed": 51.9} | {"tap": 1796535154915.0, "picture_wait
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound 2.3 ms against its picture without the sink's latency (2.3 with it), the median 69.4 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 98.5 ms after its picture, the median 69.4 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 43.2 ms after it at the median, 88.6 at most (at most 250)

