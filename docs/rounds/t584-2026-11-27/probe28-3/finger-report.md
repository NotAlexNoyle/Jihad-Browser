# Finger suite report — 2026-12-01T15:03:19

Shells: enyo, mochi, mojo. Scripts: 2. 671 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -45.1 ms against its picture without the sink's latency (-45.1 with it), the median 55.5 (at most 45 early) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 66.4 ms after it at the median, 92.7 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 53.6 ms after it at the median, 114.8 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 63.1 ms after it at the median, 253.8 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 51.8 ms after it at the median, 162.1 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 61.3 ms after it at the median, 168.1 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (185827/780207415) jihad (start) running, process 991
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (185832/791864303) jihad-mochi (start) running, process 9744
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (185838/19132302) jihad-mojo (start) running, process 18150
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +10 s, 10 content frames at +10 s; the GPU path, frames o
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 25909: alive (state R, cpu ticks 458 to 478)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796155441712 1796155445311 1796155448910 1796155452556 1796155456132 1796155459568 1796155462889 1796155466534 1796155469924 1796155473593 | tap at 1796155441352 ms: the first sound 360 ms after it | tap at 1796155444972 ms: the first sound 339 ms after it | tap at 1796155448541 ms: the first sound 369 ms after it | tap at 1796155452235 ms: the first sound 321 ms after it | tap at 1796155455828 ms: the first sound 304 ms after it | tap at 1796155459236 ms: the first sound 332 ms after it | tap at 1796155462558 ms: the first sound 331 ms after it | tap at 1796155466185 ms: the first sound 349 ms after it | tap at 1796155469534 ms: the first sound 390 ms after it | tap at 1796155473279 ms: the first sound 314 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796155439652.5 ms by the reads' lowest (1796155439894.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 367 reads, 347 flips | 10 of 10 events paired: the sound 55.5 ms after its picture at the median, from -45.1 to 92.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796155442410.1, 6.1), (1796155448116.5, 10.4), (1796155495195.9, 13.7), (1796155495495.2, 17.9), (1796155495687.9, 28.9)] | without the sink's latency: from -45.1 to 92.6 | a tap's first changed picture 47.3 ms after it at the median, 163.7 at most | {"tap": 1796155441352.0, "picture_wait": 163.7, "sound_wait": 118.6, "offset": -45.1, "offset_mixed": -45.1} | {"tap": 1796155444972.0, "picture_wait": 48.5, "sound_wait": 106.0, "offset": 57.5, "offset_mixed": 57.5} | {"tap": 1796155448541.0, "
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -45.1 ms against its picture without the sink's latency (-45.1 with it), the median 55.5 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 92.6 ms after its picture, the median 55.5 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 47.3 ms after it at the median, 163.7 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +4 s, load done at +11 s, 11 content frames at +11 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 30772: alive (state S, cpu ticks 413 to 432)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796155568738 1796155572272 1796155576033 1796155579936 1796155583579 | tap at 1796155564963 ms: the first sound 3775 ms after it | tap at 1796155568569 ms: the first sound 169 ms after it | tap at 1796155572088 ms: the first sound 184 ms after it | tap at 1796155575860 ms: the first sound 173 ms after it | tap at 1796155579720 ms: the first sound 216 ms after it | tap at 1796155583417 ms: the first sound 162 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796155563317.9 ms by the reads' lowest (1796155563346.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 267 reads, 259 flips | 5 of 6 events paired: the sound 86.7 ms after its picture at the median, from 77.3 to 119.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796155567257.1, 3.1), (1796155598118.5, 13.4), (1796155598168.5, 17.6), (1796155598356.9, 23.4)] | without the sink's latency: from 77.3 to 119.3 | a tap's first changed picture 66.4 ms after it at the median, 92.7 at most | {"tap": 1796155564963.0, "picture_wait": 92.7, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796155568569.0, "picture_wait": 57.7, "sound_wait": 144.4, "offset": 86.7, "offset_mixed": 86.7} | {"tap": 1796155572088.0, "picture_wait": 64.6, "sound_wait"
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 77.3 ms against its picture without the sink's latency (77.3 with it), the median 86.7 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 119.3 ms after its picture, the median 86.7 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 66.4 ms after it at the median, 92.7 at most (at most 250)

### mochi / flash-sync-app-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames of
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 2479: alive (state S, cpu ticks 446 to 466)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796155661504 1796155665173 1796155668911 1796155672696 1796155676504 1796155679987 1796155683796 1796155687604 1796155691412 1796155695220 | tap at 1796155661171 ms: the first sound 333 ms after it | tap at 1796155664866 ms: the first sound 307 ms after it | tap at 1796155668567 ms: the first sound 344 ms after it | tap at 1796155672369 ms: the first sound 327 ms after it | tap at 1796155676182 ms: the first sound 322 ms after it | tap at 1796155679638 ms: the first sound 349 ms after it | tap at 1796155683443 ms: the first sound 353 ms after it | tap at 1796155687248 ms: the first sound 356 ms after it | tap at 1796155691057 ms: the first sound 355 ms after it | tap at 1796155694855 ms: the first sound 365 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796155659416.7 ms by the reads' lowest (1796155659659.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 343 reads, 330 flips | 10 of 10 events paired: the sound 57.5 ms after its picture at the median, from -23.8 to 79.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796155662171.4, 7.1), (1796155664731.8, 10.5), (1796155673002.6, 13.8), (1796155673762.1, 10.8), (1796155683459.2, 14.3), (1796155688624.7, 9.9), (1796155691187.8, 14.4), (1796155705713.0, 10.5)] | without the sink's latency: from -23.8 to 79.1 | a tap's first changed picture 53.6 ms after it at the median, 114.8 at most | {"tap": 1796155661171.0, "picture_wait": 114.8, "sound_wait": 91.0, "offset": -23.8, "offset_mixed": -23.8} | {"tap": 1796155664866.0, "picture_wait": 46.5, "sound_wait": 
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -23.8 ms against its picture without the sink's latency (-23.8 with it), the median 57.5 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 79.1 ms after its picture, the median 57.5 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 53.6 ms after it at the median, 114.8 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 6963: alive (state S, cpu ticks 412 to 429)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796155782742 1796155786252 1796155789897 1796155793777 1796155797582 | tap at 1796155779042 ms: the first sound 3700 ms after it | tap at 1796155782624 ms: the first sound 118 ms after it | tap at 1796155786112 ms: the first sound 140 ms after it | tap at 1796155789730 ms: the first sound 167 ms after it | tap at 1796155793606 ms: the first sound 171 ms after it | tap at 1796155797429 ms: the first sound 153 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796155777324.7 ms by the reads' lowest (1796155777346.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 251 reads, 238 flips | 5 of 6 events paired: the sound 71.5 ms after its picture at the median, from 33.7 to 88.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796155802137.4, 3.9), (1796155812147.9, 11.8), (1796155812287.0, 15.0), (1796155812337.1, 19.9), (1796155812373.2, 32.9)] | without the sink's latency: from 33.7 to 88.6 | a tap's first changed picture 63.1 ms after it at the median, 253.8 at most | {"tap": 1796155779042.0, "picture_wait": 253.8, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796155782624.0, "picture_wait": 64.0, "sound_wait": 97.6, "offset": 33.7, "offset_mixed": 33.7} | {"tap": 1796155786112.0, "picture_w
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 33.7 ms against its picture without the sink's latency (33.7 with it), the median 71.5 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 88.6 ms after its picture, the median 71.5 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 63.1 ms after it at the median, 253.8 at most (at most 250)

### mojo / flash-sync-app-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 11155: alive (state S, cpu ticks 455 to 475)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796155874329 1796155877858 1796155881643 1796155885196 1796155889073 1796155892858 1796155896782 1796155900683 1796155904236 1796155908114 | tap at 1796155873953 ms: the first sound 376 ms after it | tap at 1796155877532 ms: the first sound 326 ms after it | tap at 1796155881293 ms: the first sound 350 ms after it | tap at 1796155884848 ms: the first sound 348 ms after it | tap at 1796155888725 ms: the first sound 348 ms after it | tap at 1796155892508 ms: the first sound 350 ms after it | tap at 1796155896432 ms: the first sound 350 ms after it | tap at 1796155900337 ms: the first sound 346 ms after it | tap at 1796155903887 ms: the first sound 349 ms after it | tap at 1796155907742 ms: the first sound 372 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796155872078.2 ms by the reads' lowest (1796155872320.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 360 reads, 340 flips | 10 of 10 events paired: the sound 65.9 ms after its picture at the median, from -28.4 to 78.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796155874835.9, 4.7), (1796155877880.3, 7.8), (1796155886091.9, 11.3), (1796155901331.7, 7.2), (1796155903839.8, 11.4), (1796155928080.7, 19.3), (1796155928114.8, 30.1)] | without the sink's latency: from -28.4 to 78.8 | a tap's first changed picture 51.8 ms after it at the median, 162.1 at most | {"tap": 1796155873953.0, "picture_wait": 162.1, "sound_wait": 133.7, "offset": -28.4, "offset_mixed": -28.4} | {"tap": 1796155877532.0, "picture_wait": 51.4, "sound_wait": 91.6, "offset": 40.2, "of
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -28.4 ms against its picture without the sink's latency (-28.4 with it), the median 65.9 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 78.8 ms after its picture, the median 65.9 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 51.8 ms after it at the median, 162.1 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 10 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 15527: alive (state S, cpu ticks 403 to 420)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796155998413 1796156002434 1796156005986 1796156010005 1796156013904 | tap at 1796155994278 ms: the first sound 4135 ms after it | tap at 1796155998244 ms: the first sound 169 ms after it | tap at 1796156002257 ms: the first sound 177 ms after it | tap at 1796156005829 ms: the first sound 157 ms after it | tap at 1796156009801 ms: the first sound 204 ms after it | tap at 1796156013732 ms: the first sound 172 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796155992223.3 ms by the reads' lowest (1796155992250.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 257 reads, 246 flips | 5 of 6 events paired: the sound 89.5 ms after its picture at the median, from 72.9 to 114.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796156001062.1, 3.2), (1796156027194.5, 17.4), (1796156027262.0, 23.1)] | without the sink's latency: from 72.9 to 114.6 | a tap's first changed picture 61.3 ms after it at the median, 168.1 at most | {"tap": 1796155994278.0, "picture_wait": 168.1, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796155998244.0, "picture_wait": 62.8, "sound_wait": 143.8, "offset": 81.1, "offset_mixed": 81.1} | {"tap": 1796156002257.0, "picture_wait": 60.3, "sound_wait": 151.2, "offset": 90.9
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 72.9 ms against its picture without the sink's latency (72.9 with it), the median 89.5 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 114.6 ms after its picture, the median 89.5 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 61.3 ms after it at the median, 168.1 at most (at most 250)

