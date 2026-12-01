# Finger suite report — 2026-11-30T15:15:10

Shells: enyo. Scripts: 1. 114 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | grp-j2500-spark | **pass** | 8 ok, 0 failed | CHECK ok 19-av-sync-late-max: the latest sound 24.8 ms after its picture, the median -4.9 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (99581/759080713) jihad (start) running, process 31208
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (99587/710461602) jihad-mochi (start) running, process 19617
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (99593/929027378) jihad-mojo (start) running, process 32052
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

### enyo / grp-j2500-spark — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +4 s, load done at +10 s, 3 content fra
    WAIT ok 11-rect m
    CHECK ok 13-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 15-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 20-plugin: plugin-container 28728: alive (state S, cpu ticks 769 to 783)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796069748810 1796069750190 1796069753019 1796069754398 1796069756685 1796069758315 1796069761022 1796069762523 1796069764898 1796069766607 1796069769185 1796069770687 1796069773107
    CHECK ok 16-sound-onsets-min: 13 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796069747948.4 ms by the reads' lowest (1796069747987.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 672 reads, 668 flips | 13 of 13 events paired: the sound -4.9 ms after its picture at the median, from -20.4 to 24.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796069748162.7, 5.5), (1796069751862.8, 10.1), (1796069775811.7, 17.0), (1796069775972.1, 20.5)] | without the sink's latency: from -20.4 to 24.8 | {"picture": 1796069748753.9, "sound": 1796069748778.7, "offset": 24.8, "offset_mixed": 24.8} | {"picture": 1796069750144.2, "sound": 1796069750159.1, "offset": 14.8, "offset_mixed": 14.8} | {"picture": 1796069752995.8, "sound": 1796069752987.3, "offset": -8.5, "offset_mixed": -8.5} | {"picture": 1796069754365.0, "sound": 1796069754366.6, "offset"
    CHECK ok 17-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 18-av-sync-early-max: the earliest sound -20.4 ms against its picture without the sink's latency (-20.4 with it), the median -4.9 (at most 45 early)
    CHECK ok 19-av-sync-late-max: the latest sound 24.8 ms after its picture, the median -4.9 (at most 125 late)

