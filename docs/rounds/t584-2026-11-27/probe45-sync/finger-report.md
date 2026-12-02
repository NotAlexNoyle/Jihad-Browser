# Finger suite report — 2026-12-01T21:20:29

Shells: enyo, mochi, mojo. Scripts: 2. 682 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 52.5 ms after it at the median, 111.6 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 57.9 ms after it at the median, 104.8 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 51.7 ms after it at the median, 136.0 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 73.0 ms after it at the median, 511.3 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 50.6 ms after it at the median, 160.0 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 71.8 ms after it at the median, 154.4 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (208469/530886287) jihad (start) running, process 1198
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (208473/770604658) jihad-mochi (start) running, process 10370
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (208478/417150878) jihad-mojo (start) running, process 18874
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +10 s, 9 content frames at +10 s; the GPU path, frames of
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 26219: alive (state S, cpu ticks 428 to 445)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796178073855 1796178078522 1796178082772 1796178087230 1796178091479 1796178095705 1796178099955 1796178104111 1796178108685 1796178113190 | tap at 1796178073510 ms: the first sound 345 ms after it | tap at 1796178078187 ms: the first sound 335 ms after it | tap at 1796178082417 ms: the first sound 355 ms after it | tap at 1796178086892 ms: the first sound 338 ms after it | tap at 1796178091146 ms: the first sound 333 ms after it | tap at 1796178095408 ms: the first sound 297 ms after it | tap at 1796178099592 ms: the first sound 363 ms after it | tap at 1796178103768 ms: the first sound 343 ms after it | tap at 1796178108332 ms: the first sound 353 ms after it | tap at 1796178112833 ms: the first sound 357 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796178070535.0 ms by the reads' lowest (1796178070767.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 387 reads, 330 flips | 10 of 10 events paired: the sound 60.4 ms after its picture at the median, from 1.6 to 80.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796178070790.7, 80.4), (1796178071083.3, 27.0), (1796178071182.3, 23.5), (1796178071297.8, 12.0), (1796178071572.8, 6.4), (1796178104523.7, 3.0), (1796178126341.3, 8.0), (1796178126531.4, 13.1)] | without the sink's latency: from 1.6 to 80.7 | a tap's first changed picture 52.5 ms after it at the median, 111.6 at most | {"tap": 1796178073510.0, "picture_wait": 111.6, "sound_wait": 113.2, "offset": 1.6, "offset_mixed": 1.6} | {"tap": 1796178078187.0, "picture_wait": 45.3, "sound_wait": 103.9, "
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 1.6 ms against its picture without the sink's latency (1.6 with it), the median 60.4 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 80.7 ms after its picture, the median 60.4 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 52.5 ms after it at the median, 111.6 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 30879: alive (state S, cpu ticks 412 to 434)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796178198112 1796178202691 1796178207334 1796178211933 1796178216320 | tap at 1796178193156 ms: the first sound 4956 ms after it | tap at 1796178197969 ms: the first sound 143 ms after it | tap at 1796178202560 ms: the first sound 131 ms after it | tap at 1796178207166 ms: the first sound 168 ms after it | tap at 1796178211781 ms: the first sound 152 ms after it | tap at 1796178216137 ms: the first sound 183 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796178189990.1 ms by the reads' lowest (1796178190013.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 265 reads, 248 flips | 5 of 6 events paired: the sound 60.6 ms after its picture at the median, from 54.8 to 106.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796178192294.8, 3.3), (1796178224923.0, 10.1), (1796178224954.1, 13.8), (1796178225004.1, 21.5), (1796178225032.4, 26.6)] | without the sink's latency: from 54.8 to 106.1 | a tap's first changed picture 57.9 ms after it at the median, 104.8 at most | {"tap": 1796178193156.0, "picture_wait": 104.8, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796178197969.0, "picture_wait": 60.7, "sound_wait": 121.4, "offset": 60.6, "offset_mixed": 60.6} | {"tap": 1796178202560.0, "pictur
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 54.8 ms against its picture without the sink's latency (54.8 with it), the median 60.6 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 106.1 ms after its picture, the median 60.6 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 57.9 ms after it at the median, 104.8 at most (at most 250)

### mochi / flash-sync-app-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +9 s, 13 content frames at +9 s; the GPU path, frames of
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 2667: alive (state S, cpu ticks 452 to 470)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796178290019 1796178294408 1796178299168 1796178303510 1796178308108 1796178312821 1796178317257 1796178321691 1796178326034 1796178330608 | tap at 1796178289681 ms: the first sound 338 ms after it | tap at 1796178294069 ms: the first sound 339 ms after it | tap at 1796178298809 ms: the first sound 359 ms after it | tap at 1796178303164 ms: the first sound 346 ms after it | tap at 1796178307797 ms: the first sound 311 ms after it | tap at 1796178312499 ms: the first sound 322 ms after it | tap at 1796178316901 ms: the first sound 356 ms after it | tap at 1796178321298 ms: the first sound 393 ms after it | tap at 1796178325717 ms: the first sound 317 ms after it | tap at 1796178330264 ms: the first sound 344 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796178286533.3 ms by the reads' lowest (1796178286768.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 357 reads, 324 flips | 10 of 10 events paired: the sound 51.4 ms after its picture at the median, from -32.2 to 84.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796178286791.6, 85.4), (1796178287246.9, 10.0), (1796178287410.8, 6.6), (1796178287547.9, 3.4), (1796178342069.9, 10.4), (1796178342532.9, 16.2), (1796178342562.3, 22.4)] | without the sink's latency: from -32.2 to 84.1 | a tap's first changed picture 51.7 ms after it at the median, 136.0 at most | {"tap": 1796178289681.0, "picture_wait": 136.0, "sound_wait": 103.8, "offset": -32.2, "offset_mixed": -32.2} | {"tap": 1796178294069.0, "picture_wait": 54.9, "sound_wait": 107.0, "offset": 52.0, "
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -32.2 ms against its picture without the sink's latency (-32.2 with it), the median 51.4 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 84.1 ms after its picture, the median 51.4 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 51.7 ms after it at the median, 136.0 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 7636: alive (state S, cpu ticks 397 to 415)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796178420573 1796178425222 1796178429656 1796178434418 1796178438874 | tap at 1796178415752 ms: the first sound 4821 ms after it | tap at 1796178420376 ms: the first sound 197 ms after it | tap at 1796178425024 ms: the first sound 198 ms after it | tap at 1796178429480 ms: the first sound 176 ms after it | tap at 1796178434261 ms: the first sound 157 ms after it | tap at 1796178438711 ms: the first sound 163 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796178412990.6 ms by the reads' lowest (1796178413015.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 267 reads, 228 flips | 5 of 6 events paired: the sound 64.4 ms after its picture at the median, from 52.7 to 110.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796178419927.6, 3.3), (1796178447626.0, 10.7), (1796178447975.9, 16.1), (1796178448006.6, 22.0)] | without the sink's latency: from 52.7 to 110.0 | a tap's first changed picture 73.0 ms after it at the median, 511.3 at most | {"tap": 1796178415752.0, "picture_wait": 511.3, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796178420376.0, "picture_wait": 121.9, "sound_wait": 174.6, "offset": 52.7, "offset_mixed": 52.7} | {"tap": 1796178425024.0, "picture_wait": 63.3, "sound_wa
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 52.7 ms against its picture without the sink's latency (52.7 with it), the median 64.4 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 110.0 ms after its picture, the median 64.4 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 73.0 ms after it at the median, 511.3 at most (at most 250)

### mojo / flash-sync-app-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 10 content frames at +8 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 11824: alive (state S, cpu ticks 418 to 437)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796178518735 1796178523287 1796178527838 1796178532389 1796178536917 1796178541584 1796178546460 1796178551011 1796178555864 1796178560694 | tap at 1796178518303 ms: the first sound 432 ms after it | tap at 1796178522972 ms: the first sound 315 ms after it | tap at 1796178527462 ms: the first sound 376 ms after it | tap at 1796178532064 ms: the first sound 325 ms after it | tap at 1796178536563 ms: the first sound 354 ms after it | tap at 1796178541262 ms: the first sound 322 ms after it | tap at 1796178546102 ms: the first sound 358 ms after it | tap at 1796178550661 ms: the first sound 350 ms after it | tap at 1796178555503 ms: the first sound 361 ms after it | tap at 1796178560331 ms: the first sound 363 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796178515149.4 ms by the reads' lowest (1796178515387.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 353 reads, 331 flips | 10 of 10 events paired: the sound 68.4 ms after its picture at the median, from 22.5 to 92.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796178515410.9, 83.8), (1796178515919.1, 17.2), (1796178516002.2, 5.4), (1796178571118.2, 8.7), (1796178571146.6, 13.9), (1796178571183.6, 27.6)] | without the sink's latency: from 22.5 to 92.9 | a tap's first changed picture 50.6 ms after it at the median, 160.0 at most | {"tap": 1796178518303.0, "picture_wait": 160.0, "sound_wait": 194.7, "offset": 34.7, "offset_mixed": 34.7} | {"tap": 1796178522972.0, "picture_wait": 52.4, "sound_wait": 80.3, "offset": 27.9, "offset_mixed": 27.9} | {"tap":
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 22.5 ms against its picture without the sink's latency (22.5 with it), the median 68.4 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 92.9 ms after its picture, the median 68.4 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 50.6 ms after it at the median, 160.0 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 16242: alive (state S, cpu ticks 425 to 445)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796178643315 1796178647894 1796178652398 1796178656927 1796178661709 | tap at 1796178638333 ms: the first sound 4982 ms after it | tap at 1796178643156 ms: the first sound 159 ms after it | tap at 1796178647736 ms: the first sound 158 ms after it | tap at 1796178652236 ms: the first sound 162 ms after it | tap at 1796178656764 ms: the first sound 163 ms after it | tap at 1796178661547 ms: the first sound 162 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796178635362.4 ms by the reads' lowest (1796178635387.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 263 reads, 243 flips | 5 of 6 events paired: the sound 67.5 ms after its picture at the median, from 61.8 to 82.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796178641669.5, 3.0), (1796178670291.4, 6.2), (1796178670320.7, 12.3), (1796178670352.8, 15.6), (1796178670400.4, 22.4)] | without the sink's latency: from 61.8 to 82.7 | a tap's first changed picture 71.8 ms after it at the median, 154.4 at most | {"tap": 1796178638333.0, "picture_wait": 154.4, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796178643156.0, "picture_wait": 71.8, "sound_wait": 135.7, "offset": 63.9, "offset_mixed": 63.9} | {"tap": 1796178647736.0, "picture_w
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 61.8 ms against its picture without the sink's latency (61.8 with it), the median 67.5 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 82.7 ms after its picture, the median 67.5 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 71.8 ms after it at the median, 154.4 at most (at most 250)

