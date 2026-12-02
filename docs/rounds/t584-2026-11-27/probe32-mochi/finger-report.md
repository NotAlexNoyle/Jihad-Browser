# Finger suite report — 2026-12-01T16:47:17

Shells: mochi. Scripts: 1. 142 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | ipc-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 51.4 ms after it at the median, 165.5 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (191538/376595492) jihad (start) running, process 457
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (191542/541608679) jihad-mochi (start) running, process 15051
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (191547/477252825) jihad-mojo (start) running, process 7221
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

### mochi / ipc-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 12101: alive (state S, cpu ticks 415 to 434)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796161678601 1796161682989 1796161687239 1796161691209 1796161695621 1796161699917 1796161703794 1796161708113 1796161712432 1796161716449 | tap at 1796161678260 ms: the first sound 341 ms after it | tap at 1796161682613 ms: the first sound 376 ms after it | tap at 1796161686871 ms: the first sound 368 ms after it | tap at 1796161690879 ms: the first sound 330 ms after it | tap at 1796161695271 ms: the first sound 350 ms after it | tap at 1796161699564 ms: the first sound 353 ms after it | tap at 1796161703448 ms: the first sound 346 ms after it | tap at 1796161707751 ms: the first sound 362 ms after it | tap at 1796161712090 ms: the first sound 342 ms after it | tap at 1796161716124 ms: the first sound 325 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796161675980.1 ms by the reads' lowest (1796161676220.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 359 reads, 310 flips | 10 of 10 events paired: the sound 53.5 ms after its picture at the median, from -23.1 to 79.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796161678732.7, 5.3), (1796161688256.7, 8.3), (1796161731956.4, 16.2), (1796161731988.2, 24.8), (1796161732019.2, 32.6)] | without the sink's latency: from -23.1 to 79.4 | a tap's first changed picture 51.4 ms after it at the median, 165.5 at most | {"tap": 1796161678260.0, "picture_wait": 119.1, "sound_wait": 100.8, "offset": -18.3, "offset_mixed": -18.3} | {"tap": 1796161682613.0, "picture_wait": 165.5, "sound_wait": 142.3, "offset": -23.1, "offset_mixed": -23.1} | {"tap": 1796161686871.0,
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound -23.1 ms against its picture without the sink's latency (-23.1 with it), the median 53.5 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 79.4 ms after its picture, the median 53.5 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 51.4 ms after it at the median, 165.5 at most (at most 250)

