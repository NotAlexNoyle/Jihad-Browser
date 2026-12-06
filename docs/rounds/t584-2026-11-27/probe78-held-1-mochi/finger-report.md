# Finger suite report — 2026-12-05T23:37:26

Shells: mochi. Scripts: 1. 145 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | legs-keys-held | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 50.6 ms after it at the median, 110.0 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (561741/675436965) jihad (start) running, process 19181
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (561747/781974742) jihad-mochi (start) running, process 635
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (561752/992701259) jihad-mojo (start) running, process 25552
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

### mochi / legs-keys-held — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 4 content frames at +9 s; the GPU path, frames off
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 29353: alive (state S, cpu ticks 433 to 452)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796531885087 1796531888338 1796531891658 1796531894909 1796531898137 1796531901457 1796531904963 1796531908307 1796531911558 1796531914901 | tap at 1796531884744 ms: the first sound 343 ms after it | tap at 1796531888001 ms: the first sound 337 ms after it | tap at 1796531891325 ms: the first sound 333 ms after it | tap at 1796531894547 ms: the first sound 362 ms after it | tap at 1796531897814 ms: the first sound 323 ms after it | tap at 1796531901106 ms: the first sound 351 ms after it | tap at 1796531904614 ms: the first sound 349 ms after it | tap at 1796531907937 ms: the first sound 370 ms after it | tap at 1796531911231 ms: the first sound 327 ms after it | tap at 1796531914540 ms: the first sound 361 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796531883051.1 ms by the reads' lowest (1796531883296.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 340 reads, 331 flips | 10 of 10 events paired: the sound 58.5 ms after its picture at the median, from -12.1 to 88.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796531885316.6, 4.1), (1796531885806.1, 8.1), (1796531887277.4, 11.3), (1796531938866.2, 16.3), (1796531939060.9, 26.5), (1796531939090.5, 32.8)] | without the sink's latency: from -12.1 to 88.7 | a tap's first changed picture 50.6 ms after it at the median, 110.0 at most | {"tap": 1796531884744.0, "picture_wait": 110.0, "sound_wait": 98.0, "offset": -12.1, "offset_mixed": -12.1} | {"tap": 1796531888001.0, "picture_wait": 41.5, "sound_wait": 103.1, "offset": 61.6, "offset_mixed": 61.6} | {"t
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound -12.1 ms against its picture without the sink's latency (-12.1 with it), the median 58.5 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 88.7 ms after its picture, the median 58.5 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 50.6 ms after it at the median, 110.0 at most (at most 250)

