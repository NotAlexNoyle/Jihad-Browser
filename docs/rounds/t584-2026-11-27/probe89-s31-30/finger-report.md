# Finger suite report — 2026-12-06T11:18:56

Shells: enyo, mochi, mojo. Scripts: 1. 288 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | h264-sync-30 | **pass** | 10 ok, 0 failed | CHECK ok 28-av-sync-late-max: the latest sound 95.1 ms after its picture, the median 65.2 (at most 125 late) | cavekit-flash.md R14 |
| mochi | h264-sync-30 | **fail** | 9 ok, 1 failed | CHECK FAIL 28-av-sync-late-max: the latest sound 275.9 ms after its picture, the median 72.4 (at most 125 late) | cavekit-flash.md R14 |
| mojo | h264-sync-30 | **pass** | 10 ok, 0 failed | CHECK ok 28-av-sync-late-max: the latest sound 87.3 ms after its picture, the median 66.7 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (603976/935340635) jihad (start) running, process 23520
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (603981/325083004) jihad-mochi (start) running, process 27282
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (603986/353197522) jihad-mojo (start) running, process 31094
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

### enyo / h264-sync-30 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-30.flv: connected at +2 s, load done at +9 s, 6 content fr
    WAIT ok 18-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 22-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 29-plugin: plugin-container 21038: alive (state S, cpu ticks 2612 to 2635)
    SOUND sound: 28.0 s, peak 25574: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796573971149 1796573972851 1796573974212 1796573977051 1796573978417 1796573980717 1796573982351 1796573985051 1796573986551 1796573988917 1796573990651 1796573993217 1796573994716 1796573997151
    CHECK ok 23-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 24-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 25-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796573971103.1 ms by the reads' lowest (1796573971127.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1022 reads, 1018 flips | 12 of 12 events paired: the sound 65.2 ms after its picture at the median, from 30.8 to 95.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796573971296.5, 7.6), (1796573971651.0, 11.3), (1796573977261.1, 15.6), (1796573977374.0, 12.4), (1796573997673.1, 16.8), (1796573999084.2, 24.3), (1796573999139.6, 33.2)] | without the sink's latency: from 30.8 to 95.1 | {"picture": 1796573974161.5, "sound": 1796573974213.2, "offset": 51.7, "offset_mixed": 51.7} | {"picture": 1796573976957.6, "sound": 1796573977052.8, "offset": 95.1, "offset_mixed": 95.1} | {"picture": 1796573978370.3, "sound": 1796573978420.4, "offset": 50.1, "offset_mixe
    CHECK ok 26-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 27-av-sync-early-max: the earliest sound 30.8 ms against its picture without the sink's latency (30.8 with it), the median 65.2 (at most 45 early)
    CHECK ok 28-av-sync-late-max: the latest sound 95.1 ms after its picture, the median 65.2 (at most 125 late)

### mochi / h264-sync-30 — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-30.flv: connected at +1 s, load done at +9 s, 7 content f
    WAIT ok 18-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 22-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 29-plugin: plugin-container 24913: alive (state S, cpu ticks 2685 to 2708)
    SOUND sound: 28.0 s, peak 25574: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796574060255 1796574061957 1796574063319 1796574066157 1796574067523 1796574069823 1796574071457 1796574074157 1796574075657 1796574078023 1796574079757 1796574082323 1796574083822 1796574086257
    CHECK ok 23-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 24-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 25-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796574058802.8 ms by the reads' lowest (1796574058863.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1087 reads, 1086 flips | 14 of 14 events paired: the sound 72.4 ms after its picture at the median, from 28.1 to 275.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796574060466.6, 6.6), (1796574061723.1, 9.6), (1796574064445.9, 14.0), (1796574078047.8, 10.7), (1796574080601.6, 16.0), (1796574081865.2, 12.9), (1796574086616.9, 19.8), (1796574086646.6, 23.5)] | without the sink's latency: from 28.1 to 275.9 | {"picture": 1796574059958.7, "sound": 1796574060197.1, "offset": 238.4, "offset_mixed": 238.4} | {"picture": 1796574061648.7, "sound": 1796574061906.4, "offset": 257.7, "offset_mixed": 257.7} | {"picture": 1796574063030.5, "sound": 1796574063268.9
    CHECK ok 26-av-sync-events-min: 14 of 14 events with a sound and a picture (at least 8)
    CHECK ok 27-av-sync-early-max: the earliest sound 28.1 ms against its picture without the sink's latency (28.1 with it), the median 72.4 (at most 45 early)
    CHECK FAIL 28-av-sync-late-max: the latest sound 275.9 ms after its picture, the median 72.4 (at most 125 late)

### mojo / h264-sync-30 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-30.flv: connected at +1 s, load done at +8 s, 10 content f
    WAIT ok 18-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 22-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 29-plugin: plugin-container 28718: alive (state S, cpu ticks 2512 to 2535)
    SOUND sound: 28.0 s, peak 25574: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796574152282 1796574153984 1796574155345 1796574158184 1796574159550 1796574161850 1796574163484 1796574166184 1796574167684 1796574170050 1796574171784 1796574174350 1796574175849 1796574178338
    CHECK ok 23-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 24-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 25-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796574151716.3 ms by the reads' lowest (1796574151728.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1054 reads, 1053 flips | 13 of 13 events paired: the sound 66.7 ms after its picture at the median, from -18.8 to 87.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796574152237.3, 5.1), (1796574155608.3, 9.0), (1796574162306.6, 13.0), (1796574170361.7, 8.9), (1796574176082.6, 12.4), (1796574176999.9, 8.9), (1796574179553.7, 15.8), (1796574179743.8, 24.2)] | without the sink's latency: from -18.8 to 87.3 | {"picture": 1796574153920.4, "sound": 1796574153978.3, "offset": 57.9, "offset_mixed": 57.9} | {"picture": 1796574155281.7, "sound": 1796574155340.0, "offset": 58.3, "offset_mixed": 58.3} | {"picture": 1796574158105.5, "sound": 1796574158179.4, "off
    CHECK ok 26-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 27-av-sync-early-max: the earliest sound -18.8 ms against its picture without the sink's latency (-18.8 with it), the median 66.7 (at most 45 early)
    CHECK ok 28-av-sync-late-max: the latest sound 87.3 ms after its picture, the median 66.7 (at most 125 late)

