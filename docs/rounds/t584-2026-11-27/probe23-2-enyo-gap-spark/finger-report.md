# Finger suite report — 2026-12-01T07:13:48

Shells: enyo. Scripts: 1. 124 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | gap-spark | **pass** | 8 ok, 0 failed | CHECK ok 21-av-sync-late-max: the latest sound 3.9 ms after its picture, the median -0.4 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (157110/901547498) jihad (start) running, process 10136
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (157116/780406311) jihad-mochi (start) running, process 31777
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (157121/591768681) jihad-mojo (start) running, process 32714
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

### enyo / gap-spark — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +10 s, 15 content fr
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 17-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 22-plugin: plugin-container 7696: alive (state S, cpu ticks 758 to 778)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 9 | onsets at ms: 1796127276965 1796127278595 1796127281302 1796127282803 1796127285178 1796127286886 1796127289465 1796127290967 1796127293386
    CHECK ok 18-sound-onsets-min: 9 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796127276175.8 ms by the reads' lowest (1796127276196.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 9 sounds, 498 reads, 491 flips | 8 of 8 events paired: the sound -0.4 ms after its picture at the median, from -12.9 to 3.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796127276219.7, 5.2), (1796127304167.5, 11.6), (1796127304197.2, 18.1)] | without the sink's latency: from -12.9 to 3.9 | {"picture": 1796127278587.9, "sound": 1796127278575.0, "offset": -12.9, "offset_mixed": -12.9} | {"picture": 1796127281280.8, "sound": 1796127281282.7, "offset": 1.9, "offset_mixed": 1.9} | {"picture": 1796127282783.3, "sound": 1796127282782.6, "offset": -0.7, "offset_mixed": -0.7} | {"picture": 1796127285160.0, "sound": 1796127285157.5, "offset": -2.4, "offset_mixed": -2.4}
    CHECK ok 19-av-sync-events-min: 8 of 8 events with a sound and a picture (at least 8)
    CHECK ok 20-av-sync-early-max: the earliest sound -12.9 ms against its picture without the sink's latency (-12.9 with it), the median -0.4 (at most 45 early)
    CHECK ok 21-av-sync-late-max: the latest sound 3.9 ms after its picture, the median -0.4 (at most 125 late)

