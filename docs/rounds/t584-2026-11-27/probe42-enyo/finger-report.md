# Finger suite report — 2026-12-01T19:33:25

Shells: enyo. Scripts: 1. 159 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | legs-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 60.8 ms after it at the median, 118.5 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (201520/337558449) jihad (start) running, process 28752
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (201527/401272078) jihad-mochi (start) running, process 15139
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (201532/975768224) jihad-mojo (start) running, process 21551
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

### enyo / legs-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +4 s, load done at +11 s, 10 content frames at +11 s; the GPU path, frames o
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 25153: alive (state S, cpu ticks 456 to 469)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796171652875 1796171656521 1796171660073 1796171663603 1796171666877 1796171670522 1796171673843 1796171677488 1796171681134 1796171684524 | tap at 1796171652534 ms: the first sound 341 ms after it | tap at 1796171656191 ms: the first sound 330 ms after it | tap at 1796171659708 ms: the first sound 365 ms after it | tap at 1796171663288 ms: the first sound 315 ms after it | tap at 1796171666533 ms: the first sound 344 ms after it | tap at 1796171670184 ms: the first sound 338 ms after it | tap at 1796171673521 ms: the first sound 322 ms after it | tap at 1796171677158 ms: the first sound 330 ms after it | tap at 1796171680782 ms: the first sound 352 ms after it | tap at 1796171684179 ms: the first sound 345 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796171650984.9 ms by the reads' lowest (1796171651229.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 364 reads, 345 flips | 10 of 10 events paired: the sound 47.4 ms after its picture at the median, from -21.5 to 65.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796171653740.4, 6.9), (1796171656314.6, 10.5), (1796171670551.1, 13.6), (1796171672920.2, 10.6), (1796171701901.2, 13.9), (1796171702830.3, 10.5), (1796171705382.5, 14.5), (1796171706806.7, 17.6)] | without the sink's latency: from -21.5 to 65.0 | a tap's first changed picture 60.8 ms after it at the median, 118.5 at most | {"tap": 1796171652534.0, "picture_wait": 118.5, "sound_wait": 97.0, "offset": -21.5, "offset_mixed": -21.5} | {"tap": 1796171656191.0, "picture_wait": 45.2, "sound_wait":
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound -21.5 ms against its picture without the sink's latency (-21.5 with it), the median 47.4 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 65.0 ms after its picture, the median 47.4 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 60.8 ms after it at the median, 118.5 at most (at most 250)

