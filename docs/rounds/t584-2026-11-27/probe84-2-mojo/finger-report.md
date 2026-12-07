# Finger suite report — 2026-12-06T06:52:36

Shells: mojo. Scripts: 1. 177 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | legs-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 47-av-sync-picture-wait-max: a tap's first changed picture 86.4 ms after it at the median, 288.0 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (587881/560147605) jihad (start) running, process 7405
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (587888/585869826) jihad-mochi (start) running, process 18960
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (587894/833179455) jihad-mojo (start) running, process 9524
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
DEVICE ok overall: 10% of /tmp used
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

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +19 s, 9 content frames at +19 s; the GPU path, frames of
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 15403: alive (state S, cpu ticks 418 to 432)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796558017693 1796558021548 1796558025519 1796558029211 1796558033065 1796558036943 1796558041122 1796558045093 1796558048437 1796558052036 | tap at 1796558017258 ms: the first sound 435 ms after it | tap at 1796558021187 ms: the first sound 361 ms after it | tap at 1796558025161 ms: the first sound 358 ms after it | tap at 1796558028828 ms: the first sound 383 ms after it | tap at 1796558032722 ms: the first sound 343 ms after it | tap at 1796558036616 ms: the first sound 327 ms after it | tap at 1796558040603 ms: the first sound 519 ms after it | tap at 1796558044208 ms: the first sound 885 ms after it | tap at 1796558048059 ms: the first sound 378 ms after it | tap at 1796558051669 ms: the first sound 367 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796558015233.3 ms by the reads' lowest (1796558015476.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 366 reads, 324 flips | 9 of 10 events paired: the sound 55.7 ms after its picture at the median, from -2.7 to 79.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796558017988.5, 6.0), (1796558021035.0, 9.4), (1796558071046.0, 13.5), (1796558071235.5, 18.9), (1796558071267.3, 27.4)] | without the sink's latency: from -2.7 to 79.8 | a tap's first changed picture 86.4 ms after it at the median, 288.0 at most | {"tap": 1796558017258.0, "picture_wait": 149.8, "sound_wait": 192.8, "offset": 43.0, "offset_mixed": 43.0} | {"tap": 1796558021187.0, "picture_wait": 64.1, "sound_wait": 127.0, "offset": 63.0, "offset_mixed": 63.0} | {"tap": 1796558025161.0, "pictur
    CHECK ok 44-av-sync-events-min: 9 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound -2.7 ms against its picture without the sink's latency (-2.7 with it), the median 55.7 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 79.8 ms after its picture, the median 55.7 (at most 125 late)
    CHECK FAIL 47-av-sync-picture-wait-max: a tap's first changed picture 86.4 ms after it at the median, 288.0 at most (at most 250)

