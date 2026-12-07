# Finger suite report — 2026-12-06T00:43:12

Shells: enyo. Scripts: 1. 121 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | piano-legs | **pass** | 11 ok, 0 failed | CHECK ok 37-av-sync-picture-wait-max: a tap's first changed picture 52.8 ms after it at the median, 93.8 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (565666/413321093) jihad (start) running, process 24263
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (565670/539304648) jihad-mochi (start) running, process 17987
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (565675/84532796) jihad-mojo (start) running, process 4299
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

### enyo / piano-legs — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +3 s, load done at +10 s, 10 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 29-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 38-plugin: plugin-container 21543: alive (state S, cpu ticks 407 to 424)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796535841052 1796535844168 1796535847465 1796535850810 1796535854105 | tap at 1796535837540 ms: the first sound 3512 ms after it | tap at 1796535840907 ms: the first sound 145 ms after it | tap at 1796535843970 ms: the first sound 198 ms after it | tap at 1796535847305 ms: the first sound 160 ms after it | tap at 1796535850644 ms: the first sound 166 ms after it | tap at 1796535853940 ms: the first sound 165 ms after it
    CHECK ok 31-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 32-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 33-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796535836345.8 ms by the reads' lowest (1796535836369.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 275 reads, 264 flips | 5 of 6 events paired: the sound 92.2 ms after its picture at the median, from 58.8 to 124.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796535839903.1, 3.7), (1796535870987.8, 8.8), (1796535871304.3, 12.4), (1796535871333.9, 18.9)] | without the sink's latency: from 58.8 to 124.0 | a tap's first changed picture 52.8 ms after it at the median, 93.8 at most | {"tap": 1796535837540.0, "picture_wait": 93.8, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796535840907.0, "picture_wait": 64.4, "sound_wait": 123.2, "offset": 58.8, "offset_mixed": 58.8} | {"tap": 1796535843970.0, "picture_wait": 52.0, "sound_wait":
    CHECK ok 34-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 35-av-sync-early-max: the earliest sound 58.8 ms against its picture without the sink's latency (58.8 with it), the median 92.2 (at most 45 early)
    CHECK ok 36-av-sync-late-max: the latest sound 124.0 ms after its picture, the median 92.2 (at most 125 late)
    CHECK ok 37-av-sync-picture-wait-max: a tap's first changed picture 52.8 ms after it at the median, 93.8 at most (at most 250)

