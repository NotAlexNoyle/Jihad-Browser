# Finger suite report — 2026-12-06T10:53:01

Shells: mojo. Scripts: 1. 149 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | legs-keys-pretap | **pass** | 11 ok, 0 failed | CHECK ok 51-av-sync-picture-wait-max: a tap's first changed picture 46.6 ms after it at the median, 75.7 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (602280/411588518) jihad (start) running, process 7242
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (602286/650583777) jihad-mochi (start) running, process 14213
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (602292/194427331) jihad-mojo (start) running, process 7187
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

### mojo / legs-keys-pretap — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +10 s, 10 content frames at +10 s; the GPU path, frames o
    WAIT ok 19-rect m
    WAIT ok 20-still m
    CHECK ok 43-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 52-plugin: plugin-container 716: alive (state S, cpu ticks 429 to 441)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796572431254 1796572434319 1796572437569 1796572440890 1796572444094 1796572447438 1796572450898 1796572454334 1796572457748 1796572461138 | tap at 1796572430924 ms: the first sound 330 ms after it | tap at 1796572433971 ms: the first sound 348 ms after it | tap at 1796572437249 ms: the first sound 320 ms after it | tap at 1796572440540 ms: the first sound 350 ms after it | tap at 1796572443766 ms: the first sound 328 ms after it | tap at 1796572447103 ms: the first sound 335 ms after it | tap at 1796572450593 ms: the first sound 305 ms after it | tap at 1796572454015 ms: the first sound 319 ms after it | tap at 1796572457432 ms: the first sound 316 ms after it | tap at 1796572460802 ms: the first sound 336 ms after it
    CHECK ok 45-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 46-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 47-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796572429248.1 ms by the reads' lowest (1796572429490.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 363 reads, 339 flips | 10 of 10 events paired: the sound 50.2 ms after its picture at the median, from 8.8 to 71.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796572432005.2, 5.6), (1796572434564.1, 8.9), (1796572453714.5, 12.2), (1796572468902.8, 9.1), (1796572483650.4, 13.2), (1796572485251.3, 19.9), (1796572485286.2, 31.5)] | without the sink's latency: from 8.8 to 71.3 | a tap's first changed picture 46.6 ms after it at the median, 75.7 at most | {"tap": 1796572430924.0, "picture_wait": 75.7, "sound_wait": 87.8, "offset": 12.0, "offset_mixed": 12.0} | {"tap": 1796572433971.0, "picture_wait": 51.6, "sound_wait": 114.2, "offset": 62.5, "offset_mix
    CHECK ok 48-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 49-av-sync-early-max: the earliest sound 8.8 ms against its picture without the sink's latency (8.8 with it), the median 50.2 (at most 45 early)
    CHECK ok 50-av-sync-late-max: the latest sound 71.3 ms after its picture, the median 50.2 (at most 125 late)
    CHECK ok 51-av-sync-picture-wait-max: a tap's first changed picture 46.6 ms after it at the median, 75.7 at most (at most 250)

