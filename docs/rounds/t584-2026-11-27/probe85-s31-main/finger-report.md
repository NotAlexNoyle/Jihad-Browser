# Finger suite report — 2026-12-06T07:35:53

Shells: enyo, mochi, mojo. Scripts: 1. 291 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | h264-sync-main | **pass** | 10 ok, 0 failed | CHECK ok 28-av-sync-late-max: the latest sound 87.0 ms after its picture, the median 62.7 (at most 125 late) | cavekit-flash.md R14 |
| mochi | h264-sync-main | **pass** | 10 ok, 0 failed | CHECK ok 28-av-sync-late-max: the latest sound 78.3 ms after its picture, the median 49.8 (at most 125 late) | cavekit-flash.md R14 |
| mojo | h264-sync-main | **pass** | 10 ok, 0 failed | CHECK ok 28-av-sync-late-max: the latest sound 81.3 ms after its picture, the median 52.5 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (590596/413398635) jihad (start) running, process 18252
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (590600/484303226) jihad-mochi (start) running, process 21925
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (590605/619169447) jihad-mojo (start) running, process 25713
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

### enyo / h264-sync-main — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-main.flv: connected at +2 s, load done at +10 s, 8 content
    WAIT ok 18-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 22-text vmeta = [vmeta codec=7 w=426 h=240 d=30.083]
    CHECK ok 29-plugin: plugin-container 15991: alive (state S, cpu ticks 2584 to 2607)
    SOUND sound: 28.0 s, peak 27247: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796560593874 1796560595249 1796560598082 1796560599457 1796560601749 1796560603374 1796560606082 1796560607582 1796560609957 1796560611666 1796560614249 1796560615749 1796560618166
    CHECK ok 23-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 24-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 25-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796560593025.6 ms by the reads' lowest (1796560593054.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 1009 reads, 1004 flips | 13 of 13 events paired: the sound 62.7 ms after its picture at the median, from 31.1 to 87.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796560593728.8, 5.3), (1796560603118.0, 9.5), (1796560607415.8, 4.1), (1796560609950.6, 7.7), (1796560620404.2, 12.7), (1796560621046.2, 17.3)] | without the sink's latency: from 31.1 to 87.0 | {"picture": 1796560593809.6, "sound": 1796560593847.5, "offset": 37.9, "offset_mixed": 37.9} | {"picture": 1796560595191.6, "sound": 1796560595222.7, "offset": 31.1, "offset_mixed": 31.1} | {"picture": 1796560598007.7, "sound": 1796560598057.7, "offset": 50.0, "offset_mixed": 50.0} | {"picture": 1796
    CHECK ok 26-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 27-av-sync-early-max: the earliest sound 31.1 ms against its picture without the sink's latency (31.1 with it), the median 62.7 (at most 45 early)
    CHECK ok 28-av-sync-late-max: the latest sound 87.0 ms after its picture, the median 62.7 (at most 125 late)

### mochi / h264-sync-main — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-main.flv: connected at +3 s, load done at +10 s, 8 conten
    WAIT ok 18-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 22-text vmeta = [vmeta codec=7 w=426 h=240 d=30.083]
    CHECK ok 29-plugin: plugin-container 19625: alive (state S, cpu ticks 2563 to 2584)
    SOUND sound: 28.0 s, peak 27247: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796560684069 1796560685776 1796560687151 1796560689985 1796560691360 1796560693651 1796560695277 1796560697985 1796560699485 1796560701860 1796560703569 1796560706152 1796560707652 1796560710069
    CHECK ok 23-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 24-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 25-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796560683646.3 ms by the reads' lowest (1796560683650.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1022 reads, 1019 flips | 12 of 12 events paired: the sound 49.8 ms after its picture at the median, from 5.4 to 78.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796560686121.6, 4.2), (1796560700214.0, 8.6), (1796560703538.3, 11.7), (1796560705449.2, 8.0), (1796560708277.6, 4.8), (1796560710993.9, 10.8), (1796560711277.3, 14.3), (1796560711319.3, 17.5)] | without the sink's latency: from 5.4 to 78.3 | {"picture": 1796560687075.6, "sound": 1796560687151.0, "offset": 75.4, "offset_mixed": 75.4} | {"picture": 1796560689937.6, "sound": 1796560689984.3, "offset": 46.8, "offset_mixed": 46.8} | {"picture": 1796560691321.4, "sound": 1796560691360.3, "offset"
    CHECK ok 26-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 27-av-sync-early-max: the earliest sound 5.4 ms against its picture without the sink's latency (5.4 with it), the median 49.8 (at most 45 early)
    CHECK ok 28-av-sync-late-max: the latest sound 78.3 ms after its picture, the median 49.8 (at most 125 late)

### mojo / h264-sync-main — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-main.flv: connected at +1 s, load done at +9 s, 11 content
    WAIT ok 18-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 22-text vmeta = [vmeta codec=7 w=426 h=240 d=30.083]
    CHECK ok 29-plugin: plugin-container 23407: alive (state S, cpu ticks 2490 to 2511)
    SOUND sound: 28.0 s, peak 27247: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796560775980 1796560777355 1796560780189 1796560781564 1796560783855 1796560785480 1796560788189 1796560789689 1796560792064 1796560793772 1796560796355 1796560797855 1796560800272
    CHECK ok 23-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 24-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 25-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796560774498.0 ms by the reads' lowest (1796560774507.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 989 reads, 987 flips | 13 of 13 events paired: the sound 52.5 ms after its picture at the median, from 11.9 to 81.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796560776159.4, 7.9), (1796560787591.8, 11.8), (1796560788373.6, 7.7), (1796560792673.2, 10.7), (1796560798968.8, 6.7), (1796560801515.1, 12.4), (1796560802036.7, 18.5), (1796560802523.8, 22.5)] | without the sink's latency: from 11.9 to 81.3 | {"picture": 1796560775906.6, "sound": 1796560775973.5, "offset": 67.0, "offset_mixed": 67.0} | {"picture": 1796560777274.7, "sound": 1796560777353.7, "offset": 79.0, "offset_mixed": 79.0} | {"picture": 1796560780125.1, "sound": 1796560780186.7, "offset
    CHECK ok 26-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 27-av-sync-early-max: the earliest sound 11.9 ms against its picture without the sink's latency (11.9 with it), the median 52.5 (at most 45 early)
    CHECK ok 28-av-sync-late-max: the latest sound 81.3 ms after its picture, the median 52.5 (at most 125 late)

