# Finger suite report — 2026-11-30T16:05:23

Shells: enyo. Scripts: 1. 112 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | late-spark-a | **pass** | 8 ok, 0 failed | CHECK ok 20-av-sync-late-max: the latest sound 9.5 ms after its picture, the median -5.1 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (102595/813111093) jihad (start) running, process 23667
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (102600/439551536) jihad-mochi (start) running, process 1260
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (102604/941637462) jihad-mojo (start) running, process 10922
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

### enyo / late-spark-a — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +8 s, 9 content fram
    WAIT ok 12-rect m
    CHECK ok 14-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 16-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 21-plugin: plugin-container 20765: alive (state S, cpu ticks 756 to 769)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796072763233 1796072766063 1796072767442 1796072769729 1796072771358 1796072774066 1796072775567 1796072777942 1796072779650 1796072782229 1796072783731 1796072786150
    CHECK ok 17-sound-onsets-min: 12 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796072762951.5 ms by the reads' lowest (1796072762974.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 623 reads, 618 flips | 11 of 11 events paired: the sound -5.1 ms after its picture at the median, from -15.5 to 9.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796072769087.2, 3.8), (1796072790808.4, 14.0)] | without the sink's latency: from -15.5 to 9.5 | {"picture": 1796072766048.5, "sound": 1796072766041.3, "offset": -7.2, "offset_mixed": -7.2} | {"picture": 1796072767426.8, "sound": 1796072767421.6, "offset": -5.2, "offset_mixed": -5.2} | {"picture": 1796072769708.1, "sound": 1796072769710.2, "offset": 2.1, "offset_mixed": 2.1} | {"picture": 1796072771344.5, "sound": 1796072771339.4, "offset": -5.1, "offset_mixed": -5.1}
    CHECK ok 18-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 19-av-sync-early-max: the earliest sound -15.5 ms against its picture without the sink's latency (-15.5 with it), the median -5.1 (at most 45 early)
    CHECK ok 20-av-sync-late-max: the latest sound 9.5 ms after its picture, the median -5.1 (at most 125 late)

