# Finger suite report — 2026-12-01T18:10:34

Shells: enyo, mochi, mojo. Scripts: 1. 523 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | load-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 48.3 ms after it at the median, 129.4 at most (at most 250) | cavekit-flash.md R14 |
| mochi | load-keys | **fail** | 3 ok, 8 failed | CHECK FAIL 17-wait-rect: no element m with a size within the bound / CHECK FAIL 18-wait-still: the region m never held still / CHECK FAIL 48-plugin: plugin-container none: gone, wanted alive (state ?, cpu ticks ? to ?) / CHECK FAIL 41-sound-onsets-min: 0 sounds begin (at least 8) / CHECK FAIL 44-av-; frames: kept/mochi-load-keys-17-wait-rect_.jpg, kept/mochi-load-keys-18-wait-still_.jpg, kept/mochi-load-keys-48-plugin_.jpg | cavekit-flash.md R14 |
| mojo | load-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 45-av-sync-early-max: the earliest sound -87.5 ms against its picture without the sink's latency (-87.5 with it), the median 60.5 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (196916/434396674) jihad (start) running, process 22439
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (196921/139935932) jihad-mochi (start) running, process 945
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (196925/576497117) jihad-mojo (start) running, process 5639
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

### enyo / load-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +3 s, load done at +10 s, 7 content frames at +10 s; the GPU path, frames of
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 19394: alive (state S, cpu ticks 434 to 451)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796166676614 1796166680143 1796166683464 1796166687040 1796166690685 1796166694052 1796166697698 1796166701390 1796166704989 1796166708425 | tap at 1796166676274 ms: the first sound 340 ms after it | tap at 1796166679825 ms: the first sound 318 ms after it | tap at 1796166683113 ms: the first sound 351 ms after it | tap at 1796166686703 ms: the first sound 337 ms after it | tap at 1796166690333 ms: the first sound 352 ms after it | tap at 1796166693716 ms: the first sound 336 ms after it | tap at 1796166697364 ms: the first sound 334 ms after it | tap at 1796166701023 ms: the first sound 367 ms after it | tap at 1796166704624 ms: the first sound 365 ms after it | tap at 1796166708073 ms: the first sound 352 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796166674343.6 ms by the reads' lowest (1796166674587.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 371 reads, 347 flips | 10 of 10 events paired: the sound 58.1 ms after its picture at the median, from -32.9 to 82.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796166677097.9, 8.0), (1796166685697.6, 12.4), (1796166703555.3, 9.3), (1796166707031.0, 12.8), (1796166730159.9, 18.2), (1796166730378.6, 28.4)] | without the sink's latency: from -32.9 to 82.1 | a tap's first changed picture 48.3 ms after it at the median, 129.4 at most | {"tap": 1796166676274.0, "picture_wait": 129.4, "sound_wait": 96.6, "offset": -32.9, "offset_mixed": -32.9} | {"tap": 1796166679825.0, "picture_wait": 59.2, "sound_wait": 84.9, "offset": 25.7, "offset_mixed": 25.7} | {"ta
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound -32.9 ms against its picture without the sink's latency (-32.9 with it), the median 58.1 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 82.1 ms after its picture, the median 58.1 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 48.3 ms after it at the median, 129.4 at most (at most 250)

### mochi / load-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 2 content frames at +38 s; the GPU path, frames of
    CHECK FAIL 17-wait-rect: no element m with a size within the bound
    CHECK FAIL 18-wait-still: the region m never held still
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK FAIL 48-plugin: plugin-container none: gone, wanted alive (state ?, cpu ticks ? to ?)
    SOUND sound: 56.0 s, peak 0: too quiet to read (a peak under 200 of 32768)
    CHECK FAIL 41-sound-onsets-min: 0 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    CHECK FAIL 44-av-sync-events-min: no pictures or no read times pulled (sound-record needs a REGION)
    CHECK FAIL 45-av-sync-early-max: no pictures or no read times pulled (sound-record needs a REGION)
    CHECK FAIL 46-av-sync-late-max: no pictures or no read times pulled (sound-record needs a REGION)
    CHECK FAIL 47-av-sync-picture-wait-max: no pictures or no read times pulled (sound-record needs a REGION)

### mojo / load-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +9 s, 4 content frames at +9 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 2540: alive (state S, cpu ticks 459 to 479)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796167060570 1796167064215 1796167067838 1796167071228 1796167074641 1796167078078 1796167081746 1796167085485 1796167089130 1796167092892 | tap at 1796167060233 ms: the first sound 337 ms after it | tap at 1796167063870 ms: the first sound 345 ms after it | tap at 1796167067487 ms: the first sound 351 ms after it | tap at 1796167070878 ms: the first sound 350 ms after it | tap at 1796167074316 ms: the first sound 325 ms after it | tap at 1796167077765 ms: the first sound 313 ms after it | tap at 1796167081394 ms: the first sound 352 ms after it | tap at 1796167085143 ms: the first sound 342 ms after it | tap at 1796167088786 ms: the first sound 344 ms after it | tap at 1796167092529 ms: the first sound 363 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796167058331.2 ms by the reads' lowest (1796167058570.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 364 reads, 333 flips | 10 of 10 events paired: the sound 60.5 ms after its picture at the median, from -87.5 to 72.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796167060604.5, 3.3), (1796167061403.9, 7.1), (1796167069024.5, 10.7), (1796167075344.4, 7.0), (1796167089924.8, 11.3), (1796167092433.8, 8.0), (1796167114304.9, 13.6), (1796167114333.0, 18.5)] | without the sink's latency: from -87.5 to 72.8 | a tap's first changed picture 52.3 ms after it at the median, 185.4 at most | {"tap": 1796167060233.0, "picture_wait": 185.4, "sound_wait": 97.9, "offset": -87.5, "offset_mixed": -87.5} | {"tap": 1796167063870.0, "picture_wait": 52.9, "sound_wait": 11
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 45-av-sync-early-max: the earliest sound -87.5 ms against its picture without the sink's latency (-87.5 with it), the median 60.5 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 72.8 ms after its picture, the median 60.5 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 52.3 ms after it at the median, 185.4 at most (at most 250)

