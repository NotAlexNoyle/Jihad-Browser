# Finger suite report — 2026-12-01T14:51:52

Shells: enyo, mochi, mojo. Scripts: 2. 684 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 52.2 ms after it at the median, 90.4 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 64.1 ms after it at the median, 96.1 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -145.8 ms against its picture without the sink's latency (-145.8 with it), the median 52.9 (at most 45 early) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 63.1 ms after it at the median, 430.8 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -84.0 ms against its picture without the sink's latency (-84.0 with it), the median 61.1 (at most 45 early) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 66.5 ms after it at the median, 144.9 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (185155/65459842) jihad (start) running, process 5062
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (185159/551570952) jihad-mochi (start) running, process 13689
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (185164/167330803) jihad-mojo (start) running, process 22208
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

### enyo / flash-sync-app-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 30225: alive (state S, cpu ticks 447 to 467)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796154755913 1796154761323 1796154766432 1796154771772 1796154776997 1796154782221 1796154787562 1796154792647 1796154797941 1796154803003 | tap at 1796154755558 ms: the first sound 355 ms after it | tap at 1796154760983 ms: the first sound 340 ms after it | tap at 1796154766095 ms: the first sound 337 ms after it | tap at 1796154771399 ms: the first sound 373 ms after it | tap at 1796154776665 ms: the first sound 332 ms after it | tap at 1796154781867 ms: the first sound 354 ms after it | tap at 1796154787218 ms: the first sound 344 ms after it | tap at 1796154792292 ms: the first sound 355 ms after it | tap at 1796154797582 ms: the first sound 359 ms after it | tap at 1796154802661 ms: the first sound 342 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796154752237.6 ms by the reads' lowest (1796154752471.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 367 reads, 341 flips | 10 of 10 events paired: the sound 57.7 ms after its picture at the median, from 31.2 to 94.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796154752494.3, 85.1), (1796154753146.4, 76.4), (1796154753164.1, 19.7), (1796154758034.3, 3.3), (1796154808046.7, 11.2), (1796154808235.2, 14.3), (1796154808269.0, 24.8)] | without the sink's latency: from 31.2 to 94.2 | a tap's first changed picture 52.2 ms after it at the median, 90.4 at most | {"tap": 1796154755558.0, "picture_wait": 90.4, "sound_wait": 121.6, "offset": 31.2, "offset_mixed": 31.2} | {"tap": 1796154760983.0, "picture_wait": 46.3, "sound_wait": 110.1, "offset": 63.8, "offse
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 31.2 ms against its picture without the sink's latency (31.2 with it), the median 57.7 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 94.2 ms after its picture, the median 57.7 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 52.2 ms after it at the median, 90.4 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 10 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 2417: alive (state S, cpu ticks 413 to 434)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796154883414 1796154888457 1796154893728 1796154899023 1796154904408 | tap at 1796154878111 ms: the first sound 5303 ms after it | tap at 1796154883241 ms: the first sound 173 ms after it | tap at 1796154888297 ms: the first sound 160 ms after it | tap at 1796154893605 ms: the first sound 123 ms after it | tap at 1796154898886 ms: the first sound 137 ms after it | tap at 1796154904244 ms: the first sound 164 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796154874752.0 ms by the reads' lowest (1796154874773.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 276 reads, 261 flips | 5 of 6 events paired: the sound 59.1 ms after its picture at the median, from 46.8 to 91.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796154880735.1, 3.2), (1796154908924.8, 7.7), (1796154909714.3, 14.8), (1796154909764.0, 19.6), (1796154909796.6, 28.9)] | without the sink's latency: from 46.8 to 91.6 | a tap's first changed picture 64.1 ms after it at the median, 96.1 at most | {"tap": 1796154878111.0, "picture_wait": 88.6, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796154883241.0, "picture_wait": 62.2, "sound_wait": 153.8, "offset": 91.6, "offset_mixed": 91.6} | {"tap": 1796154888297.0, "picture_wai
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 46.8 ms against its picture without the sink's latency (46.8 with it), the median 59.1 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 91.6 ms after its picture, the median 59.1 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 64.1 ms after it at the median, 96.1 at most (at most 250)

### mochi / flash-sync-app-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +4 s, load done at +11 s, 10 content frames at +11 s; the GPU path, frames 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 6531: alive (state S, cpu ticks 453 to 473)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796154972460 1796154975595 1796154979147 1796154982561 1796154985788 1796154988877 1796154991988 1796154995494 1796154998931 1796155002089 | tap at 1796154972117 ms: the first sound 343 ms after it | tap at 1796154975260 ms: the first sound 335 ms after it | tap at 1796154978786 ms: the first sound 361 ms after it | tap at 1796154982228 ms: the first sound 333 ms after it | tap at 1796154985402 ms: the first sound 386 ms after it | tap at 1796154988539 ms: the first sound 338 ms after it | tap at 1796154991685 ms: the first sound 303 ms after it | tap at 1796154995152 ms: the first sound 342 ms after it | tap at 1796154998575 ms: the first sound 356 ms after it | tap at 1796155001716 ms: the first sound 373 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796154970298.7 ms by the reads' lowest (1796154970542.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 346 reads, 330 flips | 10 of 10 events paired: the sound 52.9 ms after its picture at the median, from -145.8 to 94.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796154973054.3, 7.7), (1796154981653.2, 11.6), (1796155025844.9, 15.2), (1796155026144.4, 18.3), (1796155026304.0, 22.0), (1796155026333.4, 28.2)] | without the sink's latency: from -145.8 to 94.2 | a tap's first changed picture 58.6 ms after it at the median, 245.6 at most | {"tap": 1796154972117.0, "picture_wait": 245.6, "sound_wait": 99.8, "offset": -145.8, "offset_mixed": -145.8} | {"tap": 1796154975260.0, "picture_wait": 55.3, "sound_wait": 101.0, "offset": 45.7, "offset_mixed": 45.7} 
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -145.8 ms against its picture without the sink's latency (-145.8 with it), the median 52.9 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 94.2 ms after its picture, the median 52.9 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 58.6 ms after it at the median, 245.6 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 11102: alive (state S, cpu ticks 408 to 429)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796155097806 1796155101294 1796155104567 1796155108145 1796155111463 | tap at 1796155094489 ms: the first sound 3317 ms after it | tap at 1796155097656 ms: the first sound 150 ms after it | tap at 1796155101141 ms: the first sound 153 ms after it | tap at 1796155104415 ms: the first sound 152 ms after it | tap at 1796155107978 ms: the first sound 167 ms after it | tap at 1796155111286 ms: the first sound 177 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796155092365.9 ms by the reads' lowest (1796155092391.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 256 reads, 236 flips | 5 of 6 events paired: the sound 69.6 ms after its picture at the median, from 61.4 to 95.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796155097095.4, 4.3), (1796155127298.1, 9.4), (1796155127325.8, 13.9), (1796155127359.3, 18.6), (1796155127406.3, 24.7)] | without the sink's latency: from 61.4 to 95.4 | a tap's first changed picture 63.1 ms after it at the median, 430.8 at most | {"tap": 1796155094489.0, "picture_wait": 430.8, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796155097656.0, "picture_wait": 65.7, "sound_wait": 127.1, "offset": 61.4, "offset_mixed": 61.4} | {"tap": 1796155101141.0, "picture_w
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 61.4 ms against its picture without the sink's latency (61.4 with it), the median 69.6 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 95.4 ms after its picture, the median 69.6 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 63.1 ms after it at the median, 430.8 at most (at most 250)

### mojo / flash-sync-app-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 15096: alive (state R, cpu ticks 468 to 487)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796155195710 1796155198891 1796155202397 1796155205648 1796155209131 1796155212707 1796155216213 1796155219510 1796155223109 1796155226453 | tap at 1796155195367 ms: the first sound 343 ms after it | tap at 1796155198563 ms: the first sound 328 ms after it | tap at 1796155202054 ms: the first sound 343 ms after it | tap at 1796155205290 ms: the first sound 358 ms after it | tap at 1796155208789 ms: the first sound 342 ms after it | tap at 1796155212363 ms: the first sound 344 ms after it | tap at 1796155215853 ms: the first sound 360 ms after it | tap at 1796155219186 ms: the first sound 324 ms after it | tap at 1796155222766 ms: the first sound 343 ms after it | tap at 1796155226108 ms: the first sound 345 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796155193838.5 ms by the reads' lowest (1796155194082.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 359 reads, 339 flips | 10 of 10 events paired: the sound 61.1 ms after its picture at the median, from -84.0 to 69.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796155196103.5, 3.1), (1796155196595.4, 7.7), (1796155199645.2, 12.2), (1796155248237.4, 15.7), (1796155249683.5, 22.0), (1796155249875.9, 30.8)] | without the sink's latency: from -84.0 to 69.9 | a tap's first changed picture 51.2 ms after it at the median, 196.5 at most | {"tap": 1796155195367.0, "picture_wait": 150.5, "sound_wait": 99.2, "offset": -51.4, "offset_mixed": -51.4} | {"tap": 1796155198563.0, "picture_wait": 50.3, "sound_wait": 94.4, "offset": 44.1, "offset_mixed": 44.1} | {"ta
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -84.0 ms against its picture without the sink's latency (-84.0 with it), the median 61.1 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 69.9 ms after its picture, the median 61.1 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 51.2 ms after it at the median, 196.5 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 19632: alive (state S, cpu ticks 405 to 426)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796155325362 1796155328710 1796155332332 1796155335724 1796155339367 | tap at 1796155321931 ms: the first sound 3431 ms after it | tap at 1796155325219 ms: the first sound 143 ms after it | tap at 1796155328547 ms: the first sound 163 ms after it | tap at 1796155332186 ms: the first sound 146 ms after it | tap at 1796155335527 ms: the first sound 197 ms after it | tap at 1796155339180 ms: the first sound 187 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796155320200.7 ms by the reads' lowest (1796155320223.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 255 reads, 247 flips | 5 of 6 events paired: the sound 85.2 ms after its picture at the median, from 53.2 to 114.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796155325036.5, 3.0), (1796155354806.2, 7.1), (1796155354997.3, 13.1), (1796155355186.4, 16.4), (1796155355215.5, 22.3), (1796155355245.5, 29.1)] | without the sink's latency: from 53.2 to 114.2 | a tap's first changed picture 66.5 ms after it at the median, 144.9 at most | {"tap": 1796155321931.0, "picture_wait": 144.9, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796155325219.0, "picture_wait": 69.3, "sound_wait": 122.5, "offset": 53.2, "offset_mixed": 53.2} | {"tap": 
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 53.2 ms against its picture without the sink's latency (53.2 with it), the median 85.2 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 114.2 ms after its picture, the median 85.2 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 66.5 ms after it at the median, 144.9 at most (at most 250)

