# Finger suite report — 2026-11-29T13:36:50

Shells: mojo. Scripts: 1. 147 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 44.2 ms after it at the median, 151.0 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (07316/554874733) jihad (start) running, process 7018
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (07321/540046436) jihad-mochi (start) running, process 461
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (07327/747081546) jihad-mojo (start) running, process 7549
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

### mojo / flash-sync-app-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 4127: alive (state S, cpu ticks 412 to 426)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1795977455766 1795977460201 1795977464613 1795977469001 1795977473529 1795977478289 1795977483049 1795977487925 1795977492361 1795977497005 | tap at 1795977455416 ms: the first sound 350 ms after it | tap at 1795977459877 ms: the first sound 324 ms after it | tap at 1795977464279 ms: the first sound 334 ms after it | tap at 1795977468671 ms: the first sound 330 ms after it | tap at 1795977473178 ms: the first sound 351 ms after it | tap at 1795977477943 ms: the first sound 346 ms after it | tap at 1795977482698 ms: the first sound 351 ms after it | tap at 1795977487560 ms: the first sound 365 ms after it | tap at 1795977492057 ms: the first sound 304 ms after it | tap at 1795977496677 ms: the first sound 328 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1795977452317.5 ms by the reads' lowest (1795977452556.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 358 reads, 337 flips | 10 of 10 events paired: the sound 54.2 ms after its picture at the median, from -39.6 to 87.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795977452579.9, 80.9), (1795977452976.1, 16.5), (1795977457457.9, 3.3), (1795977466328.3, 8.1), (1795977466658.3, 4.9), (1795977508289.7, 12.0), (1795977508346.3, 22.3)] | without the sink's latency: from -39.6 to 87.6 | a tap's first changed picture 44.2 ms after it at the median, 151.0 at most | {"tap": 1795977455416.0, "picture_wait": 151.0, "sound_wait": 111.4, "offset": -39.6, "offset_mixed": -39.6} | {"tap": 1795977459877.0, "picture_wait": 42.4, "sound_wait": 89.0, "offset": 46.6, "of
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -39.6 ms against its picture without the sink's latency (-39.6 with it), the median 54.2 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 87.6 ms after its picture, the median 54.2 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 44.2 ms after it at the median, 151.0 at most (at most 250)

