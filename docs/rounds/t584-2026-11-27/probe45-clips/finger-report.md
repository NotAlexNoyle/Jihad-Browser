# Finger suite report — 2026-12-01T21:11:02

Shells: enyo, mochi, mojo. Scripts: 2. 565 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | gap-h264 | **pass** | 8 ok, 0 failed | CHECK ok 21-av-sync-late-max: the latest sound 84.9 ms after its picture, the median 30.1 (at most 125 late) | cavekit-flash.md R14 |
| enyo | gap-spark | **pass** | 8 ok, 0 failed | CHECK ok 21-av-sync-late-max: the latest sound 3.5 ms after its picture, the median 0.0 (at most 125 late) | cavekit-flash.md R14 |
| mochi | gap-h264 | **pass** | 8 ok, 0 failed | CHECK ok 21-av-sync-late-max: the latest sound 69.1 ms after its picture, the median 30.1 (at most 125 late) | cavekit-flash.md R14 |
| mochi | gap-spark | **pass** | 8 ok, 0 failed | CHECK ok 21-av-sync-late-max: the latest sound 5.9 ms after its picture, the median -7.2 (at most 125 late) | cavekit-flash.md R14 |
| mojo | gap-h264 | **fail** | 7 ok, 1 failed | CHECK FAIL 21-av-sync-late-max: the latest sound 258.2 ms after its picture, the median 242.4 (at most 125 late) | cavekit-flash.md R14 |
| mojo | gap-spark | **pass** | 8 ok, 0 failed | CHECK ok 21-av-sync-late-max: the latest sound 0.1 ms after its picture, the median -5.2 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (207785/24669680) jihad (start) running, process 7670
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (207789/684397234) jihad-mochi (start) running, process 15162
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (207794/562263159) jihad-mojo (start) running, process 22784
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +9 s, 8 content frame
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 17-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 22-plugin: plugin-container 1072: alive (state S, cpu ticks 2551 to 2567)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1796177505746 1796177507125 1796177509412 1796177511041 1796177513749 1796177515250 1796177517625 1796177519333 1796177521912 1796177523414 1796177525833
    CHECK ok 18-sound-onsets-min: 11 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796177504342.8 ms by the reads' lowest (1796177504369.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 723 reads, 714 flips | 9 of 9 events paired: the sound 30.1 ms after its picture at the median, from 9.7 to 84.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796177506354.3, 3.7), (1796177509994.8, 6.8), (1796177532361.5, 15.5)] | without the sink's latency: from 9.7 to 84.9 | {"picture": 1796177509306.1, "sound": 1796177509388.6, "offset": 82.5, "offset_mixed": 82.5} | {"picture": 1796177510998.8, "sound": 1796177511017.8, "offset": 19.0, "offset_mixed": 19.0} | {"picture": 1796177513672.3, "sound": 1796177513723.6, "offset": 51.3, "offset_mixed": 51.3} | {"picture": 1796177515201.9, "sound": 1796177515224.8, "offset": 22.8, "offset_mixed": 22.8}
    CHECK ok 19-av-sync-events-min: 9 of 9 events with a sound and a picture (at least 8)
    CHECK ok 20-av-sync-early-max: the earliest sound 9.7 ms against its picture without the sink's latency (9.7 with it), the median 30.1 (at most 45 early)
    CHECK ok 21-av-sync-late-max: the latest sound 84.9 ms after its picture, the median 30.1 (at most 125 late)

