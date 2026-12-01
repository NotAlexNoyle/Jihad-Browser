# Finger suite report — 2026-12-01T09:23:12

Shells: enyo, mochi, mojo. Scripts: 4. 1287 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 44-av-sync-late-max: the latest sound 201.7 ms after its picture, the median 55.2 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 61.3 ms after it at the median, 116.0 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-video-h264 | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -60.9 ms against its picture without the sink's latency (-60.9 with it), the median 10.4 (at most 45 early) | cavekit-flash.md R14 |
| enyo | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 6.8 ms after its picture, the median 3.1 (at most 125 late) | cavekit-flash.md R14 |
| mochi | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 50.0 ms after it at the median, 65.6 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 64.1 ms after it at the median, 265.4 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-video-h264 | **fail** | 9 ok, 1 failed | CHECK FAIL 27-av-sync-late-max: the latest sound 254.1 ms after its picture, the median 249.0 (at most 125 late) | cavekit-flash.md R14 |
| mochi | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 3.8 ms after its picture, the median -3.9 (at most 125 late) | cavekit-flash.md R14 |
| mojo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 48.2 ms after it at the median, 146.1 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 67.2 ms after it at the median, 121.3 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-video-h264 | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -52.5 ms against its picture without the sink's latency (-52.5 with it), the median 22.7 (at most 45 early) | cavekit-flash.md R14 |
| mojo | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 6.3 ms after its picture, the median -6.1 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (166037/454777767) jihad (start) running, process 11988
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (166043/189001174) jihad-mochi (start) running, process 28361
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (166047/828792432) jihad-mojo (start) running, process 12247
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 5 content frames at +9 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 29532: alive (state S, cpu ticks 438 to 456)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796135039547 1796135043935 1796135048301 1796135053061 1796135057403 1796135062163 1796135066900 1796135071474 1796135076072 1796135080600 | tap at 1796135038990 ms: the first sound 557 ms after it | tap at 1796135043603 ms: the first sound 332 ms after it | tap at 1796135047988 ms: the first sound 313 ms after it | tap at 1796135052724 ms: the first sound 337 ms after it | tap at 1796135057078 ms: the first sound 325 ms after it | tap at 1796135061788 ms: the first sound 375 ms after it | tap at 1796135066588 ms: the first sound 312 ms after it | tap at 1796135071147 ms: the first sound 327 ms after it | tap at 1796135075695 ms: the first sound 377 ms after it | tap at 1796135080245 ms: the first sound 355 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796135036139.2 ms by the reads' lowest (1796135036377.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 370 reads, 353 flips | 10 of 10 events paired: the sound 55.2 ms after its picture at the median, from 23.6 to 201.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796135036400.2, 81.7), (1796135036776.6, 18.8), (1796135036905.4, 10.9), (1796135037020.5, 4.4), (1796135091678.9, 8.3), (1796135092111.6, 14.7), (1796135092170.1, 24.4)] | without the sink's latency: from 23.6 to 201.7 | a tap's first changed picture 53.5 ms after it at the median, 117.3 at most | {"tap": 1796135038990.0, "picture_wait": 117.3, "sound_wait": 319.0, "offset": 201.7, "offset_mixed": 201.7} | {"tap": 1796135043603.0, "picture_wait": 65.4, "sound_wait": 98.9, "offset": 33.5, "o
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 23.6 ms against its picture without the sink's latency (23.6 with it), the median 55.2 (at most 45 early)
    CHECK FAIL 44-av-sync-late-max: the latest sound 201.7 ms after its picture, the median 55.2 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 53.5 ms after it at the median, 117.3 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 1674: alive (state S, cpu ticks 406 to 424)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796135171196 1796135175775 1796135180627 1796135185133 1796135189682 | tap at 1796135166335 ms: the first sound 4861 ms after it | tap at 1796135171040 ms: the first sound 156 ms after it | tap at 1796135175635 ms: the first sound 140 ms after it | tap at 1796135180437 ms: the first sound 190 ms after it | tap at 1796135184973 ms: the first sound 160 ms after it | tap at 1796135189528 ms: the first sound 154 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796135163638.6 ms by the reads' lowest (1796135163659.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 271 reads, 263 flips | 5 of 6 events paired: the sound 72.7 ms after its picture at the median, from 54.9 to 81.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796135194921.7, 3.8), (1796135198270.9, 9.8), (1796135198603.8, 15.2), (1796135198652.2, 21.2), (1796135198681.1, 26.9)] | without the sink's latency: from 54.9 to 81.1 | a tap's first changed picture 61.3 ms after it at the median, 116.0 at most | {"tap": 1796135166335.0, "picture_wait": 91.6, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796135171040.0, "picture_wait": 55.4, "sound_wait": 136.5, "offset": 81.1, "offset_mixed": 81.1} | {"tap": 1796135175635.0, "picture_wa
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 54.9 ms against its picture without the sink's latency (54.9 with it), the median 72.7 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 81.1 ms after its picture, the median 72.7 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 61.3 ms after it at the median, 116.0 at most (at most 250)

