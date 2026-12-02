# Finger suite report — 2026-12-01T16:55:48

Shells: mochi. Scripts: 1. 138 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | first-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 53.5 ms after it at the median, 86.6 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (192043/58988878) jihad (start) running, process 25750
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (192048/890744728) jihad-mochi (start) running, process 32266
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (192054/289795542) jihad-mojo (start) running, process 27667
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

### mochi / first-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 29162: alive (state S, cpu ticks 445 to 464)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796162189475 1796162193446 1796162197649 1796162202223 1796162206565 1796162210838 1796162214855 1796162219197 1796162223446 1796162227835 | tap at 1796162189136 ms: the first sound 339 ms after it | tap at 1796162193128 ms: the first sound 318 ms after it | tap at 1796162197299 ms: the first sound 350 ms after it | tap at 1796162201858 ms: the first sound 365 ms after it | tap at 1796162206209 ms: the first sound 356 ms after it | tap at 1796162210474 ms: the first sound 364 ms after it | tap at 1796162214493 ms: the first sound 362 ms after it | tap at 1796162218868 ms: the first sound 329 ms after it | tap at 1796162223075 ms: the first sound 371 ms after it | tap at 1796162227510 ms: the first sound 325 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796162186495.4 ms by the reads' lowest (1796162186732.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 359 reads, 326 flips | 10 of 10 events paired: the sound 65.3 ms after its picture at the median, from 16.1 to 92.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796162186756.0, 3.8), (1796162242301.9, 9.0), (1796162242491.5, 12.8), (1796162242523.9, 22.0)] | without the sink's latency: from 16.1 to 92.4 | a tap's first changed picture 53.5 ms after it at the median, 86.6 at most | {"tap": 1796162189136.0, "picture_wait": 86.6, "sound_wait": 102.7, "offset": 16.1, "offset_mixed": 16.1} | {"tap": 1796162193128.0, "picture_wait": 60.7, "sound_wait": 82.3, "offset": 21.6, "offset_mixed": 21.6} | {"tap": 1796162197299.0, "picture_wait": 56.7, "sound_wait"
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound 16.1 ms against its picture without the sink's latency (16.1 with it), the median 65.3 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 92.4 ms after its picture, the median 65.3 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 53.5 ms after it at the median, 86.6 at most (at most 250)

