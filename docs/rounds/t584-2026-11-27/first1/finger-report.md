# Finger suite report — 2026-11-29T08:08:08

Shells: enyo. Scripts: 1. 144 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 44-av-sync-late-max: the latest sound 132.5 ms after its picture, the median 68.1 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (26495/609049241) jihad (start) running, process 25590
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (26501/52922129) jihad-mochi (start) running, process 32340
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (26505/531816942) jihad-mojo (start) running, process 16801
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

### enyo / flash-sync-app-keys — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +3 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 21637: alive (state S, cpu ticks 366 to 377)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1795957735194 1795957739049 1795957743205 1795957747478 1795957751471 1795957755790 1795957759993 1795957764080 1795957768167 1795957772369 | tap at 1795957734728 ms: the first sound 466 ms after it | tap at 1795957738753 ms: the first sound 296 ms after it | tap at 1795957742896 ms: the first sound 309 ms after it | tap at 1795957747189 ms: the first sound 289 ms after it | tap at 1795957751183 ms: the first sound 288 ms after it | tap at 1795957755511 ms: the first sound 279 ms after it | tap at 1795957759675 ms: the first sound 318 ms after it | tap at 1795957763794 ms: the first sound 286 ms after it | tap at 1795957767859 ms: the first sound 308 ms after it | tap at 1795957772061 ms: the first sound 308 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1795957732566.0 ms by the reads' lowest (1795957732759.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 360 reads, 341 flips | 10 of 10 events paired: the sound 68.1 ms after its picture at the median, from 45.6 to 132.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795957736892.7, 3.9), (1795957743581.8, 7.1), (1795957788432.0, 16.2), (1795957788593.5, 21.0)] | without the sink's latency: from 45.6 to 132.5 | a tap's first changed picture 41.9 ms after it at the median, 140.6 at most | {"tap": 1795957734728.0, "picture_wait": 140.6, "sound_wait": 273.2, "offset": 132.5, "offset_mixed": 132.5} | {"tap": 1795957738753.0, "picture_wait": 41.5, "sound_wait": 107.8, "offset": 66.3, "offset_mixed": 66.3} | {"tap": 1795957742896.0, "picture_wait": 51.2, "soun
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 45.6 ms against its picture without the sink's latency (45.6 with it), the median 68.1 (at most 45 early)
    CHECK FAIL 44-av-sync-late-max: the latest sound 132.5 ms after its picture, the median 68.1 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 41.9 ms after it at the median, 140.6 at most (at most 250)

