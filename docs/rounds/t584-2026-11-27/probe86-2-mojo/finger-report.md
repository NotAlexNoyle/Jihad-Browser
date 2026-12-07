# Finger suite report — 2026-12-06T08:52:49

Shells: mojo. Scripts: 1. 176 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | legs-keys-gc | **pass** | 11 ok, 0 failed | CHECK ok 53-av-sync-picture-wait-max: a tap's first changed picture 47.5 ms after it at the median, 72.5 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (595096/405797614) jihad (start) running, process 23204
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (595101/679110650) jihad-mochi (start) running, process 27408
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (595106/247605463) jihad-mojo (start) running, process 12566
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

### mojo / legs-keys-gc — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off 
    WAIT ok 21-rect m
    WAIT ok 22-still m
    CHECK ok 45-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 54-plugin: plugin-container 8700: alive (state S, cpu ticks 537 to 551)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796565242712 1796565245986 1796565249376 1796565252720 1796565256110 1796565259523 1796565262890 1796565266280 1796565269601 1796565273130 | tap at 1796565242307 ms: the first sound 405 ms after it | tap at 1796565245664 ms: the first sound 322 ms after it | tap at 1796565249019 ms: the first sound 357 ms after it | tap at 1796565252405 ms: the first sound 315 ms after it | tap at 1796565255742 ms: the first sound 368 ms after it | tap at 1796565259165 ms: the first sound 358 ms after it | tap at 1796565262565 ms: the first sound 325 ms after it | tap at 1796565265959 ms: the first sound 321 ms after it | tap at 1796565269236 ms: the first sound 365 ms after it | tap at 1796565272777 ms: the first sound 353 ms after it
    CHECK ok 47-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 48-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 49-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796565240587.8 ms by the reads' lowest (1796565240833.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 371 reads, 321 flips | 10 of 10 events paired: the sound 55.5 ms after its picture at the median, from 34.1 to 89.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796565242854.2, 3.4), (1796565243180.7, 6.6), (1796565247041.9, 10.5), (1796565296403.1, 17.8), (1796565296433.0, 21.0), (1796565296624.3, 29.9)] | without the sink's latency: from 34.1 to 89.2 | a tap's first changed picture 47.5 ms after it at the median, 72.5 at most | {"tap": 1796565242307.0, "picture_wait": 72.5, "sound_wait": 159.8, "offset": 87.2, "offset_mixed": 87.2} | {"tap": 1796565245664.0, "picture_wait": 42.4, "sound_wait": 86.0, "offset": 43.5, "offset_mixed": 43.5} | {"tap": 1
    CHECK ok 50-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 51-av-sync-early-max: the earliest sound 34.1 ms against its picture without the sink's latency (34.1 with it), the median 55.5 (at most 45 early)
    CHECK ok 52-av-sync-late-max: the latest sound 89.2 ms after its picture, the median 55.5 (at most 125 late)
    CHECK ok 53-av-sync-picture-wait-max: a tap's first changed picture 47.5 ms after it at the median, 72.5 at most (at most 250)

