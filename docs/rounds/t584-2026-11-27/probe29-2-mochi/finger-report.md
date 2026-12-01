# Finger suite report — 2026-12-01T15:35:13

Shells: mochi. Scripts: 1. 144 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | gap-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 55.7 ms after it at the median, 249.3 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (187214/813510554) jihad (start) running, process 2445
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (187221/89531441) jihad-mochi (start) running, process 9117
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (187225/567372626) jihad-mojo (start) running, process 27370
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

### mochi / gap-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames of
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 6039: alive (state S, cpu ticks 413 to 429)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796157360134 1796157364662 1796157369259 1796157373555 1796157377781 1796157382054 1796157386512 1796157390970 1796157395452 1796157400119 | tap at 1796157359723 ms: the first sound 411 ms after it | tap at 1796157364321 ms: the first sound 341 ms after it | tap at 1796157368927 ms: the first sound 332 ms after it | tap at 1796157373196 ms: the first sound 359 ms after it | tap at 1796157377425 ms: the first sound 356 ms after it | tap at 1796157381748 ms: the first sound 306 ms after it | tap at 1796157386150 ms: the first sound 362 ms after it | tap at 1796157390592 ms: the first sound 378 ms after it | tap at 1796157395079 ms: the first sound 373 ms after it | tap at 1796157399578 ms: the first sound 541 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796157356847.8 ms by the reads' lowest (1796157357085.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 366 reads, 325 flips | 10 of 10 events paired: the sound 68.7 ms after its picture at the median, from 24.3 to 80.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796157357108.9, 80.1), (1796157357317.6, 17.9), (1796157357400.5, 4.3), (1796157412656.9, 9.2), (1796157412844.2, 13.0), (1796157412874.2, 19.8)] | without the sink's latency: from 24.3 to 80.2 | a tap's first changed picture 55.7 ms after it at the median, 249.3 at most | {"tap": 1796157359723.0, "picture_wait": 99.9, "sound_wait": 173.9, "offset": 74.0, "offset_mixed": 74.0} | {"tap": 1796157364321.0, "picture_wait": 50.7, "sound_wait": 104.4, "offset": 53.6, "offset_mixed": 53.6} | {"tap":
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound 24.3 ms against its picture without the sink's latency (24.3 with it), the median 68.7 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 80.2 ms after its picture, the median 68.7 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 55.7 ms after it at the median, 249.3 at most (at most 250)

