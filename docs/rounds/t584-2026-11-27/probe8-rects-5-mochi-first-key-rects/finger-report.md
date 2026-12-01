# Finger suite report — 2026-11-30T16:10:52

Shells: mochi. Scripts: 1. 105 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | first-key-rects | **fail** | 6 ok, 1 failed | CHECK FAIL 24-av-sync-picture-wait-max: a tap's first changed picture 54.6 ms after it at the median, 370.0 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (102915/333103772) jihad (start) running, process 29610
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (102920/391620808) jihad-mochi (start) running, process 9861
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (102927/81353992) jihad-mojo (start) running, process 10922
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

### mochi / first-key-rects — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off
    WAIT ok 12-rect m
    WAIT ok 13-still m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 25-plugin: plugin-container 7043: alive (state S, cpu ticks 199 to 211)
    SOUND sound: 14.0 s, peak 19660: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 3 | onsets at ms: 1796073099701 1796073104020 1796073108362 | tap at 1796073099251 ms: the first sound 450 ms after it | tap at 1796073103674 ms: the first sound 346 ms after it | tap at 1796073108007 ms: the first sound 355 ms after it
    CHECK ok 22-sound-onsets-min: 3 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796073096179.3 ms by the reads' lowest (1796073096411.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 3 sounds, 97 reads, 85 flips | 3 of 3 events paired: the sound 62.4 ms after its picture at the median, from -151.8 to 75.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796073096434.6, 79.7), (1796073096825.8, 11.7), (1796073097046.4, 4.8)] | without the sink's latency: from -151.8 to 75.1 | a tap's first changed picture 54.6 ms after it at the median, 370.0 at most | {"tap": 1796073099251.0, "picture_wait": 370.0, "sound_wait": 218.2, "offset": -151.8, "offset_mixed": -151.8} | {"tap": 1796073103674.0, "picture_wait": 54.6, "sound_wait": 117.1, "offset": 62.4, "offset_mixed": 62.4} | {"tap": 1796073108007.0, "picture_wait": 49.4, "sound_wait": 124.5, "offset":
    CHECK ok 23-av-sync-events-min: 3 of 3 events with a sound and a picture (at least 3)
    CHECK FAIL 24-av-sync-picture-wait-max: a tap's first changed picture 54.6 ms after it at the median, 370.0 at most (at most 250)

