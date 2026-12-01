# Finger suite report — 2026-12-01T07:24:15

Shells: mochi. Scripts: 1. 119 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | gap-spark | **pass** | 8 ok, 0 failed | CHECK ok 21-av-sync-late-max: the latest sound 33.3 ms after its picture, the median -3.3 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (157730/690388266) jihad (start) running, process 1085
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (157736/574849745) jihad-mochi (start) running, process 7084
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (157741/686891819) jihad-mojo (start) running, process 32714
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

### mochi / gap-spark — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +10 s, 8 content fr
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 17-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 22-plugin: plugin-container 4730: alive (state S, cpu ticks 775 to 798)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796127896725 1796127898105 1796127900934 1796127902313 1796127904601 1796127906230 1796127908937 1796127910438 1796127912813 1796127914522 1796127917100 1796127918603 1796127921022
    CHECK ok 18-sound-onsets-min: 13 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796127895933.2 ms by the reads' lowest (1796127895968.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 671 reads, 667 flips | 13 of 13 events paired: the sound -3.3 ms after its picture at the median, from -32.1 to 33.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796127896481.2, 4.9), (1796127896800.8, 8.5), (1796127923741.9, 14.4), (1796127923770.4, 19.7), (1796127923963.0, 26.6)] | without the sink's latency: from -32.1 to 33.3 | {"picture": 1796127896664.3, "sound": 1796127896695.4, "offset": 31.0, "offset_mixed": 31.0} | {"picture": 1796127898043.0, "sound": 1796127898076.3, "offset": 33.3, "offset_mixed": 33.3} | {"picture": 1796127900920.8, "sound": 1796127900905.5, "offset": -15.3, "offset_mixed": -15.3} | {"picture": 1796127902290.3, "sound":
    CHECK ok 19-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 20-av-sync-early-max: the earliest sound -32.1 ms against its picture without the sink's latency (-32.1 with it), the median -3.3 (at most 45 early)
    CHECK ok 21-av-sync-late-max: the latest sound 33.3 ms after its picture, the median -3.3 (at most 125 late)

