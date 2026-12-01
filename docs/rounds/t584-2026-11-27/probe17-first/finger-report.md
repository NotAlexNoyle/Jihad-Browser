# Finger suite report — 2026-12-01T04:40:58

Shells: enyo, mochi, mojo. Scripts: 1. 265 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | first-key | **fail** | 5 ok, 2 failed | CHECK FAIL 21-sound-onsets-min: 2 sounds begin (at least 3) / CHECK FAIL 22-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3) | cavekit-flash.md R14 |
| mochi | first-key | **pass** | 7 ok, 0 failed | CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 48.7 ms after it at the median, 130.2 at most (at most 250) | cavekit-flash.md R14 |
| mojo | first-key | **pass** | 7 ok, 0 failed | CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 101.4 ms after it at the median, 149.1 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (148077/327831616) jihad (start) running, process 739
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (148083/129516653) jihad-mochi (start) running, process 4666
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (148091/222961539) jihad-mojo (start) running, process 9003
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off 
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 24-plugin: plugin-container 30566: alive (state S, cpu ticks 190 to 202)
    SOUND sound: 14.0 s, peak 19660: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 2 | onsets at ms: 1796118102921 1796118108285 | tap at 1796118102561 ms: the first sound 360 ms after it | tap at 1796118107956 ms: the first sound 329 ms after it | tap at 1796118113422 ms: no sound begins after it
    CHECK FAIL 21-sound-onsets-min: 2 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796118099379.8 ms by the reads' lowest (1796118099616.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 2 sounds, 117 reads, 107 flips | 2 of 3 events paired: the sound 41.5 ms after its picture at the median, from 28.7 to 54.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796118099639.4, 79.7), (1796118100167.1, 41.2), (1796118100248.6, 12.7), (1796118104686.6, 4.8), (1796118113389.4, 7.9)] | without the sink's latency: from 28.7 to 54.2 | a tap's first changed picture 43.5 ms after it at the median, 96.0 at most | {"tap": 1796118102561.0, "picture_wait": 96.0, "sound_wait": 124.7, "offset": 28.7, "offset_mixed": 28.7} | {"tap": 1796118107956.0, "picture_wait": 43.5, "sound_wait": 97.6, "offset": 54.2, "offset_mixed": 54.2} | {"tap": 1796118113422.0, "picture_wai
    CHECK FAIL 22-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3)
    CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 43.5 ms after it at the median, 96.0 at most (at most 250)

### mochi / first-key — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +3 s, load done at +10 s, 6 content frames at +10 s; the GPU path, frames o
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 24-plugin: plugin-container 2194: alive (state S, cpu ticks 216 to 227)
    SOUND sound: 14.0 s, peak 19660: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 3 | onsets at ms: 1796118185134 1796118190010 1796118195049 | tap at 1796118184694 ms: the first sound 440 ms after it | tap at 1796118189618 ms: the first sound 392 ms after it | tap at 1796118194699 ms: the first sound 350 ms after it
    CHECK ok 21-sound-onsets-min: 3 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796118181499.7 ms by the reads' lowest (1796118181735.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 1.2 ms; 3 sounds, 97 reads, 86 flips | 3 of 3 events paired: the sound 74.3 ms after its picture at the median, from 72.0 to 110.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796118181758.9, 78.9), (1796118182257.8, 12.1), (1796118182526.7, 3.5)] | without the sink's latency: from 72.0 to 110.0 | a tap's first changed picture 48.7 ms after it at the median, 130.2 at most | {"tap": 1796118184694.0, "picture_wait": 130.2, "sound_wait": 204.5, "offset": 74.3, "offset_mixed": 74.3} | {"tap": 1796118189618.0, "picture_wait": 48.7, "sound_wait": 158.7, "offset": 110.0, "offset_mixed": 110.0} | {"tap": 1796118194699.0, "picture_wait": 43.7, "sound_wait": 115.7, "offset": 72.
    CHECK ok 22-av-sync-events-min: 3 of 3 events with a sound and a picture (at least 3)
    CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 48.7 ms after it at the median, 130.2 at most (at most 250)

### mojo / first-key — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off 
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 24-plugin: plugin-container 6168: alive (state S, cpu ticks 204 to 216)
    SOUND sound: 14.0 s, peak 19660: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 3 | onsets at ms: 1796118261190 1796118266670 1796118271360 | tap at 1796118260837 ms: the first sound 353 ms after it | tap at 1796118266277 ms: the first sound 393 ms after it | tap at 1796118270971 ms: the first sound 389 ms after it
    CHECK ok 21-sound-onsets-min: 3 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796118257620.4 ms by the reads' lowest (1796118257857.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.6 ms; 3 sounds, 101 reads, 86 flips | 3 of 3 events paired: the sound 53.0 ms after its picture at the median, from -32.6 to 91.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796118257880.2, 79.3), (1796118258407.1, 28.0), (1796118258437.5, 13.6), (1796118266086.3, 3.9)] | without the sink's latency: from -32.6 to 91.8 | a tap's first changed picture 101.4 ms after it at the median, 149.1 at most | {"tap": 1796118260837.0, "picture_wait": 149.1, "sound_wait": 116.5, "offset": -32.6, "offset_mixed": -32.6} | {"tap": 1796118266277.0, "picture_wait": 68.3, "sound_wait": 160.1, "offset": 91.8, "offset_mixed": 91.8} | {"tap": 1796118270971.0, "picture_wait": 101.4, "sound
    CHECK ok 22-av-sync-events-min: 3 of 3 events with a sound and a picture (at least 3)
    CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 101.4 ms after it at the median, 149.1 at most (at most 250)

