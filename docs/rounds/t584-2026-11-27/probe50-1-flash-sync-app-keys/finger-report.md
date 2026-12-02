# Finger suite report — 2026-12-01T23:42:58

Shells: mochi. Scripts: 1. 154 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -77.5 ms against its picture without the sink's latency (-77.5 with it), the median 50.5 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (216489/481924734) jihad (start) running, process 7858
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (216494/560441621) jihad-mochi (start) running, process 30995
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (216499/562948584) jihad-mojo (start) running, process 8959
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

### mochi / flash-sync-app-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +9 s, 12 content frames at +9 s; the GPU path, frames of
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 27712: alive (state S, cpu ticks 386 to 400)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796186626581 1796186630622 1796186634964 1796186639213 1796186643346 1796186647851 1796186652332 1796186656860 1796186661318 1796186665870 | tap at 1796186626215 ms: the first sound 366 ms after it | tap at 1796186630303 ms: the first sound 319 ms after it | tap at 1796186634635 ms: the first sound 329 ms after it | tap at 1796186638861 ms: the first sound 352 ms after it | tap at 1796186643019 ms: the first sound 327 ms after it | tap at 1796186647510 ms: the first sound 341 ms after it | tap at 1796186651974 ms: the first sound 358 ms after it | tap at 1796186656504 ms: the first sound 356 ms after it | tap at 1796186660949 ms: the first sound 369 ms after it | tap at 1796186665561 ms: the first sound 309 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796186623502.5 ms by the reads' lowest (1796186623738.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 365 reads, 321 flips | 10 of 10 events paired: the sound 50.5 ms after its picture at the median, from -77.5 to 81.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796186623761.8, 79.1), (1796186623811.5, 16.5), (1796186623914.5, 7.6), (1796186631959.2, 3.2), (1796186679308.9, 6.4), (1796186679498.7, 12.8), (1796186679530.2, 21.1)] | without the sink's latency: from -77.5 to 81.4 | a tap's first changed picture 53.0 ms after it at the median, 208.4 at most | {"tap": 1796186626215.0, "picture_wait": 208.4, "sound_wait": 130.9, "offset": -77.5, "offset_mixed": -77.5} | {"tap": 1796186630303.0, "picture_wait": 52.4, "sound_wait": 85.2, "offset": 32.8, "of
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -77.5 ms against its picture without the sink's latency (-77.5 with it), the median 50.5 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 81.4 ms after its picture, the median 50.5 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 53.0 ms after it at the median, 208.4 at most (at most 250)

