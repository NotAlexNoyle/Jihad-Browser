# Finger suite report — 2026-11-29T13:33:03

Shells: mochi. Scripts: 1. 110 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | flash-sync-video-spark | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -151.9 ms against its picture without the sink's latency (-151.9 with it), the median -3.4 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (07052/318570191) jihad (start) running, process 7018
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (07057/299010191) jihad-mochi (start) running, process 26892
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (07061/886254190) jihad-mojo (start) running, process 14814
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

### mochi / flash-sync-video-spark — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +8 s, 6 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 24197: alive (state S, cpu ticks 763 to 776)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1795977218469 1795977219849 1795977222678 1795977224057 1795977226345 1795977227974 1795977230681 1795977232182 1795977234557 1795977236266 1795977238844 1795977240347 1795977242766
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795977218360.8 ms by the reads' lowest (1795977218381.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 636 reads, 628 flips | 12 of 12 events paired: the sound -3.4 ms after its picture at the median, from -151.9 to 3.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795977223600.7, 4.3), (1795977246243.4, 10.5), (1795977246403.9, 39.8)] | without the sink's latency: from -151.9 to 3.0 | {"picture": 1795977219980.6, "sound": 1795977219828.7, "offset": -151.9, "offset_mixed": -151.9} | {"picture": 1795977222666.5, "sound": 1795977222659.1, "offset": -7.4, "offset_mixed": -7.4} | {"picture": 1795977224037.5, "sound": 1795977224040.5, "offset": 3.0, "offset_mixed": 3.0} | {"picture": 1795977226324.7, "sound": 1795977226324.6, "offset": -0.1, "offset_mixed":
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -151.9 ms against its picture without the sink's latency (-151.9 with it), the median -3.4 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 3.0 ms after its picture, the median -3.4 (at most 125 late)

