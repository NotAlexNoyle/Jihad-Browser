# Finger suite report — 2026-12-01T09:48:55

Shells: enyo, mochi, mojo. Scripts: 4. 1252 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 46.6 ms after it at the median, 107.4 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 58.3 ms after it at the median, 116.1 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-video-h264 | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 86.7 ms after its picture, the median 25.8 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 9.3 ms after its picture, the median -5.2 (at most 125 late) | cavekit-flash.md R14 |
| mochi | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 52.4 ms after it at the median, 95.0 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 65.6 ms after it at the median, 395.0 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-video-h264 | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 108.6 ms after its picture, the median 37.2 (at most 125 late) | cavekit-flash.md R14 |
| mochi | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 48.6 ms after its picture, the median -2.0 (at most 125 late) | cavekit-flash.md R14 |
| mojo | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -67.3 ms against its picture without the sink's latency (-67.3 with it), the median 60.9 (at most 45 early) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 61.2 ms after it at the median, 143.9 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-video-h264 | **fail** | 9 ok, 1 failed | CHECK FAIL 27-av-sync-late-max: the latest sound 147.5 ms after its picture, the median 45.5 (at most 125 late) | cavekit-flash.md R14 |
| mojo | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 4.7 ms after its picture, the median -3.8 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (167545/182964291) jihad (start) running, process 11886
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (167549/24973623) jihad-mochi (start) running, process 27955
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (167556/55837769) jihad-mojo (start) running, process 12017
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 29086: alive (state S, cpu ticks 432 to 449)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796136576711 1796136580241 1796136583584 1796136587044 1796136590713 1796136594149 1796136597609 1796136601255 1796136604575 1796136607989 | tap at 1796136576363 ms: the first sound 348 ms after it | tap at 1796136579908 ms: the first sound 333 ms after it | tap at 1796136583208 ms: the first sound 376 ms after it | tap at 1796136586724 ms: the first sound 320 ms after it | tap at 1796136590389 ms: the first sound 324 ms after it | tap at 1796136593758 ms: the first sound 391 ms after it | tap at 1796136597289 ms: the first sound 320 ms after it | tap at 1796136600942 ms: the first sound 313 ms after it | tap at 1796136604249 ms: the first sound 326 ms after it | tap at 1796136607619 ms: the first sound 370 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796136574386.1 ms by the reads' lowest (1796136574621.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 365 reads, 354 flips | 10 of 10 events paired: the sound 47.4 ms after its picture at the median, from 5.9 to 100.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796136588393.1, 3.3), (1796136630192.5, 6.8), (1796136630381.8, 12.4), (1796136630412.0, 19.4)] | without the sink's latency: from 5.9 to 100.9 | a tap's first changed picture 46.6 ms after it at the median, 107.4 at most | {"tap": 1796136576363.0, "picture_wait": 107.4, "sound_wait": 113.3, "offset": 5.9, "offset_mixed": 5.9} | {"tap": 1796136579908.0, "picture_wait": 43.4, "sound_wait": 99.3, "offset": 55.9, "offset_mixed": 55.9} | {"tap": 1796136583208.0, "picture_wait": 46.3, "sound_wait"
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 5.9 ms against its picture without the sink's latency (5.9 with it), the median 47.4 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 100.9 ms after its picture, the median 47.4 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 46.6 ms after it at the median, 107.4 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 1157: alive (state S, cpu ticks 390 to 410)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796136701953 1796136705649 1796136709015 1796136712500 1796136715911 | tap at 1796136698330 ms: the first sound 3623 ms after it | tap at 1796136701771 ms: the first sound 182 ms after it | tap at 1796136705463 ms: the first sound 186 ms after it | tap at 1796136708885 ms: the first sound 130 ms after it | tap at 1796136712350 ms: the first sound 150 ms after it | tap at 1796136715753 ms: the first sound 158 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796136696502.0 ms by the reads' lowest (1796136696527.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 266 reads, 261 flips | 5 of 6 events paired: the sound 73.6 ms after its picture at the median, from 57.0 to 108.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796136702160.8, 3.6), (1796136730808.4, 7.5), (1796136731298.7, 10.9), (1796136731489.7, 18.5), (1796136731518.1, 22.1)] | without the sink's latency: from 57.0 to 108.1 | a tap's first changed picture 58.3 ms after it at the median, 116.1 at most | {"tap": 1796136698330.0, "picture_wait": 116.1, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796136701771.0, "picture_wait": 70.5, "sound_wait": 158.7, "offset": 88.1, "offset_mixed": 88.1} | {"tap": 1796136705463.0, "picture
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 57.0 ms against its picture without the sink's latency (57.0 with it), the median 73.6 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 108.1 ms after its picture, the median 73.6 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 58.3 ms after it at the median, 116.1 at most (at most 250)

### enyo / flash-sync-video-h264 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +8 s, 7 content frame
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 5514: alive (state S, cpu ticks 2583 to 2606)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796136797971 1796136800800 1796136802180 1796136804467 1796136806096 1796136808803 1796136810304 1796136812679 1796136814388 1796136816967 1796136818469 1796136820888
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796136797113.5 ms by the reads' lowest (1796136797138.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 930 reads, 924 flips | 11 of 11 events paired: the sound 25.8 ms after its picture at the median, from -8.7 to 86.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796136798142.0, 4.3), (1796136824780.3, 9.8), (1796136825110.3, 16.8)] | without the sink's latency: from -8.7 to 86.7 | {"picture": 1796136800788.2, "sound": 1796136800779.5, "offset": -8.7, "offset_mixed": -8.7} | {"picture": 1796136802161.1, "sound": 1796136802158.9, "offset": -2.2, "offset_mixed": -2.2} | {"picture": 1796136804393.7, "sound": 1796136804447.7, "offset": 53.9, "offset_mixed": 53.9} | {"picture": 1796136806051.1, "sound": 1796136806076.9, "offset": 25.8, "offset_mixed": 25.8
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -8.7 ms against its picture without the sink's latency (-8.7 with it), the median 25.8 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 86.7 ms after its picture, the median 25.8 (at most 125 late)

### enyo / flash-sync-video-spark — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +10 s, 15 content fr
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 9409: alive (state S, cpu ticks 790 to 809)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796136892932 1796136895761 1796136897140 1796136899427 1796136901057 1796136903764 1796136905265 1796136907640 1796136909349 1796136911927 1796136913429 1796136915849
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796136891544.7 ms by the reads' lowest (1796136891568.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 649 reads, 643 flips | 12 of 12 events paired: the sound -5.2 ms after its picture at the median, from -30.0 to 9.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796136894151.5, 4.2), (1796136919511.0, 9.5), (1796136919544.3, 19.6), (1796136919575.8, 27.9)] | without the sink's latency: from -30.0 to 9.3 | {"picture": 1796136892940.1, "sound": 1796136892910.0, "offset": -30.0, "offset_mixed": -30.0} | {"picture": 1796136895745.2, "sound": 1796136895740.8, "offset": -4.4, "offset_mixed": -4.4} | {"picture": 1796136897126.7, "sound": 1796136897120.7, "offset": -5.9, "offset_mixed": -5.9} | {"picture": 1796136899405.6, "sound": 1796136899408.8, "offset":
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -30.0 ms against its picture without the sink's latency (-30.0 with it), the median -5.2 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 9.3 ms after its picture, the median -5.2 (at most 125 late)

### mochi / flash-sync-app-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 13295: alive (state S, cpu ticks 432 to 451)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796136986196 1796136990051 1796136993511 1796136997319 1796137000825 1796137004633 1796137008464 1796137012296 1796137015848 1796137019773 | tap at 1796136985869 ms: the first sound 327 ms after it | tap at 1796136989673 ms: the first sound 378 ms after it | tap at 1796136993202 ms: the first sound 309 ms after it | tap at 1796136996964 ms: the first sound 355 ms after it | tap at 1796137000489 ms: the first sound 336 ms after it | tap at 1796137004285 ms: the first sound 348 ms after it | tap at 1796137008122 ms: the first sound 342 ms after it | tap at 1796137011970 ms: the first sound 326 ms after it | tap at 1796137015493 ms: the first sound 355 ms after it | tap at 1796137019408 ms: the first sound 365 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796136983736.0 ms by the reads' lowest (1796136983979.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 344 reads, 331 flips | 10 of 10 events paired: the sound 57.8 ms after its picture at the median, from -8.4 to 85.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796136986491.2, 6.7), (1796136989050.9, 10.3), (1796137009781.9, 13.5), (1796137012942.8, 9.8), (1796137025946.1, 12.9), (1796137030031.0, 9.8), (1796137038133.5, 13.3), (1796137039551.0, 17.5)] | without the sink's latency: from -8.4 to 85.4 | a tap's first changed picture 52.4 ms after it at the median, 95.0 at most | {"tap": 1796136985869.0, "picture_wait": 95.0, "sound_wait": 86.6, "offset": -8.4, "offset_mixed": -8.4} | {"tap": 1796136989673.0, "picture_wait": 80.0, "sound_wait": 145.4, 
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -8.4 ms against its picture without the sink's latency (-8.4 with it), the median 57.8 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 85.4 ms after its picture, the median 57.8 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 52.4 ms after it at the median, 95.0 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 17695: alive (state S, cpu ticks 421 to 442)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796137110239 1796137113796 1796137117743 1796137121669 1796137125637 | tap at 1796137106473 ms: the first sound 3766 ms after it | tap at 1796137110096 ms: the first sound 143 ms after it | tap at 1796137113641 ms: the first sound 155 ms after it | tap at 1796137117609 ms: the first sound 134 ms after it | tap at 1796137121514 ms: the first sound 155 ms after it | tap at 1796137125479 ms: the first sound 158 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796137104722.4 ms by the reads' lowest (1796137104722.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 254 reads, 244 flips | 5 of 6 events paired: the sound 95.1 ms after its picture at the median, from 63.1 to 102.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796137111496.5, 3.2), (1796137139656.1, 10.9), (1796137139686.2, 14.7), (1796137139737.8, 23.0), (1796137139766.4, 28.4)] | without the sink's latency: from 63.1 to 102.3 | a tap's first changed picture 65.6 ms after it at the median, 395.0 at most | {"tap": 1796137106473.0, "picture_wait": 395.0, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796137110096.0, "picture_wait": 65.4, "sound_wait": 146.3, "offset": 80.9, "offset_mixed": 80.9} | {"tap": 1796137113641.0, "pictur
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 63.1 ms against its picture without the sink's latency (63.1 with it), the median 95.1 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 102.3 ms after its picture, the median 95.1 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 65.6 ms after it at the median, 395.0 at most (at most 250)

### mochi / flash-sync-video-h264 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 10 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 21797: alive (state S, cpu ticks 2415 to 2433)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796137208690 1796137210070 1796137212899 1796137214278 1796137216566 1796137218195 1796137220902 1796137222403 1796137224778 1796137226487 1796137229065 1796137230567 1796137232987
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796137207084.4 ms by the reads' lowest (1796137207087.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 992 reads, 990 flips | 12 of 12 events paired: the sound 37.2 ms after its picture at the median, from 13.0 to 108.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796137208290.4, 5.3), (1796137210843.3, 8.6), (1796137225269.6, 13.3), (1796137225422.4, 7.4), (1796137234440.6, 11.4), (1796137235081.0, 16.6), (1796137235120.5, 32.9)] | without the sink's latency: from 13.0 to 108.6 | {"picture": 1796137209968.3, "sound": 1796137210072.4, "offset": 104.1, "offset_mixed": 104.1} | {"picture": 1796137212799.1, "sound": 1796137212903.1, "offset": 104.1, "offset_mixed": 104.1} | {"picture": 1796137214197.1, "sound": 1796137214282.2, "offset": 85.1, "offset_mi
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound 13.0 ms against its picture without the sink's latency (13.0 with it), the median 37.2 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 108.6 ms after its picture, the median 37.2 (at most 125 late)

### mochi / flash-sync-video-spark — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +8 s, 6 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 25570: alive (state S, cpu ticks 779 to 799)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796137300614 1796137301993 1796137304823 1796137306202 1796137308489 1796137310119 1796137312826 1796137314327 1796137316702 1796137318410 1796137320989 1796137322491 1796137324910
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796137299526.0 ms by the reads' lowest (1796137299531.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 673 reads, 668 flips | 13 of 13 events paired: the sound -2.0 ms after its picture at the median, from -6.9 to 48.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796137300393.8, 3.8), (1796137304234.3, 6.8), (1796137327364.7, 17.5), (1796137327553.4, 24.1)] | without the sink's latency: from -6.9 to 48.6 | {"picture": 1796137300564.9, "sound": 1796137300613.5, "offset": 48.6, "offset_mixed": 48.6} | {"picture": 1796137301997.2, "sound": 1796137301993.1, "offset": -4.2, "offset_mixed": -4.2} | {"picture": 1796137304827.6, "sound": 1796137304824.4, "offset": -3.2, "offset_mixed": -3.2} | {"picture": 1796137306200.3, "sound": 1796137306203.7, "offset": 3
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -6.9 ms against its picture without the sink's latency (-6.9 with it), the median -2.0 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 48.6 ms after its picture, the median -2.0 (at most 125 late)

### mojo / flash-sync-app-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +10 s, 14 content frames at +10 s; the GPU path, frames o
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 29430: alive (state S, cpu ticks 455 to 475)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796137398432 1796137402124 1796137405816 1796137409787 1796137413502 1796137417473 1796137421165 1796137424926 1796137428549 1796137432264 | tap at 1796137398091 ms: the first sound 341 ms after it | tap at 1796137401803 ms: the first sound 321 ms after it | tap at 1796137405482 ms: the first sound 334 ms after it | tap at 1796137409438 ms: the first sound 349 ms after it | tap at 1796137413139 ms: the first sound 363 ms after it | tap at 1796137417100 ms: the first sound 373 ms after it | tap at 1796137420814 ms: the first sound 351 ms after it | tap at 1796137424563 ms: the first sound 363 ms after it | tap at 1796137428245 ms: the first sound 304 ms after it | tap at 1796137431958 ms: the first sound 306 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796137395866.7 ms by the reads' lowest (1796137396106.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 350 reads, 340 flips | 10 of 10 events paired: the sound 60.9 ms after its picture at the median, from -67.3 to 88.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796137398620.6, 4.6), (1796137401178.9, 7.9), (1796137409882.1, 12.2), (1796137410509.9, 9.0), (1796137451845.6, 21.5), (1796137451906.8, 33.5)] | without the sink's latency: from -67.3 to 88.1 | a tap's first changed picture 46.0 ms after it at the median, 169.4 at most | {"tap": 1796137398091.0, "picture_wait": 169.4, "sound_wait": 102.0, "offset": -67.3, "offset_mixed": -67.3} | {"tap": 1796137401803.0, "picture_wait": 45.7, "sound_wait": 89.9, "offset": 44.3, "offset_mixed": 44.3} | {"ta
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -67.3 ms against its picture without the sink's latency (-67.3 with it), the median 60.9 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 88.1 ms after its picture, the median 60.9 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 46.0 ms after it at the median, 169.4 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 1725: alive (state S, cpu ticks 422 to 443)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796137527661 1796137531683 1796137535769 1796137539602 1796137543315 | tap at 1796137523445 ms: the first sound 4216 ms after it | tap at 1796137527454 ms: the first sound 207 ms after it | tap at 1796137531495 ms: the first sound 188 ms after it | tap at 1796137535589 ms: the first sound 180 ms after it | tap at 1796137539452 ms: the first sound 150 ms after it | tap at 1796137543167 ms: the first sound 148 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796137521244.9 ms by the reads' lowest (1796137521270.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 255 reads, 246 flips | 5 of 6 events paired: the sound 99.3 ms after its picture at the median, from 60.4 to 124.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796137555222.7, 5.0), (1796137555882.1, 8.9), (1796137556180.1, 12.2), (1796137556230.7, 16.5), (1796137556260.1, 21.0)] | without the sink's latency: from 60.4 to 124.2 | a tap's first changed picture 61.2 ms after it at the median, 143.9 at most | {"tap": 1796137523445.0, "picture_wait": 143.9, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796137527454.0, "picture_wait": 59.0, "sound_wait": 183.3, "offset": 124.2, "offset_mixed": 124.2} | {"tap": 1796137531495.0, "pictu
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 60.4 ms against its picture without the sink's latency (60.4 with it), the median 99.3 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 124.2 ms after its picture, the median 99.3 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 61.2 ms after it at the median, 143.9 at most (at most 250)

### mojo / flash-sync-video-h264 — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +7 s, 4 content frame
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 5836: alive (state S, cpu ticks 2555 to 2577)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796137622332 1796137623712 1796137626541 1796137627921 1796137630208 1796137631837 1796137634544 1796137636045 1796137638420 1796137640129 1796137642708 1796137644210 1796137646629
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796137620749.7 ms by the reads' lowest (1796137620756.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 960 reads, 955 flips | 12 of 12 events paired: the sound 45.5 ms after its picture at the median, from 12.4 to 147.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796137621133.3, 3.6), (1796137626558.7, 6.9), (1796137632560.2, 12.8), (1796137633875.9, 9.3), (1796137644622.8, 5.5), (1796137647167.5, 9.6), (1796137648758.8, 17.3)] | without the sink's latency: from 12.4 to 147.5 | {"picture": 1796137623560.3, "sound": 1796137623707.8, "offset": 147.5, "offset_mixed": 147.5} | {"picture": 1796137626524.4, "sound": 1796137626542.0, "offset": 17.5, "offset_mixed": 17.5} | {"picture": 1796137627870.1, "sound": 1796137627921.2, "offset": 51.0, "offset_mixed"
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound 12.4 ms against its picture without the sink's latency (12.4 with it), the median 45.5 (at most 45 early)
    CHECK FAIL 27-av-sync-late-max: the latest sound 147.5 ms after its picture, the median 45.5 (at most 125 late)

### mojo / flash-sync-video-spark — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +7 s, 5 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 9555: alive (state S, cpu ticks 783 to 804)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796137711073 1796137712453 1796137715282 1796137716661 1796137718949 1796137720578 1796137723285 1796137724786 1796137727161 1796137728870 1796137731448 1796137732951 1796137735370
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796137710638.2 ms by the reads' lowest (1796137710642.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 649 reads, 646 flips | 12 of 12 events paired: the sound -3.8 ms after its picture at the median, from -27.9 to 4.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796137710884.8, 3.3), (1796137712954.6, 6.3), (1796137718833.1, 10.1), (1796137722445.3, 4.8), (1796137724975.4, 8.2), (1796137738325.8, 11.5), (1796137738612.8, 15.6), (1796137738663.4, 21.9)] | without the sink's latency: from -27.9 to 4.7 | {"picture": 1796137712480.4, "sound": 1796137712452.5, "offset": -27.9, "offset_mixed": -27.9} | {"picture": 1796137715289.8, "sound": 1796137715284.2, "offset": -5.5, "offset_mixed": -5.5} | {"picture": 1796137716661.6, "sound": 1796137716663.5, "offse
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -27.9 ms against its picture without the sink's latency (-27.9 with it), the median -3.8 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 4.7 ms after its picture, the median -3.8 (at most 125 late)

