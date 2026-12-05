# Finger suite report — 2026-12-05T14:32:22

Shells: mojo. Scripts: 1. 118 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | h264-legs | **fail** | 9 ok, 1 failed | CHECK FAIL 29-av-sync-late-max: the latest sound 204.2 ms after its picture, the median 56.8 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (529011/342050713) jihad (start) running, process 30840
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (529016/951302712) jihad-mochi (start) running, process 24906
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (529023/108281525) jihad-mojo (start) running, process 4508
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

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 10 content fram
    WAIT ok 19-rect m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 23-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 30-plugin: plugin-container 2041: alive (state S, cpu ticks 2357 to 2376)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796499184099 1796499185479 1796499188308 1796499189687 1796499191975 1796499193604 1796499196311 1796499197812 1796499200187 1796499201896 1796499204474 1796499205976 1796499208396
    CHECK ok 24-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 25-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796499183406.2 ms by the reads' lowest (1796499183406.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 729 reads, 724 flips | 10 of 10 events paired: the sound 56.8 ms after its picture at the median, from 10.3 to 204.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796499187139.0, 5.9), (1796499211375.8, 10.5), (1796499211426.7, 17.3)] | without the sink's latency: from 10.3 to 204.2 | {"picture": 1796499185469.7, "sound": 1796499185480.0, "offset": 10.3, "offset_mixed": 10.3} | {"picture": 1796499188299.9, "sound": 1796499188311.1, "offset": 11.2, "offset_mixed": 11.2} | {"picture": 1796499189571.2, "sound": 1796499189690.3, "offset": 119.2, "offset_mixed": 119.2} | {"picture": 1796499191932.7, "sound": 1796499191980.3, "offset": 47.6, "offset_mixed":
    CHECK ok 27-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 28-av-sync-early-max: the earliest sound 10.3 ms against its picture without the sink's latency (10.3 with it), the median 56.8 (at most 45 early)
    CHECK FAIL 29-av-sync-late-max: the latest sound 204.2 ms after its picture, the median 56.8 (at most 125 late)

