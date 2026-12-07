# Finger suite report — 2026-12-06T11:14:01

Shells: enyo, mochi, mojo. Scripts: 1. 293 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | h264-sync-main | **pass** | 10 ok, 0 failed | CHECK ok 28-av-sync-late-max: the latest sound 92.8 ms after its picture, the median 68.5 (at most 125 late) | cavekit-flash.md R14 |
| mochi | h264-sync-main | **pass** | 10 ok, 0 failed | CHECK ok 28-av-sync-late-max: the latest sound 82.8 ms after its picture, the median 55.8 (at most 125 late) | cavekit-flash.md R14 |
| mojo | h264-sync-main | **pass** | 10 ok, 0 failed | CHECK ok 28-av-sync-late-max: the latest sound 85.5 ms after its picture, the median 68.5 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (603685/978138469) jihad (start) running, process 10111
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (603691/121728245) jihad-mochi (start) running, process 13776
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (603696/368767800) jihad-mojo (start) running, process 17476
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-main.flv: connected at +2 s, load done at +9 s, 8 content 
    WAIT ok 18-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 22-text vmeta = [vmeta codec=7 w=426 h=240 d=30.083]
    CHECK ok 29-plugin: plugin-container 7761: alive (state S, cpu ticks 2532 to 2551)
    SOUND sound: 28.0 s, peak 27247: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796573683511 1796573684887 1796573687720 1796573689095 1796573691386 1796573693012 1796573695720 1796573697220 1796573699595 1796573701304 1796573703887 1796573705387 1796573707804
    CHECK ok 23-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 24-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 25-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796573682442.6 ms by the reads' lowest (1796573682473.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 1056 reads, 1051 flips | 13 of 13 events paired: the sound 68.5 ms after its picture at the median, from 46.6 to 92.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796573683965.3, 3.8), (1796573686198.0, 8.0), (1796573699638.5, 4.5), (1796573702198.9, 7.8), (1796573710437.7, 15.0), (1796573710469.2, 23.3)] | without the sink's latency: from 46.6 to 92.8 | {"picture": 1796573683432.9, "sound": 1796573683483.8, "offset": 51.0, "offset_mixed": 51.0} | {"picture": 1796573684779.6, "sound": 1796573684860.3, "offset": 80.7, "offset_mixed": 80.7} | {"picture": 1796573687613.6, "sound": 1796573687697.6, "offset": 84.0, "offset_mixed": 84.0} | {"picture": 1796
    CHECK ok 26-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 27-av-sync-early-max: the earliest sound 46.6 ms against its picture without the sink's latency (46.6 with it), the median 68.5 (at most 45 early)
    CHECK ok 28-av-sync-late-max: the latest sound 92.8 ms after its picture, the median 68.5 (at most 125 late)

### mochi / h264-sync-main — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-main.flv: connected at +2 s, load done at +9 s, 9 content
    WAIT ok 18-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 22-text vmeta = [vmeta codec=7 w=426 h=240 d=30.083]
    CHECK ok 29-plugin: plugin-container 11526: alive (state S, cpu ticks 2542 to 2563)
    SOUND sound: 28.0 s, peak 27247: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796573768610 1796573770318 1796573771693 1796573774526 1796573775901 1796573778193 1796573779818 1796573782526 1796573784026 1796573786401 1796573788110 1796573790693 1796573792193 1796573794610
    CHECK ok 23-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 24-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 25-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796573767269.2 ms by the reads' lowest (1796573767348.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1093 reads, 1092 flips | 14 of 14 events paired: the sound 55.8 ms after its picture at the median, from 27.7 to 82.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796573768580.8, 4.5), (1796573768906.6, 9.9), (1796573773236.2, 13.0), (1796573792389.5, 8.1), (1796573794945.5, 14.2), (1796573795222.5, 19.5), (1796573795295.5, 23.1)] | without the sink's latency: from 27.7 to 82.8 | {"picture": 1796573768497.9, "sound": 1796573768532.9, "offset": 35.0, "offset_mixed": 35.0} | {"picture": 1796573770175.5, "sound": 1796573770247.3, "offset": 71.8, "offset_mixed": 71.8} | {"picture": 1796573771554.2, "sound": 1796573771622.5, "offset": 68.3, "offset_mixed"
    CHECK ok 26-av-sync-events-min: 14 of 14 events with a sound and a picture (at least 8)
    CHECK ok 27-av-sync-early-max: the earliest sound 27.7 ms against its picture without the sink's latency (27.7 with it), the median 55.8 (at most 45 early)
    CHECK ok 28-av-sync-late-max: the latest sound 82.8 ms after its picture, the median 55.8 (at most 125 late)

### mojo / h264-sync-main — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-main.flv: connected at +2 s, load done at +9 s, 9 content 
    WAIT ok 18-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 22-text vmeta = [vmeta codec=7 w=426 h=240 d=30.083]
    CHECK ok 29-plugin: plugin-container 15219: alive (state S, cpu ticks 2631 to 2651)
    SOUND sound: 28.0 s, peak 27247: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796573862709 1796573864417 1796573865792 1796573868625 1796573870000 1796573872292 1796573873917 1796573876625 1796573878125 1796573880500 1796573882209 1796573884792 1796573886292 1796573888709
    CHECK ok 23-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 24-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 25-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796573862462.9 ms by the reads' lowest (1796573862481.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1061 reads, 1059 flips | 13 of 13 events paired: the sound 68.5 ms after its picture at the median, from 18.9 to 85.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796573862656.2, 4.6), (1796573864444.2, 7.6), (1796573874305.8, 11.2), (1796573889812.9, 17.4), (1796573890313.5, 21.6), (1796573890494.8, 28.7)] | without the sink's latency: from 18.9 to 85.5 | {"picture": 1796573864335.4, "sound": 1796573864406.3, "offset": 70.9, "offset_mixed": 70.9} | {"picture": 1796573865716.3, "sound": 1796573865782.2, "offset": 65.9, "offset_mixed": 65.9} | {"picture": 1796573868562.6, "sound": 1796573868614.8, "offset": 52.2, "offset_mixed": 52.2} | {"picture": 17
    CHECK ok 26-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 27-av-sync-early-max: the earliest sound 18.9 ms against its picture without the sink's latency (18.9 with it), the median 68.5 (at most 45 early)
    CHECK ok 28-av-sync-late-max: the latest sound 85.5 ms after its picture, the median 68.5 (at most 125 late)

