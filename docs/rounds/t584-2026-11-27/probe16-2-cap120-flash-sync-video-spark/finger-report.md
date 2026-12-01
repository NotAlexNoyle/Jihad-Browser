# Finger suite report — 2026-12-01T02:31:19

Shells: enyo. Scripts: 1. 108 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | cap120-flash-sync-video-spark | **fail** | 9 ok, 1 failed | CHECK FAIL 28-av-sync-early-max: the earliest sound -70.2 ms against its picture without the sink's latency (-70.2 with it), the median 0.6 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (140146/436409597) jihad (start) running, process 16718
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (140150/823061596) jihad-mochi (start) running, process 27288
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (140156/512281595) jihad-mojo (start) running, process 31221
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

### enyo / cap120-flash-sync-video-spark — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +9 s, 9 content fram
    WAIT ok 19-rect m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 23-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 30-plugin: plugin-container 14109: alive (state S, cpu ticks 748 to 761)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796110317537 1796110318917 1796110321746 1796110323125 1796110325413 1796110327042 1796110329749 1796110331250 1796110333625 1796110335334 1796110337912 1796110339414 1796110341834
    CHECK ok 24-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 25-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796110317204.7 ms by the reads' lowest (1796110317204.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 636 reads, 625 flips | 12 of 12 events paired: the sound 0.6 ms after its picture at the median, from -70.2 to 33.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796110319077.2, 3.5), (1796110330016.7, 7.1), (1796110345198.2, 13.5), (1796110345226.6, 18.6)] | without the sink's latency: from -70.2 to 33.8 | {"picture": 1796110318886.0, "sound": 1796110318919.8, "offset": 33.8, "offset_mixed": 33.8} | {"picture": 1796110321756.4, "sound": 1796110321750.2, "offset": -6.2, "offset_mixed": -6.2} | {"picture": 1796110323121.6, "sound": 1796110323129.4, "offset": 7.9, "offset_mixed": 7.9} | {"picture": 1796110325417.7, "sound": 1796110325417.1, "offset": -0
    CHECK ok 27-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK FAIL 28-av-sync-early-max: the earliest sound -70.2 ms against its picture without the sink's latency (-70.2 with it), the median 0.6 (at most 45 early)
    CHECK ok 29-av-sync-late-max: the latest sound 33.8 ms after its picture, the median 0.6 (at most 125 late)

