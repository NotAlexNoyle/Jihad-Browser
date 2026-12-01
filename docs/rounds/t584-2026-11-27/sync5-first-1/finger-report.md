# Finger suite report — 2026-12-01T09:44:41

Shells: enyo, mochi, mojo. Scripts: 1. 251 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | first-key | **pass** | 7 ok, 0 failed | CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 46.7 ms after it at the median, 136.2 at most (at most 250) | cavekit-flash.md R14 |
| mochi | first-key | **pass** | 7 ok, 0 failed | CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 43.7 ms after it at the median, 89.4 at most (at most 250) | cavekit-flash.md R14 |
| mojo | first-key | **pass** | 7 ok, 0 failed | CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 44.7 ms after it at the median, 165.7 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (166289/757311645) jihad (start) running, process 17943
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (166294/371114163) jihad-mochi (start) running, process 21651
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (166300/910720235) jihad-mojo (start) running, process 25438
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

### enyo / first-key — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off 
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 24-plugin: plugin-container 15690: alive (state S, cpu ticks 204 to 220)
    SOUND sound: 14.0 s, peak 19660: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 3 | onsets at ms: 1796136322826 1796136326448 1796136329583 | tap at 1796136322481 ms: the first sound 345 ms after it | tap at 1796136326086 ms: the first sound 362 ms after it | tap at 1796136329227 ms: the first sound 356 ms after it
    CHECK ok 21-sound-onsets-min: 3 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796136320935.5 ms by the reads' lowest (1796136321180.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.6 ms; 3 sounds, 115 reads, 108 flips | 3 of 3 events paired: the sound 75.7 ms after its picture at the median, from -35.7 to 84.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796136323691.1, 8.7), (1796136326081.3, 11.9), (1796136334952.9, 15.8)] | without the sink's latency: from -35.7 to 84.4 | a tap's first changed picture 46.7 ms after it at the median, 136.2 at most | {"tap": 1796136322481.0, "picture_wait": 136.2, "sound_wait": 100.5, "offset": -35.7, "offset_mixed": -35.7} | {"tap": 1796136326086.0, "picture_wait": 44.5, "sound_wait": 128.8, "offset": 84.4, "offset_mixed": 84.4} | {"tap": 1796136329227.0, "picture_wait": 46.7, "sound_wait": 122.4, "offset": 7
    CHECK ok 22-av-sync-events-min: 3 of 3 events with a sound and a picture (at least 3)
    CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 46.7 ms after it at the median, 136.2 at most (at most 250)

### mochi / first-key — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +3 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 24-plugin: plugin-container 19324: alive (state S, cpu ticks 202 to 220)
    SOUND sound: 14.0 s, peak 19660: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 3 | onsets at ms: 1796136401135 1796136404734 1796136408217 | tap at 1796136400802 ms: the first sound 333 ms after it | tap at 1796136404391 ms: the first sound 343 ms after it | tap at 1796136407874 ms: the first sound 343 ms after it
    CHECK ok 21-sound-onsets-min: 3 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796136398965.4 ms by the reads' lowest (1796136399208.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 5.9 ms; 3 sounds, 94 reads, 88 flips | 3 of 3 events paired: the sound 65.0 ms after its picture at the median, from 1.0 to 65.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796136401719.4, 5.0), (1796136404281.0, 8.6), (1796136412979.7, 12.6)] | without the sink's latency: from 1.0 to 65.0 | a tap's first changed picture 43.7 ms after it at the median, 89.4 at most | {"tap": 1796136400802.0, "picture_wait": 89.4, "sound_wait": 90.4, "offset": 1.0, "offset_mixed": 1.0} | {"tap": 1796136404391.0, "picture_wait": 43.4, "sound_wait": 108.4, "offset": 65.0, "offset_mixed": 65.0} | {"tap": 1796136407874.0, "picture_wait": 43.7, "sound_wait": 108.7, "offset": 65.0, "offset_m
    CHECK ok 22-av-sync-events-min: 3 of 3 events with a sound and a picture (at least 3)
    CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 43.7 ms after it at the median, 89.4 at most (at most 250)

### mojo / first-key — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 3 content frames at +8 s; the GPU path, frames off 
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 24-plugin: plugin-container 23100: alive (state S, cpu ticks 197 to 218)
    SOUND sound: 14.0 s, peak 19660: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 3 | onsets at ms: 1796136475218 1796136478399 1796136481998 | tap at 1796136474869 ms: the first sound 349 ms after it | tap at 1796136478103 ms: the first sound 296 ms after it | tap at 1796136481673 ms: the first sound 325 ms after it
    CHECK ok 21-sound-onsets-min: 3 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796136472976.4 ms by the reads' lowest (1796136473218.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 1.5 ms; 3 sounds, 97 reads, 87 flips | 3 of 3 events paired: the sound 20.4 ms after its picture at the median, from -58.6 to 50.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796136475732.1, 8.2), (1796136479432.3, 11.3), (1796136486992.7, 14.7)] | without the sink's latency: from -58.6 to 50.8 | a tap's first changed picture 44.7 ms after it at the median, 165.7 at most | {"tap": 1796136474869.0, "picture_wait": 165.7, "sound_wait": 107.2, "offset": -58.6, "offset_mixed": -58.6} | {"tap": 1796136478103.0, "picture_wait": 44.7, "sound_wait": 65.0, "offset": 20.4, "offset_mixed": 20.4} | {"tap": 1796136481673.0, "picture_wait": 43.8, "sound_wait": 94.7, "offset": 50.8,
    CHECK ok 22-av-sync-events-min: 3 of 3 events with a sound and a picture (at least 3)
    CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 44.7 ms after it at the median, 165.7 at most (at most 250)

