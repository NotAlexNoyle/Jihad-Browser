# Finger suite report — 2026-12-01T19:31:03

Shells: mojo. Scripts: 1. 140 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | legs-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 45-av-sync-early-max: the earliest sound -60.3 ms against its picture without the sink's latency (-60.3 with it), the median 49.0 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (201359/538209443) jihad (start) running, process 8756
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (201365/123169590) jihad-mochi (start) running, process 15139
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (201371/336609589) jihad-mojo (start) running, process 21551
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

### mojo / legs-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 18546: alive (state S, cpu ticks 446 to 463)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796171505552 1796171508919 1796171512100 1796171515629 1796171518787 1796171522061 1796171525265 1796171528539 1796171532138 1796171535389 | tap at 1796171505199 ms: the first sound 353 ms after it | tap at 1796171508609 ms: the first sound 310 ms after it | tap at 1796171511750 ms: the first sound 350 ms after it | tap at 1796171515295 ms: the first sound 334 ms after it | tap at 1796171518466 ms: the first sound 321 ms after it | tap at 1796171521686 ms: the first sound 375 ms after it | tap at 1796171524949 ms: the first sound 316 ms after it | tap at 1796171528180 ms: the first sound 359 ms after it | tap at 1796171531806 ms: the first sound 332 ms after it | tap at 1796171535039 ms: the first sound 350 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796171503339.4 ms by the reads' lowest (1796171503579.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 358 reads, 332 flips | 10 of 10 events paired: the sound 49.0 ms after its picture at the median, from -60.3 to 77.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796171505604.9, 5.1), (1796171507995.6, 8.8), (1796171519585.1, 12.5), (1796171519723.6, 9.2), (1796171539993.7, 12.3), (1796171554554.6, 8.5), (1796171558664.2, 12.2), (1796171559315.1, 15.6)] | without the sink's latency: from -60.3 to 77.8 | a tap's first changed picture 50.1 ms after it at the median, 173.3 at most | {"tap": 1796171505199.0, "picture_wait": 173.3, "sound_wait": 112.9, "offset": -60.3, "offset_mixed": -60.3} | {"tap": 1796171508609.0, "picture_wait": 50.0, "sound_wait": 7
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 45-av-sync-early-max: the earliest sound -60.3 ms against its picture without the sink's latency (-60.3 with it), the median 49.0 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 77.8 ms after its picture, the median 49.0 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 50.1 ms after it at the median, 173.3 at most (at most 250)

