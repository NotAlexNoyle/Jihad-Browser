# Finger suite report — 2026-12-01T17:59:30

Shells: mochi. Scripts: 1. 144 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | load-keys | **fail** | 9 ok, 2 failed | CHECK FAIL 45-av-sync-early-max: the earliest sound -131.4 ms against its picture without the sink's latency (-131.4 with it), the median 57.4 (at most 45 early) / CHECK FAIL 47-av-sync-picture-wait-max: a tap's first changed picture 56.7 ms after it at the median, 267.4 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (195872/191613765) jihad (start) running, process 26544
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (195876/912426357) jihad-mochi (start) running, process 3826
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (195880/967346060) jihad-mojo (start) running, process 15951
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

### mochi / load-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +3 s, load done at +9 s, 4 content frames at +9 s; the GPU path, frames off
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 601: alive (state S, cpu ticks 426 to 446)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796166018478 1796166024028 1796166029090 1796166034268 1796166039307 1796166044763 1796166050150 1796166055305 1796166060576 1796166065847 | tap at 1796166018110 ms: the first sound 368 ms after it | tap at 1796166023666 ms: the first sound 362 ms after it | tap at 1796166028758 ms: the first sound 332 ms after it | tap at 1796166033924 ms: the first sound 344 ms after it | tap at 1796166038953 ms: the first sound 354 ms after it | tap at 1796166044421 ms: the first sound 342 ms after it | tap at 1796166049806 ms: the first sound 344 ms after it | tap at 1796166054934 ms: the first sound 371 ms after it | tap at 1796166060261 ms: the first sound 315 ms after it | tap at 1796166065545 ms: the first sound 302 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796166014504.7 ms by the reads' lowest (1796166014737.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 361 reads, 315 flips | 10 of 10 events paired: the sound 57.4 ms after its picture at the median, from -131.4 to 82.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796166014760.7, 81.6), (1796166015702.9, 22.8), (1796166015738.6, 17.2), (1796166015848.5, 4.9), (1796166070311.0, 8.7), (1796166070501.2, 13.2), (1796166070532.1, 20.9)] | without the sink's latency: from -131.4 to 82.0 | a tap's first changed picture 56.7 ms after it at the median, 267.4 at most | {"tap": 1796166018110.0, "picture_wait": 267.4, "sound_wait": 136.0, "offset": -131.4, "offset_mixed": -131.4} | {"tap": 1796166023666.0, "picture_wait": 49.1, "sound_wait": 131.2, "offset": 82.
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 45-av-sync-early-max: the earliest sound -131.4 ms against its picture without the sink's latency (-131.4 with it), the median 57.4 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 82.0 ms after its picture, the median 57.4 (at most 125 late)
    CHECK FAIL 47-av-sync-picture-wait-max: a tap's first changed picture 56.7 ms after it at the median, 267.4 at most (at most 250)

