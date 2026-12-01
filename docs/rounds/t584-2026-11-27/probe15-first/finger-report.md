# Finger suite report — 2026-12-01T01:51:49

Shells: enyo, mochi, mojo. Scripts: 1. 253 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | first-key | **pass** | 7 ok, 0 failed | CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 47.6 ms after it at the median, 100.5 at most (at most 250) | cavekit-flash.md R14 |
| mochi | first-key | **pass** | 7 ok, 0 failed | CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 51.7 ms after it at the median, 109.2 at most (at most 250) | cavekit-flash.md R14 |
| mojo | first-key | **pass** | 7 ok, 0 failed | CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 43.2 ms after it at the median, 150.0 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (137920/349638621) jihad (start) running, process 23101
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (137925/646320694) jihad-mochi (start) running, process 27288
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (137932/34366766) jihad-mojo (start) running, process 31221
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +3 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off 
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 24-plugin: plugin-container 20634: alive (state S, cpu ticks 191 to 203)
    SOUND sound: 14.0 s, peak 19660: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 3 | onsets at ms: 1796107953133 1796107957986 1796107962653 | tap at 1796107952783 ms: the first sound 350 ms after it | tap at 1796107957607 ms: the first sound 379 ms after it | tap at 1796107962270 ms: the first sound 383 ms after it
    CHECK ok 21-sound-onsets-min: 3 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796107949899.5 ms by the reads' lowest (1796107950141.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 3 sounds, 119 reads, 111 flips | 3 of 3 events paired: the sound 98.1 ms after its picture at the median, from 8.2 to 99.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796107950165.0, 80.1), (1796107950357.4, 24.2), (1796107950439.7, 15.3), (1796107950497.9, 4.6), (1796107963908.9, 7.8)] | without the sink's latency: from 8.2 to 99.9 | a tap's first changed picture 47.6 ms after it at the median, 100.5 at most | {"tap": 1796107952783.0, "picture_wait": 100.5, "sound_wait": 108.7, "offset": 8.2, "offset_mixed": 8.2} | {"tap": 1796107957607.0, "picture_wait": 41.0, "sound_wait": 141.0, "offset": 99.9, "offset_mixed": 99.9} | {"tap": 1796107962270.0, "picture_wait
    CHECK ok 22-av-sync-events-min: 3 of 3 events with a sound and a picture (at least 3)
    CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 47.6 ms after it at the median, 100.5 at most (at most 250)

### mochi / first-key — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 4 content frames at +9 s; the GPU path, frames off
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 24-plugin: plugin-container 24692: alive (state S, cpu ticks 184 to 196)
    SOUND sound: 14.0 s, peak 19660: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 3 | onsets at ms: 1796108030191 1796108034441 1796108039433 | tap at 1796108029832 ms: the first sound 359 ms after it | tap at 1796108034082 ms: the first sound 359 ms after it | tap at 1796108039093 ms: the first sound 340 ms after it
    CHECK ok 21-sound-onsets-min: 3 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796108027179.3 ms by the reads' lowest (1796108027417.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 4.0 ms; 3 sounds, 94 reads, 84 flips | 3 of 3 events paired: the sound 56.9 ms after its picture at the median, from 12.7 to 82.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796108027440.5, 17.4), (1796108030909.0, 3.6)] | without the sink's latency: from 12.7 to 82.2 | a tap's first changed picture 51.7 ms after it at the median, 109.2 at most | {"tap": 1796108029832.0, "picture_wait": 109.2, "sound_wait": 121.8, "offset": 12.7, "offset_mixed": 12.7} | {"tap": 1796108034082.0, "picture_wait": 43.0, "sound_wait": 125.1, "offset": 82.2, "offset_mixed": 82.2} | {"tap": 1796108039093.0, "picture_wait": 51.7, "sound_wait": 108.5, "offset": 56.9, "offset_mixed": 56.9}
    CHECK ok 22-av-sync-events-min: 3 of 3 events with a sound and a picture (at least 3)
    CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 51.7 ms after it at the median, 109.2 at most (at most 250)

### mojo / first-key — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 10 content frames at +8 s; the GPU path, frames off
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 24-plugin: plugin-container 28764: alive (state S, cpu ticks 194 to 207)
    SOUND sound: 14.0 s, peak 19660: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 3 | onsets at ms: 1796108107027 1796108111462 1796108115781 | tap at 1796108106682 ms: the first sound 345 ms after it | tap at 1796108111146 ms: the first sound 316 ms after it | tap at 1796108115448 ms: the first sound 333 ms after it
    CHECK ok 21-sound-onsets-min: 3 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796108104063.3 ms by the reads' lowest (1796108104306.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 3 sounds, 98 reads, 86 flips | 3 of 3 events paired: the sound 35.9 ms after its picture at the median, from -46.3 to 54.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796108107134.9, 3.8), (1796108114754.8, 7.1), (1796108118076.1, 13.4)] | without the sink's latency: from -46.3 to 54.1 | a tap's first changed picture 43.2 ms after it at the median, 150.0 at most | {"tap": 1796108106682.0, "picture_wait": 150.0, "sound_wait": 103.6, "offset": -46.3, "offset_mixed": -46.3} | {"tap": 1796108111146.0, "picture_wait": 43.2, "sound_wait": 79.2, "offset": 35.9, "offset_mixed": 35.9} | {"tap": 1796108115448.0, "picture_wait": 41.2, "sound_wait": 95.3, "offset": 54.1, 
    CHECK ok 22-av-sync-events-min: 3 of 3 events with a sound and a picture (at least 3)
    CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 43.2 ms after it at the median, 150.0 at most (at most 250)

