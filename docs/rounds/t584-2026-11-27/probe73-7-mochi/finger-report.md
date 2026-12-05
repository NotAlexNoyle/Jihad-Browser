# Finger suite report — 2026-12-05T16:48:04

Shells: mochi. Scripts: 1. 109 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | h264-legs | **fail** | 7 ok, 3 failed | CHECK FAIL 27-av-sync-events-min: 0 of 13 events with a sound and a picture (at least 8) / CHECK FAIL 28-av-sync-early-max: the earliest sound None ms against its picture without the sink's latency (None with it), the median None (at most 45 early) / CHECK FAIL 29-av-sync-late-max: the latest sound  | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (537145/506844397) jihad (start) running, process 7955
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (537150/361120395) jihad-mochi (start) running, process 19649
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (537155/903684838) jihad-mojo (start) running, process 13628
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

### mochi / h264-legs — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +9 s, 5 content fram
    WAIT ok 19-rect m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 23-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 30-plugin: plugin-container 17310: alive (state S, cpu ticks 1502 to 1522)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796507320870 1796507322575 1796507323955 1796507326784 1796507328163 1796507330451 1796507332080 1796507334787 1796507336288 1796507338663 1796507340372 1796507342950 1796507344452 1796507346872
    CHECK ok 24-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 25-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796507319767.4 ms by the reads' lowest (1796507319799.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 650 reads, 647 flips | none of 13 events paired with a sound | the monitor's samples had gaps (time, ms late against the start): [(1796507326215.2, 4.3), (1796507335392.1, 7.9), (1796507347585.1, 12.8), (1796507347631.0, 16.0)] | {"picture": 1796507322044.4, "sound": null, "offset": null, "offset_mixed": null} | {"picture": 1796507323414.3, "sound": null, "offset": null, "offset_mixed": null} | {"picture": 1796507326303.5, "sound": null, "offset": null, "offset_mixed": null} | {"picture": 1796507327673.2, "sound": null, "offset": null, "offset_mixed": null} | {"picture": 1796507329982.8, "sound": null, "offset": null, "offset_mixed": null}
    CHECK FAIL 27-av-sync-events-min: 0 of 13 events with a sound and a picture (at least 8)
    CHECK FAIL 28-av-sync-early-max: the earliest sound None ms against its picture without the sink's latency (None with it), the median None (at most 45 early)
    CHECK FAIL 29-av-sync-late-max: the latest sound None ms after its picture, the median None (at most 125 late)

