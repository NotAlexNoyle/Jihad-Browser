# Finger suite report — 2026-12-05T23:28:33

Shells: mojo. Scripts: 1. 144 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | h264-sync-mp4 | **fail** | 9 ok, 1 failed | CHECK FAIL 22-wait-text: vmeta never read codec=7 within the bound; frames: kept/mojo-h264-sync-mp4-22-wait-text_.jpg | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (561207/664342549) jihad (start) running, process 31524
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (561212/628918400) jihad-mochi (start) running, process 24188
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (561217/746851435) jihad-mojo (start) running, process 6750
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
DEVICE ok overall: 4% of /tmp used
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

### mojo / h264-sync-mp4 — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-main.mp4: connected at +1 s, load done at +8 s, 8 content 
    WAIT ok 18-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 29 s
    CHECK FAIL 22-wait-text: vmeta never read codec=7 within the bound
    CHECK ok 29-plugin: plugin-container 2746: alive (state S, cpu ticks 2747 to 2768)
    SOUND sound: 28.0 s, peak 27247: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796531353682 1796531355057 1796531357891 1796531359266 1796531361557 1796531363182 1796531365891 1796531367391 1796531369766 1796531371474 1796531374057 1796531375557 1796531377974
    CHECK ok 23-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 24-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 25-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796531353048.6 ms by the reads' lowest (1796531353048.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 1000 reads, 997 flips | 12 of 12 events paired: the sound 62.7 ms after its picture at the median, from 19.9 to 87.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796531358081.3, 4.5), (1796531363904.7, 10.4), (1796531364251.4, 3.9), (1796531372770.8, 8.5), (1796531381068.8, 16.9)] | without the sink's latency: from 19.9 to 87.3 | {"picture": 1796531354996.2, "sound": 1796531355060.1, "offset": 63.9, "offset_mixed": 63.9} | {"picture": 1796531357873.8, "sound": 1796531357893.7, "offset": 19.9, "offset_mixed": 19.9} | {"picture": 1796531359209.8, "sound": 1796531359269.6, "offset": 59.8, "offset_mixed": 59.8} | {"picture": 1796531361523.1, "sound": 179
    CHECK ok 26-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 27-av-sync-early-max: the earliest sound 19.9 ms against its picture without the sink's latency (19.9 with it), the median 62.7 (at most 45 early)
    CHECK ok 28-av-sync-late-max: the latest sound 87.3 ms after its picture, the median 62.7 (at most 125 late)

