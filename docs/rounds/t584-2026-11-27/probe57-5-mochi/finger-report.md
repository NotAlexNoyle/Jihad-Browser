# Finger suite report — 2026-12-02T02:20:12

Shells: mochi. Scripts: 1. 154 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | focus-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 51.4 ms after it at the median, 98.0 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (225922/345995055) jihad (start) running, process 13429
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (225927/776918757) jihad-mochi (start) running, process 1323
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (225934/222664683) jihad-mojo (start) running, process 26627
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

### mochi / focus-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 3 content frames at +9 s; the GPU path, frames off
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 30214: alive (state S, cpu ticks 440 to 453)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796196056779 1796196060076 1796196063420 1796196066717 1796196070107 1796196073242 1796196076586 1796196079883 1796196083273 1796196086686 | tap at 1796196056433 ms: the first sound 346 ms after it | tap at 1796196059750 ms: the first sound 326 ms after it | tap at 1796196063084 ms: the first sound 336 ms after it | tap at 1796196066372 ms: the first sound 345 ms after it | tap at 1796196069774 ms: the first sound 333 ms after it | tap at 1796196072885 ms: the first sound 357 ms after it | tap at 1796196076224 ms: the first sound 362 ms after it | tap at 1796196079568 ms: the first sound 315 ms after it | tap at 1796196082925 ms: the first sound 348 ms after it | tap at 1796196086338 ms: the first sound 348 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796196054752.9 ms by the reads' lowest (1796196054997.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 355 reads, 321 flips | 10 of 10 events paired: the sound 55.0 ms after its picture at the median, from 3.9 to 69.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796196057508.1, 6.9), (1796196061477.3, 11.1), (1796196066217.8, 8.1), (1796196068768.7, 11.6), (1796196110568.7, 16.8), (1796196110756.8, 20.6), (1796196110794.9, 35.5)] | without the sink's latency: from 3.9 to 69.6 | a tap's first changed picture 51.4 ms after it at the median, 98.0 at most | {"tap": 1796196056433.0, "picture_wait": 98.0, "sound_wait": 102.0, "offset": 3.9, "offset_mixed": 3.9} | {"tap": 1796196059750.0, "picture_wait": 47.6, "sound_wait": 91.5, "offset": 44.0, "offset_mixe
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound 3.9 ms against its picture without the sink's latency (3.9 with it), the median 55.0 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 69.6 ms after its picture, the median 55.0 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 51.4 ms after it at the median, 98.0 at most (at most 250)

