# Finger suite report — 2026-12-06T00:34:10

Shells: mojo. Scripts: 1. 147 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | legs-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 45-av-sync-early-max: the earliest sound -46.4 ms against its picture without the sink's latency (-46.4 with it), the median 48.3 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (565148/401755120) jihad (start) running, process 23130
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (565154/144968896) jihad-mochi (start) running, process 16493
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (565160/498138080) jihad-mojo (start) running, process 30441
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

### mojo / legs-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 26693: alive (state S, cpu ticks 457 to 477)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796535291782 1796535294963 1796535298260 1796535301511 1796535304483 1796535307780 1796535311031 1796535314305 1796535317556 1796535320830 | tap at 1796535291441 ms: the first sound 341 ms after it | tap at 1796535294646 ms: the first sound 317 ms after it | tap at 1796535297886 ms: the first sound 374 ms after it | tap at 1796535301156 ms: the first sound 355 ms after it | tap at 1796535304179 ms: the first sound 304 ms after it | tap at 1796535307437 ms: the first sound 343 ms after it | tap at 1796535310691 ms: the first sound 340 ms after it | tap at 1796535313936 ms: the first sound 369 ms after it | tap at 1796535317234 ms: the first sound 322 ms after it | tap at 1796535320512 ms: the first sound 318 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796535289542.8 ms by the reads' lowest (1796535289782.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 351 reads, 339 flips | 10 of 10 events paired: the sound 48.3 ms after its picture at the median, from -46.4 to 96.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796535292296.1, 5.5), (1796535294856.1, 8.9), (1796535327778.4, 11.9), (1796535345085.6, 16.1), (1796535345385.9, 19.8), (1796535345575.6, 26.3)] | without the sink's latency: from -46.4 to 96.6 | a tap's first changed picture 43.7 ms after it at the median, 148.0 at most | {"tap": 1796535291441.0, "picture_wait": 148.0, "sound_wait": 101.6, "offset": -46.4, "offset_mixed": -46.4} | {"tap": 1796535294646.0, "picture_wait": 43.9, "sound_wait": 85.6, "offset": 41.6, "offset_mixed": 41.6} | {"t
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 45-av-sync-early-max: the earliest sound -46.4 ms against its picture without the sink's latency (-46.4 with it), the median 48.3 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 96.6 ms after its picture, the median 48.3 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 43.7 ms after it at the median, 148.0 at most (at most 250)

