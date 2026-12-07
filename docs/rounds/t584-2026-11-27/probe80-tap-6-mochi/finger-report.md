# Finger suite report — 2026-12-06T00:38:47

Shells: mochi. Scripts: 1. 145 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | legs-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 47.8 ms after it at the median, 92.7 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (565425/974183806) jihad (start) running, process 23130
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (565430/550875510) jihad-mochi (start) running, process 11644
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (565435/446846916) jihad-mojo (start) running, process 4299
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

### mochi / legs-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +3 s, load done at +11 s, 13 content frames at +11 s; the GPU path, frames 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 7863: alive (state S, cpu ticks 435 to 453)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796535570687 1796535573868 1796535576863 1796535580137 1796535583458 1796535586732 1796535590099 1796535593373 1796535596786 1796535600130 | tap at 1796535570352 ms: the first sound 335 ms after it | tap at 1796535573556 ms: the first sound 312 ms after it | tap at 1796535576537 ms: the first sound 326 ms after it | tap at 1796535579791 ms: the first sound 346 ms after it | tap at 1796535583093 ms: the first sound 365 ms after it | tap at 1796535586399 ms: the first sound 333 ms after it | tap at 1796535589732 ms: the first sound 367 ms after it | tap at 1796535593035 ms: the first sound 338 ms after it | tap at 1796535596449 ms: the first sound 337 ms after it | tap at 1796535599756 ms: the first sound 374 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796535568711.6 ms by the reads' lowest (1796535568959.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 347 reads, 331 flips | 10 of 10 events paired: the sound 50.8 ms after its picture at the median, from -5.5 to 94.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796535571304.6, 4.1), (1796535573833.8, 7.5), (1796535606947.6, 11.6), (1796535620555.0, 8.3), (1796535623596.0, 12.3), (1796535624716.4, 21.5), (1796535624748.3, 30.1)] | without the sink's latency: from -5.5 to 94.2 | a tap's first changed picture 47.8 ms after it at the median, 92.7 at most | {"tap": 1796535570352.0, "picture_wait": 92.7, "sound_wait": 87.3, "offset": -5.5, "offset_mixed": -5.5} | {"tap": 1796535573556.0, "picture_wait": 57.7, "sound_wait": 71.6, "offset": 13.8, "offset_mi
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound -5.5 ms against its picture without the sink's latency (-5.5 with it), the median 50.8 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 94.2 ms after its picture, the median 50.8 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 47.8 ms after it at the median, 92.7 at most (at most 250)

