# Finger suite report — 2026-12-01T03:36:27

Shells: enyo. Scripts: 1. 111 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | late-spark-a | **fail** | 7 ok, 1 failed | CHECK FAIL 19-av-sync-early-max: the earliest sound -174.4 ms against its picture without the sink's latency (-174.4 with it), the median -6.0 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (144057/613127062) jihad (start) running, process 23098
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (144061/778551802) jihad-mochi (start) running, process 5435
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (144067/309308838) jihad-mojo (start) running, process 6327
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

### enyo / late-spark-a — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +3 s, load done at +10 s, 10 content fr
    WAIT ok 12-rect m
    CHECK ok 14-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 16-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 21-plugin: plugin-container 20297: alive (state S, cpu ticks 757 to 771)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796114227043 1796114229872 1796114231251 1796114233539 1796114235168 1796114237875 1796114239376 1796114241751 1796114243460 1796114246038 1796114247541 1796114249960
    CHECK ok 17-sound-onsets-min: 12 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796114226726.6 ms by the reads' lowest (1796114226745.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 613 reads, 608 flips | 11 of 11 events paired: the sound -6.0 ms after its picture at the median, from -174.4 to 10.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796114226768.5, 3.9), (1796114254741.7, 11.8)] | without the sink's latency: from -174.4 to 10.9 | {"picture": 1796114229870.1, "sound": 1796114229853.6, "offset": -16.5, "offset_mixed": -16.5} | {"picture": 1796114231238.7, "sound": 1796114231233.6, "offset": -5.1, "offset_mixed": -5.1} | {"picture": 1796114233544.4, "sound": 1796114233522.7, "offset": -21.7, "offset_mixed": -21.7} | {"picture": 1796114235141.2, "sound": 1796114235152.0, "offset": 10.9, "offset_mixed": 10.9}
    CHECK ok 18-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK FAIL 19-av-sync-early-max: the earliest sound -174.4 ms against its picture without the sink's latency (-174.4 with it), the median -6.0 (at most 45 early)
    CHECK ok 20-av-sync-late-max: the latest sound 10.9 ms after its picture, the median -6.0 (at most 125 late)

