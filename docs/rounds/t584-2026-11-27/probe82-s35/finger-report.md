# Finger suite report — 2026-12-06T05:19:29

Shells: enyo, mochi, mojo. Scripts: 1. 298 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | h264-sync-direct | **fail** | 9 ok, 1 failed | CHECK FAIL 29-av-sync-late-max: the latest sound 168.5 ms after its picture, the median 107.3 (at most 125 late) | cavekit-flash.md R14 |
| mochi | h264-sync-direct | **pass** | 10 ok, 0 failed | CHECK ok 29-av-sync-late-max: the latest sound 80.2 ms after its picture, the median 60.1 (at most 125 late) | cavekit-flash.md R14 |
| mojo | h264-sync-direct | **pass** | 10 ok, 0 failed | CHECK ok 29-av-sync-late-max: the latest sound 83.9 ms after its picture, the median 63.2 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (582417/235278589) jihad (start) running, process 23689
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (582421/894558588) jihad-mochi (start) running, process 27489
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (582427/586988956) jihad-mojo (start) running, process 31373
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

### enyo / h264-sync-direct — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-direct.mp4: connected at +2 s, load done at +10 s, 8 conte
    WAIT ok 19-rect m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 23-text vmeta = [vmeta codec=avc1 w=426 h=240 d=30.023219954648525]
    CHECK ok 30-plugin: plugin-container 21314: alive (state S, cpu ticks 2480 to 2501)
    SOUND sound: 28.0 s, peak 27247: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796552411982 1796552413357 1796552416190 1796552417565 1796552419857 1796552421519 1796552424228 1796552425728 1796552428103 1796552429811 1796552432394 1796552433894 1796552436311
    CHECK ok 24-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 25-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796552410324.4 ms by the reads' lowest (1796552410355.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 1035 reads, 1033 flips | 13 of 13 events paired: the sound 107.3 ms after its picture at the median, from 67.0 to 168.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796552410708.3, 7.2), (1796552413098.7, 11.1), (1796552415665.1, 14.1), (1796552416106.5, 8.2), (1796552428177.9, 12.6), (1796552437809.8, 16.2), (1796552437999.1, 19.7), (1796552438031.8, 24.3)] | without the sink's latency: from 67.0 to 168.5 | {"picture": 1796552411867.3, "sound": 1796552411959.2, "offset": 91.9, "offset_mixed": 91.9} | {"picture": 1796552413201.1, "sound": 1796552413337.5, "offset": 136.4, "offset_mixed": 136.4} | {"picture": 1796552416036.4, "sound": 1796552416167.9,
    CHECK ok 27-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 28-av-sync-early-max: the earliest sound 67.0 ms against its picture without the sink's latency (67.0 with it), the median 107.3 (at most 45 early)
    CHECK FAIL 29-av-sync-late-max: the latest sound 168.5 ms after its picture, the median 107.3 (at most 125 late)

### mochi / h264-sync-direct — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-direct.mp4: connected at +2 s, load done at +9 s, 10 cont
    WAIT ok 19-rect m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 23-text vmeta = [vmeta codec=avc1 w=426 h=240 d=30.023219954648525]
    CHECK ok 30-plugin: plugin-container 25104: alive (state S, cpu ticks 2471 to 2490)
    SOUND sound: 28.0 s, peak 27247: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796552502555 1796552504263 1796552505638 1796552508472 1796552509847 1796552512138 1796552513763 1796552516472 1796552517972 1796552520347 1796552522055 1796552524638 1796552526138 1796552528555
    CHECK ok 24-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 25-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796552501633.0 ms by the reads' lowest (1796552501647.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1053 reads, 1051 flips | 13 of 13 events paired: the sound 60.1 ms after its picture at the median, from 7.0 to 80.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796552502619.0, 5.9), (1796552504604.8, 12.3), (1796552520604.7, 15.4), (1796552523597.7, 12.0), (1796552529484.7, 26.5)] | without the sink's latency: from 7.0 to 80.2 | {"picture": 1796552504250.9, "sound": 1796552504258.0, "offset": 7.0, "offset_mixed": 7.0} | {"picture": 1796552505576.0, "sound": 1796552505636.1, "offset": 60.1, "offset_mixed": 60.1} | {"picture": 1796552508394.6, "sound": 1796552508469.4, "offset": 74.8, "offset_mixed": 74.8} | {"picture": 1796552509769.1, "sound": 1796
    CHECK ok 27-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 28-av-sync-early-max: the earliest sound 7.0 ms against its picture without the sink's latency (7.0 with it), the median 60.1 (at most 45 early)
    CHECK ok 29-av-sync-late-max: the latest sound 80.2 ms after its picture, the median 60.1 (at most 125 late)

### mojo / h264-sync-direct — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-direct.mp4: connected at +1 s, load done at +8 s, 10 conte
    WAIT ok 19-rect m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 23-text vmeta = [vmeta codec=avc1 w=426 h=240 d=30.023219954648525]
    CHECK ok 30-plugin: plugin-container 28883: alive (state S, cpu ticks 2462 to 2479)
    SOUND sound: 28.0 s, peak 27247: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796552592326 1796552594034 1796552595409 1796552598242 1796552599617 1796552601908 1796552603534 1796552606242 1796552607742 1796552610117 1796552611826 1796552614409 1796552615909 1796552618326
    CHECK ok 24-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 25-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796552591744.6 ms by the reads' lowest (1796552591744.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1035 reads, 1033 flips | 13 of 13 events paired: the sound 63.2 ms after its picture at the median, from 41.2 to 83.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796552592427.9, 7.3), (1796552593732.3, 11.3), (1796552607830.2, 6.8), (1796552612886.6, 9.8), (1796552619748.2, 23.6)] | without the sink's latency: from 41.2 to 83.9 | {"picture": 1796552593981.7, "sound": 1796552594045.2, "offset": 63.5, "offset_mixed": 63.5} | {"picture": 1796552595339.5, "sound": 1796552595418.9, "offset": 79.4, "offset_mixed": 79.4} | {"picture": 1796552598192.4, "sound": 1796552598251.7, "offset": 59.3, "offset_mixed": 59.3} | {"picture": 1796552599542.9, "sound": 17
    CHECK ok 27-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 28-av-sync-early-max: the earliest sound 41.2 ms against its picture without the sink's latency (41.2 with it), the median 63.2 (at most 45 early)
    CHECK ok 29-av-sync-late-max: the latest sound 83.9 ms after its picture, the median 63.2 (at most 125 late)

