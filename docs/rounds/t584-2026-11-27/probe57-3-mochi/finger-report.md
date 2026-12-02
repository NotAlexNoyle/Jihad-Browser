# Finger suite report — 2026-12-02T02:15:24

Shells: mochi. Scripts: 1. 142 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | focus-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 58.0 ms after it at the median, 122.5 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (225621/381114817) jihad (start) running, process 13429
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (225626/281019705) jihad-mochi (start) running, process 19827
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (225631/938779852) jihad-mojo (start) running, process 1693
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

### mochi / focus-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 16753: alive (state S, cpu ticks 426 to 446)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796195761680 1796195765024 1796195768390 1796195772036 1796195775101 1796195778445 1796195781788 1796195785085 1796195788452 1796195791796 | tap at 1796195761338 ms: the first sound 342 ms after it | tap at 1796195764660 ms: the first sound 364 ms after it | tap at 1796195768016 ms: the first sound 374 ms after it | tap at 1796195771697 ms: the first sound 339 ms after it | tap at 1796195774778 ms: the first sound 323 ms after it | tap at 1796195778106 ms: the first sound 339 ms after it | tap at 1796195781438 ms: the first sound 350 ms after it | tap at 1796195784765 ms: the first sound 320 ms after it | tap at 1796195788091 ms: the first sound 361 ms after it | tap at 1796195791492 ms: the first sound 304 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796195759952.7 ms by the reads' lowest (1796195760196.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 362 reads, 303 flips | 10 of 10 events paired: the sound 42.6 ms after its picture at the median, from -25.0 to 83.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796195762708.4, 7.6), (1796195764448.4, 10.8), (1796195774459.6, 14.4), (1796195785840.0, 11.3), (1796195814839.9, 15.7), (1796195815958.2, 22.1), (1796195815990.1, 30.9)] | without the sink's latency: from -25.0 to 83.8 | a tap's first changed picture 58.0 ms after it at the median, 122.5 at most | {"tap": 1796195761338.0, "picture_wait": 122.5, "sound_wait": 97.5, "offset": -25.0, "offset_mixed": -25.0} | {"tap": 1796195764660.0, "picture_wait": 68.3, "sound_wait": 130.0, "offset": 61.7, "
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound -25.0 ms against its picture without the sink's latency (-25.0 with it), the median 42.6 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 83.8 ms after its picture, the median 42.6 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 58.0 ms after it at the median, 122.5 at most (at most 250)

