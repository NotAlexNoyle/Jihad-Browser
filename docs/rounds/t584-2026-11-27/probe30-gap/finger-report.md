# Finger suite report — 2026-12-01T15:54:03

Shells: enyo, mochi, mojo. Scripts: 1. 395 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | gap-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 48.5 ms after it at the median, 137.9 at most (at most 250) | cavekit-flash.md R14 |
| mochi | gap-keys | **fail** | 9 ok, 2 failed | CHECK FAIL 45-av-sync-early-max: the earliest sound -119.7 ms against its picture without the sink's latency (-119.7 with it), the median 52.9 (at most 45 early) / CHECK FAIL 47-av-sync-picture-wait-max: a tap's first changed picture 51.5 ms after it at the median, 256.6 at most (at most 250) | cavekit-flash.md R14 |
| mojo | gap-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 45-av-sync-early-max: the earliest sound -47.1 ms against its picture without the sink's latency (-47.1 with it), the median 47.0 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (188595/572975471) jihad (start) running, process 14873
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (188599/999961396) jihad-mochi (start) running, process 19283
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (188605/324900655) jihad-mojo (start) running, process 23920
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

### enyo / gap-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 11892: alive (state S, cpu ticks 420 to 441)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796158491599 1796158496336 1796158500794 1796158505322 1796158509873 1796158514470 1796158519021 1796158523874 1796158528774 1796158533488 | tap at 1796158491266 ms: the first sound 333 ms after it | tap at 1796158495989 ms: the first sound 347 ms after it | tap at 1796158500497 ms: the first sound 297 ms after it | tap at 1796158504970 ms: the first sound 352 ms after it | tap at 1796158509527 ms: the first sound 346 ms after it | tap at 1796158514123 ms: the first sound 347 ms after it | tap at 1796158518703 ms: the first sound 318 ms after it | tap at 1796158523520 ms: the first sound 354 ms after it | tap at 1796158528460 ms: the first sound 314 ms after it | tap at 1796158533175 ms: the first sound 313 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796158488187.8 ms by the reads' lowest (1796158488420.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 380 reads, 346 flips | 10 of 10 events paired: the sound 52.0 ms after its picture at the median, from -37.5 to 75.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796158488443.4, 81.3), (1796158488849.8, 20.4), (1796158489062.0, 4.4), (1796158543994.8, 8.7), (1796158544183.7, 12.6), (1796158544214.1, 19.7)] | without the sink's latency: from -37.5 to 75.6 | a tap's first changed picture 48.5 ms after it at the median, 137.9 at most | {"tap": 1796158491266.0, "picture_wait": 137.9, "sound_wait": 100.5, "offset": -37.5, "offset_mixed": -37.5} | {"tap": 1796158495989.0, "picture_wait": 48.0, "sound_wait": 116.3, "offset": 68.3, "offset_mixed": 68.3} | {"
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound -37.5 ms against its picture without the sink's latency (-37.5 with it), the median 52.0 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 75.6 ms after its picture, the median 52.0 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 48.5 ms after it at the median, 137.9 at most (at most 250)

### mochi / gap-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 6 content frames at +9 s; the GPU path, frames off
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 16256: alive (state S, cpu ticks 448 to 466)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796158619477 1796158624214 1796158629114 1796158633827 1796158638750 1796158643649 1796158648270 1796158653285 1796158657976 1796158662968 | tap at 1796158619101 ms: the first sound 376 ms after it | tap at 1796158623892 ms: the first sound 322 ms after it | tap at 1796158628786 ms: the first sound 328 ms after it | tap at 1796158633455 ms: the first sound 372 ms after it | tap at 1796158638388 ms: the first sound 362 ms after it | tap at 1796158643309 ms: the first sound 340 ms after it | tap at 1796158647918 ms: the first sound 352 ms after it | tap at 1796158652962 ms: the first sound 323 ms after it | tap at 1796158657631 ms: the first sound 345 ms after it | tap at 1796158662638 ms: the first sound 330 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796158616013.7 ms by the reads' lowest (1796158616253.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 359 reads, 324 flips | 10 of 10 events paired: the sound 52.9 ms after its picture at the median, from -119.7 to 90.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796158616276.3, 81.7), (1796158616729.8, 52.2), (1796158616744.5, 39.8), (1796158616778.3, 17.8), (1796158616892.0, 8.1), (1796158617031.2, 3.3), (1796158641138.3, 6.5), (1796158671826.3, 11.2)] | without the sink's latency: from -119.7 to 90.8 | a tap's first changed picture 51.5 ms after it at the median, 256.6 at most | {"tap": 1796158619101.0, "picture_wait": 256.6, "sound_wait": 137.0, "offset": -119.7, "offset_mixed": -119.7} | {"tap": 1796158623892.0, "picture_wait": 50.1, "sound_wai
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 45-av-sync-early-max: the earliest sound -119.7 ms against its picture without the sink's latency (-119.7 with it), the median 52.9 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 90.8 ms after its picture, the median 52.9 (at most 125 late)
    CHECK FAIL 47-av-sync-picture-wait-max: a tap's first changed picture 51.5 ms after it at the median, 256.6 at most (at most 250)

### mojo / gap-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 20720: alive (state S, cpu ticks 440 to 457)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796158739578 1796158744408 1796158748982 1796158753765 1796158758711 1796158763239 1796158768348 1796158773409 1796158778146 1796158782883 | tap at 1796158739225 ms: the first sound 353 ms after it | tap at 1796158744057 ms: the first sound 351 ms after it | tap at 1796158748629 ms: the first sound 353 ms after it | tap at 1796158753449 ms: the first sound 316 ms after it | tap at 1796158758335 ms: the first sound 376 ms after it | tap at 1796158762905 ms: the first sound 334 ms after it | tap at 1796158768002 ms: the first sound 346 ms after it | tap at 1796158773095 ms: the first sound 314 ms after it | tap at 1796158777798 ms: the first sound 348 ms after it | tap at 1796158782542 ms: the first sound 341 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796158736419.5 ms by the reads' lowest (1796158736653.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 367 reads, 333 flips | 10 of 10 events paired: the sound 47.0 ms after its picture at the median, from -47.1 to 71.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796158736676.4, 80.8), (1796158736803.5, 11.4), (1796158750915.6, 4.0), (1796158792414.7, 11.9), (1796158792445.9, 19.9)] | without the sink's latency: from -47.1 to 71.4 | a tap's first changed picture 51.8 ms after it at the median, 166.5 at most | {"tap": 1796158739225.0, "picture_wait": 166.5, "sound_wait": 119.4, "offset": -47.1, "offset_mixed": -47.1} | {"tap": 1796158744057.0, "picture_wait": 54.0, "sound_wait": 118.0, "offset": 63.9, "offset_mixed": 63.9} | {"tap": 1796158748629.0, "
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 45-av-sync-early-max: the earliest sound -47.1 ms against its picture without the sink's latency (-47.1 with it), the median 47.0 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 71.4 ms after its picture, the median 47.0 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 51.8 ms after it at the median, 166.5 at most (at most 250)

