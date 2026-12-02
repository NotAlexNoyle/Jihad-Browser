# Finger suite report — 2026-12-01T22:45:17

Shells: enyo. Scripts: 1. 126 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | piano-legs | **pass** | 11 ok, 0 failed | CHECK ok 37-av-sync-picture-wait-max: a tap's first changed picture 63.2 ms after it at the median, 142.6 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (213000/32082743) jihad (start) running, process 15356
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (213005/580100669) jihad-mochi (start) running, process 9170
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (213011/757469112) jihad-mojo (start) running, process 27367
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

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 29-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 38-plugin: plugin-container 12764: alive (state S, cpu ticks 420 to 436)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796183168205 1796183171042 1796183176266 1796183181608 1796183186924 | tap at 1796183160214 ms: the first sound 7991 ms after it | tap at 1796183165735 ms: the first sound 2470 ms after it | tap at 1796183170858 ms: the first sound 184 ms after it | tap at 1796183176082 ms: the first sound 184 ms after it | tap at 1796183181433 ms: the first sound 175 ms after it | tap at 1796183186764 ms: the first sound 160 ms after it
    CHECK ok 31-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 32-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 33-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796183157021.8 ms by the reads' lowest (1796183157050.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 275 reads, 221 flips | 4 of 6 events paired: the sound 86.6 ms after its picture at the median, from 71.4 to 93.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796183167872.0, 3.2), (1796183191824.7, 12.6), (1796183192010.2, 16.9), (1796183192060.4, 22.9)] | without the sink's latency: from 71.4 to 93.6 | a tap's first changed picture 63.2 ms after it at the median, 142.6 at most | {"tap": 1796183160214.0, "picture_wait": 142.6, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796183165735.0, "picture_wait": null, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796183170858.0, "picture_wait": 62.9, "sound_wait":
    CHECK ok 34-av-sync-events-min: 4 of 6 events with a sound and a picture (at least 4)
    CHECK ok 35-av-sync-early-max: the earliest sound 71.4 ms against its picture without the sink's latency (71.4 with it), the median 86.6 (at most 45 early)
    CHECK ok 36-av-sync-late-max: the latest sound 93.6 ms after its picture, the median 86.6 (at most 125 late)
    CHECK ok 37-av-sync-picture-wait-max: a tap's first changed picture 63.2 ms after it at the median, 142.6 at most (at most 250)

