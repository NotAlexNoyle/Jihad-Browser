# Finger suite report — 2026-11-28T14:03:33

Shells: enyo. Scripts: 1. 143 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys-tl | **fail** | 10 ok, 1 failed | CHECK FAIL 47-av-sync-late-max: the latest sound 166.8 ms after its picture, the median 125.2 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (22985/359211104) jihad (start) running, process 24470
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (22989/874710067) jihad-mochi (start) running, process 30730
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (22994/722113176) jihad-mojo (start) running, process 3937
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

### enyo / flash-sync-app-keys-tl — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off 
    WAIT ok 18-rect m
    WAIT ok 19-still m
    CHECK ok 40-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 49-plugin: plugin-container 20810: alive (state S, cpu ticks 368 to 380)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1795892657255 1795892662704 1795892667649 1795892673013 1795892678284 1795892683253 1795892688176 1795892693609 1795892698764 1795892704499 | tap at 1795892656811 ms: the first sound 444 ms after it | tap at 1795892662365 ms: the first sound 339 ms after it | tap at 1795892667360 ms: the first sound 289 ms after it | tap at 1795892672718 ms: the first sound 295 ms after it | tap at 1795892678025 ms: the first sound 259 ms after it | tap at 1795892682961 ms: the first sound 292 ms after it | tap at 1795892687836 ms: the first sound 340 ms after it | tap at 1795892693313 ms: the first sound 296 ms after it | tap at 1795892698477 ms: the first sound 287 ms after it | tap at 1795892704207 ms: the first sound 292 ms after it
    CHECK ok 42-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 43-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 44-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1795892653400.6 ms by the reads' lowest (1795892653557.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 376 reads, 345 flips | 10 of 10 events paired: the sound 125.2 ms after its picture at the median, from 84.3 to 166.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795892655197.2, 6.4), (1795892655388.2, 11.5), (1795892655577.2, 14.6), (1795892655767.3, 19.7), (1795892656097.6, 24.0), (1795892658685.2, 27.9), (1795892708102.0, 31.0), (1795892709399.0, 38.3)] | without the sink's latency: from 84.3 to 166.8 | a tap's first changed picture 44.7 ms after it at the median, 170.9 at most | {"tap": 1795892656811.0, "picture_wait": 170.9, "sound_wait": 314.1, "offset": 143.2, "offset_mixed": 143.2} | {"tap": 1795892662365.0, "picture_wait": 51.6, "sound_wait
    CHECK ok 45-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 46-av-sync-early-max: the earliest sound 84.3 ms against its picture without the sink's latency (84.3 with it), the median 125.2 (at most 45 early)
    CHECK FAIL 47-av-sync-late-max: the latest sound 166.8 ms after its picture, the median 125.2 (at most 125 late)
    CHECK ok 48-av-sync-picture-wait-max: a tap's first changed picture 44.7 ms after it at the median, 170.9 at most (at most 250)

