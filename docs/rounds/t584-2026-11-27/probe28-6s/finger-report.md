# Finger suite report — 2026-12-01T15:14:34

Shells: enyo, mochi, mojo. Scripts: 1. 448 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | keys-6s | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 46.7 ms after it at the median, 135.5 at most (at most 250) | cavekit-flash.md R14 |
| mochi | keys-6s | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 47.9 ms after it at the median, 88.7 at most (at most 250) | cavekit-flash.md R14 |
| mojo | keys-6s | **fail** | 10 ok, 1 failed | CHECK FAIL 45-av-sync-early-max: the earliest sound -48.7 ms against its picture without the sink's latency (-48.7 with it), the median 58.8 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (186278/272643180) jihad (start) running, process 25051
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (186283/497362734) jihad-mochi (start) running, process 29783
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (186290/751808511) jihad-mojo (start) running, process 2247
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

### enyo / keys-6s — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 21716: alive (state R, cpu ticks 591 to 609)
    SOUND sound: 70.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 9 | onsets at ms: 1796156115692 1796156123610 1796156131528 1796156139121 1796156147178 1796156155305 1796156163014 1796156171118 1796156179198 | tap at 1796156115334 ms: the first sound 358 ms after it | tap at 1796156123255 ms: the first sound 355 ms after it | tap at 1796156131187 ms: the first sound 341 ms after it | tap at 1796156138824 ms: the first sound 297 ms after it | tap at 1796156146848 ms: the first sound 330 ms after it | tap at 1796156154918 ms: the first sound 387 ms after it | tap at 1796156162675 ms: the first sound 339 ms after it | tap at 1796156170772 ms: the first sound 346 ms after it | tap at 1796156178896 ms: the first sound 302 ms after it | tap at 1796156186926 ms: no sound begins after it
    CHECK ok 41-sound-onsets-min: 9 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 70.008 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 70.008 s (at most 0)
    AVSYNC av-sync: first sample at 1796156113069.8 ms by the reads' lowest (1796156113311.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 9 sounds, 441 reads, 422 flips | 9 of 10 events paired: the sound 27.9 ms after its picture at the median, from 17.8 to 75.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796156115823.4, 3.7), (1796156118212.2, 7.0), (1796156127572.8, 10.2), (1796156139602.6, 6.6), (1796156182812.1, 12.6), (1796156183031.7, 25.4), (1796156183110.7, 32.7)] | without the sink's latency: from 17.8 to 75.7 | taps whose picture was not timed: 0 moving (the picture changed by itself just before), 1 unread | a tap's first changed picture 46.7 ms after it at the median, 135.5 at most | {"tap": 1796156115334.0, "picture_wait": 91.3, "sound_wait": 116.5, "offset": 25.3, "offset_mixed": 25
    CHECK ok 44-av-sync-events-min: 9 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound 17.8 ms against its picture without the sink's latency (17.8 with it), the median 27.9 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 75.7 ms after its picture, the median 27.9 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 46.7 ms after it at the median, 135.5 at most (at most 250)

### mochi / keys-6s — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 26506: alive (state S, cpu ticks 528 to 549)
    SOUND sound: 70.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 9 | onsets at ms: 1796156256637 1796156264717 1796156272450 1796156280437 1796156288541 1796156296645 1796156304818 1796156312690 1796156320538 | tap at 1796156256302 ms: the first sound 335 ms after it | tap at 1796156264372 ms: the first sound 345 ms after it | tap at 1796156272099 ms: the first sound 351 ms after it | tap at 1796156280104 ms: the first sound 333 ms after it | tap at 1796156288213 ms: the first sound 328 ms after it | tap at 1796156296325 ms: the first sound 320 ms after it | tap at 1796156304474 ms: the first sound 344 ms after it | tap at 1796156312360 ms: the first sound 330 ms after it | tap at 1796156320228 ms: the first sound 310 ms after it | tap at 1796156328033 ms: no sound begins after it
    CHECK ok 41-sound-onsets-min: 9 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 70.008 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 70.008 s (at most 0)
    AVSYNC av-sync: first sample at 1796156254264.9 ms by the reads' lowest (1796156254501.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 9 sounds, 423 reads, 404 flips | 9 of 10 events paired: the sound 54.0 ms after its picture at the median, from 10.0 to 72.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796156256855.5, 3.3), (1796156261805.4, 6.6), (1796156295817.2, 10.2), (1796156303436.4, 7.0), (1796156324008.2, 11.2), (1796156324196.7, 16.5), (1796156324226.3, 22.8), (1796156324258.3, 27.4)] | without the sink's latency: from 10.0 to 72.8 | taps whose picture was not timed: 0 moving (the picture changed by itself just before), 1 unread | a tap's first changed picture 47.9 ms after it at the median, 88.7 at most | {"tap": 1796156256302.0, "picture_wait": 88.7, "sound_wait": 98.8, "offset": 1
    CHECK ok 44-av-sync-events-min: 9 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound 10.0 ms against its picture without the sink's latency (10.0 with it), the median 54.0 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 72.8 ms after its picture, the median 54.0 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 47.9 ms after it at the median, 88.7 at most (at most 250)

### mojo / keys-6s — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 31224: alive (state S, cpu ticks 585 to 604)
    SOUND sound: 70.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 9 | onsets at ms: 1796156395467 1796156403594 1796156411488 1796156419592 1796156427743 1796156435800 1796156443973 1796156451961 1796156459972 | tap at 1796156395123 ms: the first sound 344 ms after it | tap at 1796156403218 ms: the first sound 376 ms after it | tap at 1796156411154 ms: the first sound 334 ms after it | tap at 1796156419235 ms: the first sound 357 ms after it | tap at 1796156427381 ms: the first sound 362 ms after it | tap at 1796156435456 ms: the first sound 344 ms after it | tap at 1796156443597 ms: the first sound 376 ms after it | tap at 1796156451653 ms: the first sound 308 ms after it | tap at 1796156459646 ms: the first sound 326 ms after it | tap at 1796156467787 ms: no sound begins after it
    CHECK ok 41-sound-onsets-min: 9 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 70.008 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 70.008 s (at most 0)
    AVSYNC av-sync: first sample at 1796156392813.2 ms by the reads' lowest (1796156393050.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 9 sounds, 434 reads, 410 flips | 9 of 10 events paired: the sound 58.8 ms after its picture at the median, from -48.7 to 98.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796156398122.0, 4.9), (1796156462558.0, 9.5), (1796156462746.9, 18.4), (1796156462801.6, 24.0), (1796156462852.3, 30.9)] | without the sink's latency: from -48.7 to 98.9 | taps whose picture was not timed: 0 moving (the picture changed by itself just before), 1 unread | a tap's first changed picture 47.7 ms after it at the median, 155.7 at most | {"tap": 1796156395123.0, "picture_wait": 155.7, "sound_wait": 106.9, "offset": -48.7, "offset_mixed": -48.7} | {"tap": 1796156403218.0, "picture_wait
    CHECK ok 44-av-sync-events-min: 9 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 45-av-sync-early-max: the earliest sound -48.7 ms against its picture without the sink's latency (-48.7 with it), the median 58.8 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 98.9 ms after its picture, the median 58.8 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 47.7 ms after it at the median, 155.7 at most (at most 250)

