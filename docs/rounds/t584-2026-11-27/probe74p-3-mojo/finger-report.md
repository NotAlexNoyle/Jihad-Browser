# Finger suite report — 2026-12-05T17:31:31

Shells: mojo. Scripts: 1. 123 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | h264-gate-pause-seek | **fail** | 4 ok, 2 failed | CHECK FAIL 23-av-sync-early-max: the earliest sound -145.8 ms against its picture without the sink's latency (-145.8 with it), the median 6.2 (at most 45 early) / CHECK FAIL 24-av-sync-late-max: the latest sound 275.1 ms after its picture, the median 6.2 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (539765/327057815) jihad (start) running, process 9292
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (539771/332490555) jihad-mochi (start) running, process 3229
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (539776/317690553) jihad-mojo (start) running, process 15286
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

### mojo / h264-gate-pause-seek — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv%26seek=20: connected at +1 s, load done at +8 s, 6 con
    WAIT ok 12-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 14 s
    CHECK ok 25-plugin: plugin-container 12887: alive (state S, cpu ticks 2145 to 2167)
    SOUND sound: 38.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796509927227 1796509928932 1796509930312 1796509933141 1796509934520 1796509940603 1796509942232 1796509944939 1796509946441 1796509951007 1796509952509 1796509954929 | tap at 1796509934768 ms: the first sound 5835 ms after it | tap at 1796509938652 ms: the first sound 1951 ms after it | tap at 1796509947571 ms: the first sound 3436 ms after it
    AVSYNC av-sync: first sample at 1796509926352.7 ms by the reads' lowest (1796509926537.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 723 reads, 712 flips | 11 of 11 events paired: the sound 6.2 ms after its picture at the median, from -145.8 to 275.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796509926560.5, 167.9), (1796509928181.4, 171.6), (1796509929922.1, 175.4), (1796509932651.3, 128.9), (1796509932674.9, 96.9), (1796509935209.1, 105.2), (1796509936193.5, 6.0)] | without the sink's latency: from -145.8 to 275.1 | {"picture": 1796509928907.9, "sound": 1796509928921.2, "offset": 13.4, "offset_mixed": 13.4} | {"picture": 1796509930250.2, "sound": 1796509930256.4, "offset": 6.2, "offset_mixed": 6.2} | {"picture": 1796509933093.7, "sound": 1796509933053.5, "offset": -40.2, "offs
    CHECK ok 22-av-sync-flashes-min: 11 of 11 events with a sound and a picture (at least 5)
    CHECK FAIL 23-av-sync-early-max: the earliest sound -145.8 ms against its picture without the sink's latency (-145.8 with it), the median 6.2 (at most 45 early)
    CHECK FAIL 24-av-sync-late-max: the latest sound 275.1 ms after its picture, the median 6.2 (at most 125 late)

