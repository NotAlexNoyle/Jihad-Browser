# Finger suite report — 2026-12-01T18:48:07

Shells: enyo, mochi, mojo. Scripts: 2. 703 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 44-av-sync-late-max: the latest sound 203.4 ms after its picture, the median 57.4 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 63.4 ms after it at the median, 138.0 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -64.7 ms against its picture without the sink's latency (-64.7 with it), the median 52.1 (at most 45 early) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 67.1 ms after it at the median, 370.1 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 56.5 ms after it at the median, 155.6 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 67.9 ms after it at the median, 177.9 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (199350/749300201) jihad (start) running, process 19674
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (199355/635550719) jihad-mochi (start) running, process 28349
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (199359/651831756) jihad-mojo (start) running, process 4573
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

### enyo / flash-sync-app-keys — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 12584: alive (state S, cpu ticks 441 to 457)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796168931289 1796168935701 1796168939718 1796168944060 1796168948518 1796168952883 1796168957017 1796168961150 1796168965608 1796168969695 | tap at 1796168930754 ms: the first sound 535 ms after it | tap at 1796168935347 ms: the first sound 354 ms after it | tap at 1796168939383 ms: the first sound 335 ms after it | tap at 1796168943734 ms: the first sound 326 ms after it | tap at 1796168948192 ms: the first sound 326 ms after it | tap at 1796168952554 ms: the first sound 329 ms after it | tap at 1796168956664 ms: the first sound 353 ms after it | tap at 1796168960816 ms: the first sound 334 ms after it | tap at 1796168965263 ms: the first sound 345 ms after it | tap at 1796168969367 ms: the first sound 328 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796168928132.7 ms by the reads' lowest (1796168928367.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 380 reads, 336 flips | 10 of 10 events paired: the sound 57.4 ms after its picture at the median, from 23.4 to 203.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796168928390.7, 83.4), (1796168928464.3, 53.1), (1796168928485.8, 26.5), (1796168933929.4, 3.4), (1796168983670.0, 7.6), (1796168983941.4, 11.1), (1796168984161.8, 22.5)] | without the sink's latency: from 23.4 to 203.4 | a tap's first changed picture 47.9 ms after it at the median, 97.1 at most | {"tap": 1796168930754.0, "picture_wait": 97.1, "sound_wait": 300.5, "offset": 203.4, "offset_mixed": 203.4} | {"tap": 1796168935347.0, "picture_wait": 65.4, "sound_wait": 122.6, "offset": 57.1, "of
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 23.4 ms against its picture without the sink's latency (23.4 with it), the median 57.4 (at most 45 early)
    CHECK FAIL 44-av-sync-late-max: the latest sound 203.4 ms after its picture, the median 57.4 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 47.9 ms after it at the median, 97.1 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 17043: alive (state S, cpu ticks 405 to 425)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796169069419 1796169073812 1796169078340 1796169082799 1796169087093 | tap at 1796169064824 ms: the first sound 4595 ms after it | tap at 1796169069256 ms: the first sound 163 ms after it | tap at 1796169073660 ms: the first sound 152 ms after it | tap at 1796169078152 ms: the first sound 188 ms after it | tap at 1796169082660 ms: the first sound 139 ms after it | tap at 1796169086942 ms: the first sound 151 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796169062440.9 ms by the reads' lowest (1796169062468.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 273 reads, 255 flips | 5 of 6 events paired: the sound 67.1 ms after its picture at the median, from 37.2 to 97.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796169077292.3, 3.1), (1796169097372.6, 8.9), (1796169097403.4, 13.1), (1796169097453.1, 19.7), (1796169097483.4, 26.8)] | without the sink's latency: from 37.2 to 97.8 | a tap's first changed picture 63.4 ms after it at the median, 138.0 at most | {"tap": 1796169064824.0, "picture_wait": 138.0, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796169069256.0, "picture_wait": 101.2, "sound_wait": 138.4, "offset": 37.2, "offset_mixed": 37.2} | {"tap": 1796169073660.0, "picture_
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 37.2 ms against its picture without the sink's latency (37.2 with it), the median 67.1 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 97.8 ms after its picture, the median 67.1 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 63.4 ms after it at the median, 138.0 at most (at most 250)

