# Finger suite report — 2026-12-06T06:10:33

Shells: mojo. Scripts: 1. 151 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | legs-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 45-av-sync-early-max: the earliest sound -61.1 ms against its picture without the sink's latency (-61.1 with it), the median 45.0 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (585335/93752691) jihad (start) running, process 24597
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (585340/322389875) jihad-mochi (start) running, process 8812
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (585345/183598614) jihad-mojo (start) running, process 32399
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
DEVICE ok overall: 7% of /tmp used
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

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +3 s, load done at +11 s, 12 content frames at +11 s; the GPU path, frames o
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 28651: alive (state S, cpu ticks 426 to 442)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796555478850 1796555482124 1796555485328 1796555488625 1796555491946 1796555495266 1796555498563 1796555501861 1796555505158 1796555508432 | tap at 1796555478505 ms: the first sound 345 ms after it | tap at 1796555481772 ms: the first sound 352 ms after it | tap at 1796555484982 ms: the first sound 346 ms after it | tap at 1796555488301 ms: the first sound 324 ms after it | tap at 1796555491602 ms: the first sound 344 ms after it | tap at 1796555494938 ms: the first sound 328 ms after it | tap at 1796555498210 ms: the first sound 353 ms after it | tap at 1796555501489 ms: the first sound 372 ms after it | tap at 1796555504807 ms: the first sound 351 ms after it | tap at 1796555508110 ms: the first sound 322 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796555476590.3 ms by the reads' lowest (1796555476841.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 354 reads, 335 flips | 10 of 10 events paired: the sound 45.0 ms after its picture at the median, from -61.1 to 81.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796555479343.6, 4.8), (1796555481904.4, 7.9), (1796555487943.1, 10.9), (1796555532136.1, 15.0), (1796555532593.8, 20.2), (1796555532628.5, 31.6)] | without the sink's latency: from -61.1 to 81.0 | a tap's first changed picture 52.0 ms after it at the median, 155.0 at most | {"tap": 1796555478505.0, "picture_wait": 155.0, "sound_wait": 93.9, "offset": -61.1, "offset_mixed": -61.1} | {"tap": 1796555481772.0, "picture_wait": 56.2, "sound_wait": 108.7, "offset": 52.5, "offset_mixed": 52.5} | {"t
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 45-av-sync-early-max: the earliest sound -61.1 ms against its picture without the sink's latency (-61.1 with it), the median 45.0 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 81.0 ms after its picture, the median 45.0 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 52.0 ms after it at the median, 155.0 at most (at most 250)

