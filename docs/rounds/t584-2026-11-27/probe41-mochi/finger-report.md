# Finger suite report — 2026-12-01T19:22:42

Shells: mochi. Scripts: 1. 148 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | first-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 51.7 ms after it at the median, 106.4 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (200869/400683612) jihad (start) running, process 23366
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (200874/494381685) jihad-mochi (start) running, process 4679
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (200879/474465092) jihad-mojo (start) running, process 29818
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

### mochi / first-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +3 s, load done at +9 s, 4 content frames at +9 s; the GPU path, frames off
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 808: alive (state S, cpu ticks 425 to 445)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796171009285 1796171014417 1796171019362 1796171024633 1796171029951 1796171034920 1796171040191 1796171045276 1796171050245 1796171055678 | tap at 1796171008928 ms: the first sound 357 ms after it | tap at 1796171014061 ms: the first sound 356 ms after it | tap at 1796171019033 ms: the first sound 329 ms after it | tap at 1796171024291 ms: the first sound 342 ms after it | tap at 1796171029592 ms: the first sound 359 ms after it | tap at 1796171034589 ms: the first sound 331 ms after it | tap at 1796171039841 ms: the first sound 350 ms after it | tap at 1796171044924 ms: the first sound 352 ms after it | tap at 1796171049870 ms: the first sound 375 ms after it | tap at 1796171055292 ms: the first sound 386 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796171005591.5 ms by the reads' lowest (1796171005843.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 360 reads, 324 flips | 10 of 10 events paired: the sound 48.0 ms after its picture at the median, from -1.0 to 88.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796171005866.6, 88.6), (1796171006497.1, 8.8), (1796171011389.1, 3.6), (1796171060472.4, 6.7), (1796171061129.3, 10.4), (1796171061589.6, 14.8), (1796171061619.6, 21.6)] | without the sink's latency: from -1.0 to 88.8 | a tap's first changed picture 51.7 ms after it at the median, 106.4 at most | {"tap": 1796171008928.0, "picture_wait": 106.4, "sound_wait": 105.4, "offset": -1.0, "offset_mixed": -1.0} | {"tap": 1796171014061.0, "picture_wait": 46.3, "sound_wait": 107.5, "offset": 61.3, "offse
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound -1.0 ms against its picture without the sink's latency (-1.0 with it), the median 48.0 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 88.8 ms after its picture, the median 48.0 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 51.7 ms after it at the median, 106.4 at most (at most 250)