### mochi / flash-sync-app-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames of
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 21068: alive (state S, cpu ticks 417 to 430)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796169169160 1796169173247 1796169177774 1796169182279 1796169186900 1796169191474 1796169196025 1796169200576 1796169204965 1796169209191 | tap at 1796169168735 ms: the first sound 425 ms after it | tap at 1796169172914 ms: the first sound 333 ms after it | tap at 1796169177405 ms: the first sound 369 ms after it | tap at 1796169181956 ms: the first sound 323 ms after it | tap at 1796169186563 ms: the first sound 337 ms after it | tap at 1796169191127 ms: the first sound 347 ms after it | tap at 1796169195688 ms: the first sound 337 ms after it | tap at 1796169200241 ms: the first sound 335 ms after it | tap at 1796169204645 ms: the first sound 320 ms after it | tap at 1796169208863 ms: the first sound 328 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796169165863.2 ms by the reads' lowest (1796169166102.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 361 reads, 319 flips | 10 of 10 events paired: the sound 52.1 ms after its picture at the median, from -64.7 to 80.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796169166125.3, 86.5), (1796169166304.4, 30.6), (1796169166330.4, 19.2), (1796169166392.1, 4.8), (1796169221672.1, 8.3), (1796169221860.9, 14.3), (1796169221890.9, 21.1)] | without the sink's latency: from -64.7 to 80.8 | a tap's first changed picture 50.2 ms after it at the median, 165.8 at most | {"tap": 1796169168735.0, "picture_wait": 105.2, "sound_wait": 186.1, "offset": 80.8, "offset_mixed": 80.8} | {"tap": 1796169172914.0, "picture_wait": 45.7, "sound_wait": 98.0, "offset": 52.3, "off
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -64.7 ms against its picture without the sink's latency (-64.7 with it), the median 52.1 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 80.8 ms after its picture, the median 52.1 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 50.2 ms after it at the median, 165.8 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 25581: alive (state S, cpu ticks 415 to 434)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796169299327 1796169303580 1796169308224 1796169312521 1796169317140 | tap at 1796169294512 ms: the first sound 4815 ms after it | tap at 1796169299184 ms: the first sound 143 ms after it | tap at 1796169303442 ms: the first sound 138 ms after it | tap at 1796169308033 ms: the first sound 191 ms after it | tap at 1796169312358 ms: the first sound 163 ms after it | tap at 1796169316943 ms: the first sound 197 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796169292070.8 ms by the reads' lowest (1796169292098.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 257 reads, 241 flips | 5 of 6 events paired: the sound 65.6 ms after its picture at the median, from 55.1 to 102.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796169294431.6, 3.6), (1796169327034.4, 13.4), (1796169327085.8, 22.5), (1796169327112.3, 25.8)] | without the sink's latency: from 55.1 to 102.3 | a tap's first changed picture 67.1 ms after it at the median, 370.1 at most | {"tap": 1796169294512.0, "picture_wait": 370.1, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796169299184.0, "picture_wait": 61.7, "sound_wait": 117.7, "offset": 55.9, "offset_mixed": 55.9} | {"tap": 1796169303442.0, "picture_wait": 58.0, "sound_wai
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 55.1 ms against its picture without the sink's latency (55.1 with it), the median 65.6 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 102.3 ms after its picture, the median 65.6 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 67.1 ms after it at the median, 370.1 at most (at most 250)

### mojo / flash-sync-app-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 29789: alive (state S, cpu ticks 453 to 473)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796169391452 1796169396003 1796169400182 1796169404826 1796169409169 1796169413534 1796169417760 1796169422404 1796169426746 1796169431158 | tap at 1796169391102 ms: the first sound 350 ms after it | tap at 1796169395660 ms: the first sound 343 ms after it | tap at 1796169399854 ms: the first sound 328 ms after it | tap at 1796169404459 ms: the first sound 367 ms after it | tap at 1796169408837 ms: the first sound 332 ms after it | tap at 1796169413169 ms: the first sound 365 ms after it | tap at 1796169417421 ms: the first sound 339 ms after it | tap at 1796169422070 ms: the first sound 334 ms after it | tap at 1796169426390 ms: the first sound 356 ms after it | tap at 1796169430823 ms: the first sound 335 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796169388551.4 ms by the reads' lowest (1796169388790.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 355 reads, 333 flips | 10 of 10 events paired: the sound 48.0 ms after its picture at the median, from -44.5 to 81.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796169388813.7, 11.7), (1796169395001.6, 3.6), (1796169438538.6, 6.6), (1796169444359.4, 9.7), (1796169444548.8, 14.1), (1796169444578.6, 20.6)] | without the sink's latency: from -44.5 to 81.4 | a tap's first changed picture 56.5 ms after it at the median, 155.6 at most | {"tap": 1796169391102.0, "picture_wait": 155.6, "sound_wait": 111.1, "offset": -44.5, "offset_mixed": -44.5} | {"tap": 1796169395660.0, "picture_wait": 46.3, "sound_wait": 107.9, "offset": 61.6, "offset_mixed": 61.6} | {"t
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -44.5 ms against its picture without the sink's latency (-44.5 with it), the median 48.0 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 81.4 ms after its picture, the median 48.0 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 56.5 ms after it at the median, 155.6 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 1823: alive (state S, cpu ticks 399 to 417)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796169516566 1796169521214 1796169525904 1796169530573 1796169535284 | tap at 1796169511897 ms: the first sound 4669 ms after it | tap at 1796169516380 ms: the first sound 186 ms after it | tap at 1796169521034 ms: the first sound 180 ms after it | tap at 1796169525740 ms: the first sound 164 ms after it | tap at 1796169530423 ms: the first sound 150 ms after it | tap at 1796169535087 ms: the first sound 197 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796169509290.3 ms by the reads' lowest (1796169509325.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 264 reads, 248 flips | 5 of 6 events paired: the sound 70.3 ms after its picture at the median, from 59.7 to 91.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796169516682.4, 3.0), (1796169544219.9, 6.8), (1796169544249.6, 13.3), (1796169544278.8, 17.1), (1796169544330.8, 24.9)] | without the sink's latency: from 59.7 to 91.9 | a tap's first changed picture 67.9 ms after it at the median, 177.9 at most | {"tap": 1796169511897.0, "picture_wait": 177.9, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796169516380.0, "picture_wait": 60.7, "sound_wait": 152.7, "offset": 91.9, "offset_mixed": 91.9} | {"tap": 1796169521034.0, "picture_w
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 59.7 ms against its picture without the sink's latency (59.7 with it), the median 70.3 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 91.9 ms after its picture, the median 70.3 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 67.9 ms after it at the median, 177.9 at most (at most 250)

