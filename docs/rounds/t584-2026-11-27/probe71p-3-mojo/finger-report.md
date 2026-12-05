# Finger suite report — 2026-12-05T15:59:11

Shells: mojo. Scripts: 1. 123 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | h264-gate-pause-seek | **fail** | 5 ok, 1 failed | CHECK FAIL 23-av-sync-early-max: the earliest sound -88.3 ms against its picture without the sink's latency (-88.3 with it), the median 50.7 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (534225/614715332) jihad (start) running, process 20695
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (534229/909748812) jihad-mochi (start) running, process 14708
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (534235/451367034) jihad-mojo (start) running, process 26657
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
    CHECK ok 25-plugin: plugin-container 24174: alive (state S, cpu ticks 2368 to 2388)
    SOUND sound: 38.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1796504389153 1796504391982 1796504393361 1796504401139 1796504403846 1796504405347 1796504407722 1796504409430 1796504412387 1796504413889 1796504416308 | tap at 1796504395111 ms: the first sound 6028 ms after it | tap at 1796504399010 ms: the first sound 2129 ms after it | tap at 1796504408948 ms: the first sound 482 ms after it
    AVSYNC av-sync: first sample at 1796504388117.6 ms by the reads' lowest (1796504388321.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 718 reads, 708 flips | 9 of 11 events paired: the sound 50.7 ms after its picture at the median, from -88.3 to 100.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796504388344.4, 174.3), (1796504392863.6, 113.2), (1796504393023.0, 88.5), (1796504395568.9, 105.9), (1796504396569.2, 10.9), (1796504396766.3, 5.9), (1796504426162.7, 34.0)] | without the sink's latency: from -88.3 to 100.7 | {"picture": 1796504391912.2, "sound": 1796504391867.2, "offset": -45.0, "offset_mixed": -45.0} | {"picture": 1796504393334.8, "sound": 1796504393246.5, "offset": -88.3, "offset_mixed": -88.3} | {"picture": 1796504399323.1, "sound": null, "offset": null, "offset_mixed":
    CHECK ok 22-av-sync-flashes-min: 9 of 11 events with a sound and a picture (at least 5)
    CHECK FAIL 23-av-sync-early-max: the earliest sound -88.3 ms against its picture without the sink's latency (-88.3 with it), the median 50.7 (at most 45 early)
    CHECK ok 24-av-sync-late-max: the latest sound 100.7 ms after its picture, the median 50.7 (at most 125 late)

