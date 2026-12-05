# Finger suite report — 2026-12-05T17:29:21

Shells: enyo. Scripts: 1. 126 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | h264-gate-pause-seek | **fail** | 4 ok, 2 failed | CHECK FAIL 23-av-sync-early-max: the earliest sound -48.7 ms against its picture without the sink's latency (-48.7 with it), the median 34.1 (at most 45 early) / CHECK FAIL 24-av-sync-late-max: the latest sound 287.3 ms after its picture, the median 34.1 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (539636/945952950) jihad (start) running, process 9292
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (539641/983260357) jihad-mochi (start) running, process 3229
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (539648/945648504) jihad-mojo (start) running, process 29176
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

### enyo / h264-gate-pause-seek — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv%26seek=20: connected at +2 s, load done at +9 s, 5 con
    WAIT ok 12-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 14 s
    CHECK ok 25-plugin: plugin-container 6764: alive (state S, cpu ticks 2029 to 2050)
    SOUND sound: 38.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796509802461 1796509804166 1796509805546 1796509808375 1796509809754 1796509815750 1796509817379 1796509820087 1796509821588 1796509825620 1796509827122 1796509829542 | tap at 1796509809544 ms: the first sound 210 ms after it | tap at 1796509813464 ms: the first sound 2286 ms after it | tap at 1796509822227 ms: the first sound 3393 ms after it
    AVSYNC av-sync: first sample at 1796509801700.2 ms by the reads' lowest (1796509801880.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 689 reads, 667 flips | 8 of 8 events paired: the sound 34.1 ms after its picture at the median, from -48.7 to 287.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796509801903.2, 164.8), (1796509802884.8, 169.2), (1796509803685.9, 173.1), (1796509807078.5, 176.8), (1796509807475.1, 123.7), (1796509807556.6, 89.7), (1796509810124.6, 105.8), (1796509811027.0, 20.0)] | without the sink's latency: from -48.7 to 287.3 | {"picture": 1796509805504.5, "sound": 1796509805455.8, "offset": -48.7, "offset_mixed": -48.7} | {"picture": 1796509815513.4, "sound": 1796509815572.7, "offset": 59.4, "offset_mixed": 59.4} | {"picture": 1796509817194.7, "sound": 17965098172
    CHECK ok 22-av-sync-flashes-min: 8 of 8 events with a sound and a picture (at least 5)
    CHECK FAIL 23-av-sync-early-max: the earliest sound -48.7 ms against its picture without the sink's latency (-48.7 with it), the median 34.1 (at most 45 early)
    CHECK FAIL 24-av-sync-late-max: the latest sound 287.3 ms after its picture, the median 34.1 (at most 125 late)

