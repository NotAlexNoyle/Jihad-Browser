# Finger suite report — 2026-12-06T06:58:48

Shells: mojo. Scripts: 1. 173 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | legs-keys-pretap30 | **pass** | 11 ok, 0 failed | CHECK ok 52-av-sync-picture-wait-max: a tap's first changed picture 47.5 ms after it at the median, 75.4 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (588253/701681459) jihad (start) running, process 7405
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (588258/511246938) jihad-mochi (start) running, process 18960
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (588263/71711827) jihad-mojo (start) running, process 1706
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
DEVICE ok overall: 7% of /tmp used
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

### mojo / legs-keys-pretap30 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off 
    WAIT ok 20-rect m
    WAIT ok 21-still m
    CHECK ok 44-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 53-plugin: plugin-container 30466: alive (state S, cpu ticks 547 to 559)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796558403975 1796558407249 1796558410616 1796558413936 1796558417025 1796558420368 1796558423735 1796558427195 1796558430678 1796558433998 | tap at 1796558403646 ms: the first sound 329 ms after it | tap at 1796558406924 ms: the first sound 325 ms after it | tap at 1796558410256 ms: the first sound 360 ms after it | tap at 1796558413569 ms: the first sound 367 ms after it | tap at 1796558416698 ms: the first sound 327 ms after it | tap at 1796558420029 ms: the first sound 339 ms after it | tap at 1796558423410 ms: the first sound 325 ms after it | tap at 1796558426866 ms: the first sound 329 ms after it | tap at 1796558430328 ms: the first sound 350 ms after it | tap at 1796558433652 ms: the first sound 346 ms after it
    CHECK ok 46-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 47-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 48-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796558401802.1 ms by the reads' lowest (1796558402048.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 348 reads, 338 flips | 10 of 10 events paired: the sound 50.4 ms after its picture at the median, from 7.7 to 77.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796558404557.1, 4.5), (1796558407119.0, 7.6), (1796558415817.5, 11.8), (1796558418814.9, 7.6), (1796558441616.5, 10.6), (1796558448145.3, 6.9), (1796558450646.5, 11.4), (1796558450975.3, 8.4)] | without the sink's latency: from 7.7 to 77.4 | a tap's first changed picture 47.5 ms after it at the median, 75.4 at most | {"tap": 1796558403646.0, "picture_wait": 75.4, "sound_wait": 83.1, "offset": 7.7, "offset_mixed": 7.7} | {"tap": 1796558406924.0, "picture_wait": 45.6, "sound_wait": 86.2, "offset
    CHECK ok 49-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 50-av-sync-early-max: the earliest sound 7.7 ms against its picture without the sink's latency (7.7 with it), the median 50.4 (at most 45 early)
    CHECK ok 51-av-sync-late-max: the latest sound 77.4 ms after its picture, the median 50.4 (at most 125 late)
    CHECK ok 52-av-sync-picture-wait-max: a tap's first changed picture 47.5 ms after it at the median, 75.4 at most (at most 250)

