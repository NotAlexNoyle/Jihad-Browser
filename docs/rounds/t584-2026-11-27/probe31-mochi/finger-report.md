# Finger suite report — 2026-12-01T16:36:41

Shells: mochi. Scripts: 1. 143 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | first-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 51.8 ms after it at the median, 105.4 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (190902/788777691) jihad (start) running, process 28920
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (190907/88377246) jihad-mochi (start) running, process 26279
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (190911/618541838) jihad-mojo (start) running, process 18571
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

### mochi / first-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 6 content frames at +9 s; the GPU path, frames off
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 22649: alive (state S, cpu ticks 420 to 437)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796161043012 1796161047029 1796161051115 1796161055086 1796161059103 1796161063074 1796161066835 1796161070597 1796161074730 1796161078817 | tap at 1796161042671 ms: the first sound 341 ms after it | tap at 1796161046707 ms: the first sound 322 ms after it | tap at 1796161050771 ms: the first sound 344 ms after it | tap at 1796161054724 ms: the first sound 362 ms after it | tap at 1796161058756 ms: the first sound 347 ms after it | tap at 1796161062758 ms: the first sound 316 ms after it | tap at 1796161066515 ms: the first sound 320 ms after it | tap at 1796161070240 ms: the first sound 357 ms after it | tap at 1796161074377 ms: the first sound 353 ms after it | tap at 1796161078489 ms: the first sound 328 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796161040017.9 ms by the reads' lowest (1796161040250.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 352 reads, 326 flips | 10 of 10 events paired: the sound 54.8 ms after its picture at the median, from 3.2 to 82.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796161040273.7, 17.9), (1796161040381.8, 6.5), (1796161047524.7, 3.1), (1796161072917.9, 6.1), (1796161079715.8, 3.1), (1796161095524.8, 7.5), (1796161096015.3, 14.1), (1796161096045.0, 20.5)] | without the sink's latency: from 3.2 to 82.3 | a tap's first changed picture 51.8 ms after it at the median, 105.4 at most | {"tap": 1796161042671.0, "picture_wait": 105.4, "sound_wait": 108.6, "offset": 3.2, "offset_mixed": 3.2} | {"tap": 1796161046707.0, "picture_wait": 52.2, "sound_wait": 92.1, "off
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound 3.2 ms against its picture without the sink's latency (3.2 with it), the median 54.8 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 82.3 ms after its picture, the median 54.8 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 51.8 ms after it at the median, 105.4 at most (at most 250)

