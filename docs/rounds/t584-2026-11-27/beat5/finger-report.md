# Finger suite report — 2026-11-28T15:14:32

Shells: enyo. Scripts: 1. 138 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys-tl | **fail** | 10 ok, 1 failed | CHECK FAIL 47-av-sync-late-max: the latest sound 325.3 ms after its picture, the median 142.2 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (27236/428499614) jihad (start) running, process 24896
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (27243/77607021) jihad-mochi (start) running, process 12105
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (27248/535326279) jihad-mojo (start) running, process 13032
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off
    WAIT ok 18-rect m
    WAIT ok 19-still m
    CHECK ok 40-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 49-plugin: plugin-container 21152: alive (state S, cpu ticks 358 to 369)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1795896910934 1795896914455 1795896918170 1795896921537 1795896925253 1795896928898 1795896932660 1795896936166 1795896939881 1795896943248 | tap at 1795896910372 ms: the first sound 562 ms after it | tap at 1795896914169 ms: the first sound 286 ms after it | tap at 1795896917847 ms: the first sound 323 ms after it | tap at 1795896921265 ms: the first sound 272 ms after it | tap at 1795896924930 ms: the first sound 323 ms after it | tap at 1795896928571 ms: the first sound 327 ms after it | tap at 1795896932346 ms: the first sound 314 ms after it | tap at 1795896935886 ms: the first sound 280 ms after it | tap at 1795896939571 ms: the first sound 310 ms after it | tap at 1795896942942 ms: the first sound 306 ms after it
    CHECK ok 42-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 43-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 44-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1795896908768.1 ms by the reads' lowest (1795896908923.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 375 reads, 334 flips | 10 of 10 events paired: the sound 142.2 ms after its picture at the median, from 102.5 to 325.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795896909936.6, 4.3), (1795896910425.9, 9.1), (1795896910552.1, 12.9), (1795896910964.1, 16.6), (1795896911278.0, 21.8), (1795896912306.0, 27.4), (1795896921666.9, 30.4), (1795896964768.5, 40.3)] | without the sink's latency: from 102.5 to 325.3 | a tap's first changed picture 41.9 ms after it at the median, 94.4 at most | {"tap": 1795896910372.0, "picture_wait": 94.4, "sound_wait": 419.6, "offset": 325.3, "offset_mixed": 325.3} | {"tap": 1795896914169.0, "picture_wait": 37.4, "sound_wait"
    CHECK ok 45-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 46-av-sync-early-max: the earliest sound 102.5 ms against its picture without the sink's latency (102.5 with it), the median 142.2 (at most 45 early)
    CHECK FAIL 47-av-sync-late-max: the latest sound 325.3 ms after its picture, the median 142.2 (at most 125 late)
    CHECK ok 48-av-sync-picture-wait-max: a tap's first changed picture 41.9 ms after it at the median, 94.4 at most (at most 250)

