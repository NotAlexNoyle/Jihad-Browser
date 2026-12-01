# Finger suite report — 2026-11-29T13:28:33

Shells: mochi. Scripts: 1. 141 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | flash-sync-app-keys | **fail** | 9 ok, 2 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -383.1 ms against its picture without the sink's latency (-383.1 with it), the median 69.0 (at most 45 early) / CHECK FAIL 45-av-sync-picture-wait-max: a tap's first changed picture 43.6 ms after it at the median, 493.0 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (06815/187624460) jihad (start) running, process 7018
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (06820/681959423) jihad-mochi (start) running, process 14041
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (06825/347518532) jihad-mojo (start) running, process 14814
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

### mochi / flash-sync-app-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +3 s, load done at +10 s, 7 content frames at +10 s; the GPU path, frames o
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 10443: alive (state S, cpu ticks 394 to 406)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1795976956924 1795976961290 1795976965841 1795976970485 1795976974966 1795976979216 1795976983929 1795976988341 1795976992799 1795976997211 | tap at 1795976956561 ms: the first sound 363 ms after it | tap at 1795976960909 ms: the first sound 381 ms after it | tap at 1795976965464 ms: the first sound 377 ms after it | tap at 1795976970083 ms: the first sound 402 ms after it | tap at 1795976974617 ms: the first sound 349 ms after it | tap at 1795976978870 ms: the first sound 346 ms after it | tap at 1795976983558 ms: the first sound 371 ms after it | tap at 1795976987995 ms: the first sound 346 ms after it | tap at 1795976992458 ms: the first sound 341 ms after it | tap at 1795976996838 ms: the first sound 373 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1795976954208.6 ms by the reads' lowest (1795976954462.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 349 reads, 322 flips | 10 of 10 events paired: the sound 69.0 ms after its picture at the median, from -383.1 to 111.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795976957939.0, 4.3), (1795976966480.1, 7.4), (1795977010021.3, 13.1), (1795977010240.3, 25.2)] | without the sink's latency: from -383.1 to 111.9 | a tap's first changed picture 43.6 ms after it at the median, 493.0 at most | {"tap": 1795976956561.0, "picture_wait": 493.0, "sound_wait": 110.0, "offset": -383.1, "offset_mixed": -383.1} | {"tap": 1795976960909.0, "picture_wait": 39.5, "sound_wait": 133.0, "offset": 93.5, "offset_mixed": 93.5} | {"tap": 1795976965464.0, "picture_wait": 43.4,
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -383.1 ms against its picture without the sink's latency (-383.1 with it), the median 69.0 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 111.9 ms after its picture, the median 69.0 (at most 125 late)
    CHECK FAIL 45-av-sync-picture-wait-max: a tap's first changed picture 43.6 ms after it at the median, 493.0 at most (at most 250)

