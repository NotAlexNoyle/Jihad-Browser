# Finger suite report — 2026-12-01T22:13:01

Shells: enyo, mochi, mojo. Scripts: 2. 579 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | gap-h264 | **pass** | 8 ok, 0 failed | CHECK ok 21-av-sync-late-max: the latest sound 83.6 ms after its picture, the median 51.0 (at most 125 late) | cavekit-flash.md R14 |
| enyo | gap-spark | **pass** | 8 ok, 0 failed | CHECK ok 21-av-sync-late-max: the latest sound 0.6 ms after its picture, the median -2.9 (at most 125 late) | cavekit-flash.md R14 |
| mochi | gap-h264 | **pass** | 8 ok, 0 failed | CHECK ok 21-av-sync-late-max: the latest sound 79.3 ms after its picture, the median 23.7 (at most 125 late) | cavekit-flash.md R14 |
| mochi | gap-spark | **pass** | 8 ok, 0 failed | CHECK ok 21-av-sync-late-max: the latest sound 4.5 ms after its picture, the median -5.2 (at most 125 late) | cavekit-flash.md R14 |
| mojo | gap-h264 | **pass** | 8 ok, 0 failed | CHECK ok 21-av-sync-late-max: the latest sound 84.2 ms after its picture, the median 12.1 (at most 125 late) | cavekit-flash.md R14 |
| mojo | gap-spark | **pass** | 8 ok, 0 failed | CHECK ok 21-av-sync-late-max: the latest sound -0.5 ms after its picture, the median -12.3 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (211515/933855179) jihad (start) running, process 2122
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (211521/136616659) jihad-mochi (start) running, process 9986
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (211527/799393991) jihad-mojo (start) running, process 17543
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

