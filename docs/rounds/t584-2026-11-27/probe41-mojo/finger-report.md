# Finger suite report — 2026-12-01T19:20:19

Shells: mojo. Scripts: 1. 141 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | first-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 45-av-sync-early-max: the earliest sound -49.0 ms against its picture without the sink's latency (-49.0 with it), the median 63.9 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (200718/998466751) jihad (start) running, process 23366
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (200724/329060823) jihad-mochi (start) running, process 24314
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (200729/394206602) jihad-mojo (start) running, process 29818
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

### mojo / first-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 26737: alive (state S, cpu ticks 414 to 434)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796170865504 1796170870728 1796170875651 1796170880620 1796170885868 1796170891185 1796170896294 1796170901681 1796170906859 1796170911874 | tap at 1796170865161 ms: the first sound 343 ms after it | tap at 1796170870381 ms: the first sound 347 ms after it | tap at 1796170875258 ms: the first sound 393 ms after it | tap at 1796170880268 ms: the first sound 352 ms after it | tap at 1796170885538 ms: the first sound 330 ms after it | tap at 1796170890809 ms: the first sound 376 ms after it | tap at 1796170895933 ms: the first sound 361 ms after it | tap at 1796170901343 ms: the first sound 338 ms after it | tap at 1796170906503 ms: the first sound 356 ms after it | tap at 1796170911509 ms: the first sound 365 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796170861583.2 ms by the reads' lowest (1796170861817.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 358 reads, 337 flips | 10 of 10 events paired: the sound 63.9 ms after its picture at the median, from -49.0 to 88.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796170861840.3, 86.9), (1796170862726.2, 35.1), (1796170866895.5, 3.3), (1796170893343.1, 7.0), (1796170910753.3, 3.7), (1796170916463.9, 6.8), (1796170917391.6, 10.8), (1796170917582.6, 16.1)] | without the sink's latency: from -49.0 to 88.6 | a tap's first changed picture 60.3 ms after it at the median, 199.0 at most | {"tap": 1796170865161.0, "picture_wait": 160.8, "sound_wait": 111.8, "offset": -49.0, "offset_mixed": -49.0} | {"tap": 1796170870381.0, "picture_wait": 46.3, "sound_wait": 1
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 45-av-sync-early-max: the earliest sound -49.0 ms against its picture without the sink's latency (-49.0 with it), the median 63.9 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 88.6 ms after its picture, the median 63.9 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 60.3 ms after it at the median, 199.0 at most (at most 250)

