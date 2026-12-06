# Finger suite report — 2026-12-05T23:55:17

Shells: enyo. Scripts: 1. 141 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | legs-keys-held | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 44.4 ms after it at the median, 110.1 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (562811/82148313) jihad (start) running, process 20533
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (562816/269871718) jihad-mochi (start) running, process 538
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (562820/587001940) jihad-mojo (start) running, process 13892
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

### enyo / legs-keys-held — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +3 s, load done at +10 s, 12 content frames at +10 s; the GPU path, frames o
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 17405: alive (state S, cpu ticks 426 to 440)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796532957910 1796532961184 1796532964226 1796532967500 1796532970751 1796532974025 1796532977066 1796532980410 1796532983661 1796532987005 | tap at 1796532957555 ms: the first sound 355 ms after it | tap at 1796532960858 ms: the first sound 326 ms after it | tap at 1796532963890 ms: the first sound 336 ms after it | tap at 1796532967145 ms: the first sound 355 ms after it | tap at 1796532970417 ms: the first sound 334 ms after it | tap at 1796532973704 ms: the first sound 321 ms after it | tap at 1796532976767 ms: the first sound 299 ms after it | tap at 1796532980061 ms: the first sound 349 ms after it | tap at 1796532983334 ms: the first sound 327 ms after it | tap at 1796532986676 ms: the first sound 329 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796532955912.6 ms by the reads' lowest (1796532956155.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 372 reads, 342 flips | 10 of 10 events paired: the sound 54.0 ms after its picture at the median, from 2.4 to 73.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796532958674.7, 6.0), (1796532959477.8, 9.4), (1796532969956.4, 12.5), (1796532985117.4, 9.0), (1796533009226.1, 12.2), (1796533011735.2, 16.2), (1796533011916.3, 20.4), (1796533011947.3, 28.2)] | without the sink's latency: from 2.4 to 73.2 | a tap's first changed picture 44.4 ms after it at the median, 110.1 at most | {"tap": 1796532957555.0, "picture_wait": 110.1, "sound_wait": 112.5, "offset": 2.4, "offset_mixed": 2.4} | {"tap": 1796532960858.0, "picture_wait": 46.0, "sound_wait": 91.8, "o
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound 2.4 ms against its picture without the sink's latency (2.4 with it), the median 54.0 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 73.2 ms after its picture, the median 54.0 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 44.4 ms after it at the median, 110.1 at most (at most 250)