### enyo / flash-sync-video-h264 — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +8 s, 4 content frame
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 5695: alive (state R, cpu ticks 2534 to 2556)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796135261342 1796135264171 1796135265550 1796135267837 1796135269467 1796135272174 1796135273675 1796135276050 1796135277759 1796135280337 1796135281839 1796135284259
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796135260747.6 ms by the reads' lowest (1796135260780.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 880 reads, 874 flips | 11 of 11 events paired: the sound 10.4 ms after its picture at the median, from -60.9 to 118.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796135265788.4, 3.3), (1796135288578.8, 6.9), (1796135288739.4, 11.8), (1796135288768.2, 17.3)] | without the sink's latency: from -60.9 to 118.8 | {"picture": 1796135264121.0, "sound": 1796135264140.3, "offset": 19.3, "offset_mixed": 19.3} | {"picture": 1796135265508.4, "sound": 1796135265519.5, "offset": 11.1, "offset_mixed": 11.1} | {"picture": 1796135267815.6, "sound": 1796135267807.4, "offset": -8.2, "offset_mixed": -8.2} | {"picture": 1796135269435.6, "sound": 1796135269435.8, "offset
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -60.9 ms against its picture without the sink's latency (-60.9 with it), the median 10.4 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 118.8 ms after its picture, the median 10.4 (at most 125 late)

### enyo / flash-sync-video-spark — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +8 s, 5 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 9473: alive (state S, cpu ticks 788 to 809)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796135360883 1796135363712 1796135365091 1796135367379 1796135369008 1796135371715 1796135373216 1796135375591 1796135377300 1796135379878 1796135381381 1796135383800
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796135360137.9 ms by the reads' lowest (1796135360161.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 627 reads, 621 flips | 11 of 11 events paired: the sound 3.1 ms after its picture at the median, from -11.4 to 6.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796135364979.1, 3.2), (1796135387615.8, 8.7), (1796135388133.7, 15.7), (1796135388164.2, 23.0)] | without the sink's latency: from -11.4 to 6.8 | {"picture": 1796135363702.8, "sound": 1796135363691.5, "offset": -11.4, "offset_mixed": -11.4} | {"picture": 1796135365069.3, "sound": 1796135365071.1, "offset": 1.7, "offset_mixed": 1.7} | {"picture": 1796135367363.7, "sound": 1796135367358.5, "offset": -5.2, "offset_mixed": -5.2} | {"picture": 1796135368982.8, "sound": 1796135368987.7, "offset": 4.
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -11.4 ms against its picture without the sink's latency (-11.4 with it), the median 3.1 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 6.8 ms after its picture, the median 3.1 (at most 125 late)

### mochi / flash-sync-app-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +4 s, load done at +11 s, 5 content frames at +11 s; the GPU path, frames o
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 13429: alive (state S, cpu ticks 424 to 441)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796135465279 1796135470109 1796135475101 1796135480256 1796135485040 1796135490125 1796135494815 1796135499947 1796135505055 1796135510140 | tap at 1796135464855 ms: the first sound 424 ms after it | tap at 1796135469756 ms: the first sound 353 ms after it | tap at 1796135474768 ms: the first sound 333 ms after it | tap at 1796135479915 ms: the first sound 341 ms after it | tap at 1796135484689 ms: the first sound 351 ms after it | tap at 1796135489796 ms: the first sound 329 ms after it | tap at 1796135494444 ms: the first sound 371 ms after it | tap at 1796135499576 ms: the first sound 371 ms after it | tap at 1796135504716 ms: the first sound 339 ms after it | tap at 1796135509827 ms: the first sound 313 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796135461795.6 ms by the reads' lowest (1796135462028.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 340 reads, 328 flips | 9 of 10 events paired: the sound 65.3 ms after its picture at the median, from 39.2 to 98.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796135462051.6, 85.2), (1796135462508.1, 24.2), (1796135462556.5, 9.3), (1796135471833.9, 3.1), (1796135517762.9, 7.1), (1796135517791.5, 12.5), (1796135517822.1, 20.0)] | without the sink's latency: from 39.2 to 98.1 | a tap's first changed picture 50.0 ms after it at the median, 65.6 at most | {"tap": 1796135464855.0, "picture_wait": null, "sound_wait": 192.1, "offset": null, "offset_mixed": null} | {"tap": 1796135469756.0, "picture_wait": 55.4, "sound_wait": 123.1, "offset": 67.6, "offset_m
    CHECK ok 42-av-sync-events-min: 9 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 39.2 ms against its picture without the sink's latency (39.2 with it), the median 65.3 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 98.1 ms after its picture, the median 65.3 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 50.0 ms after it at the median, 65.6 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 5 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 17872: alive (state S, cpu ticks 417 to 437)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796135595332 1796135600190 1796135605251 1796135610082 1796135615165 | tap at 1796135590540 ms: the first sound 4792 ms after it | tap at 1796135595198 ms: the first sound 134 ms after it | tap at 1796135600044 ms: the first sound 146 ms after it | tap at 1796135605076 ms: the first sound 175 ms after it | tap at 1796135609935 ms: the first sound 147 ms after it | tap at 1796135615012 ms: the first sound 153 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796135587546.9 ms by the reads' lowest (1796135587566.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 255 reads, 244 flips | 5 of 6 events paired: the sound 69.7 ms after its picture at the median, from 58.3 to 86.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796135592081.1, 3.8), (1796135622510.0, 14.6), (1796135622560.7, 21.4), (1796135622589.5, 26.9)] | without the sink's latency: from 58.3 to 86.1 | a tap's first changed picture 64.1 ms after it at the median, 265.4 at most | {"tap": 1796135590540.0, "picture_wait": 265.4, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796135595198.0, "picture_wait": 58.1, "sound_wait": 116.3, "offset": 58.3, "offset_mixed": 58.3} | {"tap": 1796135600044.0, "picture_wait": 58.1, "sound_wait"
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 58.3 ms against its picture without the sink's latency (58.3 with it), the median 69.7 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 86.1 ms after its picture, the median 69.7 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 64.1 ms after it at the median, 265.4 at most (at most 250)

### mochi / flash-sync-video-h264 — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 3 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 22021: alive (state S, cpu ticks 1446 to 1471)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796135689093 1796135690472 1796135693302 1796135694681 1796135696968 1796135698597 1796135701305 1796135702806 1796135705181 1796135706889 1796135709468 1796135710970 1796135713389
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796135688766.0 ms by the reads' lowest (1796135688768.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 628 reads, 620 flips | 11 of 11 events paired: the sound 249.0 ms after its picture at the median, from 234.2 to 254.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796135691241.9, 5.2), (1796135716571.6, 11.3), (1796135716761.9, 15.9), (1796135716789.9, 20.6)] | without the sink's latency: from 234.2 to 254.1 | {"picture": 1796135693065.3, "sound": 1796135693301.1, "offset": 235.8, "offset_mixed": 235.8} | {"picture": 1796135694428.4, "sound": 1796135694680.3, "offset": 251.9, "offset_mixed": 251.9} | {"picture": 1796135696735.3, "sound": 1796135696969.5, "offset": 234.2, "offset_mixed": 234.2} | {"picture": 1796135698344.9, "sound": 1796135698599.0,
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound 234.2 ms against its picture without the sink's latency (234.2 with it), the median 249.0 (at most 45 early)
    CHECK FAIL 27-av-sync-late-max: the latest sound 254.1 ms after its picture, the median 249.0 (at most 125 late)

### mochi / flash-sync-video-spark — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +9 s, 6 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 25841: alive (state S, cpu ticks 811 to 834)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796135784679 1796135787509 1796135788888 1796135791175 1796135792804 1796135795511 1796135797013 1796135799388 1796135801096 1796135803675 1796135805177 1796135807596
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796135783848.1 ms by the reads' lowest (1796135783848.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 620 reads, 615 flips | 11 of 11 events paired: the sound -3.9 ms after its picture at the median, from -44.6 to 3.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796135783920.9, 3.2), (1796135811522.2, 9.0), (1796135811842.7, 14.5), (1796135811870.5, 19.1)] | without the sink's latency: from -44.6 to 3.8 | {"picture": 1796135787523.2, "sound": 1796135787511.5, "offset": -11.7, "offset_mixed": -11.7} | {"picture": 1796135788887.0, "sound": 1796135788890.7, "offset": 3.8, "offset_mixed": 3.8} | {"picture": 1796135791188.7, "sound": 1796135791178.2, "offset": -10.5, "offset_mixed": -10.5} | {"picture": 1796135792813.9, "sound": 1796135792807.4, "offset":
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -44.6 ms against its picture without the sink's latency (-44.6 with it), the median -3.9 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 3.8 ms after its picture, the median -3.9 (at most 125 late)

### mojo / flash-sync-app-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 29709: alive (state S, cpu ticks 446 to 470)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796135882971 1796135887684 1796135892839 1796135897971 1796135902847 1796135907932 1796135913157 1796135918056 1796135923327 1796135928273 | tap at 1796135882624 ms: the first sound 347 ms after it | tap at 1796135887354 ms: the first sound 330 ms after it | tap at 1796135892467 ms: the first sound 372 ms after it | tap at 1796135897635 ms: the first sound 336 ms after it | tap at 1796135902506 ms: the first sound 341 ms after it | tap at 1796135907602 ms: the first sound 330 ms after it | tap at 1796135912805 ms: the first sound 352 ms after it | tap at 1796135917721 ms: the first sound 335 ms after it | tap at 1796135923005 ms: the first sound 322 ms after it | tap at 1796135927942 ms: the first sound 331 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796135879420.3 ms by the reads' lowest (1796135879656.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 354 reads, 337 flips | 10 of 10 events paired: the sound 51.6 ms after its picture at the median, from -35.1 to 87.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796135879679.4, 82.8), (1796135880215.6, 26.2), (1796135880299.8, 5.1), (1796135935231.1, 9.8), (1796135935421.8, 18.1), (1796135935448.5, 21.6)] | without the sink's latency: from -35.1 to 87.6 | a tap's first changed picture 48.2 ms after it at the median, 146.1 at most | {"tap": 1796135882624.0, "picture_wait": 146.1, "sound_wait": 111.0, "offset": -35.1, "offset_mixed": -35.1} | {"tap": 1796135887354.0, "picture_wait": 48.1, "sound_wait": 96.3, "offset": 48.3, "offset_mixed": 48.3} | {"t
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -35.1 ms against its picture without the sink's latency (-35.1 with it), the median 51.6 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 87.6 ms after its picture, the median 51.6 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 48.2 ms after it at the median, 146.1 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 1785: alive (state S, cpu ticks 412 to 431)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796136015015 1796136019989 1796136025027 1796136029928 1796136035197 | tap at 1796136009932 ms: the first sound 5083 ms after it | tap at 1796136014844 ms: the first sound 171 ms after it | tap at 1796136019824 ms: the first sound 165 ms after it | tap at 1796136024871 ms: the first sound 156 ms after it | tap at 1796136029785 ms: the first sound 143 ms after it | tap at 1796136035046 ms: the first sound 151 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796136006743.6 ms by the reads' lowest (1796136006766.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 259 reads, 250 flips | 5 of 6 events paired: the sound 73.0 ms after its picture at the median, from 48.2 to 86.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796136027278.9, 3.5), (1796136041539.0, 11.9), (1796136041730.8, 18.0), (1796136041758.5, 21.4)] | without the sink's latency: from 48.2 to 86.8 | a tap's first changed picture 67.2 ms after it at the median, 121.3 at most | {"tap": 1796136009932.0, "picture_wait": 121.3, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796136014844.0, "picture_wait": 64.4, "sound_wait": 151.2, "offset": 86.8, "offset_mixed": 86.8} | {"tap": 1796136019824.0, "picture_wait": 68.9, "sound_wait"
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 48.2 ms against its picture without the sink's latency (48.2 with it), the median 73.0 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 86.8 ms after its picture, the median 73.0 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 67.2 ms after it at the median, 121.3 at most (at most 250)

### mojo / flash-sync-video-h264 — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 4 content frame
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 5930: alive (state S, cpu ticks 2610 to 2631)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1796136107468 1796136108847 1796136111135 1796136112764 1796136115471 1796136116972 1796136119347 1796136121056 1796136123634 1796136125136 1796136127556
    CHECK ok 22-sound-onsets-min: 11 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796136105194.3 ms by the reads' lowest (1796136105220.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 797 reads, 790 flips | 9 of 9 events paired: the sound 22.7 ms after its picture at the median, from -52.5 to 93.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796136110061.7, 5.2), (1796136133211.3, 13.8)] | without the sink's latency: from -52.5 to 93.0 | {"picture": 1796136111165.8, "sound": 1796136111113.2, "offset": -52.5, "offset_mixed": -52.5} | {"picture": 1796136112716.5, "sound": 1796136112739.2, "offset": 22.7, "offset_mixed": 22.7} | {"picture": 1796136115451.1, "sound": 1796136115445.4, "offset": -5.7, "offset_mixed": -5.7} | {"picture": 1796136116933.9, "sound": 1796136116946.6, "offset": 12.7, "offset_mixed": 12.7}
    CHECK ok 25-av-sync-events-min: 9 of 9 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -52.5 ms against its picture without the sink's latency (-52.5 with it), the median 22.7 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 93.0 ms after its picture, the median 22.7 (at most 125 late)

### mojo / flash-sync-video-spark — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +9 s, 9 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 9762: alive (state R, cpu ticks 795 to 816)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796136202489 1796136205318 1796136206697 1796136208984 1796136210614 1796136213321 1796136214822 1796136217197 1796136218906 1796136221484 1796136222986 1796136225406
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796136201986.7 ms by the reads' lowest (1796136202011.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 611 reads, 605 flips | 11 of 11 events paired: the sound -6.1 ms after its picture at the median, from -44.5 to 6.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796136202717.5, 3.2), (1796136227614.7, 6.3), (1796136229654.7, 13.0)] | without the sink's latency: from -44.5 to 6.3 | {"picture": 1796136205306.0, "sound": 1796136205295.3, "offset": -10.8, "offset_mixed": -10.8} | {"picture": 1796136206683.7, "sound": 1796136206674.5, "offset": -9.2, "offset_mixed": -9.2} | {"picture": 1796136209009.7, "sound": 1796136208965.2, "offset": -44.5, "offset_mixed": -44.5} | {"picture": 1796136210614.1, "sound": 1796136210593.1, "offset": -21.0, "offset_mixed":
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -44.5 ms against its picture without the sink's latency (-44.5 with it), the median -6.1 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 6.3 ms after its picture, the median -6.1 (at most 125 late)

