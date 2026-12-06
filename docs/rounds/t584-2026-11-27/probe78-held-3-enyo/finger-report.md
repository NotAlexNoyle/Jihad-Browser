# Finger suite report — 2026-12-05T23:41:56

Shells: enyo. Scripts: 1. 142 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | legs-keys-held | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 45.0 ms after it at the median, 97.2 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (562010/371121506) jihad (start) running, process 13709
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (562015/155881504) jihad-mochi (start) running, process 7229
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (562020/988736762) jihad-mojo (start) running, process 25552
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

### enyo / legs-keys-held — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 10630: alive (state S, cpu ticks 457 to 478)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796532154440 1796532157714 1796532160663 1796532163891 1796532167095 1796532170416 1796532173690 1796532177057 1796532180331 1796532183674 | tap at 1796532154077 ms: the first sound 363 ms after it | tap at 1796532157356 ms: the first sound 358 ms after it | tap at 1796532160312 ms: the first sound 351 ms after it | tap at 1796532163540 ms: the first sound 351 ms after it | tap at 1796532166783 ms: the first sound 312 ms after it | tap at 1796532170056 ms: the first sound 360 ms after it | tap at 1796532173344 ms: the first sound 346 ms after it | tap at 1796532176704 ms: the first sound 353 ms after it | tap at 1796532180007 ms: the first sound 324 ms after it | tap at 1796532183386 ms: the first sound 288 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796532152351.3 ms by the reads' lowest (1796532152595.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 361 reads, 349 flips | 10 of 10 events paired: the sound 66.3 ms after its picture at the median, from 14.7 to 83.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796532155106.7, 7.7), (1796532158156.0, 10.8), (1796532181716.8, 13.8), (1796532192012.0, 10.8), (1796532201196.8, 13.9), (1796532208166.6, 17.8), (1796532208356.9, 22.3), (1796532208388.6, 30.8)] | without the sink's latency: from 14.7 to 83.7 | a tap's first changed picture 45.0 ms after it at the median, 97.2 at most | {"tap": 1796532154077.0, "picture_wait": 97.2, "sound_wait": 119.6, "offset": 22.4, "offset_mixed": 22.4} | {"tap": 1796532157356.0, "picture_wait": 61.2, "sound_wait": 124.
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound 14.7 ms against its picture without the sink's latency (14.7 with it), the median 66.3 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 83.7 ms after its picture, the median 66.3 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 45.0 ms after it at the median, 97.2 at most (at most 250)

