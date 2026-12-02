# Finger suite report — 2026-12-02T00:35:05

Shells: enyo. Scripts: 1. 134 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | legs-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 49.3 ms after it at the median, 122.8 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (219597/34697761) jihad (start) running, process 9250
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (219601/748286353) jihad-mochi (start) running, process 2729
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (219607/60688426) jihad-mojo (start) running, process 30372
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

### enyo / legs-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 6082: alive (state S, cpu ticks 448 to 466)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796189742357 1796189745631 1796189748882 1796189752226 1796189755407 1796189758472 1796189761746 1796189765183 1796189768480 1796189771870 | tap at 1796189741994 ms: the first sound 363 ms after it | tap at 1796189745270 ms: the first sound 361 ms after it | tap at 1796189748546 ms: the first sound 336 ms after it | tap at 1796189751837 ms: the first sound 389 ms after it | tap at 1796189755102 ms: the first sound 305 ms after it | tap at 1796189758156 ms: the first sound 316 ms after it | tap at 1796189761419 ms: the first sound 327 ms after it | tap at 1796189764826 ms: the first sound 357 ms after it | tap at 1796189768148 ms: the first sound 332 ms after it | tap at 1796189771522 ms: the first sound 348 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796189740519.7 ms by the reads' lowest (1796189740757.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 375 reads, 342 flips | 10 of 10 events paired: the sound 52.4 ms after its picture at the median, from 3.4 to 92.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796189745170.4, 5.3), (1796189753450.2, 9.0), (1796189754210.5, 5.3), (1796189776739.9, 8.7), (1796189780221.0, 5.4), (1796189796059.3, 11.0), (1796189796519.2, 16.2), (1796189796548.9, 22.7)] | without the sink's latency: from 3.4 to 92.8 | a tap's first changed picture 49.3 ms after it at the median, 122.8 at most | {"tap": 1796189741994.0, "picture_wait": 122.8, "sound_wait": 126.1, "offset": 3.4, "offset_mixed": 3.4} | {"tap": 1796189745270.0, "picture_wait": 50.2, "sound_wait": 129.5, "of
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound 3.4 ms against its picture without the sink's latency (3.4 with it), the median 52.4 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 92.8 ms after its picture, the median 52.4 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 49.3 ms after it at the median, 122.8 at most (at most 250)

