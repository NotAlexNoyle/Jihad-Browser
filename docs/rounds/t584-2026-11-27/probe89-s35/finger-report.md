# Finger suite report — 2026-12-06T11:28:29

Shells: enyo, mochi, mojo. Scripts: 1. 298 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | h264-sync-direct | **pass** | 10 ok, 0 failed | CHECK ok 29-av-sync-late-max: the latest sound 91.0 ms after its picture, the median 73.0 (at most 125 late) | cavekit-flash.md R14 |
| mochi | h264-sync-direct | **pass** | 10 ok, 0 failed | CHECK ok 29-av-sync-late-max: the latest sound 96.9 ms after its picture, the median 61.3 (at most 125 late) | cavekit-flash.md R14 |
| mojo | h264-sync-direct | **fail** | 9 ok, 1 failed | CHECK FAIL 29-av-sync-late-max: the latest sound 161.5 ms after its picture, the median 96.6 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (604557/429419336) jihad (start) running, process 18060
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (604562/626601855) jihad-mochi (start) running, process 21797
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (604568/462977557) jihad-mojo (start) running, process 25703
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

### enyo / h264-sync-direct — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-direct.mp4: connected at +2 s, load done at +9 s, 7 conten
    WAIT ok 19-rect m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 23-text vmeta = [vmeta codec=avc1 w=426 h=240 d=30.023219954648525]
    CHECK ok 30-plugin: plugin-container 15774: alive (state S, cpu ticks 2512 to 2532)
    SOUND sound: 28.0 s, peak 27247: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796574550853 1796574552228 1796574555061 1796574556436 1796574558727 1796574560353 1796574563061 1796574564561 1796574566936 1796574568645 1796574571228 1796574572728 1796574575145
    CHECK ok 24-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 25-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796574549454.6 ms by the reads' lowest (1796574549461.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 1048 reads, 1044 flips | 13 of 13 events paired: the sound 73.0 ms after its picture at the median, from 8.8 to 91.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796574551107.4, 4.2), (1796574557154.2, 7.5), (1796574557825.5, 4.2), (1796574569807.4, 8.3), (1796574575823.5, 12.4), (1796574577427.1, 15.8), (1796574577477.7, 19.8)] | without the sink's latency: from 8.8 to 91.0 | {"picture": 1796574550794.4, "sound": 1796574550846.2, "offset": 51.7, "offset_mixed": 51.7} | {"picture": 1796574552168.9, "sound": 1796574552224.2, "offset": 55.3, "offset_mixed": 55.3} | {"picture": 1796574554983.1, "sound": 1796574555058.0, "offset": 74.9, "offset_mixed": 7
    CHECK ok 27-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 28-av-sync-early-max: the earliest sound 8.8 ms against its picture without the sink's latency (8.8 with it), the median 73.0 (at most 45 early)
    CHECK ok 29-av-sync-late-max: the latest sound 91.0 ms after its picture, the median 73.0 (at most 125 late)

### mochi / h264-sync-direct — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-direct.mp4: connected at +2 s, load done at +9 s, 11 cont
    WAIT ok 19-rect m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 23-text vmeta = [vmeta codec=avc1 w=426 h=240 d=30.023219954648525]
    CHECK ok 30-plugin: plugin-container 19439: alive (state S, cpu ticks 2490 to 2510)
    SOUND sound: 28.0 s, peak 27247: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796574643424 1796574645132 1796574646507 1796574649340 1796574650715 1796574653006 1796574654632 1796574657340 1796574658840 1796574661215 1796574662924 1796574665507 1796574667007 1796574669424
    CHECK ok 24-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 25-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796574642649.7 ms by the reads' lowest (1796574642652.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1064 reads, 1063 flips | 14 of 14 events paired: the sound 61.3 ms after its picture at the median, from 25.0 to 96.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796574644482.1, 7.4), (1796574651967.7, 10.8), (1796574670597.4, 14.1), (1796574670674.7, 21.8)] | without the sink's latency: from 25.0 to 96.9 | {"picture": 1796574643381.5, "sound": 1796574643422.2, "offset": 40.7, "offset_mixed": 40.7} | {"picture": 1796574645069.8, "sound": 1796574645135.0, "offset": 65.1, "offset_mixed": 65.1} | {"picture": 1796574646441.2, "sound": 1796574646510.1, "offset": 68.9, "offset_mixed": 68.9} | {"picture": 1796574649287.5, "sound": 1796574649343.5, "offset"
    CHECK ok 27-av-sync-events-min: 14 of 14 events with a sound and a picture (at least 8)
    CHECK ok 28-av-sync-early-max: the earliest sound 25.0 ms against its picture without the sink's latency (25.0 with it), the median 61.3 (at most 45 early)
    CHECK ok 29-av-sync-late-max: the latest sound 96.9 ms after its picture, the median 61.3 (at most 125 late)

### mojo / h264-sync-direct — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-direct.mp4: connected at +1 s, load done at +8 s, 6 conten
    WAIT ok 19-rect m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 23-text vmeta = [vmeta codec=avc1 w=426 h=240 d=30.023219954648525]
    CHECK ok 30-plugin: plugin-container 23222: alive (state S, cpu ticks 2608 to 2631)
    SOUND sound: 28.0 s, peak 27247: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796574732444 1796574733819 1796574736653 1796574738028 1796574740319 1796574741944 1796574744653 1796574746153 1796574748528 1796574750236 1796574752819 1796574754319 1796574756736
    CHECK ok 24-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 25-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796574730756.3 ms by the reads' lowest (1796574730773.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 1044 reads, 1041 flips | 13 of 13 events paired: the sound 96.6 ms after its picture at the median, from 55.5 to 161.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796574731133.6, 3.0), (1796574733884.6, 6.3), (1796574739929.1, 9.5), (1796574740983.5, 4.4), (1796574747493.5, 8.5), (1796574757966.1, 12.0), (1796574758595.8, 17.3), (1796574758648.2, 22.9)] | without the sink's latency: from 55.5 to 161.5 | {"picture": 1796574732303.0, "sound": 1796574732430.3, "offset": 127.3, "offset_mixed": 127.3} | {"picture": 1796574733644.9, "sound": 1796574733806.3, "offset": 161.5, "offset_mixed": 161.5} | {"picture": 1796574736491.2, "sound": 1796574736639.7, "
    CHECK ok 27-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 28-av-sync-early-max: the earliest sound 55.5 ms against its picture without the sink's latency (55.5 with it), the median 96.6 (at most 45 early)
    CHECK FAIL 29-av-sync-late-max: the latest sound 161.5 ms after its picture, the median 96.6 (at most 125 late)

