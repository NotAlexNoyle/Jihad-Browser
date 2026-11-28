# Finger suite report — 2026-11-28T15:02:46

Shells: enyo. Scripts: 1. 142 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys-tl | **fail** | 10 ok, 1 failed | CHECK FAIL 47-av-sync-late-max: the latest sound 177.1 ms after its picture, the median 129.4 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (26536/394302714) jihad (start) running, process 28573
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (26542/728949822) jihad-mochi (start) running, process 15151
DEVICE FAIL daemons-mochi: 2 daemons
DEVICE FAIL hand-daemon-mochi: 1 with the inject channel
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (26548/183410711) jihad-mojo (start) running, process 16096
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
DEVICE FAIL overall: 2% of /tmp used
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

novacom: unexpected EOF from server
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### enyo / flash-sync-app-keys-tl — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off 
    WAIT ok 18-rect m
    WAIT ok 19-still m
    CHECK ok 40-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 49-plugin: plugin-container 24970: alive (state S, cpu ticks 366 to 378)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1795896210776 1795896216071 1795896221016 1795896226148 1795896231512 1795896236272 1795896241148 1795896246257 1795896251226 1795896256102 | tap at 1795896210378 ms: the first sound 398 ms after it | tap at 1795896215770 ms: the first sound 301 ms after it | tap at 1795896220727 ms: the first sound 289 ms after it | tap at 1795896225790 ms: the first sound 358 ms after it | tap at 1795896231204 ms: the first sound 308 ms after it | tap at 1795896235958 ms: the first sound 314 ms after it | tap at 1795896240819 ms: the first sound 329 ms after it | tap at 1795896245938 ms: the first sound 319 ms after it | tap at 1795896250918 ms: the first sound 308 ms after it | tap at 1795896255814 ms: the first sound 288 ms after it
    CHECK ok 42-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 43-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 44-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1795896206710.2 ms by the reads' lowest (1795896206869.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 373 reads, 342 flips | 10 of 10 events paired: the sound 129.4 ms after its picture at the median, from 84.7 to 177.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795896208520.1, 7.0), (1795896208697.9, 12.0), (1795896208887.3, 15.0), (1795896209216.4, 19.7), (1795896209406.8, 23.6), (1795896211988.0, 28.0), (1795896260918.3, 31.1), (1795896262710.0, 39.7)] | without the sink's latency: from 84.7 to 177.1 | a tap's first changed picture 48.5 ms after it at the median, 92.4 at most | {"tap": 1795896210378.0, "picture_wait": 88.9, "sound_wait": 266.0, "offset": 177.1, "offset_mixed": 177.1} | {"tap": 1795896215770.0, "picture_wait": 47.1, "sound_wait":
    CHECK ok 45-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 46-av-sync-early-max: the earliest sound 84.7 ms against its picture without the sink's latency (84.7 with it), the median 129.4 (at most 45 early)
    CHECK FAIL 47-av-sync-late-max: the latest sound 177.1 ms after its picture, the median 129.4 (at most 125 late)
    CHECK ok 48-av-sync-picture-wait-max: a tap's first changed picture 48.5 ms after it at the median, 92.4 at most (at most 250)

