# Finger suite report — 2026-12-01T20:19:20

Shells: mochi. Scripts: 1. 140 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | off-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 50.5 ms after it at the median, 167.5 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (204259/969408881) jihad (start) running, process 28553
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (204264/575572436) jihad-mochi (start) running, process 2863
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (204269/295712879) jihad-mojo (start) running, process 30728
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

### mochi / off-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +3 s, load done at +10 s, 11 content frames at +10 s; the GPU path, frames 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 32110: alive (state S, cpu ticks 439 to 460)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796174405892 1796174410536 1796174415064 1796174419848 1796174424445 1796174429368 1796174433942 1796174438516 1796174443091 1796174447758 | tap at 1796174405461 ms: the first sound 431 ms after it | tap at 1796174410221 ms: the first sound 315 ms after it | tap at 1796174414719 ms: the first sound 345 ms after it | tap at 1796174419534 ms: the first sound 314 ms after it | tap at 1796174424084 ms: the first sound 361 ms after it | tap at 1796174429021 ms: the first sound 347 ms after it | tap at 1796174433620 ms: the first sound 322 ms after it | tap at 1796174438152 ms: the first sound 364 ms after it | tap at 1796174442725 ms: the first sound 366 ms after it | tap at 1796174447396 ms: the first sound 362 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796174402444.0 ms by the reads' lowest (1796174402680.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 353 reads, 323 flips | 10 of 10 events paired: the sound 62.9 ms after its picture at the median, from 27.8 to 84.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796174402703.8, 82.0), (1796174403050.7, 15.0), (1796174403344.9, 9.6), (1796174403463.2, 3.6), (1796174457980.8, 6.8), (1796174458440.9, 13.6), (1796174458469.6, 19.1)] | without the sink's latency: from 27.8 to 84.2 | a tap's first changed picture 50.5 ms after it at the median, 167.5 at most | {"tap": 1796174405461.0, "picture_wait": 167.5, "sound_wait": 195.3, "offset": 27.8, "offset_mixed": 27.8} | {"tap": 1796174410221.0, "picture_wait": 49.3, "sound_wait": 81.0, "offset": 31.7, "offset
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound 27.8 ms against its picture without the sink's latency (27.8 with it), the median 62.9 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 84.2 ms after its picture, the median 62.9 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 50.5 ms after it at the median, 167.5 at most (at most 250)

