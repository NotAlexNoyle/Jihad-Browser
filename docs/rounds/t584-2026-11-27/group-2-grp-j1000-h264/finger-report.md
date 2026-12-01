# Finger suite report — 2026-11-30T15:32:26

Shells: enyo. Scripts: 1. 109 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | grp-j1000-h264 | **fail** | 7 ok, 1 failed | CHECK FAIL 19-av-sync-late-max: the latest sound 274.5 ms after its picture, the median 250.7 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (100616/47710587) jihad (start) running, process 21666
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (100620/526966586) jihad-mochi (start) running, process 19617
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (100624/909707918) jihad-mojo (start) running, process 32052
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
DEVICE ok overall: 2% of /tmp used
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

### enyo / grp-j1000-h264 — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +8 s, 5 content frame
    WAIT ok 11-rect m
    CHECK ok 13-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 15-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 20-plugin: plugin-container 19085: alive (state S, cpu ticks 1586 to 1598)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796070782703 1796070785532 1796070786911 1796070789199 1796070790828 1796070793535 1796070795036 1796070797411 1796070799120 1796070801698 1796070803200 1796070805620
    CHECK ok 16-sound-onsets-min: 12 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796070781618.7 ms by the reads' lowest (1796070781652.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 632 reads, 625 flips | 11 of 11 events paired: the sound 250.7 ms after its picture at the median, from 225.6 to 274.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796070782515.6, 4.1), (1796070809635.0, 13.0)] | without the sink's latency: from 225.6 to 274.5 | {"picture": 1796070785260.7, "sound": 1796070785499.7, "offset": 239.0, "offset_mixed": 239.0} | {"picture": 1796070786632.5, "sound": 1796070786879.0, "offset": 246.4, "offset_mixed": 246.4} | {"picture": 1796070788915.7, "sound": 1796070789166.4, "offset": 250.7, "offset_mixed": 250.7} | {"picture": 1796070790544.2, "sound": 1796070790796.5, "offset": 252.3, "offset_mixed": 252.3}
    CHECK ok 17-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 18-av-sync-early-max: the earliest sound 225.6 ms against its picture without the sink's latency (225.6 with it), the median 250.7 (at most 45 early)
    CHECK FAIL 19-av-sync-late-max: the latest sound 274.5 ms after its picture, the median 250.7 (at most 125 late)

