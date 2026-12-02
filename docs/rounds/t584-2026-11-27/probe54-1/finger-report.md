# Finger suite report — 2026-12-02T01:26:21

Shells: enyo, mochi, mojo. Scripts: 2. 558 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-video-h264 | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -65.5 ms against its picture without the sink's latency (-65.5 with it), the median 25.4 (at most 45 early) | cavekit-flash.md R14 |
| enyo | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 38.4 ms after its picture, the median -6.4 (at most 125 late) | cavekit-flash.md R14 |
| mochi | flash-sync-video-h264 | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -148.1 ms against its picture without the sink's latency (-148.1 with it), the median 20.5 (at most 45 early) | cavekit-flash.md R14 |
| mochi | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 36.8 ms after its picture, the median -6.7 (at most 125 late) | cavekit-flash.md R14 |
| mojo | flash-sync-video-h264 | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -51.9 ms against its picture without the sink's latency (-51.9 with it), the median 25.5 (at most 45 early) | cavekit-flash.md R14 |
| mojo | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 29.2 ms after its picture, the median -3.6 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (223096/277991602) jihad (start) running, process 16820
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (223101/855491749) jihad-mochi (start) running, process 24533
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (223106/609352489) jihad-mojo (start) running, process 32222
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

### enyo / flash-sync-video-h264 — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +10 s, 8 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 10685: alive (state S, cpu ticks 2330 to 2348)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796192822221 1796192825051 1796192826430 1796192828717 1796192830346 1796192833053 1796192834555 1796192836930 1796192838638 1796192841217 1796192842719 1796192845138
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796192820816.7 ms by the reads' lowest (1796192820844.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 787 reads, 781 flips | 11 of 11 events paired: the sound 25.4 ms after its picture at the median, from -65.5 to 53.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796192822637.7, 3.2), (1796192829791.6, 9.4), (1796192831217.3, 5.3), (1796192848647.0, 12.8), (1796192848678.0, 17.4)] | without the sink's latency: from -65.5 to 53.8 | {"picture": 1796192825017.6, "sound": 1796192825026.3, "offset": 8.7, "offset_mixed": 8.7} | {"picture": 1796192826375.1, "sound": 1796192826405.5, "offset": 30.4, "offset_mixed": 30.4} | {"picture": 1796192828670.5, "sound": 1796192828695.9, "offset": 25.4, "offset_mixed": 25.4} | {"picture": 1796192830289.6, "sound": 1796
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -65.5 ms against its picture without the sink's latency (-65.5 with it), the median 25.4 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 53.8 ms after its picture, the median 25.4 (at most 125 late)

### enyo / flash-sync-video-spark — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +9 s, 8 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 14493: alive (state S, cpu ticks 789 to 807)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796192912774 1796192915603 1796192916982 1796192919270 1796192920899 1796192923606 1796192925107 1796192927482 1796192929191 1796192931769 1796192933271 1796192935691
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796192911851.9 ms by the reads' lowest (1796192911888.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 653 reads, 647 flips | 12 of 12 events paired: the sound -6.4 ms after its picture at the median, from -25.2 to 38.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796192916722.2, 4.7), (1796192939850.7, 15.3)] | without the sink's latency: from -25.2 to 38.4 | {"picture": 1796192912699.3, "sound": 1796192912737.7, "offset": 38.4, "offset_mixed": 38.4} | {"picture": 1796192915586.4, "sound": 1796192915568.0, "offset": -18.4, "offset_mixed": -18.4} | {"picture": 1796192916954.9, "sound": 1796192916949.8, "offset": -5.1, "offset_mixed": -5.1} | {"picture": 1796192919244.2, "sound": 1796192919237.1, "offset": -7.1, "offset_mixed": -7.1}
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -25.2 ms against its picture without the sink's latency (-25.2 with it), the median -6.4 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 38.4 ms after its picture, the median -6.4 (at most 125 late)

### mochi / flash-sync-video-h264 — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +9 s, 8 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 18288: alive (state S, cpu ticks 2239 to 2255)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796193002079 1796193004908 1796193006287 1796193008574 1796193010204 1796193012911 1796193014412 1796193016787 1796193018496 1796193021074 1796193022576 1796193024996
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796193000864.2 ms by the reads' lowest (1796193000864.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 546 reads, 535 flips | 11 of 11 events paired: the sound 20.5 ms after its picture at the median, from -148.1 to 69.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796193001586.1, 3.5), (1796193028698.5, 8.9), (1796193028860.6, 16.3), (1796193028887.2, 19.7)] | without the sink's latency: from -148.1 to 69.0 | {"picture": 1796193004871.0, "sound": 1796193004912.0, "offset": 41.0, "offset_mixed": 41.0} | {"picture": 1796193006276.3, "sound": 1796193006287.3, "offset": 11.0, "offset_mixed": 11.0} | {"picture": 1796193008554.2, "sound": 1796193008574.7, "offset": 20.5, "offset_mixed": 20.5} | {"picture": 1796193010138.1, "sound": 1796193010203.9, "offset
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -148.1 ms against its picture without the sink's latency (-148.1 with it), the median 20.5 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 69.0 ms after its picture, the median 20.5 (at most 125 late)

### mochi / flash-sync-video-spark — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +9 s, 5 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 22220: alive (state S, cpu ticks 792 to 814)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796193088520 1796193089900 1796193092729 1796193094108 1796193096396 1796193098025 1796193100732 1796193102233 1796193104608 1796193106317 1796193108895 1796193110397 1796193112817
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796193087402.4 ms by the reads' lowest (1796193087408.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 674 reads, 670 flips | 13 of 13 events paired: the sound -6.7 ms after its picture at the median, from -22.3 to 36.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796193090527.1, 3.7), (1796193097488.5, 7.9), (1796193098909.8, 3.7), (1796193111918.8, 7.5), (1796193115237.7, 17.3), (1796193115428.1, 22.5)] | without the sink's latency: from -22.3 to 36.8 | {"picture": 1796193088476.6, "sound": 1796193088513.4, "offset": 36.8, "offset_mixed": 36.8} | {"picture": 1796193089871.5, "sound": 1796193089894.1, "offset": 22.6, "offset_mixed": 22.6} | {"picture": 1796193092736.6, "sound": 1796193092726.5, "offset": -10.1, "offset_mixed": -10.1} | {"picture": 17
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -22.3 ms against its picture without the sink's latency (-22.3 with it), the median -6.7 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 36.8 ms after its picture, the median -6.7 (at most 125 late)

### mojo / flash-sync-video-h264 — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 7 content frame
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 25899: alive (state S, cpu ticks 2473 to 2489)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796193174172 1796193175552 1796193178381 1796193179760 1796193182048 1796193183677 1796193186384 1796193187885 1796193190260 1796193191969 1796193194547 1796193196049 1796193198469
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796193174054.2 ms by the reads' lowest (1796193174081.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 764 reads, 761 flips | 12 of 12 events paired: the sound 25.5 ms after its picture at the median, from -51.9 to 90.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796193174105.0, 3.6), (1796193180970.8, 7.3), (1796193202050.8, 14.1)] | without the sink's latency: from -51.9 to 90.2 | {"picture": 1796193175438.1, "sound": 1796193175528.3, "offset": 90.2, "offset_mixed": 90.2} | {"picture": 1796193178331.5, "sound": 1796193178357.5, "offset": 26.0, "offset_mixed": 26.0} | {"picture": 1796193179731.9, "sound": 1796193179735.2, "offset": 3.3, "offset_mixed": 3.3} | {"picture": 1796193181988.0, "sound": 1796193182022.7, "offset": 34.7, "offset_mixed": 34.7
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -51.9 ms against its picture without the sink's latency (-51.9 with it), the median 25.5 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 90.2 ms after its picture, the median 25.5 (at most 125 late)

### mojo / flash-sync-video-spark — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +7 s, 6 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 29760: alive (state S, cpu ticks 774 to 793)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796193266113 1796193267492 1796193270321 1796193271701 1796193273988 1796193275617 1796193278324 1796193279826 1796193282201 1796193283909 1796193286488 1796193287990 1796193290409
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796193265419.0 ms by the reads' lowest (1796193265437.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 663 reads, 659 flips | 12 of 12 events paired: the sound -3.6 ms after its picture at the median, from -17.2 to 29.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796193268219.6, 3.9), (1796193272954.0, 7.6), (1796193274208.0, 3.9), (1796193291782.5, 7.6), (1796193293438.5, 16.2)] | without the sink's latency: from -17.2 to 29.2 | {"picture": 1796193267445.1, "sound": 1796193267474.3, "offset": 29.2, "offset_mixed": 29.2} | {"picture": 1796193270319.7, "sound": 1796193270307.9, "offset": -11.8, "offset_mixed": -11.8} | {"picture": 1796193271691.5, "sound": 1796193271688.4, "offset": -3.0, "offset_mixed": -3.0} | {"picture": 1796193273991.3, "sound": 1
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -17.2 ms against its picture without the sink's latency (-17.2 with it), the median -3.6 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 29.2 ms after its picture, the median -3.6 (at most 125 late)

