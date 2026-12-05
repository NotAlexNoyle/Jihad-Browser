# Finger suite report — 2026-12-05T15:19:15

Shells: mochi. Scripts: 1. 115 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | h264-legs | **pass** | 10 ok, 0 failed | CHECK ok 29-av-sync-late-max: the latest sound 68.6 ms after its picture, the median 35.1 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (531819/949256390) jihad (start) running, process 29405
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (531826/134407945) jihad-mochi (start) running, process 8889
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (531831/586613129) jihad-mojo (start) running, process 2988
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

### mochi / h264-legs — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +10 s, 5 content fra
    WAIT ok 19-rect m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 23-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 30-plugin: plugin-container 6526: alive (state S, cpu ticks 2189 to 2210)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796501995141 1796501996846 1796501998226 1796502001055 1796502002434 1796502004722 1796502006351 1796502009058 1796502010559 1796502012934 1796502014643 1796502017221 1796502018724 1796502021143
    CHECK ok 24-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 25-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796501994686.5 ms by the reads' lowest (1796501994696.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 766 reads, 760 flips | 13 of 13 events paired: the sound 35.1 ms after its picture at the median, from -19.1 to 68.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796501995203.7, 6.4), (1796502007151.4, 10.4), (1796502019016.3, 7.1), (1796502022491.9, 11.2), (1796502022529.7, 21.3), (1796502022601.6, 26.2), (1796502022720.4, 30.7)] | without the sink's latency: from -19.1 to 68.6 | {"picture": 1796501996829.6, "sound": 1796501996842.3, "offset": 12.7, "offset_mixed": 12.7} | {"picture": 1796501998181.3, "sound": 1796501998221.9, "offset": 40.6, "offset_mixed": 40.6} | {"picture": 1796502001030.5, "sound": 1796502001051.1, "offset": 20.6, "offset_mixed
    CHECK ok 27-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 28-av-sync-early-max: the earliest sound -19.1 ms against its picture without the sink's latency (-19.1 with it), the median 35.1 (at most 45 early)
    CHECK ok 29-av-sync-late-max: the latest sound 68.6 ms after its picture, the median 35.1 (at most 125 late)

