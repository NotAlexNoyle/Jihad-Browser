# Finger suite report — 2026-12-01T22:58:08

Shells: enyo. Scripts: 1. 125 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | piano-legs | **pass** | 11 ok, 0 failed | CHECK ok 37-av-sync-picture-wait-max: a tap's first changed picture 70.8 ms after it at the median, 213.1 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (213770/82724372) jihad (start) running, process 12745
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (213775/188478593) jihad-mochi (start) running, process 6424
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (213779/508910887) jihad-mojo (start) running, process 2120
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

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +3 s, load done at +9 s, 6 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 29-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 38-plugin: plugin-container 9939: alive (state S, cpu ticks 412 to 429)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796183941194 1796183946586 1796183951461 1796183956943 1796183962188 | tap at 1796183935982 ms: the first sound 5212 ms after it | tap at 1796183941026 ms: the first sound 168 ms after it | tap at 1796183946409 ms: the first sound 177 ms after it | tap at 1796183951334 ms: the first sound 127 ms after it | tap at 1796183956741 ms: the first sound 202 ms after it | tap at 1796183961962 ms: the first sound 226 ms after it
    CHECK ok 31-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 32-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 33-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796183932647.0 ms by the reads' lowest (1796183932670.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 274 reads, 246 flips | 5 of 6 events paired: the sound 66.4 ms after its picture at the median, from -9.2 to 118.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796183935442.3, 3.6), (1796183967441.7, 9.7), (1796183967634.5, 18.3), (1796183967662.0, 22.5)] | without the sink's latency: from -9.2 to 118.0 | a tap's first changed picture 70.8 ms after it at the median, 213.1 at most | {"tap": 1796183935982.0, "picture_wait": 120.0, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796183941026.0, "picture_wait": 78.8, "sound_wait": 145.2, "offset": 66.4, "offset_mixed": 66.4} | {"tap": 1796183946409.0, "picture_wait": 61.4, "sound_wait
    CHECK ok 34-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 35-av-sync-early-max: the earliest sound -9.2 ms against its picture without the sink's latency (-9.2 with it), the median 66.4 (at most 45 early)
    CHECK ok 36-av-sync-late-max: the latest sound 118.0 ms after its picture, the median 66.4 (at most 125 late)
    CHECK ok 37-av-sync-picture-wait-max: a tap's first changed picture 70.8 ms after it at the median, 213.1 at most (at most 250)

