# Finger suite report — 2026-11-30T15:22:48

Shells: enyo. Scripts: 1. 110 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | grp-app-spark | **fail** | 7 ok, 1 failed | CHECK FAIL 18-av-sync-early-max: the earliest sound -57.8 ms against its picture without the sink's latency (-57.8 with it), the median -0.6 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (100038/398074848) jihad (start) running, process 22856
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (100043/18118254) jihad-mochi (start) running, process 19617
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (100047/372950105) jihad-mojo (start) running, process 32052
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

### enyo / grp-app-spark — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +8 s, 7 content fram
    WAIT ok 11-rect m
    CHECK ok 13-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 15-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 20-plugin: plugin-container 20068: alive (state S, cpu ticks 725 to 739)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796070206258 1796070209087 1796070210466 1796070212754 1796070214383 1796070217090 1796070218591 1796070220966 1796070222675 1796070225253 1796070226755 1796070229175
    CHECK ok 16-sound-onsets-min: 12 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796070205035.0 ms by the reads' lowest (1796070205062.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 637 reads, 635 flips | 12 of 12 events paired: the sound -0.6 ms after its picture at the median, from -57.8 to 35.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796070218796.0, 3.2), (1796070233047.2, 8.9)] | without the sink's latency: from -57.8 to 35.8 | {"picture": 1796070206195.0, "sound": 1796070206230.8, "offset": 35.8, "offset_mixed": 35.8} | {"picture": 1796070209071.4, "sound": 1796070209061.3, "offset": -10.1, "offset_mixed": -10.1} | {"picture": 1796070210441.9, "sound": 1796070210440.5, "offset": -1.4, "offset_mixed": -1.4} | {"picture": 1796070212740.8, "sound": 1796070212727.9, "offset": -12.9, "offset_mixed": -12.9}
    CHECK ok 17-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK FAIL 18-av-sync-early-max: the earliest sound -57.8 ms against its picture without the sink's latency (-57.8 with it), the median -0.6 (at most 45 early)
    CHECK ok 19-av-sync-late-max: the latest sound 35.8 ms after its picture, the median -0.6 (at most 125 late)

