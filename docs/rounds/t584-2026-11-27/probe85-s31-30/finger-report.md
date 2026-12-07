# Finger suite report — 2026-12-06T07:40:45

Shells: enyo, mochi, mojo. Scripts: 1. 296 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | h264-sync-30 | **pass** | 10 ok, 0 failed | CHECK ok 28-av-sync-late-max: the latest sound 77.3 ms after its picture, the median 63.3 (at most 125 late) | cavekit-flash.md R14 |
| mochi | h264-sync-30 | **pass** | 10 ok, 0 failed | CHECK ok 28-av-sync-late-max: the latest sound 90.7 ms after its picture, the median 56.6 (at most 125 late) | cavekit-flash.md R14 |
| mojo | h264-sync-30 | **pass** | 10 ok, 0 failed | CHECK ok 28-av-sync-late-max: the latest sound 86.4 ms after its picture, the median 48.4 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (590889/151911467) jihad (start) running, process 31528
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (590894/723544354) jihad-mochi (start) running, process 2981
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (590900/707371316) jihad-mojo (start) running, process 6828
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

### enyo / h264-sync-30 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-30.flv: connected at +1 s, load done at +8 s, 5 content fr
    WAIT ok 18-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 22-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 29-plugin: plugin-container 29166: alive (state S, cpu ticks 2591 to 2612)
    SOUND sound: 28.0 s, peak 25574: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796560881587 1796560883288 1796560884650 1796560887488 1796560888854 1796560891154 1796560892788 1796560895488 1796560896988 1796560899354 1796560901088 1796560903654 1796560905153 1796560907588
    CHECK ok 23-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 24-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 25-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796560881130.5 ms by the reads' lowest (1796560881169.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1038 reads, 1035 flips | 13 of 13 events paired: the sound 63.3 ms after its picture at the median, from 52.9 to 77.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796560881496.1, 5.1), (1796560882471.4, 8.9), (1796560885974.7, 12.6), (1796560893298.8, 16.0), (1796560893600.3, 12.7), (1796560908154.9, 18.1), (1796560908842.5, 24.8), (1796560909168.5, 34.8)] | without the sink's latency: from 52.9 to 77.3 | {"picture": 1796560883201.3, "sound": 1796560883258.5, "offset": 57.2, "offset_mixed": 57.2} | {"picture": 1796560884545.6, "sound": 1796560884620.9, "offset": 75.3, "offset_mixed": 75.3} | {"picture": 1796560887404.4, "sound": 1796560887460.8, "off
    CHECK ok 26-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 27-av-sync-early-max: the earliest sound 52.9 ms against its picture without the sink's latency (52.9 with it), the median 63.3 (at most 45 early)
    CHECK ok 28-av-sync-late-max: the latest sound 77.3 ms after its picture, the median 63.3 (at most 125 late)

### mochi / h264-sync-30 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-30.flv: connected at +1 s, load done at +8 s, 9 content f
    WAIT ok 18-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 22-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 29-plugin: plugin-container 518: alive (state S, cpu ticks 2572 to 2597)
    SOUND sound: 28.0 s, peak 25574: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796560975335 1796560977036 1796560978398 1796560981236 1796560982603 1796560984903 1796560986536 1796560989236 1796560990736 1796560993103 1796560994836 1796560997402 1796560998902 1796561001336
    CHECK ok 23-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 24-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 25-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796560974439.3 ms by the reads' lowest (1796560974454.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1026 reads, 1025 flips | 14 of 14 events paired: the sound 56.6 ms after its picture at the median, from 16.5 to 90.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796560974805.0, 3.9), (1796560976235.0, 7.8), (1796560978794.7, 13.3), (1796560999918.6, 18.1), (1796561002449.6, 30.3), (1796561002485.5, 42.9)] | without the sink's latency: from 16.5 to 90.7 | {"picture": 1796560975307.3, "sound": 1796560975323.8, "offset": 16.5, "offset_mixed": 16.5} | {"picture": 1796560976976.6, "sound": 1796560977029.3, "offset": 52.7, "offset_mixed": 52.7} | {"picture": 1796560978328.9, "sound": 1796560978392.1, "offset": 63.2, "offset_mixed": 63.2} | {"picture": 17
    CHECK ok 26-av-sync-events-min: 14 of 14 events with a sound and a picture (at least 8)
    CHECK ok 27-av-sync-early-max: the earliest sound 16.5 ms against its picture without the sink's latency (16.5 with it), the median 56.6 (at most 45 early)
    CHECK ok 28-av-sync-late-max: the latest sound 90.7 ms after its picture, the median 56.6 (at most 125 late)

### mojo / h264-sync-30 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-30.flv: connected at +1 s, load done at +8 s, 6 content fr
    WAIT ok 18-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 22-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 29-plugin: plugin-container 4413: alive (state S, cpu ticks 2608 to 2630)
    SOUND sound: 28.0 s, peak 25574: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796561061606 1796561063307 1796561064669 1796561067507 1796561068873 1796561071173 1796561072807 1796561075507 1796561077007 1796561079373 1796561081107 1796561083673 1796561085172 1796561087607
    CHECK ok 23-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 24-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 25-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796561060436.3 ms by the reads' lowest (1796561060480.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 984 reads, 980 flips | 12 of 12 events paired: the sound 48.4 ms after its picture at the median, from -22.6 to 86.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796561062914.9, 7.1), (1796561068133.9, 10.9), (1796561088116.2, 20.0), (1796561088464.8, 25.2)] | without the sink's latency: from -22.6 to 86.4 | {"picture": 1796561064588.9, "sound": 1796561064632.7, "offset": 43.8, "offset_mixed": 43.8} | {"picture": 1796561067493.7, "sound": 1796561067471.1, "offset": -22.6, "offset_mixed": -22.6} | {"picture": 1796561068824.8, "sound": 1796561068838.8, "offset": 14.0, "offset_mixed": 14.0} | {"picture": 1796561071091.0, "sound": 1796561071138.8, "offse
    CHECK ok 26-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 27-av-sync-early-max: the earliest sound -22.6 ms against its picture without the sink's latency (-22.6 with it), the median 48.4 (at most 45 early)
    CHECK ok 28-av-sync-late-max: the latest sound 86.4 ms after its picture, the median 48.4 (at most 125 late)

