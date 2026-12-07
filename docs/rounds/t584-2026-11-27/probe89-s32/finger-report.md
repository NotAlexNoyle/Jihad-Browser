# Finger suite report — 2026-12-06T11:33:28

Shells: enyo, mochi, mojo. Scripts: 1. 295 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | h264-auto-pause-seek | **pass** | 6 ok, 0 failed | CHECK ok 19-av-sync-late-max: the latest sound 83.8 ms after its picture, the median 58.6 (at most 125 late) | cavekit-flash.md R14 |
| mochi | h264-auto-pause-seek | **pass** | 6 ok, 0 failed | CHECK ok 19-av-sync-late-max: the latest sound 79.5 ms after its picture, the median 56.1 (at most 125 late) | cavekit-flash.md R14 |
| mojo | h264-auto-pause-seek | **pass** | 6 ok, 0 failed | CHECK ok 19-av-sync-late-max: the latest sound 78.4 ms after its picture, the median 57.1 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (604856/110021502) jihad (start) running, process 31776
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (604860/627760759) jihad-mochi (start) running, process 3455
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (604864/854407722) jihad-mojo (start) running, process 7447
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
    CHECK ok 20-plugin: plugin-container 29250: alive (state S, cpu ticks 2515 to 2535)
    SOUND sound: 34.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796574844278 1796574845982 1796574847362 1796574850191 1796574851570 1796574853858 1796574855487 1796574858194 1796574859695 1796574862070 1796574863779 1796574866357 1796574867860 1796574870279
    AVSYNC av-sync: first sample at 1796574844122.2 ms by the reads' lowest (1796574844131.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1139 reads, 1132 flips | 13 of 13 events paired: the sound 58.6 ms after its picture at the median, from 29.6 to 83.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796574844314.9, 6.9), (1796574848045.5, 10.2), (1796574858327.4, 14.2), (1796574862415.8, 10.2), (1796574864971.0, 13.4), (1796574871288.5, 9.7), (1796574877643.8, 15.1), (1796574878114.7, 19.4)] | without the sink's latency: from 29.6 to 83.8 | {"picture": 1796574845936.8, "sound": 1796574845981.5, "offset": 44.8, "offset_mixed": 44.8} | {"picture": 1796574847297.7, "sound": 1796574847361.1, "offset": 63.4, "offset_mixed": 63.4} | {"picture": 1796574850145.8, "sound": 1796574850193.4, "off
    CHECK ok 17-av-sync-flashes-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 18-av-sync-early-max: the earliest sound 29.6 ms against its picture without the sink's latency (29.6 with it), the median 58.6 (at most 45 early)
    CHECK ok 19-av-sync-late-max: the latest sound 83.8 ms after its picture, the median 58.6 (at most 125 late)

### mochi / h264-auto-pause-seek — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv%26seek=20%26pa=180%26ra=270%26sa=510: connected at +1
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 30 s
    CHECK ok 20-plugin: plugin-container 864: alive (state R, cpu ticks 2684 to 2709)
    SOUND sound: 34.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796574935925 1796574937630 1796574939010 1796574941839 1796574943218 1796574945506 1796574947135 1796574949842 1796574951343 1796574953718 1796574955427 1796574958005 1796574959508 1796574961927
    AVSYNC av-sync: first sample at 1796574935338.3 ms by the reads' lowest (1796574935344.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1113 reads, 1109 flips | 13 of 13 events paired: the sound 56.1 ms after its picture at the median, from 28.8 to 79.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796574935856.4, 5.5), (1796574937148.2, 9.5), (1796574943403.4, 15.2), (1796574946666.1, 10.9), (1796574950527.4, 14.5), (1796574962841.4, 11.3), (1796574968540.1, 14.8), (1796574969189.1, 19.3)] | without the sink's latency: from 28.8 to 79.5 | {"picture": 1796574937597.4, "sound": 1796574937634.1, "offset": 36.7, "offset_mixed": 36.7} | {"picture": 1796574938959.5, "sound": 1796574939015.6, "offset": 56.1, "offset_mixed": 56.1} | {"picture": 1796574941812.0, "sound": 1796574941845.1, "off
    CHECK ok 17-av-sync-flashes-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 18-av-sync-early-max: the earliest sound 28.8 ms against its picture without the sink's latency (28.8 with it), the median 56.1 (at most 45 early)
    CHECK ok 19-av-sync-late-max: the latest sound 79.5 ms after its picture, the median 56.1 (at most 125 late)

### mojo / h264-auto-pause-seek — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv%26seek=20%26pa=180%26ra=270%26sa=510: connected at +1 
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 30 s
    CHECK ok 20-plugin: plugin-container 4912: alive (state S, cpu ticks 2655 to 2675)
    SOUND sound: 34.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796575026849 1796575028229 1796575031058 1796575032437 1796575034724 1796575036354 1796575039061 1796575040562 1796575042937 1796575044646 1796575047224 1796575048726 1796575051146
    AVSYNC av-sync: first sample at 1796575025396.9 ms by the reads' lowest (1796575025434.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 1071 reads, 1065 flips | 13 of 13 events paired: the sound 57.1 ms after its picture at the median, from 29.5 to 78.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796575025783.3, 7.6), (1796575031994.7, 11.6), (1796575047993.1, 14.6), (1796575051147.4, 10.4), (1796575059251.2, 20.8), (1796575059442.2, 28.1)] | without the sink's latency: from 29.5 to 78.4 | {"picture": 1796575026775.2, "sound": 1796575026819.7, "offset": 44.4, "offset_mixed": 44.4} | {"picture": 1796575028133.1, "sound": 1796575028200.3, "offset": 67.2, "offset_mixed": 67.2} | {"picture": 1796575030984.9, "sound": 1796575031029.9, "offset": 45.0, "offset_mixed": 45.0} | {"picture": 1
    CHECK ok 17-av-sync-flashes-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 18-av-sync-early-max: the earliest sound 29.5 ms against its picture without the sink's latency (29.5 with it), the median 57.1 (at most 45 early)
    CHECK ok 19-av-sync-late-max: the latest sound 78.4 ms after its picture, the median 57.1 (at most 125 late)

