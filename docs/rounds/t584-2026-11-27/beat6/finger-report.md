# Finger suite report — 2026-11-28T17:03:15

Shells: enyo. Scripts: 4. 419 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 44-av-sync-late-max: the latest sound 168.1 ms after its picture, the median 140.2 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 34-av-sync-late-max: the latest sound 174.4 ms after its picture, the median 165.1 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-sync-video-h264 | **fail** | 8 ok, 2 failed | CHECK FAIL 25-av-sync-events-min: 7 of 7 events with a sound and a picture (at least 8) / CHECK FAIL 26-av-sync-early-max: the earliest sound -60.9 ms against its picture without the sink's latency (-60.9 with it), the median 3.6 (at most 45 early) | cavekit-flash.md R14 |
| enyo | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 20.6 ms after its picture, the median -0.9 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (34046/241058592) jihad (start) running, process 12453
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (34050/94147331) jihad-mochi (start) running, process 12390
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (34054/17845404) jihad-mojo (start) running, process 22664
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

### enyo / flash-sync-app-keys — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +3 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 28441: alive (state S, cpu ticks 355 to 367)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1795903440565 1795903445093 1795903449923 1795903455055 1795903459559 1795903464575 1795903469614 1795903474652 1795903479738 1795903484846 | tap at 1795903440194 ms: the first sound 371 ms after it | tap at 1795903444783 ms: the first sound 310 ms after it | tap at 1795903449597 ms: the first sound 326 ms after it | tap at 1795903454735 ms: the first sound 320 ms after it | tap at 1795903459224 ms: the first sound 335 ms after it | tap at 1795903464254 ms: the first sound 321 ms after it | tap at 1795903469294 ms: the first sound 320 ms after it | tap at 1795903474309 ms: the first sound 343 ms after it | tap at 1795903479465 ms: the first sound 273 ms after it | tap at 1795903484541 ms: the first sound 305 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1795903437013.5 ms by the reads' lowest (1795903437175.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 361 reads, 340 flips | 10 of 10 events paired: the sound 140.2 ms after its picture at the median, from 103.8 to 168.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795903438809.7, 6.0), (1795903438860.3, 12.4), (1795903439029.4, 17.5), (1795903439220.6, 21.3), (1795903439761.2, 25.9), (1795903447382.9, 30.2), (1795903493010.9, 37.3), (1795903493041.2, 44.4)] | without the sink's latency: from 103.8 to 168.1 | a tap's first changed picture 43.4 ms after it at the median, 124.5 at most | {"tap": 1795903440194.0, "picture_wait": 124.5, "sound_wait": 236.1, "offset": 111.7, "offset_mixed": 111.7} | {"tap": 1795903444783.0, "picture_wait": 60.0, "sound_wa
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 103.8 ms against its picture without the sink's latency (103.8 with it), the median 140.2 (at most 45 early)
    CHECK FAIL 44-av-sync-late-max: the latest sound 168.1 ms after its picture, the median 140.2 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 43.4 ms after it at the median, 124.5 at most (at most 250)

### enyo / flash-sync-app-piano — fail

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 1052: alive (state S, cpu ticks 370 to 381)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1795903563059 1795903568520 1795903573559 1795903578669 1795903583636 | tap at 1795903557736 ms: the first sound 5323 ms after it | tap at 1795903562828 ms: the first sound 231 ms after it | tap at 1795903568288 ms: the first sound 232 ms after it | tap at 1795903573316 ms: the first sound 243 ms after it | tap at 1795903578430 ms: the first sound 239 ms after it | tap at 1795903583420 ms: the first sound 216 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1795903554532.9 ms by the reads' lowest (1795903554541.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 282 reads, 261 flips | 5 of 6 events paired: the sound 165.1 ms after its picture at the median, from 156.0 to 174.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795903568194.9, 3.5), (1795903589451.6, 10.1)] | without the sink's latency: from 156.0 to 174.4 | a tap's first changed picture 63.6 ms after it at the median, 94.6 at most | {"tap": 1795903557736.0, "picture_wait": 94.6, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1795903562828.0, "picture_wait": 68.0, "sound_wait": 224.0, "offset": 156.0, "offset_mixed": 156.0} | {"tap": 1795903568288.0, "picture_wait": 50.6, "sound_wait": 225.0, "offset": 174.4, "offset_mixed": 174
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 156.0 ms against its picture without the sink's latency (156.0 with it), the median 165.1 (at most 45 early)
    CHECK FAIL 34-av-sync-late-max: the latest sound 174.4 ms after its picture, the median 165.1 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 63.6 ms after it at the median, 94.6 at most (at most 250)

### enyo / flash-sync-video-h264 — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +8 s, 8 content frame
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 5661: alive (state S, cpu ticks 2425 to 2437)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1795903657506 1795903658885 1795903661173 1795903662802 1795903665509 1795903667010 1795903669385 1795903671094 1795903673672 1795903675174 1795903677594
    CHECK ok 22-sound-onsets-min: 11 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795903655957.9 ms by the reads' lowest (1795903655966.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 763 reads, 756 flips | 7 of 7 events paired: the sound 3.6 ms after its picture at the median, from -60.9 to 61.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795903663425.7, 3.0), (1795903683880.2, 8.3), (1795903683929.4, 14.8), (1795903683959.1, 21.2), (1795903683988.7, 27.5)] | without the sink's latency: from -60.9 to 61.9 | {"picture": 1795903662822.3, "sound": 1795903662793.8, "offset": -28.4, "offset_mixed": -28.4} | {"picture": 1795903665461.1, "sound": 1795903665500.9, "offset": 39.8, "offset_mixed": 39.8} | {"picture": 1795903666941.8, "sound": 1795903667003.7, "offset": 61.9, "offset_mixed": 61.9} | {"picture": 1795903669432.1, "sound": 17
    CHECK FAIL 25-av-sync-events-min: 7 of 7 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -60.9 ms against its picture without the sink's latency (-60.9 with it), the median 3.6 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 61.9 ms after its picture, the median 3.6 (at most 125 late)

### enyo / flash-sync-video-spark — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +9 s, 8 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 9651: alive (state S, cpu ticks 750 to 762)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1795903747451 1795903748830 1795903751659 1795903753039 1795903755326 1795903756955 1795903759662 1795903761164 1795903763538 1795903765247 1795903767826 1795903769328 1795903771747
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795903747038.7 ms by the reads' lowest (1795903747046.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 655 reads, 650 flips | 12 of 12 events paired: the sound -0.9 ms after its picture at the median, from -12.4 to 20.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795903750229.0, 4.6)] | without the sink's latency: from -12.4 to 20.6 | {"picture": 1795903748803.0, "sound": 1795903748823.6, "offset": 20.6, "offset_mixed": 20.6} | {"picture": 1795903751663.2, "sound": 1795903751654.7, "offset": -8.5, "offset_mixed": -8.5} | {"picture": 1795903753047.0, "sound": 1795903753034.7, "offset": -12.4, "offset_mixed": -12.4} | {"picture": 1795903755317.0, "sound": 1795903755322.1, "offset": 5.1, "offset_mixed": 5.1}
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -12.4 ms against its picture without the sink's latency (-12.4 with it), the median -0.9 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 20.6 ms after its picture, the median -0.9 (at most 125 late)

