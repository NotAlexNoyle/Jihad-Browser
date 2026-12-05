# Finger suite report — 2026-12-05T17:27:16

Shells: mochi. Scripts: 1. 121 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | h264-gate-pause-seek | **fail** | 4 ok, 2 failed | CHECK FAIL 23-av-sync-early-max: the earliest sound -140.2 ms against its picture without the sink's latency (-140.2 with it), the median 46.1 (at most 45 early) / CHECK FAIL 24-av-sync-late-max: the latest sound 300.0 ms after its picture, the median 46.1 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (539511/338997863) jihad (start) running, process 23064
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (539515/764126307) jihad-mochi (start) running, process 3229
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (539520/659633713) jihad-mojo (start) running, process 29176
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

### mochi / h264-gate-pause-seek — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv%26seek=20: connected at +1 s, load done at +9 s, 11 c
    WAIT ok 12-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 14 s
    CHECK ok 25-plugin: plugin-container 646: alive (state S, cpu ticks 2122 to 2143)
    SOUND sound: 38.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796509678738 1796509680442 1796509681822 1796509684651 1796509686030 1796509691930 1796509693560 1796509696267 1796509697768 1796509702497 1796509703999 1796509706419 | tap at 1796509686518 ms: the first sound 5412 ms after it | tap at 1796509690188 ms: the first sound 1742 ms after it | tap at 1796509699090 ms: the first sound 3407 ms after it
    AVSYNC av-sync: first sample at 1796509678258.5 ms by the reads' lowest (1796509678431.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 749 reads, 735 flips | 11 of 11 events paired: the sound 46.1 ms after its picture at the median, from -140.2 to 300.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796509678454.5, 169.0), (1796509679624.3, 174.0), (1796509682838.0, 180.3), (1796509684274.8, 107.5), (1796509687743.2, 22.4), (1796509687800.6, 12.9), (1796509688014.1, 7.3), (1796509697753.3, 3.4)] | without the sink's latency: from -140.2 to 300.0 | {"picture": 1796509680446.5, "sound": 1796509680444.0, "offset": -2.5, "offset_mixed": -2.5} | {"picture": 1796509681777.0, "sound": 1796509681824.2, "offset": 47.2, "offset_mixed": 47.2} | {"picture": 1796509684645.0, "sound": 1796509684584
    CHECK ok 22-av-sync-flashes-min: 11 of 11 events with a sound and a picture (at least 5)
    CHECK FAIL 23-av-sync-early-max: the earliest sound -140.2 ms against its picture without the sink's latency (-140.2 with it), the median 46.1 (at most 45 early)
    CHECK FAIL 24-av-sync-late-max: the latest sound 300.0 ms after its picture, the median 46.1 (at most 125 late)

