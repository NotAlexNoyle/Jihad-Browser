# Finger suite report — 2026-12-01T17:49:35

Shells: enyo. Scripts: 1. 141 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | first-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 45-av-sync-early-max: the earliest sound -141.2 ms against its picture without the sink's latency (-141.2 with it), the median 54.8 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (195273/968668103) jihad (start) running, process 26544
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (195279/159156843) jihad-mochi (start) running, process 5126
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (195283/388230471) jihad-mojo (start) running, process 15951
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
DEVICE ok overall: 5% of /tmp used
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

### enyo / first-keys — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 23437: alive (state S, cpu ticks 429 to 446)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796165420140 1796165425208 1796165430433 1796165435634 1796165440975 1796165445990 1796165451145 1796165456230 1796165461617 1796165467004 | tap at 1796165419735 ms: the first sound 405 ms after it | tap at 1796165424876 ms: the first sound 332 ms after it | tap at 1796165430066 ms: the first sound 367 ms after it | tap at 1796165435313 ms: the first sound 321 ms after it | tap at 1796165440628 ms: the first sound 347 ms after it | tap at 1796165445666 ms: the first sound 324 ms after it | tap at 1796165450826 ms: the first sound 319 ms after it | tap at 1796165455861 ms: the first sound 369 ms after it | tap at 1796165461236 ms: the first sound 381 ms after it | tap at 1796165466674 ms: the first sound 330 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796165416557.0 ms by the reads' lowest (1796165416790.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 385 reads, 343 flips | 10 of 10 events paired: the sound 54.8 ms after its picture at the median, from -141.2 to 91.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796165416813.4, 78.6), (1796165417359.9, 33.3), (1796165417471.3, 16.0), (1796165417579.1, 3.9), (1796165472093.9, 7.8), (1796165472553.2, 12.8), (1796165472584.5, 20.9)] | without the sink's latency: from -141.2 to 91.7 | a tap's first changed picture 49.1 ms after it at the median, 229.0 at most | {"tap": 1796165419735.0, "picture_wait": 116.8, "sound_wait": 171.9, "offset": 55.1, "offset_mixed": 55.1} | {"tap": 1796165424876.0, "picture_wait": 47.1, "sound_wait": 101.5, "offset": 54.4, "
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 45-av-sync-early-max: the earliest sound -141.2 ms against its picture without the sink's latency (-141.2 with it), the median 54.8 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 91.7 ms after its picture, the median 54.8 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 49.1 ms after it at the median, 229.0 at most (at most 250)

