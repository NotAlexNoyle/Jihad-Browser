# Finger suite report — 2026-12-01T23:04:26

Shells: enyo, mochi, mojo. Scripts: 2. 683 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 51.0 ms after it at the median, 139.9 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 62.3 ms after it at the median, 110.4 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -119.4 ms against its picture without the sink's latency (-119.4 with it), the median 64.7 (at most 45 early) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 71.2 ms after it at the median, 272.9 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 52.0 ms after it at the median, 163.2 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 67.7 ms after it at the median, 147.6 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (214706/172140635) jihad (start) running, process 3848
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (214710/945004930) jihad-mochi (start) running, process 12896
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (214716/868349225) jihad-mojo (start) running, process 21304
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +10 s, 8 content frames at +10 s; the GPU path, frames of
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 28846: alive (state S, cpu ticks 440 to 454)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796184311234 1796184314648 1796184317759 1796184321126 1796184324238 1796184327651 1796184331157 1796184334501 1796184337937 1796184341142 | tap at 1796184310892 ms: the first sound 342 ms after it | tap at 1796184314328 ms: the first sound 320 ms after it | tap at 1796184317406 ms: the first sound 353 ms after it | tap at 1796184320805 ms: the first sound 321 ms after it | tap at 1796184323909 ms: the first sound 329 ms after it | tap at 1796184327332 ms: the first sound 319 ms after it | tap at 1796184330804 ms: the first sound 353 ms after it | tap at 1796184334198 ms: the first sound 303 ms after it | tap at 1796184337601 ms: the first sound 336 ms after it | tap at 1796184340796 ms: the first sound 346 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796184309429.0 ms by the reads' lowest (1796184309670.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 368 reads, 340 flips | 10 of 10 events paired: the sound 42.9 ms after its picture at the median, from -38.5 to 75.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796184312181.6, 4.7), (1796184313161.7, 8.1), (1796184323443.1, 11.7), (1796184331362.1, 8.5), (1796184340102.1, 11.8), (1796184355722.8, 8.4), (1796184363825.7, 13.0), (1796184365431.9, 19.6)] | without the sink's latency: from -38.5 to 75.7 | a tap's first changed picture 51.0 ms after it at the median, 139.9 at most | {"tap": 1796184310892.0, "picture_wait": 139.9, "sound_wait": 101.4, "offset": -38.5, "offset_mixed": -38.5} | {"tap": 1796184314328.0, "picture_wait": 61.9, "sound_wait": 8
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -38.5 ms against its picture without the sink's latency (-38.5 with it), the median 42.9 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 75.7 ms after its picture, the median 42.9 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 51.0 ms after it at the median, 139.9 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +9 s, 12 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 995: alive (state S, cpu ticks 416 to 435)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796184442262 1796184445610 1796184448860 1796184452461 1796184456012 | tap at 1796184438681 ms: the first sound 3581 ms after it | tap at 1796184442149 ms: the first sound 113 ms after it | tap at 1796184445476 ms: the first sound 134 ms after it | tap at 1796184448706 ms: the first sound 154 ms after it | tap at 1796184452299 ms: the first sound 162 ms after it | tap at 1796184455858 ms: the first sound 154 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796184437216.8 ms by the reads' lowest (1796184437216.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 269 reads, 253 flips | 5 of 6 events paired: the sound 80.2 ms after its picture at the median, from 52.2 to 109.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796184440180.5, 3.5), (1796184472150.2, 10.5), (1796184472181.2, 14.3), (1796184472231.5, 22.3), (1796184472260.5, 28.0)] | without the sink's latency: from 52.2 to 109.3 | a tap's first changed picture 62.3 ms after it at the median, 110.4 at most | {"tap": 1796184438681.0, "picture_wait": 110.4, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796184442149.0, "picture_wait": 64.1, "sound_wait": 116.3, "offset": 52.2, "offset_mixed": 52.2} | {"tap": 1796184445476.0, "pictur
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 52.2 ms against its picture without the sink's latency (52.2 with it), the median 80.2 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 109.3 ms after its picture, the median 80.2 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 62.3 ms after it at the median, 110.4 at most (at most 250)

### mochi / flash-sync-app-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames of
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 5358: alive (state S, cpu ticks 456 to 475)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796184532711 1796184536240 1796184539793 1796184543322 1796184546968 1796184550567 1796184553934 1796184557533 1796184560853 1796184564499 | tap at 1796184532345 ms: the first sound 366 ms after it | tap at 1796184535924 ms: the first sound 316 ms after it | tap at 1796184539439 ms: the first sound 354 ms after it | tap at 1796184543017 ms: the first sound 305 ms after it | tap at 1796184546615 ms: the first sound 353 ms after it | tap at 1796184550214 ms: the first sound 353 ms after it | tap at 1796184553587 ms: the first sound 347 ms after it | tap at 1796184557182 ms: the first sound 351 ms after it | tap at 1796184560544 ms: the first sound 309 ms after it | tap at 1796184564150 ms: the first sound 349 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796184530710.0 ms by the reads' lowest (1796184530947.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 348 reads, 324 flips | 10 of 10 events paired: the sound 64.7 ms after its picture at the median, from -119.4 to 72.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796184533302.3, 5.1), (1796184537432.7, 9.1), (1796184586523.5, 15.6), (1796184586712.9, 19.5), (1796184586743.7, 27.1)] | without the sink's latency: from -119.4 to 72.7 | a tap's first changed picture 52.4 ms after it at the median, 248.1 at most | {"tap": 1796184532345.0, "picture_wait": 248.1, "sound_wait": 128.7, "offset": -119.4, "offset_mixed": -119.4} | {"tap": 1796184535924.0, "picture_wait": 49.5, "sound_wait": 86.5, "offset": 37.0, "offset_mixed": 37.0} | {"tap": 1796184539439.0,
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -119.4 ms against its picture without the sink's latency (-119.4 with it), the median 64.7 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 72.7 ms after its picture, the median 64.7 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 52.4 ms after it at the median, 248.1 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 10053: alive (state S, cpu ticks 406 to 424)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796184658303 1796184661698 1796184665111 1796184668572 1796184671867 | tap at 1796184654799 ms: the first sound 3504 ms after it | tap at 1796184658108 ms: the first sound 195 ms after it | tap at 1796184661531 ms: the first sound 167 ms after it | tap at 1796184664953 ms: the first sound 158 ms after it | tap at 1796184668378 ms: the first sound 194 ms after it | tap at 1796184671733 ms: the first sound 134 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796184652913.7 ms by the reads' lowest (1796184652941.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 258 reads, 242 flips | 5 of 6 events paired: the sound 72.4 ms after its picture at the median, from 39.2 to 93.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796184659384.8, 4.6), (1796184687848.6, 12.0), (1796184687926.1, 19.9), (1796184687955.6, 26.2)] | without the sink's latency: from 39.2 to 93.5 | a tap's first changed picture 71.2 ms after it at the median, 272.9 at most | {"tap": 1796184654799.0, "picture_wait": 272.9, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796184658108.0, "picture_wait": 97.5, "sound_wait": 169.8, "offset": 72.4, "offset_mixed": 72.4} | {"tap": 1796184661531.0, "picture_wait": 63.3, "sound_wait"
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 39.2 ms against its picture without the sink's latency (39.2 with it), the median 72.4 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 93.5 ms after its picture, the median 72.4 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 71.2 ms after it at the median, 272.9 at most (at most 250)

### mojo / flash-sync-app-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 14361: alive (state S, cpu ticks 435 to 452)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796184752026 1796184755532 1796184759201 1796184762544 1796184766144 1796184769859 1796184773667 1796184777336 1796184780749 1796184784185 | tap at 1796184751510 ms: the first sound 516 ms after it | tap at 1796184755221 ms: the first sound 311 ms after it | tap at 1796184758827 ms: the first sound 374 ms after it | tap at 1796184762212 ms: the first sound 332 ms after it | tap at 1796184765840 ms: the first sound 304 ms after it | tap at 1796184769509 ms: the first sound 350 ms after it | tap at 1796184773326 ms: the first sound 341 ms after it | tap at 1796184776998 ms: the first sound 338 ms after it | tap at 1796184780407 ms: the first sound 342 ms after it | tap at 1796184783855 ms: the first sound 330 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796184749788.1 ms by the reads' lowest (1796184750026.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 362 reads, 338 flips | 10 of 10 events paired: the sound 52.0 ms after its picture at the median, from 25.1 to 114.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796184752054.8, 5.2), (1796184754443.0, 9.1), (1796184770289.5, 12.3), (1796184775672.1, 9.0), (1796184794231.9, 12.3), (1796184796131.9, 8.8), (1796184804187.8, 12.3), (1796184805602.6, 16.0)] | without the sink's latency: from 25.1 to 114.7 | a tap's first changed picture 52.0 ms after it at the median, 163.2 at most | {"tap": 1796184751510.0, "picture_wait": 163.2, "sound_wait": 277.9, "offset": 114.7, "offset_mixed": 114.7} | {"tap": 1796184755221.0, "picture_wait": 50.7, "sound_wait": 8
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 25.1 ms against its picture without the sink's latency (25.1 with it), the median 52.0 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 114.7 ms after its picture, the median 52.0 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 52.0 ms after it at the median, 163.2 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 18738: alive (state S, cpu ticks 407 to 428)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796184877343 1796184880760 1796184884312 1796184888076 1796184891951 | tap at 1796184873513 ms: the first sound 3830 ms after it | tap at 1796184877186 ms: the first sound 157 ms after it | tap at 1796184880598 ms: the first sound 162 ms after it | tap at 1796184884140 ms: the first sound 172 ms after it | tap at 1796184887881 ms: the first sound 195 ms after it | tap at 1796184891791 ms: the first sound 160 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796184871949.2 ms by the reads' lowest (1796184871972.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 253 reads, 240 flips | 5 of 6 events paired: the sound 72.1 ms after its picture at the median, from 54.1 to 88.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796184879966.4, 5.2), (1796184906586.5, 9.5), (1796184906884.9, 12.9), (1796184906934.9, 16.4), (1796184906964.6, 20.6)] | without the sink's latency: from 54.1 to 88.4 | a tap's first changed picture 67.7 ms after it at the median, 147.6 at most | {"tap": 1796184873513.0, "picture_wait": 147.6, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796184877186.0, "picture_wait": 66.0, "sound_wait": 135.4, "offset": 69.4, "offset_mixed": 69.4} | {"tap": 1796184880598.0, "picture_w
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 54.1 ms against its picture without the sink's latency (54.1 with it), the median 72.1 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 88.4 ms after its picture, the median 72.1 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 67.7 ms after it at the median, 147.6 at most (at most 250)

