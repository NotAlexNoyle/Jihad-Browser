# Finger suite report — 2026-12-05T16:42:13

Shells: mochi. Scripts: 1. 116 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | h264-legs | **fail** | 7 ok, 3 failed | CHECK FAIL 27-av-sync-events-min: 0 of 13 events with a sound and a picture (at least 8) / CHECK FAIL 28-av-sync-early-max: the earliest sound None ms against its picture without the sink's latency (None with it), the median None (at most 45 early) / CHECK FAIL 29-av-sync-late-max: the latest sound  | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (536801/598027722) jihad (start) running, process 22289
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (536805/768909943) jihad-mochi (start) running, process 1746
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (536811/632676165) jihad-mojo (start) running, process 28133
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

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +9 s, 10 content fra
    WAIT ok 19-rect m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 23-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 30-plugin: plugin-container 31689: alive (state S, cpu ticks 1520 to 1544)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796506972320 1796506974025 1796506975404 1796506978234 1796506979613 1796506981900 1796506983530 1796506986237 1796506987738 1796506990113 1796506991821 1796506994400 1796506995902 1796506998321
    CHECK ok 24-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 25-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796506971425.7 ms by the reads' lowest (1796506971428.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 652 reads, 649 flips | none of 13 events paired with a sound | the monitor's samples had gaps (time, ms late against the start): [(1796506974821.9, 3.5), (1796506983092.0, 6.8), (1796506994206.4, 10.9), (1796506994333.2, 7.2), (1796506995123.0, 4.1), (1796506999231.3, 11.3), (1796506999263.5, 15.2), (1796506999454.5, 25.5)] | {"picture": 1796506973520.5, "sound": null, "offset": null, "offset_mixed": null} | {"picture": 1796506974893.8, "sound": null, "offset": null, "offset_mixed": null} | {"picture": 1796506977790.3, "sound": null, "offset": null, "offset_mixed": null} | {"picture": 1796506979151.3, "sound": null, "offset": null, "offset_mixed": null} | {"picture": 1796506981459.2, "sound": 
    CHECK FAIL 27-av-sync-events-min: 0 of 13 events with a sound and a picture (at least 8)
    CHECK FAIL 28-av-sync-early-max: the earliest sound None ms against its picture without the sink's latency (None with it), the median None (at most 45 early)
    CHECK FAIL 29-av-sync-late-max: the latest sound None ms after its picture, the median None (at most 125 late)

