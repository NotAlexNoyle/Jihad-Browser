# Finger suite report — 2026-12-05T23:48:43

Shells: mochi. Scripts: 1. 116 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | piano-legs-held | **fail** | 10 ok, 1 failed | CHECK FAIL 37-av-sync-picture-wait-max: a tap's first changed picture 63.1 ms after it at the median, 272.7 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (562392/364966616) jihad (start) running, process 13709
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (562396/856611357) jihad-mochi (start) running, process 538
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (562402/57913429) jihad-mojo (start) running, process 19944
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

### mochi / piano-legs-held — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 29-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 38-plugin: plugin-container 30176: alive (state S, cpu ticks 397 to 416)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796532565739 1796532569343 1796532572709 1796532576031 1796532579419 | tap at 1796532562296 ms: the first sound 3443 ms after it | tap at 1796532565593 ms: the first sound 146 ms after it | tap at 1796532569154 ms: the first sound 189 ms after it | tap at 1796532572557 ms: the first sound 152 ms after it | tap at 1796532575847 ms: the first sound 184 ms after it | tap at 1796532579217 ms: the first sound 202 ms after it
    CHECK ok 31-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 32-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 33-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796532560793.5 ms by the reads' lowest (1796532560819.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 254 reads, 242 flips | 5 of 6 events paired: the sound 99.1 ms after its picture at the median, from 65.1 to 107.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796532564874.7, 3.5), (1796532595723.8, 7.5), (1796532595755.4, 15.9), (1796532595790.4, 25.8)] | without the sink's latency: from 65.1 to 107.5 | a tap's first changed picture 63.1 ms after it at the median, 272.7 at most | {"tap": 1796532562296.0, "picture_wait": 272.7, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796532565593.0, "picture_wait": 59.2, "sound_wait": 124.3, "offset": 65.1, "offset_mixed": 65.1} | {"tap": 1796532569154.0, "picture_wait": 67.0, "sound_wait
    CHECK ok 34-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 35-av-sync-early-max: the earliest sound 65.1 ms against its picture without the sink's latency (65.1 with it), the median 99.1 (at most 45 early)
    CHECK ok 36-av-sync-late-max: the latest sound 107.5 ms after its picture, the median 99.1 (at most 125 late)
    CHECK FAIL 37-av-sync-picture-wait-max: a tap's first changed picture 63.1 ms after it at the median, 272.7 at most (at most 250)

