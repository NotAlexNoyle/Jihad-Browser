# Finger suite report — 2026-12-01T12:47:27

Shells: mochi. Scripts: 1. 119 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | gap-h264 | **fail** | 7 ok, 1 failed | CHECK FAIL 20-av-sync-early-max: the earliest sound -92.9 ms against its picture without the sink's latency (-92.9 with it), the median 7.1 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (177123/557983916) jihad (start) running, process 32444
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (177128/351431618) jihad-mochi (start) running, process 14086
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (177134/769846728) jihad-mojo (start) running, process 8150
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

### mochi / gap-h264 — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 9 content fram
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 17-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 22-plugin: plugin-container 11671: alive (state S, cpu ticks 2514 to 2529)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796147289276 1796147292105 1796147293484 1796147295772 1796147297401 1796147300108 1796147301609 1796147303984 1796147305693 1796147308271 1796147309774 1796147312193
    CHECK ok 18-sound-onsets-min: 12 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796147288875.5 ms by the reads' lowest (1796147288905.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 783 reads, 777 flips | 11 of 11 events paired: the sound 7.1 ms after its picture at the median, from -92.9 to 41.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796147292456.8, 3.3), (1796147302012.1, 6.5), (1796147302748.9, 3.3), (1796147307344.5, 8.1), (1796147316676.4, 5.0), (1796147316865.4, 9.8), (1796147316897.0, 18.2)] | without the sink's latency: from -92.9 to 41.2 | {"picture": 1796147292144.5, "sound": 1796147292076.4, "offset": -68.0, "offset_mixed": -68.0} | {"picture": 1796147293427.1, "sound": 1796147293458.3, "offset": 31.2, "offset_mixed": 31.2} | {"picture": 1796147295759.5, "sound": 1796147295746.3, "offset": -13.2, "offset_mixed":
    CHECK ok 19-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK FAIL 20-av-sync-early-max: the earliest sound -92.9 ms against its picture without the sink's latency (-92.9 with it), the median 7.1 (at most 45 early)
    CHECK ok 21-av-sync-late-max: the latest sound 41.2 ms after its picture, the median 7.1 (at most 125 late)

