# Finger suite report — 2026-12-01T06:08:53

Shells: mochi. Scripts: 1. 101 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | gap-spark | **pass** | 8 ok, 0 failed | CHECK ok 21-av-sync-late-max: the latest sound 7.3 ms after its picture, the median -9.5 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (153195/39466033) jihad (start) running, process 23864
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (153199/514382033) jihad-mochi (start) running, process 4237
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (153203/717554179) jihad-mojo (start) running, process 14631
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

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +8 s, 7 content fra
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 17-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 22-plugin: plugin-container 1305: alive (state S, cpu ticks 752 to 765)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796123368846 1796123370225 1796123373054 1796123374434 1796123376721 1796123378350 1796123381057 1796123382559 1796123384934 1796123386642 1796123389221 1796123390723 1796123393142
    CHECK ok 18-sound-onsets-min: 13 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796123367597.9 ms by the reads' lowest (1796123367597.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 665 reads, 661 flips | 12 of 12 events paired: the sound -9.5 ms after its picture at the median, from -34.9 to 7.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796123368140.9, 5.3), (1796123371160.5, 8.5), (1796123390975.0, 11.9), (1796123395116.9, 16.8), (1796123395469.2, 20.4)] | without the sink's latency: from -34.9 to 7.3 | {"picture": 1796123370227.7, "sound": 1796123370231.1, "offset": 3.4, "offset_mixed": 3.4} | {"picture": 1796123373070.5, "sound": 1796123373060.7, "offset": -9.8, "offset_mixed": -9.8} | {"picture": 1796123374449.1, "sound": 1796123374440.0, "offset": -9.2, "offset_mixed": -9.2} | {"picture": 1796123376741.5, "sound": 17961
    CHECK ok 19-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 20-av-sync-early-max: the earliest sound -34.9 ms against its picture without the sink's latency (-34.9 with it), the median -9.5 (at most 45 early)
    CHECK ok 21-av-sync-late-max: the latest sound 7.3 ms after its picture, the median -9.5 (at most 125 late)

