# Finger suite report — 2026-11-30T17:27:17

Shells: enyo, mochi, mojo. Scripts: 1. 261 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | piano-same-twice | **fail** | 4 ok, 2 failed | CHECK FAIL 19-sound-onsets-min: 2 sounds begin (at least 3) / CHECK FAIL 20-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3) | cavekit-flash.md R14 |
| mochi | piano-same-twice | **fail** | 4 ok, 2 failed | CHECK FAIL 19-sound-onsets-min: 2 sounds begin (at least 3) / CHECK FAIL 20-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3) | cavekit-flash.md R14 |
| mojo | piano-same-twice | **fail** | 4 ok, 2 failed | CHECK FAIL 19-sound-onsets-min: 2 sounds begin (at least 3) / CHECK FAIL 20-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (107659/188520631) jihad (start) running, process 17283
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (107664/191883741) jihad-mochi (start) running, process 21271
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (107669/394792035) jihad-mojo (start) running, process 25310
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

### enyo / piano-same-twice — fail

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 9-rect m
    WAIT ok 10-still m
    CHECK ok 17-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 21-plugin: plugin-container 14872: alive (state S, cpu ticks 249 to 261)
    SOUND sound: 14.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 2 | onsets at ms: 1796077687196 1796077691059 | tap at 1796077682555 ms: the first sound 4641 ms after it | tap at 1796077686897 ms: the first sound 299 ms after it | tap at 1796077690916 ms: the first sound 143 ms after it
    CHECK FAIL 19-sound-onsets-min: 2 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796077679950.9 ms by the reads' lowest (1796077679978.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 2 sounds, 126 reads, 121 flips | 2 of 3 events paired: the sound 50.7 ms after its picture at the median, from 35.3 to 66.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796077682277.5, 3.1), (1796077693379.9, 6.4), (1796077693870.0, 10.4), (1796077693928.6, 22.6), (1796077693956.5, 27.0)] | without the sink's latency: from 35.3 to 66.1 | a tap's first changed picture 100.6 ms after it at the median, 237.9 at most | {"tap": 1796077682555.0, "picture_wait": 100.6, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796077686897.0, "picture_wait": 237.9, "sound_wait": 273.2, "offset": 35.3, "offset_mixed": 35.3} | {"tap": 1796077690916.0, "picture
    CHECK FAIL 20-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3)

### mochi / piano-same-twice — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 9-rect m
    WAIT ok 10-still m
    CHECK ok 17-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 21-plugin: plugin-container 18719: alive (state S, cpu ticks 249 to 262)
    SOUND sound: 14.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 2 | onsets at ms: 1796077768161 1796077772534 | tap at 1796077764016 ms: the first sound 4145 ms after it | tap at 1796077767934 ms: the first sound 227 ms after it | tap at 1796077772362 ms: the first sound 172 ms after it
    CHECK FAIL 19-sound-onsets-min: 2 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796077761511.1 ms by the reads' lowest (1796077761535.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 2 sounds, 107 reads, 100 flips | 2 of 3 events paired: the sound 120.4 ms after its picture at the median, from 99.3 to 141.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796077767345.0, 3.7)] | without the sink's latency: from 99.3 to 141.6 | a tap's first changed picture 63.1 ms after it at the median, 262.8 at most | {"tap": 1796077764016.0, "picture_wait": 262.8, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796077767934.0, "picture_wait": 63.1, "sound_wait": 204.8, "offset": 141.6, "offset_mixed": 141.6} | {"tap": 1796077772362.0, "picture_wait": 51.4, "sound_wait": 150.7, "offset": 99.3, "offset_mixed": 99.3}
    CHECK FAIL 20-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3)

### mojo / piano-same-twice — fail

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 5 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 9-rect m
    WAIT ok 10-still m
    CHECK ok 17-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 21-plugin: plugin-container 22663: alive (state S, cpu ticks 243 to 257)
    SOUND sound: 14.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 2 | onsets at ms: 1796077844757 1796077849409 | tap at 1796077840223 ms: the first sound 4534 ms after it | tap at 1796077844526 ms: the first sound 231 ms after it | tap at 1796077849214 ms: the first sound 195 ms after it
    CHECK FAIL 19-sound-onsets-min: 2 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796077838109.0 ms by the reads' lowest (1796077838124.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 2 sounds, 112 reads, 102 flips | 2 of 3 events paired: the sound 130.1 ms after its picture at the median, from 119.6 to 140.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796077844277.3, 4.9), (1796077852059.2, 18.2), (1796077852088.1, 23.4), (1796077852138.6, 28.0)] | without the sink's latency: from 119.6 to 140.7 | a tap's first changed picture 74.7 ms after it at the median, 118.7 at most | {"tap": 1796077840223.0, "picture_wait": 118.7, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796077844526.0, "picture_wait": 74.7, "sound_wait": 215.5, "offset": 140.7, "offset_mixed": 140.7} | {"tap": 1796077849214.0, "picture_wait": 61.4, "soun
    CHECK FAIL 20-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3)

