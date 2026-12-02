# Finger suite report — 2026-12-02T02:10:32

Shells: mochi. Scripts: 1. 147 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | focus-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 55.5 ms after it at the median, 155.3 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (225337/354679020) jihad (start) running, process 31926
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (225342/179948501) jihad-mochi (start) running, process 6922
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (225346/842119759) jihad-mojo (start) running, process 1693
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

### mochi / focus-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 3300: alive (state S, cpu ticks 448 to 461)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796195477332 1796195480745 1796195484274 1796195487618 1796195491078 1796195494468 1796195497765 1796195501109 1796195504197 1796195507401 | tap at 1796195476965 ms: the first sound 367 ms after it | tap at 1796195480413 ms: the first sound 332 ms after it | tap at 1796195483932 ms: the first sound 342 ms after it | tap at 1796195487255 ms: the first sound 363 ms after it | tap at 1796195490776 ms: the first sound 302 ms after it | tap at 1796195494131 ms: the first sound 337 ms after it | tap at 1796195497446 ms: the first sound 319 ms after it | tap at 1796195500772 ms: the first sound 337 ms after it | tap at 1796195503841 ms: the first sound 356 ms after it | tap at 1796195507050 ms: the first sound 351 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796195475254.9 ms by the reads' lowest (1796195475495.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 358 reads, 326 flips | 10 of 10 events paired: the sound 38.7 ms after its picture at the median, from -28.9 to 81.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796195478009.3, 5.7), (1796195478990.5, 9.1), (1796195489269.1, 12.3), (1796195497818.8, 9.3), (1796195514799.8, 12.6), (1796195527149.3, 9.4), (1796195530585.6, 13.0), (1796195531069.4, 16.5)] | without the sink's latency: from -28.9 to 81.6 | a tap's first changed picture 55.5 ms after it at the median, 155.3 at most | {"tap": 1796195476965.0, "picture_wait": 155.3, "sound_wait": 126.4, "offset": -28.9, "offset_mixed": -28.9} | {"tap": 1796195480413.0, "picture_wait": 58.8, "sound_wait": 1
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound -28.9 ms against its picture without the sink's latency (-28.9 with it), the median 38.7 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 81.6 ms after its picture, the median 38.7 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 55.5 ms after it at the median, 155.3 at most (at most 250)

