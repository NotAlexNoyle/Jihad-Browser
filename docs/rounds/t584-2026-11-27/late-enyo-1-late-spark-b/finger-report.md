# Finger suite report — 2026-11-30T14:43:54

Shells: enyo. Scripts: 1. 109 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | late-spark-b | **pass** | 8 ok, 0 failed | CHECK ok 20-av-sync-late-max: the latest sound 29.1 ms after its picture, the median 1.7 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (97701/343958707) jihad (start) running, process 26562
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (97706/774372188) jihad-mochi (start) running, process 24060
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (97711/612389668) jihad-mojo (start) running, process 28277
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

### enyo / late-spark-b — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +8 s, 4 content fram
    WAIT ok 12-rect m
    CHECK ok 14-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 16-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 21-plugin: plugin-container 23955: alive (state S, cpu ticks 764 to 777)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796067868777 1796067870157 1796067872986 1796067874365 1796067876653 1796067878282 1796067880989 1796067882490 1796067884865 1796067886574 1796067889152 1796067890655 1796067893074
    CHECK ok 17-sound-onsets-min: 13 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796067868020.6 ms by the reads' lowest (1796067868020.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 658 reads, 652 flips | 12 of 12 events paired: the sound 1.7 ms after its picture at the median, from -24.0 to 29.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796067868103.7, 6.4), (1796067872563.5, 9.5), (1796067895203.3, 13.0), (1796067895721.0, 18.5), (1796067895915.8, 30.6), (1796067896072.8, 48.9)] | without the sink's latency: from -24.0 to 29.1 | {"picture": 1796067870136.2, "sound": 1796067870165.3, "offset": 29.1, "offset_mixed": 29.1} | {"picture": 1796067873007.6, "sound": 1796067872996.3, "offset": -11.3, "offset_mixed": -11.3} | {"picture": 1796067874372.6, "sound": 1796067874375.5, "offset": 2.9, "offset_mixed": 2.9} | {"picture": 179
    CHECK ok 18-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 19-av-sync-early-max: the earliest sound -24.0 ms against its picture without the sink's latency (-24.0 with it), the median 1.7 (at most 45 early)
    CHECK ok 20-av-sync-late-max: the latest sound 29.1 ms after its picture, the median 1.7 (at most 125 late)

