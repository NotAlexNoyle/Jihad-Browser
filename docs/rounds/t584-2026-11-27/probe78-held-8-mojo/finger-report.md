# Finger suite report — 2026-12-05T23:52:46

Shells: mojo. Scripts: 1. 149 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | legs-keys-held | **fail** | 10 ok, 1 failed | CHECK FAIL 45-av-sync-early-max: the earliest sound -56.8 ms against its picture without the sink's latency (-56.8 with it), the median 35.6 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (562667/7374859) jihad (start) running, process 7045
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (562672/405421821) jihad-mochi (start) running, process 538
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (562677/280340486) jihad-mojo (start) running, process 13892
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

### mojo / legs-keys-held — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 10684: alive (state S, cpu ticks 427 to 444)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796532809707 1796532812632 1796532815883 1796532819157 1796532822547 1796532825543 1796532828747 1796532831882 1796532835225 1796532838499 | tap at 1796532809376 ms: the first sound 331 ms after it | tap at 1796532812319 ms: the first sound 313 ms after it | tap at 1796532815576 ms: the first sound 307 ms after it | tap at 1796532818828 ms: the first sound 329 ms after it | tap at 1796532822196 ms: the first sound 351 ms after it | tap at 1796532825190 ms: the first sound 353 ms after it | tap at 1796532828419 ms: the first sound 328 ms after it | tap at 1796532831574 ms: the first sound 308 ms after it | tap at 1796532834889 ms: the first sound 336 ms after it | tap at 1796532838190 ms: the first sound 309 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796532807737.7 ms by the reads' lowest (1796532807979.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 354 reads, 340 flips | 10 of 10 events paired: the sound 35.6 ms after its picture at the median, from -56.8 to 76.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796532810492.4, 7.1), (1796532816203.0, 10.5), (1796532863063.1, 14.6), (1796532863742.7, 21.7), (1796532863774.3, 30.0)] | without the sink's latency: from -56.8 to 76.1 | a tap's first changed picture 47.2 ms after it at the median, 146.2 at most | {"tap": 1796532809376.0, "picture_wait": 146.2, "sound_wait": 89.4, "offset": -56.8, "offset_mixed": -56.8} | {"tap": 1796532812319.0, "picture_wait": 43.3, "sound_wait": 79.7, "offset": 36.4, "offset_mixed": 36.4} | {"tap": 1796532815576.0, "pi
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 45-av-sync-early-max: the earliest sound -56.8 ms against its picture without the sink's latency (-56.8 with it), the median 35.6 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 76.1 ms after its picture, the median 35.6 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 47.2 ms after it at the median, 146.2 at most (at most 250)

