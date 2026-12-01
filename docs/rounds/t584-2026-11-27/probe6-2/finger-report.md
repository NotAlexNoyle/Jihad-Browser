# Finger suite report — 2026-11-30T09:56:48

Shells: enyo. Scripts: 2. 184 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | keys-mp3-first | **fail** | 4 ok, 2 failed | CHECK FAIL 23-sound-onsets-min: 3 sounds begin (at least 4) / CHECK FAIL 24-av-sync-events-min: 3 of 4 events with a sound and a picture (at least 4) | cavekit-flash.md R14 |
| enyo | piano-same-twice | **fail** | 4 ok, 2 failed | CHECK FAIL 19-sound-onsets-min: 2 sounds begin (at least 3) / CHECK FAIL 20-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (80552/463906028) jihad (start) running, process 29910
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (80556/834013139) jihad-mochi (start) running, process 2378
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (80561/374283953) jihad-mojo (start) running, process 9063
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
DEVICE ok overall: 2% of /tmp used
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

### enyo / keys-mp3-first — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off 
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 25-plugin: plugin-container 23167: alive (state S, cpu ticks 213 to 226)
    SOUND sound: 16.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 3 | onsets at ms: 1796050651688 1796050655937 1796050660534 | tap at 1796050651218 ms: the first sound 470 ms after it | tap at 1796050655578 ms: the first sound 359 ms after it | tap at 1796050660205 ms: the first sound 329 ms after it | tap at 1796050664817 ms: no sound begins after it
    CHECK FAIL 23-sound-onsets-min: 3 sounds begin (at least 4)
    AVSYNC av-sync: first sample at 1796050648025.3 ms by the reads' lowest (1796050648260.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 3 sounds, 122 reads, 110 flips | 3 of 4 events paired: the sound 64.5 ms after its picture at the median, from 63.7 to 147.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796050648283.5, 80.8), (1796050648923.1, 49.6), (1796050648952.8, 12.5), (1796050653335.3, 5.1), (1796050662527.4, 8.2)] | without the sink's latency: from 63.7 to 147.0 | a tap's first changed picture 53.2 ms after it at the median, 87.9 at most | {"tap": 1796050651218.0, "picture_wait": 87.9, "sound_wait": 234.9, "offset": 147.0, "offset_mixed": 147.0} | {"tap": 1796050655578.0, "picture_wait": 63.9, "sound_wait": 128.4, "offset": 64.5, "offset_mixed": 64.5} | {"tap": 1796050660205.0, "pictur
    CHECK FAIL 24-av-sync-events-min: 3 of 4 events with a sound and a picture (at least 4)

### enyo / piano-same-twice — fail

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 9-rect m
    WAIT ok 10-still m
    CHECK ok 17-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 21-plugin: plugin-container 27258: alive (state S, cpu ticks 272 to 283)
    SOUND sound: 14.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 2 | onsets at ms: 1796050741273 1796050746367 | tap at 1796050735921 ms: the first sound 5352 ms after it | tap at 1796050741051 ms: the first sound 222 ms after it | tap at 1796050746197 ms: the first sound 170 ms after it
    CHECK FAIL 19-sound-onsets-min: 2 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796050732670.5 ms by the reads' lowest (1796050732691.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 2 sounds, 132 reads, 121 flips | 2 of 3 events paired: the sound 119.8 ms after its picture at the median, from 100.8 to 138.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796050746459.3, 9.5)] | without the sink's latency: from 100.8 to 138.7 | a tap's first changed picture 63.1 ms after it at the median, 99.7 at most | {"tap": 1796050735921.0, "picture_wait": 99.7, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796050741051.0, "picture_wait": 63.1, "sound_wait": 201.8, "offset": 138.7, "offset_mixed": 138.7} | {"tap": 1796050746197.0, "picture_wait": 50.6, "sound_wait": 151.4, "offset": 100.8, "offset_mixed": 100.8}
    CHECK FAIL 20-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3)

