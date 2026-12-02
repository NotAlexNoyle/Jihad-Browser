# Finger suite report — 2026-12-01T18:19:20

Shells: enyo, mochi, mojo. Scripts: 1. 379 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | first-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 48.8 ms after it at the median, 118.6 at most (at most 250) | cavekit-flash.md R14 |
| mochi | first-keys | **pass** | 11 ok, 0 failed | CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 51.2 ms after it at the median, 115.1 at most (at most 250) | cavekit-flash.md R14 |
| mojo | first-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 45-av-sync-early-max: the earliest sound -50.5 ms against its picture without the sink's latency (-50.5 with it), the median 68.0 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (197296/779465044) jihad (start) running, process 12174
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (197301/484817487) jihad-mochi (start) running, process 16582
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (197307/74534970) jihad-mojo (start) running, process 21026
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

### enyo / first-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 9122: alive (state S, cpu ticks 437 to 454)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796167200904 1796167204363 1796167207753 1796167211236 1796167214859 1796167218574 1796167222336 1796167226097 1796167229464 1796167232994 | tap at 1796167200566 ms: the first sound 338 ms after it | tap at 1796167204055 ms: the first sound 308 ms after it | tap at 1796167207426 ms: the first sound 327 ms after it | tap at 1796167210870 ms: the first sound 366 ms after it | tap at 1796167214529 ms: the first sound 330 ms after it | tap at 1796167218248 ms: the first sound 326 ms after it | tap at 1796167222023 ms: the first sound 313 ms after it | tap at 1796167225729 ms: the first sound 368 ms after it | tap at 1796167229130 ms: the first sound 334 ms after it | tap at 1796167232644 ms: the first sound 350 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796167198830.0 ms by the reads' lowest (1796167199067.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 368 reads, 344 flips | 10 of 10 events paired: the sound 51.4 ms after its picture at the median, from -18.2 to 94.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796167201095.8, 5.4), (1796167206203.3, 9.4), (1796167254643.1, 13.5), (1796167254832.5, 19.2), (1796167254864.1, 27.6)] | without the sink's latency: from -18.2 to 94.1 | a tap's first changed picture 48.8 ms after it at the median, 118.6 at most | {"tap": 1796167200566.0, "picture_wait": 118.6, "sound_wait": 100.5, "offset": -18.2, "offset_mixed": -18.2} | {"tap": 1796167204055.0, "picture_wait": 47.0, "sound_wait": 79.2, "offset": 32.2, "offset_mixed": 32.2} | {"tap": 1796167207426.0, "pi
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound -18.2 ms against its picture without the sink's latency (-18.2 with it), the median 51.4 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 94.1 ms after its picture, the median 51.4 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 48.8 ms after it at the median, 118.6 at most (at most 250)

### mochi / first-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 3 content frames at +9 s; the GPU path, frames off
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 13576: alive (state S, cpu ticks 429 to 448)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796167318296 1796167321756 1796167325146 1796167328582 1796167332437 1796167336082 1796167339890 1796167343420 1796167346903 1796167350781 | tap at 1796167317899 ms: the first sound 397 ms after it | tap at 1796167321410 ms: the first sound 346 ms after it | tap at 1796167324811 ms: the first sound 335 ms after it | tap at 1796167328272 ms: the first sound 310 ms after it | tap at 1796167332086 ms: the first sound 351 ms after it | tap at 1796167335744 ms: the first sound 338 ms after it | tap at 1796167339539 ms: the first sound 351 ms after it | tap at 1796167343076 ms: the first sound 344 ms after it | tap at 1796167346569 ms: the first sound 334 ms after it | tap at 1796167350449 ms: the first sound 332 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796167316070.5 ms by the reads' lowest (1796167316308.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 359 reads, 326 flips | 10 of 10 events paired: the sound 53.9 ms after its picture at the median, from 32.3 to 72.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796167318337.1, 3.6), (1796167320722.9, 7.2), (1796167329664.7, 10.2), (1796167333089.3, 7.1), (1796167370465.0, 10.2), (1796167372072.4, 18.6), (1796167372104.8, 27.8)] | without the sink's latency: from 32.3 to 72.9 | a tap's first changed picture 51.2 ms after it at the median, 115.1 at most | {"tap": 1796167317899.0, "picture_wait": 115.1, "sound_wait": 159.3, "offset": 44.2, "offset_mixed": 44.2} | {"tap": 1796167321410.0, "picture_wait": 52.6, "sound_wait": 114.0, "offset": 61.4, "offse
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound 32.3 ms against its picture without the sink's latency (32.3 with it), the median 53.9 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 72.9 ms after its picture, the median 53.9 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 51.2 ms after it at the median, 115.1 at most (at most 250)

### mojo / first-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off 
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 17982: alive (state S, cpu ticks 464 to 482)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796167437467 1796167441276 1796167444689 1796167448172 1796167452003 1796167455509 1796167459318 1796167462870 1796167466794 1796167470649 | tap at 1796167437116 ms: the first sound 351 ms after it | tap at 1796167440892 ms: the first sound 384 ms after it | tap at 1796167444331 ms: the first sound 358 ms after it | tap at 1796167447833 ms: the first sound 339 ms after it | tap at 1796167451624 ms: the first sound 379 ms after it | tap at 1796167455157 ms: the first sound 352 ms after it | tap at 1796167458984 ms: the first sound 334 ms after it | tap at 1796167462506 ms: the first sound 364 ms after it | tap at 1796167466447 ms: the first sound 347 ms after it | tap at 1796167470334 ms: the first sound 315 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796167435009.8 ms by the reads' lowest (1796167435250.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 360 reads, 339 flips | 10 of 10 events paired: the sound 68.0 ms after its picture at the median, from -50.5 to 95.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796167438079.6, 3.7), (1796167443044.0, 6.9), (1796167490819.7, 11.0), (1796167491009.4, 16.3), (1796167491040.4, 24.0)] | without the sink's latency: from -50.5 to 95.6 | a tap's first changed picture 49.0 ms after it at the median, 161.7 at most | {"tap": 1796167437116.0, "picture_wait": 161.7, "sound_wait": 111.3, "offset": -50.5, "offset_mixed": -50.5} | {"tap": 1796167440892.0, "picture_wait": 53.3, "sound_wait": 148.9, "offset": 95.6, "offset_mixed": 95.6} | {"tap": 1796167444331.0, "p
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 45-av-sync-early-max: the earliest sound -50.5 ms against its picture without the sink's latency (-50.5 with it), the median 68.0 (at most 45 early)
    CHECK ok 46-av-sync-late-max: the latest sound 95.6 ms after its picture, the median 68.0 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 49.0 ms after it at the median, 161.7 at most (at most 250)

