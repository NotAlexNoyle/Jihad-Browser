# Finger suite report — 2026-12-05T16:36:34

Shells: mochi. Scripts: 1. 110 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | h264-legs | **fail** | 7 ok, 3 failed | CHECK FAIL 27-av-sync-events-min: 0 of 13 events with a sound and a picture (at least 8) / CHECK FAIL 28-av-sync-early-max: the earliest sound None ms against its picture without the sink's latency (None with it), the median None (at most 45 early) / CHECK FAIL 29-av-sync-late-max: the latest sound  | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (536457/382989565) jihad (start) running, process 10575
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (536462/819299194) jihad-mochi (start) running, process 16280
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (536467/861616527) jihad-mojo (start) running, process 12372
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

### mochi / h264-legs — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +9 s, 9 content fram
    WAIT ok 19-rect m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 23-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 30-plugin: plugin-container 13817: alive (state S, cpu ticks 1515 to 1536)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796506631165 1796506632913 1796506634292 1796506637121 1796506638501 1796506640788 1796506642417 1796506645124 1796506646626 1796506649001 1796506650709 1796506653288 1796506654790 1796506657209
    CHECK ok 24-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 25-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796506630170.6 ms by the reads' lowest (1796506630203.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 656 reads, 654 flips | none of 13 events paired with a sound | the monitor's samples had gaps (time, ms late against the start): [(1796506632615.2, 3.6), (1796506633084.0, 8.4), (1796506633439.5, 4.1), (1796506640237.7, 9.1), (1796506644534.4, 5.3), (1796506657977.2, 12.3), (1796506658007.7, 19.6), (1796506658173.7, 23.1)] | {"picture": 1796506632380.2, "sound": null, "offset": null, "offset_mixed": null} | {"picture": 1796506633800.8, "sound": null, "offset": null, "offset_mixed": null} | {"picture": 1796506636636.2, "sound": null, "offset": null, "offset_mixed": null} | {"picture": 1796506638004.9, "sound": null, "offset": null, "offset_mixed": null} | {"picture": 1796506640302.3, "sound": n
    CHECK FAIL 27-av-sync-events-min: 0 of 13 events with a sound and a picture (at least 8)
    CHECK FAIL 28-av-sync-early-max: the earliest sound None ms against its picture without the sink's latency (None with it), the median None (at most 45 early)
    CHECK FAIL 29-av-sync-late-max: the latest sound None ms after its picture, the median None (at most 125 late)

