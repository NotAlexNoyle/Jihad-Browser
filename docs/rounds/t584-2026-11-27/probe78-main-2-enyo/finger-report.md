# Finger suite report — 2026-12-05T23:19:44

Shells: enyo. Scripts: 1. 116 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | h264-sync-main | **pass** | 10 ok, 0 failed | CHECK ok 28-av-sync-late-max: the latest sound 79.6 ms after its picture, the median 59.1 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (560652/720435694) jihad (start) running, process 10365
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (560657/301164138) jihad-mochi (start) running, process 4393
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (560662/477878210) jihad-mojo (start) running, process 30467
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
DEVICE ok overall: 4% of /tmp used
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

### enyo / h264-sync-main — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-main.flv: connected at +2 s, load done at +9 s, 7 content 
    WAIT ok 18-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 22-text vmeta = [vmeta codec=7 w=426 h=240 d=30.083]
    CHECK ok 29-plugin: plugin-container 7869: alive (state S, cpu ticks 2531 to 2554)
    SOUND sound: 28.0 s, peak 27247: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796530826302 1796530829136 1796530830511 1796530832802 1796530834427 1796530837136 1796530838636 1796530841011 1796530842719 1796530845302 1796530846802 1796530849219
    CHECK ok 23-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 24-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 25-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796530825446.7 ms by the reads' lowest (1796530825474.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 974 reads, 972 flips | 11 of 11 events paired: the sound 59.1 ms after its picture at the median, from 32.8 to 79.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796530827320.9, 3.3), (1796530831892.3, 7.6), (1796530843590.2, 3.0), (1796530846640.6, 7.8), (1796530847244.6, 4.2), (1796530853277.6, 7.8), (1796530853438.8, 12.1), (1796530853467.2, 17.2)] | without the sink's latency: from 32.8 to 79.6 | {"picture": 1796530829030.3, "sound": 1796530829109.9, "offset": 79.6, "offset_mixed": 79.6} | {"picture": 1796530830442.0, "sound": 1796530830484.9, "offset": 43.0, "offset_mixed": 43.0} | {"picture": 1796530832715.4, "sound": 1796530832777.5, "offset": 
    CHECK ok 26-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 27-av-sync-early-max: the earliest sound 32.8 ms against its picture without the sink's latency (32.8 with it), the median 59.1 (at most 45 early)
    CHECK ok 28-av-sync-late-max: the latest sound 79.6 ms after its picture, the median 59.1 (at most 125 late)

