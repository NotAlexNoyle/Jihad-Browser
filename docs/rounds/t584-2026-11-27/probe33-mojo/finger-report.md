# Finger suite report — 2026-12-01T16:58:08

Shells: mojo. Scripts: 1. 139 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | first-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 45-av-sync-early-max: the earliest sound -73.8 ms against its picture without the sink's latency (-73.8 with it), the median 51.6 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (192183/204082036) jihad (start) running, process 25750
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (192188/917684997) jihad-mochi (start) running, process 32266
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (192195/86942330) jihad-mojo (start) running, process 6620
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

### mojo / first-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 3437: alive (state S, cpu ticks 427 to 443)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796162328451 1796162332468 1796162336833 1796162341199 1796162345332 1796162349651 1796162354039 1796162358381 1796162362863 1796162366996 | tap at 1796162328107 ms: the first sound 344 ms after it | tap at 1796162332134 ms: the first sound 334 ms after it | tap at 1796162336485 ms: the first sound 348 ms after it | tap at 1796162340864 ms: the first sound 335 ms after it | tap at 1796162344970 ms: the first sound 362 ms after it | tap at 1796162349281 ms: the first sound 370 ms after it | tap at 1796162353690 ms: the first sound 349 ms after it | tap at 1796162358070 ms: the first sound 311 ms after it | tap at 1796162362541 ms: the first sound 322 ms after it | tap at 1796162366658 ms: the first sound 338 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796162325428.6 ms by the reads' lowest (1796162325663.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 359 reads, 332 flips | 10 of 10 events paired: the sound 51.6 ms after its picture at the median, from -73.8 to 90.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796162325686.8, 9.4), (1796162332149.4, 3.0), (1796162347877.1, 6.1), (1796162364446.2, 3.1), (1796162380477.0, 6.4), (1796162381236.3, 9.4), (1796162381426.0, 14.2), (1796162381456.8, 21.6)] | without the sink's latency: from -73.8 to 90.4 | a tap's first changed picture 52.3 ms after it at the median, 184.3 at most | {"tap": 1796162328107.0, "picture_wait": 184.3, "sound_wait": 110.5, "offset": -73.8, "offset_mixed": -73.8} | {"tap": 1796162332134.0, "picture_wait": 51.6, "sound_wait": 103
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 45-av-sync-early-max: the earliest sound -73.8 ms against its picture without the sink's latency (-73.8 with it), the median 51.6 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 90.4 ms after its picture, the median 51.6 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 52.3 ms after it at the median, 184.3 at most (at most 250)

