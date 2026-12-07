# Finger suite report — 2026-12-06T04:16:52

Shells: mojo. Scripts: 1. 137 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | legs-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 43.0 ms after it at the median, 179.2 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (578502/392991346) jihad (start) running, process 5662
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (578506/940978606) jihad-mochi (start) running, process 26188
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (578512/316575641) jihad-mojo (start) running, process 12778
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

### mojo / legs-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 9425: alive (state S, cpu ticks 424 to 438)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796548650137 1796548653202 1796548656430 1796548659681 1796548663048 1796548665997 1796548669271 1796548672591 1796548675842 1796548678930 | tap at 1796548649732 ms: the first sound 405 ms after it | tap at 1796548652888 ms: the first sound 314 ms after it | tap at 1796548656094 ms: the first sound 336 ms after it | tap at 1796548659339 ms: the first sound 342 ms after it | tap at 1796548662696 ms: the first sound 352 ms after it | tap at 1796548665678 ms: the first sound 319 ms after it | tap at 1796548668954 ms: the first sound 317 ms after it | tap at 1796548672247 ms: the first sound 344 ms after it | tap at 1796548675508 ms: the first sound 334 ms after it | tap at 1796548678625 ms: the first sound 305 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796548648099.7 ms by the reads' lowest (1796548648340.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 349 reads, 337 flips | 10 of 10 events paired: the sound 54.3 ms after its picture at the median, from -14.1 to 78.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796548650364.2, 3.1), (1796548650853.6, 7.3), (1796548670334.9, 10.5), (1796548703921.4, 16.4), (1796548704107.2, 24.1), (1796548704135.3, 29.0)] | without the sink's latency: from -14.1 to 78.4 | a tap's first changed picture 43.0 ms after it at the median, 179.2 at most | {"tap": 1796548649732.0, "picture_wait": 179.2, "sound_wait": 165.1, "offset": -14.1, "offset_mixed": -14.1} | {"tap": 1796548652888.0, "picture_wait": 44.0, "sound_wait": 82.6, "offset": 38.7, "offset_mixed": 38.7} | {"t
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound -14.1 ms against its picture without the sink's latency (-14.1 with it), the median 54.3 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 78.4 ms after its picture, the median 54.3 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 43.0 ms after it at the median, 179.2 at most (at most 250)

