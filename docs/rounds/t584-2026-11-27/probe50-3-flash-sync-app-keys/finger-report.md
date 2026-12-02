# Finger suite report — 2026-12-01T23:47:46

Shells: mochi. Scripts: 1. 149 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 54.2 ms after it at the median, 106.8 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (216774/591512382) jihad (start) running, process 7858
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (216779/274586604) jihad-mochi (start) running, process 11686
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (216784/232807936) jihad-mojo (start) running, process 8959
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

### mochi / flash-sync-app-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames of
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 8522: alive (state S, cpu ticks 419 to 438)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796186915353 1796186919834 1796186924014 1796186928286 1796186932582 1796186937017 1796186941522 1796186946119 1796186950740 1796186954989 | tap at 1796186915014 ms: the first sound 339 ms after it | tap at 1796186919512 ms: the first sound 322 ms after it | tap at 1796186923694 ms: the first sound 320 ms after it | tap at 1796186927935 ms: the first sound 351 ms after it | tap at 1796186932204 ms: the first sound 378 ms after it | tap at 1796186936695 ms: the first sound 322 ms after it | tap at 1796186941214 ms: the first sound 308 ms after it | tap at 1796186945769 ms: the first sound 350 ms after it | tap at 1796186950385 ms: the first sound 355 ms after it | tap at 1796186954675 ms: the first sound 314 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796186912218.8 ms by the reads' lowest (1796186912454.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 356 reads, 327 flips | 10 of 10 events paired: the sound 32.3 ms after its picture at the median, from -4.3 to 92.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796186912478.1, 81.2), (1796186912570.6, 36.3), (1796186912607.1, 3.3), (1796186937335.9, 6.9), (1796186951916.5, 3.8), (1796186965530.2, 7.0), (1796186968027.9, 11.5), (1796186968056.1, 14.7)] | without the sink's latency: from -4.3 to 92.4 | a tap's first changed picture 54.2 ms after it at the median, 106.8 at most | {"tap": 1796186915014.0, "picture_wait": 106.8, "sound_wait": 102.5, "offset": -4.3, "offset_mixed": -4.3} | {"tap": 1796186919512.0, "picture_wait": 50.3, "sound_wait": 88.7,
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -4.3 ms against its picture without the sink's latency (-4.3 with it), the median 32.3 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 92.4 ms after its picture, the median 32.3 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 54.2 ms after it at the median, 106.8 at most (at most 250)

