# Finger suite report — 2026-12-01T18:43:10

Shells: mochi. Scripts: 1. 149 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | first-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 55.3 ms after it at the median, 111.5 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (198496/306372812) jihad (start) running, process 27757
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (198503/361780811) jihad-mochi (start) running, process 2335
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (198507/972666737) jihad-mojo (start) running, process 23372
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

### mochi / first-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +7 s, 11 content frames at +8 s; the GPU path, frames of
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 31359: alive (state S, cpu ticks 443 to 456)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796168634502 1796168638728 1796168642907 1796168647203 1796168651615 1796168655702 1796168659997 1796168664293 1796168668635 1796168673070 | tap at 1796168634088 ms: the first sound 414 ms after it | tap at 1796168638389 ms: the first sound 339 ms after it | tap at 1796168642544 ms: the first sound 363 ms after it | tap at 1796168646840 ms: the first sound 363 ms after it | tap at 1796168651265 ms: the first sound 350 ms after it | tap at 1796168655368 ms: the first sound 334 ms after it | tap at 1796168659661 ms: the first sound 336 ms after it | tap at 1796168663936 ms: the first sound 357 ms after it | tap at 1796168668286 ms: the first sound 349 ms after it | tap at 1796168672745 ms: the first sound 325 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796168631758.5 ms by the reads' lowest (1796168631997.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 364 reads, 322 flips | 10 of 10 events paired: the sound 63.1 ms after its picture at the median, from 18.7 to 77.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796168634511.0, 3.9), (1796168643109.2, 8.5), (1796168660961.1, 5.4), (1796168664439.6, 8.6), (1796168687574.9, 11.7), (1796168687758.9, 17.2), (1796168687789.3, 24.3)] | without the sink's latency: from 18.7 to 77.0 | a tap's first changed picture 55.3 ms after it at the median, 111.5 at most | {"tap": 1796168634088.0, "picture_wait": 111.5, "sound_wait": 175.3, "offset": 63.8, "offset_mixed": 63.8} | {"tap": 1796168638389.0, "picture_wait": 87.7, "sound_wait": 106.4, "offset": 18.7, "offset
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound 18.7 ms against its picture without the sink's latency (18.7 with it), the median 63.1 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 77.0 ms after its picture, the median 63.1 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 55.3 ms after it at the median, 111.5 at most (at most 250)