### enyo / gap-h264 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +4 s, load done at +13 s, 5 content fram
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 17-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 22-plugin: plugin-container 28313: alive (state S, cpu ticks 2520 to 2534)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1796181230016 1796181231396 1796181233683 1796181235312 1796181238019 1796181239521 1796181241896 1796181243604 1796181246183 1796181247685 1796181250104
    CHECK ok 18-sound-onsets-min: 11 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796181228308.8 ms by the reads' lowest (1796181228340.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 693 reads, 682 flips | 9 of 9 events paired: the sound 51.0 ms after its picture at the median, from -11.2 to 83.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796181233167.5, 3.2), (1796181243760.2, 6.7), (1796181245183.1, 3.6), (1796181255974.0, 7.1), (1796181256302.3, 12.3)] | without the sink's latency: from -11.2 to 83.6 | {"picture": 1796181233604.9, "sound": 1796181233655.9, "offset": 51.0, "offset_mixed": 51.0} | {"picture": 1796181235260.2, "sound": 1796181235283.8, "offset": 23.6, "offset_mixed": 23.6} | {"picture": 1796181237936.9, "sound": 1796181237989.1, "offset": 52.3, "offset_mixed": 52.3} | {"picture": 1796181239501.5, "sound": 17961
    CHECK ok 19-av-sync-events-min: 9 of 9 events with a sound and a picture (at least 8)
    CHECK ok 20-av-sync-early-max: the earliest sound -11.2 ms against its picture without the sink's latency (-11.2 with it), the median 51.0 (at most 45 early)
    CHECK ok 21-av-sync-late-max: the latest sound 83.6 ms after its picture, the median 51.0 (at most 125 late)

### enyo / gap-spark — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +9 s, 18 content fra
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 17-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 22-plugin: plugin-container 32119: alive (state S, cpu ticks 792 to 805)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796181319031 1796181321861 1796181323240 1796181325527 1796181327156 1796181329863 1796181331365 1796181333740 1796181335448 1796181338027 1796181339529 1796181341948
    CHECK ok 18-sound-onsets-min: 12 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796181318695.9 ms by the reads' lowest (1796181318717.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 617 reads, 609 flips | 11 of 11 events paired: the sound -2.9 ms after its picture at the median, from -16.8 to 0.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796181325111.3, 3.2), (1796181346659.1, 6.4), (1796181346688.8, 12.9), (1796181346720.2, 21.0)] | without the sink's latency: from -16.8 to 0.6 | {"picture": 1796181321857.3, "sound": 1796181321840.4, "offset": -16.8, "offset_mixed": -16.8} | {"picture": 1796181323227.6, "sound": 1796181323220.3, "offset": -7.3, "offset_mixed": -7.3} | {"picture": 1796181325508.7, "sound": 1796181325508.8, "offset": 0.1, "offset_mixed": 0.1} | {"picture": 1796181327135.8, "sound": 1796181327136.4, "offset": 0
    CHECK ok 19-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 20-av-sync-early-max: the earliest sound -16.8 ms against its picture without the sink's latency (-16.8 with it), the median -2.9 (at most 45 early)
    CHECK ok 21-av-sync-late-max: the latest sound 0.6 ms after its picture, the median -2.9 (at most 125 late)

### mochi / gap-h264 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +9 s, 11 content fra
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 17-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 22-plugin: plugin-container 3662: alive (state S, cpu ticks 2317 to 2333)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796181409252 1796181410631 1796181413460 1796181414840 1796181417127 1796181418756 1796181421463 1796181422965 1796181425339 1796181427048 1796181429627 1796181431129 1796181433548
    CHECK ok 18-sound-onsets-min: 13 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796181408055.6 ms by the reads' lowest (1796181408056.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 819 reads, 812 flips | 12 of 12 events paired: the sound 23.7 ms after its picture at the median, from 0.9 to 79.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796181409577.2, 3.3), (1796181412106.3, 7.9), (1796181416277.1, 4.2), (1796181427183.6, 7.6), (1796181432902.7, 4.1), (1796181436066.6, 20.7)] | without the sink's latency: from 0.9 to 79.3 | {"picture": 1796181410555.9, "sound": 1796181410635.2, "offset": 79.3, "offset_mixed": 79.3} | {"picture": 1796181413448.0, "sound": 1796181413465.9, "offset": 17.9, "offset_mixed": 17.9} | {"picture": 1796181414842.4, "sound": 1796181414843.3, "offset": 0.9, "offset_mixed": 0.9} | {"picture": 17961814171
    CHECK ok 19-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 20-av-sync-early-max: the earliest sound 0.9 ms against its picture without the sink's latency (0.9 with it), the median 23.7 (at most 45 early)
    CHECK ok 21-av-sync-late-max: the latest sound 79.3 ms after its picture, the median 23.7 (at most 125 late)

### mochi / gap-spark — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +8 s, 7 content fra
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 17-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 22-plugin: plugin-container 7501: alive (state S, cpu ticks 792 to 806)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796181500723 1796181503553 1796181504932 1796181507219 1796181508848 1796181511556 1796181513057 1796181515432 1796181517140 1796181519719 1796181521221 1796181523640
    CHECK ok 18-sound-onsets-min: 12 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796181499361.2 ms by the reads' lowest (1796181499391.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 639 reads, 632 flips | 11 of 11 events paired: the sound -5.2 ms after its picture at the median, from -17.2 to 4.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796181503873.2, 3.9), (1796181527191.1, 12.3), (1796181527384.6, 20.1)] | without the sink's latency: from -17.2 to 4.5 | {"picture": 1796181503531.8, "sound": 1796181503524.3, "offset": -7.5, "offset_mixed": -7.5} | {"picture": 1796181504910.2, "sound": 1796181504905.9, "offset": -4.3, "offset_mixed": -4.3} | {"picture": 1796181507211.2, "sound": 1796181507194.0, "offset": -17.2, "offset_mixed": -17.2} | {"picture": 1796181508825.0, "sound": 1796181508820.4, "offset": -4.6, "offset_mixed": -
    CHECK ok 19-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 20-av-sync-early-max: the earliest sound -17.2 ms against its picture without the sink's latency (-17.2 with it), the median -5.2 (at most 45 early)
    CHECK ok 21-av-sync-late-max: the latest sound 4.5 ms after its picture, the median -5.2 (at most 125 late)

### mojo / gap-h264 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 10 content fram
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 17-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 22-plugin: plugin-container 11498: alive (state S, cpu ticks 2396 to 2410)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796181593420 1796181596249 1796181597628 1796181599915 1796181601545 1796181604252 1796181605753 1796181608128 1796181609837 1796181612415 1796181613917 1796181616337
    CHECK ok 18-sound-onsets-min: 12 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796181592829.6 ms by the reads' lowest (1796181592858.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 739 reads, 731 flips | 11 of 11 events paired: the sound 12.1 ms after its picture at the median, from -6.6 to 84.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796181598029.9, 3.3), (1796181620819.5, 9.9), (1796181620849.7, 16.9)] | without the sink's latency: from -6.6 to 84.2 | {"picture": 1796181596165.3, "sound": 1796181596221.7, "offset": 56.4, "offset_mixed": 56.4} | {"picture": 1796181597573.8, "sound": 1796181597600.9, "offset": 27.1, "offset_mixed": 27.1} | {"picture": 1796181599878.1, "sound": 1796181599890.1, "offset": 12.1, "offset_mixed": 12.1} | {"picture": 1796181601525.9, "sound": 1796181601519.3, "offset": -6.6, "offset_mixed": -6.6
    CHECK ok 19-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 20-av-sync-early-max: the earliest sound -6.6 ms against its picture without the sink's latency (-6.6 with it), the median 12.1 (at most 45 early)
    CHECK ok 21-av-sync-late-max: the latest sound 84.2 ms after its picture, the median 12.1 (at most 125 late)

### mojo / gap-spark — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +8 s, 14 content fra
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 17-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 22-plugin: plugin-container 15221: alive (state S, cpu ticks 801 to 816)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1796181688810 1796181690189 1796181692477 1796181694106 1796181696813 1796181698314 1796181700689 1796181702398 1796181704976 1796181706478 1796181708898
    CHECK ok 18-sound-onsets-min: 11 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796181685967.1 ms by the reads' lowest (1796181685993.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 614 reads, 607 flips | 11 of 11 events paired: the sound -12.3 ms after its picture at the median, from -20.7 to -0.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796181686509.0, 3.1), (1796181692275.9, 7.5), (1796181693968.1, 3.9), (1796181713825.9, 13.3)] | without the sink's latency: from -20.7 to -0.5 | {"picture": 1796181688802.1, "sound": 1796181688785.3, "offset": -16.8, "offset_mixed": -16.8} | {"picture": 1796181690167.4, "sound": 1796181690166.9, "offset": -0.5, "offset_mixed": -0.5} | {"picture": 1796181692462.9, "sound": 1796181692454.7, "offset": -8.2, "offset_mixed": -8.2} | {"picture": 1796181694088.4, "sound": 1796181694083.9, "offset
    CHECK ok 19-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 20-av-sync-early-max: the earliest sound -20.7 ms against its picture without the sink's latency (-20.7 with it), the median -12.3 (at most 45 early)
    CHECK ok 21-av-sync-late-max: the latest sound -0.5 ms after its picture, the median -12.3 (at most 125 late)

