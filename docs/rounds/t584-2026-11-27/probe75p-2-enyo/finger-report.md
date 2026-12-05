# Finger suite report — 2026-12-05T17:49:55

Shells: enyo. Scripts: 1. 133 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | h264-gate-pause-seek | **fail** | 5 ok, 1 failed | CHECK FAIL 23-av-sync-early-max: the earliest sound -124.1 ms against its picture without the sink's latency (-124.1 with it), the median 8.9 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (540877/792026192) jihad (start) running, process 2673
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (540884/310898486) jihad-mochi (start) running, process 28664
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (540889/471928410) jihad-mojo (start) running, process 22230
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv%26seek=20: connected at +2 s, load done at +9 s, 7 con
    WAIT ok 12-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 14 s
    CHECK ok 25-plugin: plugin-container 32393: alive (state S, cpu ticks 2352 to 2377)
    SOUND sound: 38.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796511039970 1796511041350 1796511044179 1796511045558 1796511047846 1796511053029 1796511055736 1796511057237 1796511059612 1796511061321 1796511064822 1796511066324 1796511068744 | tap at 1796511047992 ms: the first sound 5037 ms after it | tap at 1796511051705 ms: the first sound 1324 ms after it | tap at 1796511061244 ms: the first sound 77 ms after it
    AVSYNC av-sync: first sample at 1796511039669.9 ms by the reads' lowest (1796511039881.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 741 reads, 727 flips | 12 of 12 events paired: the sound 8.9 ms after its picture at the median, from -124.1 to 63.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796511039904.4, 172.4), (1796511040875.8, 176.0), (1796511044680.5, 179.7), (1796511045856.5, 105.5), (1796511049291.7, 12.4), (1796511058231.7, 5.6), (1796511077578.1, 13.3), (1796511077607.7, 19.6)] | without the sink's latency: from -124.1 to 63.0 | {"picture": 1796511041251.6, "sound": 1796511041314.6, "offset": 63.0, "offset_mixed": 63.0} | {"picture": 1796511044106.9, "sound": 1796511044073.5, "offset": -33.4, "offset_mixed": -33.4} | {"picture": 1796511045464.3, "sound": 1796511045452
    CHECK ok 22-av-sync-flashes-min: 12 of 12 events with a sound and a picture (at least 5)
    CHECK FAIL 23-av-sync-early-max: the earliest sound -124.1 ms against its picture without the sink's latency (-124.1 with it), the median 8.9 (at most 45 early)
    CHECK ok 24-av-sync-late-max: the latest sound 63.0 ms after its picture, the median 8.9 (at most 125 late)

