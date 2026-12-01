# Finger suite report — 2026-11-30T15:34:16

Shells: enyo. Scripts: 1. 116 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | grp-j2500-spark | **pass** | 8 ok, 0 failed | CHECK ok 19-av-sync-late-max: the latest sound 8.8 ms after its picture, the median 0.8 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (100731/369261380) jihad (start) running, process 28107
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (100736/748639453) jihad-mochi (start) running, process 19617
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (100741/831383747) jihad-mojo (start) running, process 32052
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

### enyo / grp-j2500-spark — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +9 s, 16 content fra
    WAIT ok 11-rect m
    CHECK ok 13-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 15-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 20-plugin: plugin-container 25235: alive (state S, cpu ticks 798 to 809)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1796070896852 1796070898232 1796070900519 1796070902148 1796070904855 1796070906357 1796070908731 1796070910440 1796070913019 1796070914521 1796070916940
    CHECK ok 16-sound-onsets-min: 11 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796070894667.7 ms by the reads' lowest (1796070894689.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 585 reads, 580 flips | 10 of 10 events paired: the sound 0.8 ms after its picture at the median, from -8.3 to 8.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796070895091.3, 5.6), (1796070922690.5, 19.5)] | without the sink's latency: from -8.3 to 8.8 | {"picture": 1796070898209.2, "sound": 1796070898210.3, "offset": 1.1, "offset_mixed": 1.1} | {"picture": 1796070900504.5, "sound": 1796070900498.7, "offset": -5.7, "offset_mixed": -5.7} | {"picture": 1796070902127.6, "sound": 1796070902128.1, "offset": 0.5, "offset_mixed": 0.5} | {"picture": 1796070904842.6, "sound": 1796070904834.2, "offset": -8.3, "offset_mixed": -8.3}
    CHECK ok 17-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 18-av-sync-early-max: the earliest sound -8.3 ms against its picture without the sink's latency (-8.3 with it), the median 0.8 (at most 45 early)
    CHECK ok 19-av-sync-late-max: the latest sound 8.8 ms after its picture, the median 0.8 (at most 125 late)

