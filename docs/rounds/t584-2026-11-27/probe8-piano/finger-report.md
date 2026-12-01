# Finger suite report — 2026-11-30T15:47:58

Shells: enyo, mochi, mojo. Scripts: 1. 242 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | piano-same-twice | **fail** | 4 ok, 2 failed | CHECK FAIL 19-sound-onsets-min: 2 sounds begin (at least 3) / CHECK FAIL 20-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3) | cavekit-flash.md R14 |
| mochi | piano-same-twice | **fail** | 4 ok, 2 failed | CHECK FAIL 19-sound-onsets-min: 2 sounds begin (at least 3) / CHECK FAIL 20-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3) | cavekit-flash.md R14 |
| mojo | piano-same-twice | **fail** | 4 ok, 2 failed | CHECK FAIL 19-sound-onsets-min: 2 sounds begin (at least 3) / CHECK FAIL 20-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (101681/462794085) jihad (start) running, process 3975
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (101685/745347269) jihad-mochi (start) running, process 8109
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (101689/645273638) jihad-mojo (start) running, process 12281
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

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 9-rect m
    WAIT ok 10-still m
    CHECK ok 17-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 21-plugin: plugin-container 1434: alive (state S, cpu ticks 236 to 251)
    SOUND sound: 14.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 2 | onsets at ms: 1796071723651 1796071727165 | tap at 1796071719925 ms: the first sound 3726 ms after it | tap at 1796071723486 ms: the first sound 165 ms after it | tap at 1796071727025 ms: the first sound 140 ms after it
    CHECK FAIL 19-sound-onsets-min: 2 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796071717435.6 ms by the reads' lowest (1796071717455.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 2 sounds, 124 reads, 111 flips | 2 of 3 events paired: the sound 72.5 ms after its picture at the median, from 60.9 to 84.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796071717858.0, 3.0), (1796071731363.0, 18.7), (1796071731438.0, 24.0), (1796071731468.8, 31.6)] | without the sink's latency: from 60.9 to 84.1 | taps whose picture was not timed: 1 moving (the picture changed by itself just before), 0 unread | a tap's first changed picture 61.5 ms after it at the median, 62.3 at most | {"tap": 1796071719925.0, "picture_wait": null, "sound_wait": null, "not_timed": "moving", "offset": null, "offset_mixed": null} | {"tap": 1796071723486.0, "picture_wait": 62.3, 
    CHECK FAIL 20-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3)

### mochi / piano-same-twice — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 6 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 9-rect m
    WAIT ok 10-still m
    CHECK ok 17-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 21-plugin: plugin-container 5400: alive (state S, cpu ticks 234 to 248)
    SOUND sound: 14.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 2 | onsets at ms: 1796071798628 1796071803024 | tap at 1796071794131 ms: the first sound 4497 ms after it | tap at 1796071798466 ms: the first sound 162 ms after it | tap at 1796071802865 ms: the first sound 159 ms after it
    CHECK FAIL 19-sound-onsets-min: 2 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796071792176.1 ms by the reads' lowest (1796071792201.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 2 sounds, 115 reads, 102 flips | 2 of 3 events paired: the sound 67.9 ms after its picture at the median, from 59.8 to 76.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796071795618.7, 3.8), (1796071806069.6, 7.9), (1796071806128.2, 17.0), (1796071806179.0, 24.5), (1796071806207.1, 29.4)] | without the sink's latency: from 59.8 to 76.0 | a tap's first changed picture 75.5 ms after it at the median, 230.4 at most | {"tap": 1796071794131.0, "picture_wait": 230.4, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796071798466.0, "picture_wait": 63.7, "sound_wait": 139.7, "offset": 76.0, "offset_mixed": 76.0} | {"tap": 1796071802865.0, "picture_w
    CHECK FAIL 20-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3)

### mojo / piano-same-twice — fail

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 9-rect m
    WAIT ok 10-still m
    CHECK ok 17-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 21-plugin: plugin-container 9520: alive (state S, cpu ticks 235 to 250)
    SOUND sound: 14.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 2 | onsets at ms: 1796071873599 1796071877531 | tap at 1796071868911 ms: the first sound 4688 ms after it | tap at 1796071873415 ms: the first sound 184 ms after it | tap at 1796071877395 ms: the first sound 136 ms after it
    CHECK FAIL 19-sound-onsets-min: 2 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796071866774.5 ms by the reads' lowest (1796071866795.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 2 sounds, 117 reads, 98 flips | 2 of 3 events paired: the sound 72.9 ms after its picture at the median, from 55.6 to 90.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796071868937.5, 3.5), (1796071880529.5, 8.8), (1796071880589.3, 16.7), (1796071880726.9, 20.5), (1796071880779.1, 26.2), (1796071880809.1, 32.9)] | without the sink's latency: from 55.6 to 90.2 | taps whose picture was not timed: 1 moving (the picture changed by itself just before), 0 unread | a tap's first changed picture 68.6 ms after it at the median, 75.2 at most | {"tap": 1796071868911.0, "picture_wait": null, "sound_wait": null, "not_timed": "moving", "offset": null, "offset_mixed": null} |
    CHECK FAIL 20-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3)

