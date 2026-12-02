# Finger suite report — 2026-12-02T00:39:45

Shells: mojo. Scripts: 1. 136 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | legs-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 45-av-sync-early-max: the earliest sound -50.5 ms against its picture without the sink's latency (-50.5 with it), the median 54.4 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (219878/787821558) jihad (start) running, process 9250
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (219883/422558596) jihad-mochi (start) running, process 15913
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (219888/821570447) jihad-mojo (start) running, process 22619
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

### mojo / legs-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 19388: alive (state S, cpu ticks 458 to 478)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796190022867 1796190026211 1796190029508 1796190032852 1796190036149 1796190039446 1796190042720 1796190046040 1796190049407 1796190052774 | tap at 1796190022517 ms: the first sound 350 ms after it | tap at 1796190025873 ms: the first sound 338 ms after it | tap at 1796190029178 ms: the first sound 330 ms after it | tap at 1796190032528 ms: the first sound 324 ms after it | tap at 1796190035797 ms: the first sound 352 ms after it | tap at 1796190039106 ms: the first sound 340 ms after it | tap at 1796190042367 ms: the first sound 353 ms after it | tap at 1796190045689 ms: the first sound 351 ms after it | tap at 1796190049078 ms: the first sound 329 ms after it | tap at 1796190052431 ms: the first sound 343 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796190021122.4 ms by the reads' lowest (1796190021357.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 358 reads, 335 flips | 10 of 10 events paired: the sound 54.4 ms after its picture at the median, from -50.5 to 73.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796190025775.7, 5.8), (1796190031815.5, 10.1), (1796190038137.8, 6.7), (1796190052225.5, 10.6), (1796190052568.1, 6.8), (1796190075515.5, 10.5), (1796190077123.2, 17.5), (1796190077153.0, 24.0)] | without the sink's latency: from -50.5 to 73.3 | a tap's first changed picture 58.9 ms after it at the median, 165.9 at most | {"tap": 1796190022517.0, "picture_wait": 165.9, "sound_wait": 115.4, "offset": -50.5, "offset_mixed": -50.5} | {"tap": 1796190025873.0, "picture_wait": 54.3, "sound_wait": 
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 45-av-sync-early-max: the earliest sound -50.5 ms against its picture without the sink's latency (-50.5 with it), the median 54.4 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 73.3 ms after its picture, the median 54.4 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 58.9 ms after it at the median, 165.9 at most (at most 250)

