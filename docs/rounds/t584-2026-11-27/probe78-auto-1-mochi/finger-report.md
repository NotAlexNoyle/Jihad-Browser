# Finger suite report — 2026-12-05T23:31:10

Shells: mochi. Scripts: 1. 117 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | h264-auto-pause-seek | **pass** | 6 ok, 0 failed | CHECK ok 19-av-sync-late-max: the latest sound 113.8 ms after its picture, the median 82.7 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (561339/989473487) jihad (start) running, process 31524
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (561344/713626522) jihad-mochi (start) running, process 13070
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (561348/768009337) jihad-mojo (start) running, process 6750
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

### mochi / h264-auto-pause-seek — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv%26seek=20%26pa=180%26ra=270%26sa=510: connected at +1
    WAIT ok 13-rect m
    CHECK ok 15-quiet: no line FATAL SIGNAL for 30 s
    CHECK ok 20-plugin: plugin-container 10755: alive (state S, cpu ticks 2623 to 2641)
    SOUND sound: 34.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796531507535 1796531509240 1796531510620 1796531513449 1796531514828 1796531517115 1796531518745 1796531521452 1796531522953 1796531525328 1796531527037 1796531529615 1796531531117 1796531533537
    AVSYNC av-sync: first sample at 1796531506731.1 ms by the reads' lowest (1796531506736.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1091 reads, 1087 flips | 13 of 13 events paired: the sound 82.7 ms after its picture at the median, from 21.4 to 113.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796531508229.2, 6.9), (1796531516169.5, 11.1), (1796531521859.8, 7.5), (1796531525672.8, 12.2), (1796531529787.6, 7.4), (1796531532339.4, 10.5), (1796531534681.6, 6.8), (1796531539900.3, 10.7)] | without the sink's latency: from 21.4 to 113.8 | {"picture": 1796531509213.3, "sound": 1796531509241.9, "offset": 28.6, "offset_mixed": 28.6} | {"picture": 1796531510600.1, "sound": 1796531510621.5, "offset": 21.4, "offset_mixed": 21.4} | {"picture": 1796531513429.9, "sound": 1796531513451.8, "off
    CHECK ok 17-av-sync-flashes-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 18-av-sync-early-max: the earliest sound 21.4 ms against its picture without the sink's latency (21.4 with it), the median 82.7 (at most 45 early)
    CHECK ok 19-av-sync-late-max: the latest sound 113.8 ms after its picture, the median 82.7 (at most 125 late)

