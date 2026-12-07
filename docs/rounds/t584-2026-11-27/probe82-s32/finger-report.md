# Finger suite report — 2026-12-06T05:24:28

Shells: enyo, mochi, mojo. Scripts: 1. 311 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | h264-auto-pause-seek | **pass** | 6 ok, 0 failed | CHECK ok 19-av-sync-late-max: the latest sound 78.8 ms after its picture, the median 60.7 (at most 125 late) | cavekit-flash.md R14 |
| mochi | h264-auto-pause-seek | **pass** | 6 ok, 0 failed | CHECK ok 19-av-sync-late-max: the latest sound 68.8 ms after its picture, the median 54.3 (at most 125 late) | cavekit-flash.md R14 |
| mojo | h264-auto-pause-seek | **pass** | 6 ok, 0 failed | CHECK ok 19-av-sync-late-max: the latest sound 83.8 ms after its picture, the median 54.4 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (582732/133271861) jihad (start) running, process 4868
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (582737/140859415) jihad-mochi (start) running, process 8812
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (582742/494899562) jihad-mojo (start) running, process 12515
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

### enyo / h264-auto-pause-seek — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv%26seek=20%26pa=180%26ra=270%26sa=510: connected at +2 
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 30 s
    CHECK ok 20-plugin: plugin-container 2476: alive (state S, cpu ticks 2579 to 2601)
    SOUND sound: 34.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796552710279 1796552711658 1796552714488 1796552715867 1796552718154 1796552719783 1796552722491 1796552723992 1796552726367 1796552728075 1796552730654 1796552732156 1796552734575
    AVSYNC av-sync: first sample at 1796552708700.5 ms by the reads' lowest (1796552708700.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 1088 reads, 1082 flips | 12 of 12 events paired: the sound 60.7 ms after its picture at the median, from 25.9 to 78.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796552709896.2, 4.9), (1796552718301.1, 8.1), (1796552733165.3, 4.0), (1796552735727.0, 7.1), (1796552742682.4, 11.2), (1796552742711.5, 17.0), (1796552742744.3, 26.6)] | without the sink's latency: from 25.9 to 78.8 | {"picture": 1796552710213.3, "sound": 1796552710283.4, "offset": 70.1, "offset_mixed": 70.1} | {"picture": 1796552711587.0, "sound": 1796552711663.0, "offset": 76.0, "offset_mixed": 76.0} | {"picture": 1796552714466.3, "sound": 1796552714492.2, "offset": 25.9, "offset_mixed":
    CHECK ok 17-av-sync-flashes-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 18-av-sync-early-max: the earliest sound 25.9 ms against its picture without the sink's latency (25.9 with it), the median 60.7 (at most 45 early)
    CHECK ok 19-av-sync-late-max: the latest sound 78.8 ms after its picture, the median 60.7 (at most 125 late)

### mochi / h264-auto-pause-seek — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv%26seek=20%26pa=180%26ra=270%26sa=510: connected at +1
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 30 s
    CHECK ok 20-plugin: plugin-container 6292: alive (state S, cpu ticks 2621 to 2642)
    SOUND sound: 34.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796552807230 1796552808610 1796552811439 1796552812819 1796552815106 1796552816735 1796552819442 1796552820943 1796552823318 1796552825027 1796552827606 1796552829108 1796552831527
    AVSYNC av-sync: first sample at 1796552805920.0 ms by the reads' lowest (1796552805951.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 1052 reads, 1047 flips | 13 of 13 events paired: the sound 54.3 ms after its picture at the median, from -3.2 to 68.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796552806470.7, 4.4), (1796552810161.6, 7.6), (1796552823767.7, 10.9), (1796552824423.9, 7.3), (1796552829973.5, 10.4), (1796552832756.0, 6.2), (1796552839932.7, 16.7)] | without the sink's latency: from -3.2 to 68.8 | {"picture": 1796552807151.3, "sound": 1796552807203.8, "offset": 52.5, "offset_mixed": 52.5} | {"picture": 1796552808516.4, "sound": 1796552808583.4, "offset": 67.0, "offset_mixed": 67.0} | {"picture": 1796552811350.6, "sound": 1796552811415.9, "offset": 65.3, "offset_mixed":
    CHECK ok 17-av-sync-flashes-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 18-av-sync-early-max: the earliest sound -3.2 ms against its picture without the sink's latency (-3.2 with it), the median 54.3 (at most 45 early)
    CHECK ok 19-av-sync-late-max: the latest sound 68.8 ms after its picture, the median 54.3 (at most 125 late)

### mojo / h264-auto-pause-seek — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv%26seek=20%26pa=180%26ra=270%26sa=510: connected at +1 
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 30 s
    CHECK ok 20-plugin: plugin-container 10225: alive (state S, cpu ticks 2621 to 2642)
    SOUND sound: 34.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796552899520 1796552900900 1796552903729 1796552905108 1796552907396 1796552909025 1796552911732 1796552913233 1796552915608 1796552917317 1796552919895 1796552921398 1796552923817
    AVSYNC av-sync: first sample at 1796552898837.1 ms by the reads' lowest (1796552898840.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 1049 reads, 1044 flips | 13 of 13 events paired: the sound 54.4 ms after its picture at the median, from 10.9 to 83.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796552899081.7, 3.8), (1796552901319.2, 8.7), (1796552901475.0, 5.1), (1796552904468.6, 9.0), (1796552904800.0, 4.7), (1796552914293.0, 8.8), (1796552924116.7, 5.1), (1796552932222.2, 8.6)] | without the sink's latency: from 10.9 to 83.8 | {"picture": 1796552899496.0, "sound": 1796552899521.9, "offset": 25.9, "offset_mixed": 25.9} | {"picture": 1796552900876.9, "sound": 1796552900901.5, "offset": 24.6, "offset_mixed": 24.6} | {"picture": 1796552903679.9, "sound": 1796552903730.7, "offset": 
    CHECK ok 17-av-sync-flashes-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 18-av-sync-early-max: the earliest sound 10.9 ms against its picture without the sink's latency (10.9 with it), the median 54.4 (at most 45 early)
    CHECK ok 19-av-sync-late-max: the latest sound 83.8 ms after its picture, the median 54.4 (at most 125 late)

