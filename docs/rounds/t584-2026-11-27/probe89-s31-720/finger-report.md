# Finger suite report — 2026-12-06T11:23:46

Shells: enyo, mochi, mojo. Scripts: 1. 281 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | h264-sync-720 | **pass** | 10 ok, 0 failed | CHECK ok 28-av-sync-late-max: the latest sound 70.8 ms after its picture, the median 39.0 (at most 125 late) | cavekit-flash.md R14 |
| mochi | h264-sync-720 | **pass** | 10 ok, 0 failed | CHECK ok 28-av-sync-late-max: the latest sound 72.6 ms after its picture, the median 45.8 (at most 125 late) | cavekit-flash.md R14 |
| mojo | h264-sync-720 | **fail** | 9 ok, 1 failed | CHECK FAIL 28-av-sync-late-max: the latest sound 283.9 ms after its picture, the median 18.2 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (604258/411075543) jihad (start) running, process 4483
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (604263/202376875) jihad-mochi (start) running, process 8388
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (604268/539664874) jihad-mojo (start) running, process 12307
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

### enyo / h264-sync-720 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-720.flv: connected at +2 s, load done at +9 s, 9 content f
    WAIT ok 18-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 22-text vmeta = [vmeta codec=7 w=1280 h=720 d=30.025]
    CHECK ok 29-plugin: plugin-container 2122: alive (state S, cpu ticks 2596 to 2619)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796574262925 1796574264304 1796574267134 1796574268513 1796574270800 1796574272429 1796574275137 1796574276638 1796574279013 1796574280721 1796574283300 1796574284802 1796574287221
    CHECK ok 23-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 24-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 25-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796574261860.1 ms by the reads' lowest (1796574261863.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 664 reads, 655 flips | 12 of 12 events paired: the sound 39.0 ms after its picture at the median, from 7.6 to 70.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796574265262.5, 4.2), (1796574279244.4, 8.1), (1796574284471.7, 5.1), (1796574289695.7, 15.0), (1796574289884.7, 21.3)] | without the sink's latency: from 7.6 to 70.8 | {"picture": 1796574262868.8, "sound": 1796574262923.0, "offset": 54.1, "offset_mixed": 54.1} | {"picture": 1796574267065.4, "sound": 1796574267132.8, "offset": 67.4, "offset_mixed": 67.4} | {"picture": 1796574268487.4, "sound": 1796574268512.0, "offset": 24.6, "offset_mixed": 24.6} | {"picture": 1796574270771.2, "sound": 179657
    CHECK ok 26-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 27-av-sync-early-max: the earliest sound 7.6 ms against its picture without the sink's latency (7.6 with it), the median 39.0 (at most 45 early)
    CHECK ok 28-av-sync-late-max: the latest sound 70.8 ms after its picture, the median 39.0 (at most 125 late)

### mochi / h264-sync-720 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-720.flv: connected at +2 s, load done at +9 s, 6 content 
    WAIT ok 18-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 22-text vmeta = [vmeta codec=7 w=1280 h=720 d=30.025]
    CHECK ok 29-plugin: plugin-container 5969: alive (state S, cpu ticks 2683 to 2704)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796574349767 1796574351471 1796574352851 1796574355680 1796574357059 1796574359347 1796574360976 1796574363683 1796574365184 1796574367559 1796574369268 1796574371846 1796574373349 1796574375768
    CHECK ok 23-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 24-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 25-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796574348772.7 ms by the reads' lowest (1796574348777.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 675 reads, 673 flips | 12 of 12 events paired: the sound 45.8 ms after its picture at the median, from -43.8 to 72.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796574349620.1, 4.6), (1796574352994.8, 7.9), (1796574355879.9, 11.2), (1796574362190.8, 7.5), (1796574367416.5, 10.8), (1796574376094.9, 14.2), (1796574376776.3, 20.2)] | without the sink's latency: from -43.8 to 72.6 | {"picture": 1796574351437.7, "sound": 1796574351473.1, "offset": 35.4, "offset_mixed": 35.4} | {"picture": 1796574352807.5, "sound": 1796574352853.4, "offset": 46.0, "offset_mixed": 46.0} | {"picture": 1796574355669.8, "sound": 1796574355686.6, "offset": 16.8, "offset_mixed"
    CHECK ok 26-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 27-av-sync-early-max: the earliest sound -43.8 ms against its picture without the sink's latency (-43.8 with it), the median 45.8 (at most 45 early)
    CHECK ok 28-av-sync-late-max: the latest sound 72.6 ms after its picture, the median 45.8 (at most 125 late)

### mojo / h264-sync-720 — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-720.flv: connected at +1 s, load done at +8 s, 6 content f
    WAIT ok 18-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 22-text vmeta = [vmeta codec=7 w=1280 h=720 d=30.025]
    CHECK ok 29-plugin: plugin-container 9811: alive (state S, cpu ticks 2666 to 2686)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796574437237 1796574438942 1796574440322 1796574443151 1796574444530 1796574446818 1796574448447 1796574451154 1796574452655 1796574455030 1796574456739 1796574459317 1796574460820 1796574463239
    CHECK ok 23-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 24-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 25-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796574436229.1 ms by the reads' lowest (1796574436234.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 672 reads, 671 flips | 14 of 14 events paired: the sound 18.2 ms after its picture at the median, from -24.7 to 283.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796574438054.8, 8.3), (1796574445352.7, 11.6), (1796574464178.3, 15.6), (1796574464204.7, 18.8), (1796574464256.6, 24.2)] | without the sink's latency: from -24.7 to 283.9 | {"picture": 1796574437018.0, "sound": 1796574437234.5, "offset": 216.4, "offset_mixed": 216.4} | {"picture": 1796574438662.3, "sound": 1796574438946.2, "offset": 283.9, "offset_mixed": 283.9} | {"picture": 1796574440089.3, "sound": 1796574440325.8, "offset": 236.5, "offset_mixed": 236.5} | {"picture": 1796574443177.1, "
    CHECK ok 26-av-sync-events-min: 14 of 14 events with a sound and a picture (at least 8)
    CHECK ok 27-av-sync-early-max: the earliest sound -24.7 ms against its picture without the sink's latency (-24.7 with it), the median 18.2 (at most 45 early)
    CHECK FAIL 28-av-sync-late-max: the latest sound 283.9 ms after its picture, the median 18.2 (at most 125 late)

