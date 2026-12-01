# Finger suite report — 2026-12-01T00:23:22

Shells: enyo, mochi, mojo. Scripts: 1. 249 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | piano-same-twice | **fail** | 4 ok, 2 failed | CHECK FAIL 19-sound-onsets-min: 2 sounds begin (at least 3) / CHECK FAIL 20-av-sync-events-min: 1 of 3 events with a sound and a picture (at least 3) | cavekit-flash.md R14 |
| mochi | piano-same-twice | **fail** | 4 ok, 2 failed | CHECK FAIL 19-sound-onsets-min: 2 sounds begin (at least 3) / CHECK FAIL 20-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3) | cavekit-flash.md R14 |
| mojo | piano-same-twice | **fail** | 4 ok, 2 failed | CHECK FAIL 19-sound-onsets-min: 2 sounds begin (at least 3) / CHECK FAIL 20-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (132611/667674167) jihad (start) running, process 7351
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (132616/305599500) jihad-mochi (start) running, process 11406
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (132620/223746166) jihad-mojo (start) running, process 15435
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

### enyo / piano-same-twice — fail

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +3 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 9-rect m
    WAIT ok 10-still m
    CHECK ok 17-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 21-plugin: plugin-container 4663: alive (state S, cpu ticks 235 to 247)
    SOUND sound: 14.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 2 | onsets at ms: 1796102648422 1796102652284 | tap at 1796102644470 ms: the first sound 3952 ms after it | tap at 1796102648268 ms: the first sound 154 ms after it | tap at 1796102652103 ms: the first sound 181 ms after it
    CHECK FAIL 19-sound-onsets-min: 2 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796102642726.4 ms by the reads' lowest (1796102642743.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 2 sounds, 124 reads, 116 flips | 1 of 3 events paired: the sound 114.2 ms after its picture at the median, from 114.2 to 114.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796102653297.1, 3.3), (1796102656618.1, 10.9), (1796102656678.0, 16.4), (1796102656728.8, 24.0), (1796102656757.4, 29.4)] | without the sink's latency: from 114.2 to 114.2 | taps whose picture was not timed: 1 moving (the picture changed by itself just before), 0 unread | a tap's first changed picture 106.0 ms after it at the median, 160.4 at most | {"tap": 1796102644470.0, "picture_wait": 160.4, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796102648268.0, "picture_wai
    CHECK FAIL 20-av-sync-events-min: 1 of 3 events with a sound and a picture (at least 3)

### mochi / piano-same-twice — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +3 s, load done at +10 s, 9 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 9-rect m
    WAIT ok 10-still m
    CHECK ok 17-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 21-plugin: plugin-container 8808: alive (state S, cpu ticks 245 to 257)
    SOUND sound: 14.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 2 | onsets at ms: 1796102727040 1796102730717 | tap at 1796102722982 ms: the first sound 4058 ms after it | tap at 1796102726858 ms: the first sound 182 ms after it | tap at 1796102730571 ms: the first sound 146 ms after it
    CHECK FAIL 19-sound-onsets-min: 2 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796102720867.3 ms by the reads' lowest (1796102720885.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 2 sounds, 107 reads, 97 flips | 2 of 3 events paired: the sound 85.2 ms after its picture at the median, from 68.6 to 101.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796102733809.1, 4.5), (1796102734787.1, 11.1), (1796102734817.8, 18.5), (1796102734897.0, 28.0)] | without the sink's latency: from 68.6 to 101.9 | a tap's first changed picture 64.3 ms after it at the median, 250.7 at most | {"tap": 1796102722982.0, "picture_wait": 250.7, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796102726858.0, "picture_wait": 64.3, "sound_wait": 166.3, "offset": 101.9, "offset_mixed": 101.9} | {"tap": 1796102730571.0, "picture_wait": 62.1, "sound_wa
    CHECK FAIL 20-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3)

### mojo / piano-same-twice — fail

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 9-rect m
    WAIT ok 10-still m
    CHECK ok 17-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 21-plugin: plugin-container 12926: alive (state S, cpu ticks 238 to 251)
    SOUND sound: 14.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 2 | onsets at ms: 1796102804032 1796102807593 | tap at 1796102799857 ms: the first sound 4175 ms after it | tap at 1796102803847 ms: the first sound 185 ms after it | tap at 1796102807421 ms: the first sound 172 ms after it
    CHECK FAIL 19-sound-onsets-min: 2 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796102797541.9 ms by the reads' lowest (1796102797564.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 2 sounds, 112 reads, 101 flips | 2 of 3 events paired: the sound 95.7 ms after its picture at the median, from 91.0 to 100.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796102810969.6, 5.3), (1796102811459.4, 8.7), (1796102811491.2, 17.2), (1796102811518.8, 21.6), (1796102811548.9, 25.4)] | without the sink's latency: from 91.0 to 100.4 | a tap's first changed picture 73.1 ms after it at the median, 125.1 at most | {"tap": 1796102799857.0, "picture_wait": 125.1, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796102803847.0, "picture_wait": 73.1, "sound_wait": 164.0, "offset": 91.0, "offset_mixed": 91.0} | {"tap": 1796102807421.0, "picture
    CHECK FAIL 20-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3)

