# Finger suite report — 2026-12-01T02:26:30

Shells: enyo. Scripts: 1. 144 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | cap80-flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 45.0 ms after it at the median, 100.5 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (139892/757763424) jihad (start) running, process 3083
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (139897/829441201) jihad-mochi (start) running, process 27288
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (139903/16918681) jihad-mojo (start) running, process 31221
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

### enyo / cap80-flash-sync-app-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 31528: alive (state S, cpu ticks 390 to 401)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796110032906 1796110036505 1796110040313 1796110043703 1796110047442 1796110051134 1796110055011 1796110058773 1796110062535 1796110066389 | tap at 1796110032576 ms: the first sound 330 ms after it | tap at 1796110036164 ms: the first sound 341 ms after it | tap at 1796110039974 ms: the first sound 339 ms after it | tap at 1796110043349 ms: the first sound 354 ms after it | tap at 1796110047115 ms: the first sound 327 ms after it | tap at 1796110050793 ms: the first sound 341 ms after it | tap at 1796110054696 ms: the first sound 315 ms after it | tap at 1796110058392 ms: the first sound 381 ms after it | tap at 1796110062178 ms: the first sound 357 ms after it | tap at 1796110066031 ms: the first sound 358 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796110030362.1 ms by the reads' lowest (1796110030598.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 381 reads, 344 flips | 10 of 10 events paired: the sound 65.0 ms after its picture at the median, from -6.5 to 91.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796110037079.6, 4.7), (1796110086170.9, 9.8), (1796110086359.5, 14.1), (1796110086390.8, 22.1)] | without the sink's latency: from -6.5 to 91.7 | a tap's first changed picture 45.0 ms after it at the median, 100.5 at most | {"tap": 1796110032576.0, "picture_wait": 100.5, "sound_wait": 94.0, "offset": -6.5, "offset_mixed": -6.5} | {"tap": 1796110036164.0, "picture_wait": 43.0, "sound_wait": 107.4, "offset": 64.4, "offset_mixed": 64.4} | {"tap": 1796110039974.0, "picture_wait": 39.8, "sound_wai
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound -6.5 ms against its picture without the sink's latency (-6.5 with it), the median 65.0 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 91.7 ms after its picture, the median 65.0 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 45.0 ms after it at the median, 100.5 at most (at most 250)

