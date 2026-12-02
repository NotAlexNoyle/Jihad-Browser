# Finger suite report — 2026-12-02T00:47:05

Shells: mochi. Scripts: 1. 146 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | legs-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 54.3 ms after it at the median, 119.2 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (220326/541825324) jihad (start) running, process 1258
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (220332/788672286) jihad-mochi (start) running, process 8256
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (220338/56577767) jihad-mojo (start) running, process 3260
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

### mochi / legs-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 12 content frames at +9 s; the GPU path, frames of
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 4769: alive (state S, cpu ticks 433 to 448)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796190464779 1796190468053 1796190471048 1796190474345 1796190477619 1796190480986 1796190484307 1796190487650 1796190491017 1796190494059 | tap at 1796190464419 ms: the first sound 360 ms after it | tap at 1796190467691 ms: the first sound 362 ms after it | tap at 1796190470692 ms: the first sound 356 ms after it | tap at 1796190473975 ms: the first sound 370 ms after it | tap at 1796190477303 ms: the first sound 316 ms after it | tap at 1796190480635 ms: the first sound 351 ms after it | tap at 1796190483986 ms: the first sound 321 ms after it | tap at 1796190487316 ms: the first sound 334 ms after it | tap at 1796190490652 ms: the first sound 365 ms after it | tap at 1796190493707 ms: the first sound 352 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796190462777.0 ms by the reads' lowest (1796190463015.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 355 reads, 322 flips | 10 of 10 events paired: the sound 63.4 ms after its picture at the median, from 2.5 to 88.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796190465531.3, 6.1), (1796190470149.9, 11.4), (1796190470289.2, 8.3), (1796190518590.9, 14.7), (1796190518781.3, 21.0), (1796190518809.2, 25.6)] | without the sink's latency: from 2.5 to 88.1 | a tap's first changed picture 54.3 ms after it at the median, 119.2 at most | {"tap": 1796190464419.0, "picture_wait": 119.2, "sound_wait": 121.7, "offset": 2.5, "offset_mixed": 2.5} | {"tap": 1796190467691.0, "picture_wait": 65.1, "sound_wait": 131.6, "offset": 66.5, "offset_mixed": 66.5} | {"tap": 17
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound 2.5 ms against its picture without the sink's latency (2.5 with it), the median 63.4 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 88.1 ms after its picture, the median 63.4 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 54.3 ms after it at the median, 119.2 at most (at most 250)

