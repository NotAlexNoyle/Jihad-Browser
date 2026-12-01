# Finger suite report — 2026-11-30T17:43:04

Shells: enyo, mochi, mojo. Scripts: 1. 267 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | first-key | **pass** | 7 ok, 0 failed | CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 51.4 ms after it at the median, 112.2 at most (at most 250) | cavekit-flash.md R14 |
| mochi | first-key | **pass** | 7 ok, 0 failed | CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 61.2 ms after it at the median, 80.9 at most (at most 250) | cavekit-flash.md R14 |
| mojo | first-key | **pass** | 7 ok, 0 failed | CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 63.2 ms after it at the median, 130.2 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (108609/695789188) jihad (start) running, process 29415
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (108614/243129779) jihad-mochi (start) running, process 760
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (108620/229305777) jihad-mojo (start) running, process 4988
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

### enyo / first-key — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off 
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 24-plugin: plugin-container 26737: alive (state S, cpu ticks 201 to 215)
    SOUND sound: 14.0 s, peak 19660: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 3 | onsets at ms: 1796078629042 1796078634243 1796078638771 | tap at 1796078628701 ms: the first sound 341 ms after it | tap at 1796078633864 ms: the first sound 379 ms after it | tap at 1796078638414 ms: the first sound 357 ms after it
    CHECK ok 21-sound-onsets-min: 3 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796078625415.6 ms by the reads' lowest (1796078625654.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 3 sounds, 116 reads, 106 flips | 3 of 3 events paired: the sound 72.2 ms after its picture at the median, from -10.1 to 93.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796078625677.8, 80.6), (1796078626254.3, 35.2), (1796078626285.1, 3.9), (1796078639424.6, 7.3)] | without the sink's latency: from -10.1 to 93.1 | a tap's first changed picture 51.4 ms after it at the median, 112.2 at most | {"tap": 1796078628701.0, "picture_wait": 112.2, "sound_wait": 102.1, "offset": -10.1, "offset_mixed": -10.1} | {"tap": 1796078633864.0, "picture_wait": 51.4, "sound_wait": 144.5, "offset": 93.1, "offset_mixed": 93.1} | {"tap": 1796078638414.0, "picture_wait": 49.4, "sound_w
    CHECK ok 22-av-sync-events-min: 3 of 3 events with a sound and a picture (at least 3)
    CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 51.4 ms after it at the median, 112.2 at most (at most 250)

### mochi / first-key — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +10 s, 7 content frames at +10 s; the GPU path, frames o
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 24-plugin: plugin-container 30721: alive (state S, cpu ticks 203 to 215)
    SOUND sound: 14.0 s, peak 19660: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 3 | onsets at ms: 1796078712310 1796078717070 1796078721505 | tap at 1796078711967 ms: the first sound 343 ms after it | tap at 1796078716683 ms: the first sound 387 ms after it | tap at 1796078721180 ms: the first sound 325 ms after it
    CHECK ok 21-sound-onsets-min: 3 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796078708946.0 ms by the reads' lowest (1796078709182.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 3 sounds, 95 reads, 83 flips | 3 of 3 events paired: the sound 31.1 ms after its picture at the median, from 26.4 to 94.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796078709205.2, 79.7), (1796078709543.8, 5.5)] | without the sink's latency: from 26.4 to 94.7 | a tap's first changed picture 61.2 ms after it at the median, 80.9 at most | {"tap": 1796078711967.0, "picture_wait": 80.9, "sound_wait": 107.2, "offset": 26.4, "offset_mixed": 26.4} | {"tap": 1796078716683.0, "picture_wait": 59.7, "sound_wait": 154.5, "offset": 94.7, "offset_mixed": 94.7} | {"tap": 1796078721180.0, "picture_wait": 61.2, "sound_wait": 92.3, "offset": 31.1, "offset_mixed": 31.1}
    CHECK ok 22-av-sync-events-min: 3 of 3 events with a sound and a picture (at least 3)
    CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 61.2 ms after it at the median, 80.9 at most (at most 250)

### mojo / first-key — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off 
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 24-plugin: plugin-container 2278: alive (state S, cpu ticks 208 to 219)
    SOUND sound: 14.0 s, peak 19660: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 3 | onsets at ms: 1796078790713 1796078795357 1796078800070 | tap at 1796078790349 ms: the first sound 364 ms after it | tap at 1796078794982 ms: the first sound 375 ms after it | tap at 1796078799769 ms: the first sound 301 ms after it
    CHECK ok 21-sound-onsets-min: 3 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796078787197.9 ms by the reads' lowest (1796078787434.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 3 sounds, 99 reads, 85 flips | 3 of 3 events paired: the sound 18.5 ms after its picture at the median, from -2.7 to 78.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796078787457.7, 78.8), (1796078787955.7, 4.9)] | without the sink's latency: from -2.7 to 78.2 | a tap's first changed picture 63.2 ms after it at the median, 130.2 at most | {"tap": 1796078790349.0, "picture_wait": 130.2, "sound_wait": 127.6, "offset": -2.7, "offset_mixed": -2.7} | {"tap": 1796078794982.0, "picture_wait": 63.2, "sound_wait": 141.3, "offset": 78.2, "offset_mixed": 78.2} | {"tap": 1796078799769.0, "picture_wait": 49.9, "sound_wait": 68.4, "offset": 18.5, "offset_mixed": 18.5}
    CHECK ok 22-av-sync-events-min: 3 of 3 events with a sound and a picture (at least 3)
    CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 63.2 ms after it at the median, 130.2 at most (at most 250)

