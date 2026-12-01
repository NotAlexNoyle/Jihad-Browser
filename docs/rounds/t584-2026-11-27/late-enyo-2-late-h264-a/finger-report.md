# Finger suite report — 2026-11-30T14:53:22

Shells: enyo. Scripts: 1. 114 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | late-h264-a | **fail** | 7 ok, 1 failed | CHECK FAIL 19-av-sync-early-max: the earliest sound -123.2 ms against its picture without the sink's latency (-123.2 with it), the median 29.8 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (98276/722499633) jihad (start) running, process 25021
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (98281/826318150) jihad-mochi (start) running, process 24060
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (98286/209331928) jihad-mojo (start) running, process 28277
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

### enyo / late-h264-a — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +9 s, 6 content frame
    WAIT ok 12-rect m
    CHECK ok 14-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 16-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 21-plugin: plugin-container 22374: alive (state S, cpu ticks 2457 to 2471)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796068441133 1796068443962 1796068445342 1796068447629 1796068449258 1796068451965 1796068453467 1796068455841 1796068457550 1796068460129 1796068461631 1796068464050
    CHECK ok 17-sound-onsets-min: 12 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796068440654.7 ms by the reads' lowest (1796068440681.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 831 reads, 818 flips | 11 of 11 events paired: the sound 29.8 ms after its picture at the median, from -123.2 to 97.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796068446467.5, 4.0), (1796068461707.2, 8.2), (1796068462766.4, 3.8), (1796068468668.6, 10.6)] | without the sink's latency: from -123.2 to 97.3 | {"picture": 1796068443947.5, "sound": 1796068443937.4, "offset": -10.1, "offset_mixed": -10.1} | {"picture": 1796068445337.1, "sound": 1796068445316.7, "offset": -20.5, "offset_mixed": -20.5} | {"picture": 1796068447508.2, "sound": 1796068447605.6, "offset": 97.3, "offset_mixed": 97.3} | {"picture": 1796068449358.0, "sound": 1796068449234.8, "off
    CHECK ok 18-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK FAIL 19-av-sync-early-max: the earliest sound -123.2 ms against its picture without the sink's latency (-123.2 with it), the median 29.8 (at most 45 early)
    CHECK ok 20-av-sync-late-max: the latest sound 97.3 ms after its picture, the median 29.8 (at most 125 late)

