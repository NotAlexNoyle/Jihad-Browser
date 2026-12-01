# Finger suite report — 2026-12-01T05:41:35

Shells: enyo, mochi, mojo. Scripts: 1. 254 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | first-key | **pass** | 7 ok, 0 failed | CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 58.7 ms after it at the median, 129.8 at most (at most 250) | cavekit-flash.md R14 |
| mochi | first-key | **pass** | 7 ok, 0 failed | CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 52.3 ms after it at the median, 101.2 at most (at most 250) | cavekit-flash.md R14 |
| mojo | first-key | **pass** | 7 ok, 0 failed | CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 83.3 ms after it at the median, 159.6 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (151708/752984692) jihad (start) running, process 31452
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (151713/2405431) jihad-mochi (start) running, process 3213
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (151718/816512541) jihad-mojo (start) running, process 7146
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
    CHECK ok 24-plugin: plugin-container 28782: alive (state S, cpu ticks 204 to 216)
    SOUND sound: 14.0 s, peak 19660: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 3 | onsets at ms: 1796121738660 1796121743583 1796121748366 | tap at 1796121738313 ms: the first sound 347 ms after it | tap at 1796121743212 ms: the first sound 371 ms after it | tap at 1796121748039 ms: the first sound 327 ms after it
    CHECK ok 21-sound-onsets-min: 3 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796121735470.6 ms by the reads' lowest (1796121735708.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 2.4 ms; 3 sounds, 116 reads, 106 flips | 3 of 3 events paired: the sound 44.0 ms after its picture at the median, from -20.1 to 77.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796121735731.4, 84.7), (1796121735885.5, 6.2)] | without the sink's latency: from -20.1 to 77.6 | a tap's first changed picture 58.7 ms after it at the median, 129.8 at most | {"tap": 1796121738313.0, "picture_wait": 129.8, "sound_wait": 109.7, "offset": -20.1, "offset_mixed": -20.1} | {"tap": 1796121743212.0, "picture_wait": 58.7, "sound_wait": 136.3, "offset": 77.6, "offset_mixed": 77.6} | {"tap": 1796121748039.0, "picture_wait": 48.9, "sound_wait": 92.9, "offset": 44.0, "offset_mixed": 44.0}
    CHECK ok 22-av-sync-events-min: 3 of 3 events with a sound and a picture (at least 3)
    CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 58.7 ms after it at the median, 129.8 at most (at most 250)

### mochi / first-key — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 24-plugin: plugin-container 374: alive (state S, cpu ticks 202 to 215)
    SOUND sound: 14.0 s, peak 19660: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 3 | onsets at ms: 1796121819116 1796121824247 1796121828961 | tap at 1796121818706 ms: the first sound 410 ms after it | tap at 1796121823898 ms: the first sound 349 ms after it | tap at 1796121828604 ms: the first sound 357 ms after it
    CHECK ok 21-sound-onsets-min: 3 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796121815755.9 ms by the reads' lowest (1796121815985.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 5.3 ms; 3 sounds, 98 reads, 86 flips | 3 of 3 events paired: the sound 79.5 ms after its picture at the median, from 69.8 to 89.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796121816008.8, 81.7), (1796121816274.4, 34.3), (1796121828510.7, 3.5)] | without the sink's latency: from 69.8 to 89.3 | a tap's first changed picture 52.3 ms after it at the median, 101.2 at most | {"tap": 1796121818706.0, "picture_wait": 101.2, "sound_wait": 180.7, "offset": 79.5, "offset_mixed": 79.5} | {"tap": 1796121823898.0, "picture_wait": 52.3, "sound_wait": 122.1, "offset": 69.8, "offset_mixed": 69.8} | {"tap": 1796121828604.0, "picture_wait": 42.0, "sound_wait": 131.2, "offset": 89.3, "
    CHECK ok 22-av-sync-events-min: 3 of 3 events with a sound and a picture (at least 3)
    CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 52.3 ms after it at the median, 101.2 at most (at most 250)

### mojo / first-key — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 10 content frames at +8 s; the GPU path, frames off
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 24-plugin: plugin-container 4686: alive (state S, cpu ticks 218 to 232)
    SOUND sound: 14.0 s, peak 19660: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 3 | onsets at ms: 1796121898133 1796121903103 1796121907839 | tap at 1796121897779 ms: the first sound 354 ms after it | tap at 1796121902787 ms: the first sound 316 ms after it | tap at 1796121907474 ms: the first sound 365 ms after it
    CHECK ok 21-sound-onsets-min: 3 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796121894398.7 ms by the reads' lowest (1796121894637.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 2.4 ms; 3 sounds, 100 reads, 91 flips | 3 of 3 events paired: the sound -2.5 ms after its picture at the median, from -43.5 to 90.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796121894660.8, 83.5), (1796121895350.3, 32.0), (1796121895384.9, 21.0), (1796121898126.8, 3.5), (1796121908406.8, 6.5)] | without the sink's latency: from -43.5 to 90.5 | a tap's first changed picture 83.3 ms after it at the median, 159.6 at most | {"tap": 1796121897779.0, "picture_wait": 159.6, "sound_wait": 116.0, "offset": -43.5, "offset_mixed": -43.5} | {"tap": 1796121902787.0, "picture_wait": 83.3, "sound_wait": 80.8, "offset": -2.5, "offset_mixed": -2.5} | {"tap": 1796121907474.0, "pictur
    CHECK ok 22-av-sync-events-min: 3 of 3 events with a sound and a picture (at least 3)
    CHECK ok 23-av-sync-picture-wait-max: a tap's first changed picture 83.3 ms after it at the median, 159.6 at most (at most 250)

