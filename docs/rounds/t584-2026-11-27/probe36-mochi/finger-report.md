# Finger suite report — 2026-12-01T17:28:55

Shells: mochi. Scripts: 1. 145 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | first-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 45-av-sync-early-max: the earliest sound -96.0 ms against its picture without the sink's latency (-96.0 with it), the median 42.8 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (194039/23787454) jihad (start) running, process 27255
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (194044/149285379) jihad-mochi (start) running, process 7178
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (194048/830325823) jihad-mojo (start) running, process 20523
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
DEVICE ok overall: 5% of /tmp used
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

### mochi / first-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 3 content frames at +8 s; the GPU path, frames off
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 3571: alive (state S, cpu ticks 414 to 434)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796164178795 1796164183695 1796164188501 1796164193586 1796164198207 1796164203223 1796164207820 1796164212464 1796164217480 1796164222634 | tap at 1796164178419 ms: the first sound 376 ms after it | tap at 1796164183376 ms: the first sound 319 ms after it | tap at 1796164188131 ms: the first sound 370 ms after it | tap at 1796164193235 ms: the first sound 351 ms after it | tap at 1796164197869 ms: the first sound 338 ms after it | tap at 1796164202787 ms: the first sound 436 ms after it | tap at 1796164207432 ms: the first sound 388 ms after it | tap at 1796164212109 ms: the first sound 355 ms after it | tap at 1796164217153 ms: the first sound 327 ms after it | tap at 1796164222285 ms: the first sound 349 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796164175192.3 ms by the reads' lowest (1796164175426.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 349 reads, 326 flips | 10 of 10 events paired: the sound 42.8 ms after its picture at the median, from -96.0 to 93.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796164175449.5, 81.0), (1796164176063.4, 18.5), (1796164192089.1, 3.4), (1796164231187.8, 12.2), (1796164231217.5, 18.7)] | without the sink's latency: from -96.0 to 93.6 | a tap's first changed picture 54.0 ms after it at the median, 238.3 at most | {"tap": 1796164178419.0, "picture_wait": 238.3, "sound_wait": 142.4, "offset": -96.0, "offset_mixed": -96.0} | {"tap": 1796164183376.0, "picture_wait": 48.5, "sound_wait": 86.3, "offset": 37.8, "offset_mixed": 37.8} | {"tap": 1796164188131.0, "p
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 45-av-sync-early-max: the earliest sound -96.0 ms against its picture without the sink's latency (-96.0 with it), the median 42.8 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 93.6 ms after its picture, the median 42.8 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 54.0 ms after it at the median, 238.3 at most (at most 250)

