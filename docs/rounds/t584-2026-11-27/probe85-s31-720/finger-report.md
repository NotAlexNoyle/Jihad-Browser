# Finger suite report — 2026-12-06T07:45:42

Shells: enyo, mochi, mojo. Scripts: 1. 281 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | h264-sync-720 | **pass** | 10 ok, 0 failed | CHECK ok 28-av-sync-late-max: the latest sound 63.2 ms after its picture, the median 49.2 (at most 125 late) | cavekit-flash.md R14 |
| mochi | h264-sync-720 | **pass** | 10 ok, 0 failed | CHECK ok 28-av-sync-late-max: the latest sound 69.3 ms after its picture, the median 26.6 (at most 125 late) | cavekit-flash.md R14 |
| mojo | h264-sync-720 | **pass** | 10 ok, 0 failed | CHECK ok 28-av-sync-late-max: the latest sound 70.6 ms after its picture, the median 33.6 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (591176/154769189) jihad (start) running, process 12500
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (591180/249469484) jihad-mochi (start) running, process 16173
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (591185/692608445) jihad-mojo (start) running, process 19954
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-720.flv: connected at +1 s, load done at +8 s, 7 content f
    WAIT ok 18-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 22-text vmeta = [vmeta codec=7 w=1280 h=720 d=30.025]
    CHECK ok 29-plugin: plugin-container 10244: alive (state S, cpu ticks 2656 to 2673)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796561177919 1796561179624 1796561181003 1796561183832 1796561185212 1796561187499 1796561189128 1796561191835 1796561193337 1796561195711 1796561197420 1796561199999 1796561201501 1796561203920
    CHECK ok 23-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 24-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 25-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796561177224.3 ms by the reads' lowest (1796561177229.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 706 reads, 705 flips | 14 of 14 events paired: the sound 49.2 ms after its picture at the median, from 7.2 to 63.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796561179018.5, 4.1), (1796561179998.3, 7.7), (1796561194258.7, 11.4), (1796561204880.0, 16.5), (1796561205089.8, 21.3)] | without the sink's latency: from 7.2 to 63.2 | {"picture": 1796561177878.8, "sound": 1796561177915.8, "offset": 37.0, "offset_mixed": 37.0} | {"picture": 1796561179574.7, "sound": 1796561179624.8, "offset": 50.2, "offset_mixed": 50.2} | {"picture": 1796561180954.6, "sound": 1796561181006.2, "offset": 51.6, "offset_mixed": 51.6} | {"picture": 1796561183781.9, "sound": 17965
    CHECK ok 26-av-sync-events-min: 14 of 14 events with a sound and a picture (at least 8)
    CHECK ok 27-av-sync-early-max: the earliest sound 7.2 ms against its picture without the sink's latency (7.2 with it), the median 49.2 (at most 45 early)
    CHECK ok 28-av-sync-late-max: the latest sound 63.2 ms after its picture, the median 49.2 (at most 125 late)

### mochi / h264-sync-720 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-720.flv: connected at +1 s, load done at +8 s, 5 content 
    WAIT ok 18-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 22-text vmeta = [vmeta codec=7 w=1280 h=720 d=30.025]
    CHECK ok 29-plugin: plugin-container 13924: alive (state S, cpu ticks 2573 to 2591)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796561268915 1796561270620 1796561271999 1796561274829 1796561276208 1796561278495 1796561280124 1796561282832 1796561284333 1796561286708 1796561288416 1796561290995 1796561292497 1796561294916
    CHECK ok 23-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 24-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 25-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796561268133.2 ms by the reads' lowest (1796561268142.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 651 reads, 649 flips | 13 of 13 events paired: the sound 26.6 ms after its picture at the median, from -34.5 to 69.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796561269926.2, 5.1), (1796561270458.5, 9.3), (1796561296115.5, 23.9)] | without the sink's latency: from -34.5 to 69.3 | {"picture": 1796561268941.6, "sound": 1796561268907.1, "offset": -34.5, "offset_mixed": -34.5} | {"picture": 1796561271937.6, "sound": 1796561271997.0, "offset": 59.4, "offset_mixed": 59.4} | {"picture": 1796561274771.0, "sound": 1796561274826.6, "offset": 55.6, "offset_mixed": 55.6} | {"picture": 1796561276153.5, "sound": 1796561276205.9, "offset": 52.3, "offset_mixed": 
    CHECK ok 26-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 27-av-sync-early-max: the earliest sound -34.5 ms against its picture without the sink's latency (-34.5 with it), the median 26.6 (at most 45 early)
    CHECK ok 28-av-sync-late-max: the latest sound 69.3 ms after its picture, the median 26.6 (at most 125 late)

### mojo / h264-sync-720 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-720.flv: connected at +1 s, load done at +8 s, 5 content f
    WAIT ok 18-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 22-text vmeta = [vmeta codec=7 w=1280 h=720 d=30.025]
    CHECK ok 29-plugin: plugin-container 17620: alive (state S, cpu ticks 2593 to 2613)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796561352866 1796561354571 1796561355951 1796561358780 1796561360159 1796561362446 1796561364076 1796561366783 1796561368284 1796561370659 1796561372368 1796561374946 1796561376448 1796561378868
    CHECK ok 23-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 24-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 25-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796561352109.5 ms by the reads' lowest (1796561352122.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 682 reads, 681 flips | 13 of 13 events paired: the sound 33.6 ms after its picture at the median, from -12.9 to 70.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796561352793.6, 5.1), (1796561354075.5, 8.6), (1796561355873.8, 12.9), (1796561358865.7, 9.9), (1796561366975.4, 13.5), (1796561374105.4, 16.6), (1796561375795.0, 12.0), (1796561379625.2, 17.4)] | without the sink's latency: from -12.9 to 70.6 | {"picture": 1796561354543.3, "sound": 1796561354567.0, "offset": 23.7, "offset_mixed": 23.7} | {"picture": 1796561355899.3, "sound": 1796561355950.2, "offset": 50.9, "offset_mixed": 50.9} | {"picture": 1796561358790.1, "sound": 1796561358777.2, "offs
    CHECK ok 26-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 27-av-sync-early-max: the earliest sound -12.9 ms against its picture without the sink's latency (-12.9 with it), the median 33.6 (at most 45 early)
    CHECK ok 28-av-sync-late-max: the latest sound 70.6 ms after its picture, the median 33.6 (at most 125 late)

