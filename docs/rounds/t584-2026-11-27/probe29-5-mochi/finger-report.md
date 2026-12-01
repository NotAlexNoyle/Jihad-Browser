# Finger suite report — 2026-12-01T15:42:53

Shells: mochi. Scripts: 1. 150 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | gap-keys | **fail** | 9 ok, 2 failed | CHECK FAIL 45-av-sync-early-max: the earliest sound -174.3 ms against its picture without the sink's latency (-174.3 with it), the median 59.7 (at most 45 early) / CHECK FAIL 47-av-sync-picture-wait-max: a tap's first changed picture 54.3 ms after it at the median, 312.3 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (187681/722423204) jihad (start) running, process 22174
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (187686/521752981) jihad-mochi (start) running, process 28973
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (187691/347074017) jihad-mojo (start) running, process 15699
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

### mochi / gap-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 25821: alive (state S, cpu ticks 444 to 462)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796157822995 1796157827546 1796157831981 1796157836649 1796157841153 1796157845937 1796157850743 1796157855317 1796157859822 1796157864443 | tap at 1796157822621 ms: the first sound 374 ms after it | tap at 1796157827217 ms: the first sound 329 ms after it | tap at 1796157831604 ms: the first sound 377 ms after it | tap at 1796157836319 ms: the first sound 330 ms after it | tap at 1796157840795 ms: the first sound 358 ms after it | tap at 1796157845577 ms: the first sound 360 ms after it | tap at 1796157850374 ms: the first sound 369 ms after it | tap at 1796157854958 ms: the first sound 359 ms after it | tap at 1796157859495 ms: the first sound 327 ms after it | tap at 1796157864097 ms: the first sound 346 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796157819670.8 ms by the reads' lowest (1796157819906.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 357 reads, 322 flips | 10 of 10 events paired: the sound 59.7 ms after its picture at the median, from -174.3 to 89.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796157819930.1, 84.5), (1796157820218.6, 14.6), (1796157820273.3, 9.0), (1796157820520.1, 5.5), (1796157875506.6, 9.7), (1796157875667.0, 12.8), (1796157875697.5, 20.1)] | without the sink's latency: from -174.3 to 89.1 | a tap's first changed picture 54.3 ms after it at the median, 312.3 at most | {"tap": 1796157822621.0, "picture_wait": 312.3, "sound_wait": 138.0, "offset": -174.3, "offset_mixed": -174.3} | {"tap": 1796157827217.0, "picture_wait": 57.9, "sound_wait": 94.1, "offset": 36.3,
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 45-av-sync-early-max: the earliest sound -174.3 ms against its picture without the sink's latency (-174.3 with it), the median 59.7 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 89.1 ms after its picture, the median 59.7 (at most 125 late)
    CHECK FAIL 47-av-sync-picture-wait-max: a tap's first changed picture 54.3 ms after it at the median, 312.3 at most (at most 250)

