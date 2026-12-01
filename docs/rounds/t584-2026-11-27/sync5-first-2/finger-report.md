# Finger suite report — 2026-12-01T10:09:50

Shells: enyo, mochi, mojo. Scripts: 1. 263 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | first-key | **fail** | 6 ok, 1 failed | CHECK FAIL 22-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3) | cavekit-flash.md R14 |
| mochi | first-key | **pass** | 7 ok, 0 failed | CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 47.9 ms after it at the median, 89.8 at most (at most 250) | cavekit-flash.md R14 |
| mojo | first-key | **pass** | 7 ok, 0 failed | CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 49.3 ms after it at the median, 160.8 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (167810/307623350) jihad (start) running, process 17742
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (167815/663086312) jihad-mochi (start) running, process 21479
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (167820/956005570) jihad-mojo (start) running, process 25337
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

### enyo / first-key — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +3 s, load done at +10 s, 11 content frames at +10 s; the GPU path, frames o
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 24-plugin: plugin-container 15424: alive (state S, cpu ticks 217 to 236)
    SOUND sound: 14.0 s, peak 19660: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 3 | onsets at ms: 1796137833881 1796137838038 1796137841962 | tap at 1796137833477 ms: the first sound 404 ms after it | tap at 1796137837651 ms: the first sound 387 ms after it | tap at 1796137841628 ms: the first sound 334 ms after it
    CHECK ok 21-sound-onsets-min: 3 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796137830907.3 ms by the reads' lowest (1796137831138.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 3.5 ms; 3 sounds, 110 reads, 99 flips | 2 of 3 events paired: the sound 59.6 ms after its picture at the median, from 57.4 to 61.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796137831162.1, 13.0), (1796137837357.9, 3.5), (1796137843845.4, 6.9)] | without the sink's latency: from 57.4 to 61.8 | a tap's first changed picture 81.3 ms after it at the median, 116.1 at most | {"tap": 1796137833477.0, "picture_wait": 116.1, "sound_wait": 173.6, "offset": 57.4, "offset_mixed": 57.4} | {"tap": 1796137837651.0, "picture_wait": null, "sound_wait": 159.7, "offset": null, "offset_mixed": null} | {"tap": 1796137841628.0, "picture_wait": 46.5, "sound_wait": 108.3, "offset": 61.8, "
    CHECK FAIL 22-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3)
    CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 81.3 ms after it at the median, 116.1 at most (at most 250)

### mochi / first-key — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 6 content frames at +9 s; the GPU path, frames off
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 24-plugin: plugin-container 19171: alive (state S, cpu ticks 195 to 214)
    SOUND sound: 14.0 s, peak 19660: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 3 | onsets at ms: 1796137914654 1796137918462 1796137922664 | tap at 1796137914310 ms: the first sound 344 ms after it | tap at 1796137918138 ms: the first sound 324 ms after it | tap at 1796137922340 ms: the first sound 324 ms after it
    CHECK ok 21-sound-onsets-min: 3 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796137911795.8 ms by the reads' lowest (1796137912028.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 2.8 ms; 3 sounds, 97 reads, 87 flips | 3 of 3 events paired: the sound 48.7 ms after its picture at the median, from 21.7 to 52.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796137912051.7, 8.4), (1796137918255.8, 4.2), (1796137925650.6, 15.1)] | without the sink's latency: from 21.7 to 52.9 | a tap's first changed picture 47.9 ms after it at the median, 89.8 at most | {"tap": 1796137914310.0, "picture_wait": 89.8, "sound_wait": 111.4, "offset": 21.7, "offset_mixed": 21.7} | {"tap": 1796137918138.0, "picture_wait": 42.9, "sound_wait": 95.8, "offset": 52.9, "offset_mixed": 52.9} | {"tap": 1796137922340.0, "picture_wait": 47.9, "sound_wait": 96.6, "offset": 48.7, "offse
    CHECK ok 22-av-sync-events-min: 3 of 3 events with a sound and a picture (at least 3)
    CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 47.9 ms after it at the median, 89.8 at most (at most 250)

### mojo / first-key — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off 
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 24-plugin: plugin-container 22861: alive (state S, cpu ticks 198 to 216)
    SOUND sound: 14.0 s, peak 19660: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 3 | onsets at ms: 1796137991175 1796137995029 1796137999255 | tap at 1796137990685 ms: the first sound 490 ms after it | tap at 1796137994672 ms: the first sound 357 ms after it | tap at 1796137998911 ms: the first sound 344 ms after it
    CHECK ok 21-sound-onsets-min: 3 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796137988420.0 ms by the reads' lowest (1796137988658.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 3 sounds, 97 reads, 87 flips | 3 of 3 events paired: the sound 78.0 ms after its picture at the median, from 68.4 to 91.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796137991173.7, 3.9), (1796137993732.6, 7.9), (1796138002433.8, 14.9)] | without the sink's latency: from 68.4 to 91.0 | a tap's first changed picture 49.3 ms after it at the median, 160.8 at most | {"tap": 1796137990685.0, "picture_wait": 160.8, "sound_wait": 251.7, "offset": 91.0, "offset_mixed": 91.0} | {"tap": 1796137994672.0, "picture_wait": 49.3, "sound_wait": 127.3, "offset": 78.0, "offset_mixed": 78.0} | {"tap": 1796137998911.0, "picture_wait": 45.8, "sound_wait": 114.3, "offset": 68.4, "o
    CHECK ok 22-av-sync-events-min: 3 of 3 events with a sound and a picture (at least 3)
    CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 49.3 ms after it at the median, 160.8 at most (at most 250)

