# Finger suite report — 2026-12-05T14:43:53

Shells: mojo. Scripts: 1. 111 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | h264-legs | **fail** | 9 ok, 1 failed | CHECK FAIL 25-sound-dropouts: dropouts 1 in 28.003 s (at most 0) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (529696/843320506) jihad (start) running, process 1884
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (529702/660789394) jihad-mochi (start) running, process 28067
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (529707/851103318) jihad-mojo (start) running, process 7887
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

### mojo / h264-legs — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 7 content frame
    WAIT ok 19-rect m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 23-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 30-plugin: plugin-container 5467: alive (state S, cpu ticks 2369 to 2389)
    SOUND sound: 28.0 s, peak 26375: dropouts 1, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | dropout at 1796499895120 ms, 47.9 ms long | onsets at ms: 1796499872987 1796499874692 1796499876071 1796499878901 1796499880280 1796499882567 1796499884196 1796499886904 1796499888405 1796499890780 1796499892488 1796499895067 1796499896617 1796499899036
    CHECK ok 24-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK FAIL 25-sound-dropouts: dropouts 1 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796499872690.7 ms by the reads' lowest (1796499872692.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 715 reads, 708 flips | 12 of 12 events paired: the sound 31.4 ms after its picture at the median, from -10.0 to 87.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796499873702.7, 4.3), (1796499876255.0, 7.5), (1796499883606.2, 11.7), (1796499885482.0, 7.3), (1796499890704.2, 10.8), (1796499900743.4, 49.3)] | without the sink's latency: from -10.0 to 87.4 | {"picture": 1796499876019.8, "sound": 1796499876075.0, "offset": 55.1, "offset_mixed": 55.1} | {"picture": 1796499878883.1, "sound": 1796499878908.1, "offset": 25.0, "offset_mixed": 25.0} | {"picture": 1796499880279.1, "sound": 1796499880287.3, "offset": 8.2, "offset_mixed": 8.2} | {"picture": 17964
    CHECK ok 27-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 28-av-sync-early-max: the earliest sound -10.0 ms against its picture without the sink's latency (-10.0 with it), the median 31.4 (at most 45 early)
    CHECK ok 29-av-sync-late-max: the latest sound 87.4 ms after its picture, the median 31.4 (at most 125 late)

