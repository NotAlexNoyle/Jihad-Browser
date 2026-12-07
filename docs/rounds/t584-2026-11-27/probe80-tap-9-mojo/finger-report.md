# Finger suite report — 2026-12-06T00:45:15

Shells: mojo. Scripts: 1. 140 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | legs-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 45-av-sync-early-max: the earliest sound -60.7 ms against its picture without the sink's latency (-60.7 with it), the median 57.5 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (565807/192468770) jihad (start) running, process 24263
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (565812/177401509) jihad-mochi (start) running, process 17987
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (565817/910800027) jihad-mojo (start) running, process 31011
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

### mojo / legs-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 27768: alive (state S, cpu ticks 439 to 457)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796535956421 1796535959695 1796535962969 1796535966313 1796535969540 1796535972837 1796535975879 1796535979130 1796535982404 1796535985794 | tap at 1796535956084 ms: the first sound 337 ms after it | tap at 1796535959375 ms: the first sound 320 ms after it | tap at 1796535962631 ms: the first sound 338 ms after it | tap at 1796535965970 ms: the first sound 343 ms after it | tap at 1796535969197 ms: the first sound 343 ms after it | tap at 1796535972484 ms: the first sound 353 ms after it | tap at 1796535975528 ms: the first sound 351 ms after it | tap at 1796535978793 ms: the first sound 337 ms after it | tap at 1796535982083 ms: the first sound 321 ms after it | tap at 1796535985435 ms: the first sound 359 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796535954385.5 ms by the reads' lowest (1796535954630.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 353 reads, 339 flips | 10 of 10 events paired: the sound 57.5 ms after its picture at the median, from -60.7 to 78.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796535956650.9, 3.6), (1796535957140.6, 7.2), (1796535959701.2, 10.3), (1796535965742.6, 13.3), (1796536010202.0, 17.8), (1796536010391.3, 22.5), (1796536010423.2, 31.2)] | without the sink's latency: from -60.7 to 78.9 | a tap's first changed picture 47.3 ms after it at the median, 153.1 at most | {"tap": 1796535956084.0, "picture_wait": 153.1, "sound_wait": 92.4, "offset": -60.7, "offset_mixed": -60.7} | {"tap": 1796535959375.0, "picture_wait": 43.5, "sound_wait": 83.8, "offset": 40.3, "of
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 45-av-sync-early-max: the earliest sound -60.7 ms against its picture without the sink's latency (-60.7 with it), the median 57.5 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 78.9 ms after its picture, the median 57.5 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 47.3 ms after it at the median, 153.1 at most (at most 250)

