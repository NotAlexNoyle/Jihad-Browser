# Finger suite report — 2026-12-02T00:37:21

Shells: mochi. Scripts: 1. 142 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | legs-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 45-av-sync-early-max: the earliest sound -84.2 ms against its picture without the sink's latency (-84.2 with it), the median 45.3 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (219741/409451511) jihad (start) running, process 9250
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (219745/737826177) jihad-mochi (start) running, process 15913
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (219751/260097583) jihad-mojo (start) running, process 30372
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

### mochi / legs-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 12808: alive (state S, cpu ticks 441 to 459)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796189880853 1796189884347 1796189887366 1796189890802 1796189894123 1796189897234 1796189900532 1796189903875 1796189907242 1796189910586 | tap at 1796189880446 ms: the first sound 407 ms after it | tap at 1796189884008 ms: the first sound 339 ms after it | tap at 1796189887061 ms: the first sound 305 ms after it | tap at 1796189890470 ms: the first sound 332 ms after it | tap at 1796189893803 ms: the first sound 320 ms after it | tap at 1796189896884 ms: the first sound 350 ms after it | tap at 1796189900212 ms: the first sound 320 ms after it | tap at 1796189903529 ms: the first sound 346 ms after it | tap at 1796189906905 ms: the first sound 337 ms after it | tap at 1796189910283 ms: the first sound 303 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796189878785.3 ms by the reads' lowest (1796189879027.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 353 reads, 325 flips | 10 of 10 events paired: the sound 45.3 ms after its picture at the median, from -84.2 to 66.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796189881050.5, 6.5), (1796189883441.9, 9.9), (1796189892370.0, 14.1), (1796189907360.4, 10.3), (1796189910382.6, 13.4), (1796189934768.9, 22.8), (1796189934821.5, 29.6)] | without the sink's latency: from -84.2 to 66.8 | a tap's first changed picture 50.5 ms after it at the median, 249.5 at most | {"tap": 1796189880446.0, "picture_wait": 249.5, "sound_wait": 165.3, "offset": -84.2, "offset_mixed": -84.2} | {"tap": 1796189884008.0, "picture_wait": 50.0, "sound_wait": 108.3, "offset": 58.3, "
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 45-av-sync-early-max: the earliest sound -84.2 ms against its picture without the sink's latency (-84.2 with it), the median 45.3 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 66.8 ms after its picture, the median 45.3 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 50.5 ms after it at the median, 249.5 at most (at most 250)

