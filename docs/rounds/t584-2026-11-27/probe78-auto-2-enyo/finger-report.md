# Finger suite report — 2026-12-05T23:33:10

Shells: enyo. Scripts: 1. 121 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | h264-auto-pause-seek | **pass** | 6 ok, 0 failed | CHECK ok 19-av-sync-late-max: the latest sound 76.4 ms after its picture, the median 64.5 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (561462/37470648) jihad (start) running, process 19181
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (561467/91396573) jihad-mochi (start) running, process 13070
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (561473/334674794) jihad-mojo (start) running, process 6750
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

### enyo / h264-auto-pause-seek — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv%26seek=20%26pa=180%26ra=270%26sa=510: connected at +3 
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 30 s
    CHECK ok 20-plugin: plugin-container 16653: alive (state S, cpu ticks 2648 to 2667)
    SOUND sound: 34.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796531630394 1796531631774 1796531634603 1796531635982 1796531638270 1796531639899 1796531642606 1796531644107 1796531646482 1796531648191 1796531650769 1796531652272 1796531654691
    AVSYNC av-sync: first sample at 1796531629730.1 ms by the reads' lowest (1796531629768.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 1032 reads, 1026 flips | 11 of 11 events paired: the sound 64.5 ms after its picture at the median, from 41.9 to 76.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796531632500.8, 4.9), (1796531634308.5, 10.0), (1796531643174.1, 6.8), (1796531663580.6, 12.3), (1796531663741.4, 17.3), (1796531663767.8, 20.4)] | without the sink's latency: from 41.9 to 76.4 | {"picture": 1796531634497.5, "sound": 1796531634573.0, "offset": 75.5, "offset_mixed": 75.5} | {"picture": 1796531635882.3, "sound": 1796531635946.8, "offset": 64.5, "offset_mixed": 64.5} | {"picture": 1796531638192.3, "sound": 1796531638234.2, "offset": 41.9, "offset_mixed": 41.9} | {"picture": 17
    CHECK ok 17-av-sync-flashes-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 18-av-sync-early-max: the earliest sound 41.9 ms against its picture without the sink's latency (41.9 with it), the median 64.5 (at most 45 early)
    CHECK ok 19-av-sync-late-max: the latest sound 76.4 ms after its picture, the median 64.5 (at most 125 late)

