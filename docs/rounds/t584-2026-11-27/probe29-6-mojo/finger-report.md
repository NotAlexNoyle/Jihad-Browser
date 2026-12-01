# Finger suite report — 2026-12-01T15:45:25

Shells: mojo. Scripts: 1. 141 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | gap-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 54.6 ms after it at the median, 162.4 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (187823/281816362) jihad (start) running, process 22174
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (187829/804158731) jihad-mochi (start) running, process 28973
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (187834/437716360) jihad-mojo (start) running, process 3225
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

### mojo / gap-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 32476: alive (state S, cpu ticks 427 to 445)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796157968284 1796157972649 1796157977084 1796157981589 1796157986070 1796157990900 1796157995683 1796158000699 1796158005668 1796158010544 | tap at 1796157967929 ms: the first sound 355 ms after it | tap at 1796157972316 ms: the first sound 333 ms after it | tap at 1796157976747 ms: the first sound 337 ms after it | tap at 1796157981261 ms: the first sound 328 ms after it | tap at 1796157985713 ms: the first sound 357 ms after it | tap at 1796157990530 ms: the first sound 370 ms after it | tap at 1796157995325 ms: the first sound 358 ms after it | tap at 1796158000351 ms: the first sound 348 ms after it | tap at 1796158005293 ms: the first sound 375 ms after it | tap at 1796158010193 ms: the first sound 351 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796157964840.5 ms by the reads' lowest (1796157965078.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 379 reads, 333 flips | 10 of 10 events paired: the sound 67.0 ms after its picture at the median, from -45.0 to 92.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796157965102.0, 82.7), (1796157965531.3, 28.9), (1796157965610.7, 10.6), (1796157965694.7, 4.9), (1796158020649.5, 9.5), (1796158020837.8, 14.0), (1796158020870.6, 23.5)] | without the sink's latency: from -45.0 to 92.5 | a tap's first changed picture 54.6 ms after it at the median, 162.4 at most | {"tap": 1796157967929.0, "picture_wait": 162.4, "sound_wait": 117.4, "offset": -45.0, "offset_mixed": -45.0} | {"tap": 1796157972316.0, "picture_wait": 56.9, "sound_wait": 99.1, "offset": 42.2, "o
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound -45.0 ms against its picture without the sink's latency (-45.0 with it), the median 67.0 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 92.5 ms after its picture, the median 67.0 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 54.6 ms after it at the median, 162.4 at most (at most 250)