### enyo / gap-spark — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +9 s, 9 content fram
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 17-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 22-plugin: plugin-container 5322: alive (state S, cpu ticks 805 to 819)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1796177599969 1796177601348 1796177603635 1796177605264 1796177607972 1796177609473 1796177611848 1796177613556 1796177616135 1796177617637 1796177620056
    CHECK ok 18-sound-onsets-min: 11 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796177597180.2 ms by the reads' lowest (1796177597206.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 622 reads, 616 flips | 11 of 11 events paired: the sound 0.0 ms after its picture at the median, from -12.8 to 3.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796177599355.0, 3.1), (1796177625144.4, 7.4), (1796177625172.9, 12.7), (1796177625203.2, 19.8)] | without the sink's latency: from -12.8 to 3.5 | {"picture": 1796177599947.1, "sound": 1796177599945.9, "offset": -1.2, "offset_mixed": -1.2} | {"picture": 1796177601322.8, "sound": 1796177601325.1, "offset": 2.3, "offset_mixed": 2.3} | {"picture": 1796177603612.6, "sound": 1796177603612.6, "offset": -0.1, "offset_mixed": -0.1} | {"picture": 1796177605242.8, "sound": 1796177605240.2, "offset": -2.6
    CHECK ok 19-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 20-av-sync-early-max: the earliest sound -12.8 ms against its picture without the sink's latency (-12.8 with it), the median 0.0 (at most 45 early)
    CHECK ok 21-av-sync-late-max: the latest sound 3.5 ms after its picture, the median 0.0 (at most 125 late)

### mochi / gap-h264 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +10 s, 7 content fra
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 17-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 22-plugin: plugin-container 9058: alive (state S, cpu ticks 2519 to 2535)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796177687062 1796177688442 1796177691271 1796177692650 1796177694937 1796177696567 1796177699274 1796177700775 1796177703150 1796177704859 1796177707437 1796177708939 1796177711359
    CHECK ok 18-sound-onsets-min: 13 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796177686865.5 ms by the reads' lowest (1796177686901.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 785 reads, 779 flips | 11 of 11 events paired: the sound 30.1 ms after its picture at the median, from -35.4 to 69.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796177693009.7, 3.9), (1796177703269.3, 7.9), (1796177714858.7, 13.2), (1796177714889.2, 20.5)] | without the sink's latency: from -35.4 to 69.1 | {"picture": 1796177691173.0, "sound": 1796177691235.9, "offset": 62.9, "offset_mixed": 62.9} | {"picture": 1796177692546.1, "sound": 1796177692615.1, "offset": 69.1, "offset_mixed": 69.1} | {"picture": 1796177694912.8, "sound": 1796177694907.2, "offset": -5.6, "offset_mixed": -5.6} | {"picture": 1796177696528.7, "sound": 1796177696534.5, "offset":
    CHECK ok 19-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 20-av-sync-early-max: the earliest sound -35.4 ms against its picture without the sink's latency (-35.4 with it), the median 30.1 (at most 45 early)
    CHECK ok 21-av-sync-late-max: the latest sound 69.1 ms after its picture, the median 30.1 (at most 125 late)

### mochi / gap-spark — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +8 s, 10 content fr
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 17-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 22-plugin: plugin-container 12888: alive (state S, cpu ticks 789 to 804)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796177780028 1796177782857 1796177784236 1796177786524 1796177788153 1796177790860 1796177792361 1796177794736 1796177796445 1796177799023 1796177800525 1796177802945
    CHECK ok 18-sound-onsets-min: 12 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796177779172.7 ms by the reads' lowest (1796177779197.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 634 reads, 629 flips | 11 of 11 events paired: the sound -7.2 ms after its picture at the median, from -13.4 to 5.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796177786242.0, 3.6), (1796177807136.6, 7.1), (1796177807165.2, 12.4), (1796177807198.6, 22.6)] | without the sink's latency: from -13.4 to 5.9 | {"picture": 1796177782840.7, "sound": 1796177782833.3, "offset": -7.4, "offset_mixed": -7.4} | {"picture": 1796177784219.8, "sound": 1796177784212.5, "offset": -7.3, "offset_mixed": -7.3} | {"picture": 1796177786507.6, "sound": 1796177786499.6, "offset": -8.0, "offset_mixed": -8.0} | {"picture": 1796177788142.2, "sound": 1796177788128.8, "offset": -
    CHECK ok 19-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 20-av-sync-early-max: the earliest sound -13.4 ms against its picture without the sink's latency (-13.4 with it), the median -7.2 (at most 45 early)
    CHECK ok 21-av-sync-late-max: the latest sound 5.9 ms after its picture, the median -7.2 (at most 125 late)

### mojo / gap-h264 — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 5 content frame
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 17-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 22-plugin: plugin-container 16601: alive (state S, cpu ticks 1457 to 1471)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796177867105 1796177869934 1796177871314 1796177873601 1796177875230 1796177877937 1796177879439 1796177881813 1796177883522 1796177886101 1796177887603 1796177890022
    CHECK ok 18-sound-onsets-min: 12 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796177865985.7 ms by the reads' lowest (1796177866011.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 623 reads, 618 flips | 11 of 11 events paired: the sound 242.4 ms after its picture at the median, from 231.2 to 258.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796177868456.4, 3.4), (1796177893953.3, 10.7), (1796177893983.2, 14.8)] | without the sink's latency: from 231.2 to 258.2 | {"picture": 1796177869678.6, "sound": 1796177869911.8, "offset": 233.2, "offset_mixed": 233.2} | {"picture": 1796177871049.6, "sound": 1796177871291.1, "offset": 241.4, "offset_mixed": 241.4} | {"picture": 1796177873335.6, "sound": 1796177873577.6, "offset": 241.9, "offset_mixed": 241.9} | {"picture": 1796177874958.7, "sound": 1796177875206.8, "offset": 248.1, "offset
    CHECK ok 19-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 20-av-sync-early-max: the earliest sound 231.2 ms against its picture without the sink's latency (231.2 with it), the median 242.4 (at most 45 early)
    CHECK FAIL 21-av-sync-late-max: the latest sound 258.2 ms after its picture, the median 242.4 (at most 125 late)

### mojo / gap-spark — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +7 s, 7 content fram
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 17-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 22-plugin: plugin-container 20495: alive (state S, cpu ticks 786 to 798)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796177954986 1796177957815 1796177959194 1796177961481 1796177963111 1796177965818 1796177967319 1796177969694 1796177971403 1796177973981 1796177975483 1796177977903
    CHECK ok 18-sound-onsets-min: 12 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796177953988.1 ms by the reads' lowest (1796177953991.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 635 reads, 633 flips | 11 of 11 events paired: the sound -5.2 ms after its picture at the median, from -18.4 to 0.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796177957390.1, 3.4), (1796177981983.4, 15.3), (1796177982012.4, 21.1)] | without the sink's latency: from -18.4 to 0.1 | {"picture": 1796177957823.1, "sound": 1796177957815.2, "offset": -7.9, "offset_mixed": -7.9} | {"picture": 1796177959201.5, "sound": 1796177959194.0, "offset": -7.6, "offset_mixed": -7.6} | {"picture": 1796177961484.4, "sound": 1796177961481.4, "offset": -3.0, "offset_mixed": -3.0} | {"picture": 1796177963111.8, "sound": 1796177963110.6, "offset": -1.1, "offset_mixed": -1.
    CHECK ok 19-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 20-av-sync-early-max: the earliest sound -18.4 ms against its picture without the sink's latency (-18.4 with it), the median -5.2 (at most 45 early)
    CHECK ok 21-av-sync-late-max: the latest sound 0.1 ms after its picture, the median -5.2 (at most 125 late)

