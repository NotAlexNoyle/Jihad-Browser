# Finger suite report — 2026-12-02T01:35:41

Shells: enyo, mochi, mojo. Scripts: 2. 550 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-video-h264 | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 86.3 ms after its picture, the median 17.5 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 28.2 ms after its picture, the median -7.1 (at most 125 late) | cavekit-flash.md R14 |
| mochi | flash-sync-video-h264 | **fail** | 9 ok, 1 failed | CHECK FAIL 27-av-sync-late-max: the latest sound 205.9 ms after its picture, the median 34.8 (at most 125 late) | cavekit-flash.md R14 |
| mochi | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 23.6 ms after its picture, the median 0.8 (at most 125 late) | cavekit-flash.md R14 |
| mojo | flash-sync-video-h264 | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 87.2 ms after its picture, the median 39.6 (at most 125 late) | cavekit-flash.md R14 |
| mojo | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 32.1 ms after its picture, the median -6.2 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (223646/564293569) jihad (start) running, process 9756
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (223652/283927791) jihad-mochi (start) running, process 17468
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (223657/817936382) jihad-mojo (start) running, process 25112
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

### enyo / flash-sync-video-h264 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +9 s, 10 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 3410: alive (state S, cpu ticks 2472 to 2486)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1796193383288 1796193384667 1796193386954 1796193388584 1796193391291 1796193392792 1796193395167 1796193396875 1796193399454 1796193400956 1796193403375
    CHECK ok 22-sound-onsets-min: 11 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796193381610.6 ms by the reads' lowest (1796193381639.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 732 reads, 725 flips | 11 of 11 events paired: the sound 17.5 ms after its picture at the median, from -18.4 to 86.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796193382044.6, 5.8), (1796193409601.6, 10.9), (1796193409632.1, 18.2)] | without the sink's latency: from -18.4 to 86.3 | {"picture": 1796193383281.1, "sound": 1796193383262.7, "offset": -18.4, "offset_mixed": -18.4} | {"picture": 1796193384608.0, "sound": 1796193384642.0, "offset": 34.0, "offset_mixed": 34.0} | {"picture": 1796193386939.2, "sound": 1796193386929.4, "offset": -9.8, "offset_mixed": -9.8} | {"picture": 1796193388545.4, "sound": 1796193388555.2, "offset": 9.8, "offset_mixed": 
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -18.4 ms against its picture without the sink's latency (-18.4 with it), the median 17.5 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 86.3 ms after its picture, the median 17.5 (at most 125 late)

### enyo / flash-sync-video-spark — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +9 s, 9 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 7366: alive (state S, cpu ticks 793 to 806)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796193470653 1796193473482 1796193474861 1796193477149 1796193478778 1796193481485 1796193482986 1796193485361 1796193487070 1796193489648 1796193491151 1796193493570
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796193470051.1 ms by the reads' lowest (1796193470079.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 650 reads, 645 flips | 12 of 12 events paired: the sound -7.1 ms after its picture at the median, from -10.3 to 28.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796193470596.5, 3.3), (1796193483492.6, 6.4), (1796193492472.2, 3.3), (1796193497689.9, 7.1), (1796193497719.1, 11.0), (1796193497911.8, 15.1), (1796193498049.6, 18.5)] | without the sink's latency: from -10.3 to 28.2 | {"picture": 1796193470598.6, "sound": 1796193470626.8, "offset": 28.2, "offset_mixed": 28.2} | {"picture": 1796193473467.5, "sound": 1796193473458.0, "offset": -9.5, "offset_mixed": -9.5} | {"picture": 1796193474845.0, "sound": 1796193474837.2, "offset": -7.8, "offset_mixed":
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -10.3 ms against its picture without the sink's latency (-10.3 with it), the median -7.1 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 28.2 ms after its picture, the median -7.1 (at most 125 late)

### mochi / flash-sync-video-h264 — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 8 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 11201: alive (state S, cpu ticks 2323 to 2343)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796193558225 1796193559604 1796193562434 1796193563813 1796193566100 1796193567729 1796193570437 1796193571938 1796193574313 1796193576021 1796193578600 1796193580102 1796193582521
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796193556963.3 ms by the reads' lowest (1796193557002.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 803 reads, 798 flips | 12 of 12 events paired: the sound 34.8 ms after its picture at the median, from -13.4 to 205.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796193557991.5, 6.6), (1796193562959.8, 10.2), (1796193574972.5, 13.6), (1796193578624.4, 8.9), (1796193584941.4, 16.9), (1796193584991.0, 24.5)] | without the sink's latency: from -13.4 to 205.9 | {"picture": 1796193559367.2, "sound": 1796193559573.1, "offset": 205.9, "offset_mixed": 205.9} | {"picture": 1796193562340.6, "sound": 1796193562403.3, "offset": 62.7, "offset_mixed": 62.7} | {"picture": 1796193563691.8, "sound": 1796193563784.2, "offset": 92.4, "offset_mixed": 92.4} | {"picture"
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -13.4 ms against its picture without the sink's latency (-13.4 with it), the median 34.8 (at most 45 early)
    CHECK FAIL 27-av-sync-late-max: the latest sound 205.9 ms after its picture, the median 34.8 (at most 125 late)

### mochi / flash-sync-video-spark — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +8 s, 6 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 15166: alive (state S, cpu ticks 768 to 788)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796193647730 1796193649110 1796193651939 1796193653318 1796193655605 1796193657235 1796193659942 1796193661443 1796193663818 1796193665527 1796193668105 1796193669607 1796193672027
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796193646531.8 ms by the reads' lowest (1796193646542.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 678 reads, 675 flips | 13 of 13 events paired: the sound 0.8 ms after its picture at the median, from -19.6 to 23.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796193648028.0, 4.0), (1796193655379.0, 8.7), (1796193661063.8, 5.5), (1796193674044.8, 10.7), (1796193674504.0, 15.4), (1796193674532.4, 20.2)] | without the sink's latency: from -19.6 to 23.6 | {"picture": 1796193647700.3, "sound": 1796193647722.7, "offset": 22.4, "offset_mixed": 22.4} | {"picture": 1796193649079.7, "sound": 1796193649103.3, "offset": 23.6, "offset_mixed": 23.6} | {"picture": 1796193651954.0, "sound": 1796193651934.4, "offset": -19.6, "offset_mixed": -19.6} | {"picture": 17
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -19.6 ms against its picture without the sink's latency (-19.6 with it), the median 0.8 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 23.6 ms after its picture, the median 0.8 (at most 125 late)

### mojo / flash-sync-video-h264 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 7 content frame
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 18910: alive (state S, cpu ticks 2509 to 2528)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796193731289 1796193732669 1796193735498 1796193736877 1796193739165 1796193740794 1796193743501 1796193745002 1796193747377 1796193749086 1796193751664 1796193753167 1796193755586
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796193731234.9 ms by the reads' lowest (1796193731264.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 743 reads, 739 flips | 11 of 11 events paired: the sound 39.6 ms after its picture at the median, from -11.0 to 87.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796193737202.8, 5.1), (1796193759227.7, 12.8), (1796193759259.7, 21.5)] | without the sink's latency: from -11.0 to 87.2 | {"picture": 1796193735459.2, "sound": 1796193735469.3, "offset": 10.1, "offset_mixed": 10.1} | {"picture": 1796193736861.5, "sound": 1796193736850.5, "offset": -11.0, "offset_mixed": -11.0} | {"picture": 1796193739077.4, "sound": 1796193739137.9, "offset": 60.5, "offset_mixed": 60.5} | {"picture": 1796193740767.0, "sound": 1796193740767.6, "offset": 0.6, "offset_mixed": 
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -11.0 ms against its picture without the sink's latency (-11.0 with it), the median 39.6 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 87.2 ms after its picture, the median 39.6 (at most 125 late)

### mojo / flash-sync-video-spark — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +8 s, 14 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 22660: alive (state S, cpu ticks 806 to 823)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796193818949 1796193821778 1796193823158 1796193825445 1796193827074 1796193829781 1796193831283 1796193833658 1796193835366 1796193837945 1796193839447 1796193841866
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796193817736.7 ms by the reads' lowest (1796193817737.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 653 reads, 648 flips | 12 of 12 events paired: the sound -6.2 ms after its picture at the median, from -28.6 to 32.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796193823852.3, 3.2), (1796193835879.9, 6.3), (1796193845573.8, 11.8), (1796193845759.3, 19.4)] | without the sink's latency: from -28.6 to 32.1 | {"picture": 1796193818916.8, "sound": 1796193818948.9, "offset": 32.1, "offset_mixed": 32.1} | {"picture": 1796193821787.2, "sound": 1796193821781.1, "offset": -6.0, "offset_mixed": -6.0} | {"picture": 1796193823159.6, "sound": 1796193823160.4, "offset": 0.7, "offset_mixed": 0.7} | {"picture": 1796193825456.2, "sound": 1796193825447.6, "offset": -
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -28.6 ms against its picture without the sink's latency (-28.6 with it), the median -6.2 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 32.1 ms after its picture, the median -6.2 (at most 125 late)

