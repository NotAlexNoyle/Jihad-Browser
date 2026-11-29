# Finger suite report — 2026-11-28T19:48:18

Shells: enyo. Scripts: 4. 417 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 44-av-sync-late-max: the latest sound 269.2 ms after its picture, the median 85.9 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 62.1 ms after it at the median, 92.1 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-video-h264 | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 107.3 ms after its picture, the median 36.8 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 4.4 ms after its picture, the median -1.0 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (00516/716237681) jihad (start) running, process 21348
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (00525/366320049) jihad-mochi (start) running, process 3733
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (00533/407257380) jihad-mojo (start) running, process 3742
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
DEVICE ok overall: 1% of /tmp used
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

### enyo / flash-sync-app-keys — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +10 s, 8 content frames at +10 s; the GPU path, frames of
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 5341: alive (state S, cpu ticks 358 to 370)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1795913343433 1795913347032 1795913350399 1795913353998 1795913357644 1795913361754 1795913365283 1795913368998 1795913373248 1795913376916 | tap at 1795913342836 ms: the first sound 597 ms after it | tap at 1795913346671 ms: the first sound 361 ms after it | tap at 1795913350019 ms: the first sound 380 ms after it | tap at 1795913353659 ms: the first sound 339 ms after it | tap at 1795913357312 ms: the first sound 332 ms after it | tap at 1795913361383 ms: the first sound 371 ms after it | tap at 1795913364936 ms: the first sound 347 ms after it | tap at 1795913368635 ms: the first sound 363 ms after it | tap at 1795913372864 ms: the first sound 384 ms after it | tap at 1795913376559 ms: the first sound 357 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1795913341003.3 ms by the reads' lowest (1795913341243.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 370 reads, 341 flips | 10 of 10 events paired: the sound 85.9 ms after its picture at the median, from 60.2 to 269.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795913344734.1, 6.2), (1795913356164.1, 9.8), (1795913396816.7, 15.2), (1795913397037.1, 27.2)] | without the sink's latency: from 60.2 to 269.2 | a tap's first changed picture 43.7 ms after it at the median, 88.4 at most | {"tap": 1795913342836.0, "picture_wait": 88.4, "sound_wait": 357.6, "offset": 269.2, "offset_mixed": 269.2} | {"tap": 1795913346671.0, "picture_wait": 42.1, "sound_wait": 128.0, "offset": 85.8, "offset_mixed": 85.8} | {"tap": 1795913350019.0, "picture_wait": 64.3, "sound_
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 60.2 ms against its picture without the sink's latency (60.2 with it), the median 85.9 (at most 45 early)
    CHECK FAIL 44-av-sync-late-max: the latest sound 269.2 ms after its picture, the median 85.9 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 43.7 ms after it at the median, 88.4 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 10799: alive (state S, cpu ticks 360 to 370)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1795913467300 1795913471252 1795913475176 1795913479102 1795913483093 | tap at 1795913463439 ms: the first sound 3861 ms after it | tap at 1795913467103 ms: the first sound 197 ms after it | tap at 1795913471079 ms: the first sound 173 ms after it | tap at 1795913474997 ms: the first sound 179 ms after it | tap at 1795913478952 ms: the first sound 150 ms after it | tap at 1795913482899 ms: the first sound 194 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1795913461403.0 ms by the reads' lowest (1795913461441.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 278 reads, 263 flips | 5 of 6 events paired: the sound 75.5 ms after its picture at the median, from 54.6 to 98.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795913466125.5, 3.2), (1795913496064.2, 6.8), (1795913496382.8, 10.5), (1795913496411.4, 15.9), (1795913496441.7, 23.0)] | without the sink's latency: from 54.6 to 98.7 | taps whose picture was not timed: 1 moving (the picture changed by itself just before), 0 unread | a tap's first changed picture 62.1 ms after it at the median, 92.1 at most | {"tap": 1795913463439.0, "picture_wait": null, "sound_wait": null, "not_timed": "moving", "offset": null, "offset_mixed": null} | {"tap": 1795913467103.0
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 54.6 ms against its picture without the sink's latency (54.6 with it), the median 75.5 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 98.7 ms after its picture, the median 75.5 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 62.1 ms after it at the median, 92.1 at most (at most 250)

### enyo / flash-sync-video-h264 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +8 s, 4 content frame
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 14979: alive (state S, cpu ticks 2433 to 2445)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1795913552194 1795913555023 1795913556402 1795913558690 1795913560319 1795913563026 1795913564527 1795913566902 1795913568611 1795913571189 1795913572691 1795913575111
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795913550876.7 ms by the reads' lowest (1795913550898.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 892 reads, 884 flips | 11 of 11 events paired: the sound 36.8 ms after its picture at the median, from -5.2 to 107.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795913553389.2, 3.2), (1795913578887.9, 7.9)] | without the sink's latency: from -5.2 to 107.3 | {"picture": 1795913554950.6, "sound": 1795913555003.0, "offset": 52.4, "offset_mixed": 52.4} | {"picture": 1795913556334.5, "sound": 1795913556382.2, "offset": 47.7, "offset_mixed": 47.7} | {"picture": 1795913558671.1, "sound": 1795913558670.7, "offset": -0.4, "offset_mixed": -0.4} | {"picture": 1795913560210.4, "sound": 1795913560300.8, "offset": 90.4, "offset_mixed": 90.4}
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -5.2 ms against its picture without the sink's latency (-5.2 with it), the median 36.8 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 107.3 ms after its picture, the median 36.8 (at most 125 late)

### enyo / flash-sync-video-spark — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +9 s, 14 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 18792: alive (state S, cpu ticks 771 to 783)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1795913635394 1795913638223 1795913639603 1795913641890 1795913643519 1795913646226 1795913647728 1795913650103 1795913651811 1795913654390 1795913655892 1795913658311
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795913634873.1 ms by the reads' lowest (1795913634890.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 621 reads, 614 flips | 11 of 11 events paired: the sound -1.0 ms after its picture at the median, from -22.2 to 4.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795913646105.4, 4.2), (1795913662592.7, 11.1), (1795913662893.1, 16.8)] | without the sink's latency: from -22.2 to 4.4 | {"picture": 1795913638213.5, "sound": 1795913638206.5, "offset": -7.0, "offset_mixed": -7.0} | {"picture": 1795913639594.0, "sound": 1795913639586.3, "offset": -7.7, "offset_mixed": -7.7} | {"picture": 1795913641875.9, "sound": 1795913641875.3, "offset": -0.5, "offset_mixed": -0.5} | {"picture": 1795913643500.6, "sound": 1795913643504.7, "offset": 4.1, "offset_mixed": 4.1}
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -22.2 ms against its picture without the sink's latency (-22.2 with it), the median -1.0 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 4.4 ms after its picture, the median -1.0 (at most 125 late)

