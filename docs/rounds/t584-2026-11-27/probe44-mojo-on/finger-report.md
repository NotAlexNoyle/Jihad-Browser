# Finger suite report — 2026-12-01T20:21:43

Shells: mojo. Scripts: 1. 143 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | off-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 55.8 ms after it at the median, 142.3 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (204402/597373446) jihad (start) running, process 28553
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (204408/880443370) jihad-mochi (start) running, process 2863
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (204413/896619664) jihad-mojo (start) running, process 9602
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

### mojo / off-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 6385: alive (state S, cpu ticks 457 to 478)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796174549089 1796174553617 1796174558191 1796174562998 1796174567851 1796174572309 1796174577209 1796174582201 1796174586845 1796174591512 | tap at 1796174548733 ms: the first sound 356 ms after it | tap at 1796174553224 ms: the first sound 393 ms after it | tap at 1796174557859 ms: the first sound 332 ms after it | tap at 1796174562662 ms: the first sound 336 ms after it | tap at 1796174567462 ms: the first sound 389 ms after it | tap at 1796174571981 ms: the first sound 328 ms after it | tap at 1796174576867 ms: the first sound 342 ms after it | tap at 1796174581859 ms: the first sound 342 ms after it | tap at 1796174586517 ms: the first sound 328 ms after it | tap at 1796174591171 ms: the first sound 341 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796174545485.9 ms by the reads' lowest (1796174545720.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 359 reads, 332 flips | 10 of 10 events paired: the sound 50.0 ms after its picture at the median, from -20.3 to 95.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796174545743.3, 87.5), (1796174546330.0, 46.6), (1796174546364.6, 16.9), (1796174553944.3, 4.6), (1796174601293.6, 9.8), (1796174601483.4, 14.1), (1796174601516.7, 24.3)] | without the sink's latency: from -20.3 to 95.0 | a tap's first changed picture 55.8 ms after it at the median, 142.3 at most | {"tap": 1796174548733.0, "picture_wait": 142.3, "sound_wait": 122.0, "offset": -20.3, "offset_mixed": -20.3} | {"tap": 1796174553224.0, "picture_wait": 72.9, "sound_wait": 161.4, "offset": 88.5, "
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound -20.3 ms against its picture without the sink's latency (-20.3 with it), the median 50.0 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 95.0 ms after its picture, the median 50.0 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 55.8 ms after it at the median, 142.3 at most (at most 250)

