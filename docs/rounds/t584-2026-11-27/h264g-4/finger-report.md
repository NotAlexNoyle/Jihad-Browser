# Finger suite report — 2026-12-01T12:53:35

Shells: mochi. Scripts: 1. 125 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | gap-h264 | **pass** | 8 ok, 0 failed | CHECK ok 21-av-sync-late-max: the latest sound 66.7 ms after its picture, the median 19.1 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (177498/605378065) jihad (start) running, process 32444
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (177504/176499693) jihad-mochi (start) running, process 32098
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (177508/372569027) jihad-mojo (start) running, process 8150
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

### mochi / gap-h264 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +10 s, 6 content fra
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 17-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 22-plugin: plugin-container 29602: alive (state S, cpu ticks 2509 to 2525)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1796147663616 1796147664995 1796147667283 1796147668912 1796147671619 1796147673120 1796147675495 1796147677204 1796147679782 1796147681284 1796147683704
    CHECK ok 18-sound-onsets-min: 11 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796147662910.8 ms by the reads' lowest (1796147662935.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 685 reads, 676 flips | 8 of 8 events paired: the sound 19.1 ms after its picture at the median, from -5.8 to 66.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796147665899.4, 3.5), (1796147668560.7, 7.0), (1796147681684.3, 3.7), (1796147683421.9, 7.1), (1796147690278.8, 3.5), (1796147690738.7, 10.4), (1796147690932.0, 20.4)] | without the sink's latency: from -5.8 to 66.7 | {"picture": 1796147668871.4, "sound": 1796147668889.9, "offset": 18.6, "offset_mixed": 18.6} | {"picture": 1796147671590.4, "sound": 1796147671597.0, "offset": 6.6, "offset_mixed": 6.6} | {"picture": 1796147673065.2, "sound": 1796147673100.9, "offset": 35.7, "offset_mixed": 35.7} 
    CHECK ok 19-av-sync-events-min: 8 of 8 events with a sound and a picture (at least 8)
    CHECK ok 20-av-sync-early-max: the earliest sound -5.8 ms against its picture without the sink's latency (-5.8 with it), the median 19.1 (at most 45 early)
    CHECK ok 21-av-sync-late-max: the latest sound 66.7 ms after its picture, the median 19.1 (at most 125 late)

