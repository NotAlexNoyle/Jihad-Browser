# Finger suite report — 2026-12-06T11:38:25

Shells: enyo, mochi, mojo. Scripts: 5. 1578 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 41.9 ms after it at the median, 91.2 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 12 ok, 0 failed | CHECK ok 42-av-sync-picture-wait-max: a tap's first changed picture 54.5 ms after it at the median, 70.3 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-video-h264 | **fail** | 9 ok, 1 failed | CHECK FAIL 27-av-sync-late-max: the latest sound 200.2 ms after its picture, the median 94.1 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 53.1 ms after its picture, the median 2.2 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-video-controls | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 27381: alive (state S, cpu ticks 2373 to 2394) | cavekit-flash.md R8 |
| mochi | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 47.0 ms after it at the median, 95.4 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **pass** | 12 ok, 0 failed | CHECK ok 42-av-sync-picture-wait-max: a tap's first changed picture 57.2 ms after it at the median, 69.6 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-video-h264 | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 79.4 ms after its picture, the median 59.7 (at most 125 late) | cavekit-flash.md R14 |
| mochi | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 39.4 ms after its picture, the median -2.7 (at most 125 late) | cavekit-flash.md R14 |
| mochi | flash-video-controls | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 18079: alive (state S, cpu ticks 2323 to 2342) | cavekit-flash.md R8 |
| mojo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 44.6 ms after it at the median, 142.2 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 12 ok, 0 failed | CHECK ok 42-av-sync-picture-wait-max: a tap's first changed picture 58.0 ms after it at the median, 84.4 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-video-h264 | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 78.0 ms after its picture, the median 63.7 (at most 125 late) | cavekit-flash.md R14 |
| mojo | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 47.0 ms after its picture, the median -1.4 (at most 125 late) | cavekit-flash.md R14 |
| mojo | flash-video-controls | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 8756: alive (state S, cpu ticks 2369 to 2391) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (606432/152202529) jihad (start) running, process 32276
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (606438/562089937) jihad-mochi (start) running, process 22944
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (606444/73594380) jihad-mojo (start) running, process 13741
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 10844: alive (state S, cpu ticks 445 to 458)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796575144332 1796575147513 1796575150509 1796575153783 1796575156941 1796575160215 1796575163465 1796575166739 1796575169944 1796575173148 | tap at 1796575143983 ms: the first sound 349 ms after it | tap at 1796575147213 ms: the first sound 300 ms after it | tap at 1796575150187 ms: the first sound 322 ms after it | tap at 1796575153441 ms: the first sound 342 ms after it | tap at 1796575156632 ms: the first sound 309 ms after it | tap at 1796575159897 ms: the first sound 318 ms after it | tap at 1796575163133 ms: the first sound 332 ms after it | tap at 1796575166367 ms: the first sound 372 ms after it | tap at 1796575169619 ms: the first sound 325 ms after it | tap at 1796575172852 ms: the first sound 296 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796575142307.6 ms by the reads' lowest (1796575142550.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 365 reads, 353 flips | 10 of 10 events paired: the sound 44.7 ms after its picture at the median, from 15.5 to 72.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796575145064.6, 6.4), (1796575147622.0, 10.9), (1796575156163.2, 14.1), (1796575164242.5, 10.3), (1796575168354.7, 13.8), (1796575171563.5, 10.5), (1796575194044.4, 14.3), (1796575198125.0, 19.9)] | without the sink's latency: from 15.5 to 72.0 | a tap's first changed picture 41.9 ms after it at the median, 91.2 at most | {"tap": 1796575143983.0, "picture_wait": 91.2, "sound_wait": 106.7, "offset": 15.5, "offset_mixed": 15.5} | {"tap": 1796575147213.0, "picture_wait": 41.2, "sound_wait": 65.7
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 15.5 ms against its picture without the sink's latency (15.5 with it), the median 44.7 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 72.0 ms after its picture, the median 44.7 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 41.9 ms after it at the median, 91.2 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +3 s, load done at +10 s, 9 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 18-rect m
    WAIT ok 19-still m
    WAIT ok 21-still m
    CHECK ok 34-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 43-plugin: plugin-container 15452: alive (state S, cpu ticks 432 to 448)
    SOUND sound: 35.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 6 | onsets at ms: 1796575270999 1796575274049 1796575277304 1796575280624 1796575283621 1796575286893 | tap at 1796575270822 ms: the first sound 177 ms after it | tap at 1796575273887 ms: the first sound 162 ms after it | tap at 1796575277138 ms: the first sound 166 ms after it | tap at 1796575280481 ms: the first sound 143 ms after it | tap at 1796575283469 ms: the first sound 152 ms after it | tap at 1796575286745 ms: the first sound 148 ms after it
    CHECK ok 36-sound-onsets-min: 6 sounds begin (at least 6)
    CHECK ok 37-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 38-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796575269357.0 ms by the reads' lowest (1796575269384.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 6 sounds, 265 reads, 257 flips | 6 of 6 events paired: the sound 76.9 ms after its picture at the median, from 55.7 to 97.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796575272947.6, 3.1), (1796575303827.2, 8.5), (1796575304317.2, 14.2), (1796575304347.5, 17.4), (1796575304398.5, 25.7)] | without the sink's latency: from 55.7 to 97.8 | a tap's first changed picture 54.5 ms after it at the median, 70.3 at most | {"tap": 1796575270822.0, "picture_wait": 52.1, "sound_wait": 149.9, "offset": 97.8, "offset_mixed": 97.8} | {"tap": 1796575273887.0, "picture_wait": 56.9, "sound_wait": 136.2, "offset": 79.3, "offset_mixed": 79.3} | {"tap": 1796575277138.0, "picture_wa
    CHECK ok 39-av-sync-events-min: 6 of 6 events with a sound and a picture (at least 5)
    CHECK ok 40-av-sync-early-max: the earliest sound 55.7 ms against its picture without the sink's latency (55.7 with it), the median 76.9 (at most 45 early)
    CHECK ok 41-av-sync-late-max: the latest sound 97.8 ms after its picture, the median 76.9 (at most 125 late)
    CHECK ok 42-av-sync-picture-wait-max: a tap's first changed picture 54.5 ms after it at the median, 70.3 at most (at most 250)

### enyo / flash-sync-video-h264 — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +9 s, 9 content frame
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 19746: alive (state S, cpu ticks 2623 to 2646)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796575364541 1796575366246 1796575367626 1796575370455 1796575371834 1796575374122 1796575375751 1796575378458 1796575379959 1796575382334 1796575384043 1796575386621 1796575388123 1796575390543
    CHECK ok 22-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796575364327.4 ms by the reads' lowest (1796575364334.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1102 reads, 1099 flips | 13 of 13 events paired: the sound 94.1 ms after its picture at the median, from 1.6 to 200.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796575364876.3, 6.5), (1796575367270.8, 11.2), (1796575376628.1, 15.0), (1796575376963.9, 10.9), (1796575382206.1, 14.1), (1796575383606.7, 9.2), (1796575386155.3, 12.6), (1796575392165.9, 19.6)] | without the sink's latency: from 1.6 to 200.2 | {"picture": 1796575366064.5, "sound": 1796575366246.0, "offset": 181.5, "offset_mixed": 181.5} | {"picture": 1796575367431.4, "sound": 1796575367627.4, "offset": 196.0, "offset_mixed": 196.0} | {"picture": 1796575370280.5, "sound": 1796575370456.7, 
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound 1.6 ms against its picture without the sink's latency (1.6 with it), the median 94.1 (at most 45 early)
    CHECK FAIL 27-av-sync-late-max: the latest sound 200.2 ms after its picture, the median 94.1 (at most 125 late)

### enyo / flash-sync-video-spark — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +9 s, 8 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 23484: alive (state S, cpu ticks 784 to 802)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796575452133 1796575453513 1796575456342 1796575457721 1796575460009 1796575461638 1796575464345 1796575465846 1796575468221 1796575469930 1796575472508 1796575474010 1796575476430
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796575451209.4 ms by the reads' lowest (1796575451212.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 673 reads, 669 flips | 13 of 13 events paired: the sound 2.2 ms after its picture at the median, from -12.3 to 53.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796575451454.5, 3.7), (1796575454635.6, 8.8), (1796575478693.9, 12.2), (1796575479184.1, 17.9), (1796575479211.5, 22.1), (1796575479238.2, 25.6)] | without the sink's latency: from -12.3 to 53.1 | {"picture": 1796575452082.7, "sound": 1796575452135.8, "offset": 53.1, "offset_mixed": 53.1} | {"picture": 1796575453484.4, "sound": 1796575453515.9, "offset": 31.5, "offset_mixed": 31.5} | {"picture": 1796575456353.1, "sound": 1796575456345.1, "offset": -8.0, "offset_mixed": -8.0} | {"picture": 179
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -12.3 ms against its picture without the sink's latency (-12.3 with it), the median 2.2 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 53.1 ms after its picture, the median 2.2 (at most 125 late)

### enyo / flash-video-controls — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +2 s, load done at +9 s, 9 content f
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=1.436 dropped=16 fps=10.92896174863388]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 1292 rms 257 frames 45056 hz 151 env 395,870,858,1292,1132,1037, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=7.366]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.1 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=7.366]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 8401 rms 1649 frames 45056 hz 439 env 4705,6235,5196,8401,5474,4721, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=14.027]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=41.333 dropped=37 fps=23.734177215189874]
    CHECK ok 34-number: vseekms = 232 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 40.333 (wanted 37..46)
    CHECK ok 36-number: vtime = 42.579 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.778 dropped=83 fps=24.502297090352222 242 ms before]
    CHECK ok 38-number: vendtime = 86.778 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 27381: alive (state S, cpu ticks 2373 to 2394)

### mochi / flash-sync-app-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +10 s, 13 content frames at +10 s; the GPU path, frames 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 1437: alive (state S, cpu ticks 445 to 459)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796575670876 1796575673849 1796575677076 1796575680327 1796575683624 1796575686852 1796575689847 1796575693121 1796575696372 1796575699623 | tap at 1796575670470 ms: the first sound 406 ms after it | tap at 1796575673526 ms: the first sound 323 ms after it | tap at 1796575676741 ms: the first sound 335 ms after it | tap at 1796575679975 ms: the first sound 352 ms after it | tap at 1796575683284 ms: the first sound 340 ms after it | tap at 1796575686492 ms: the first sound 360 ms after it | tap at 1796575689521 ms: the first sound 326 ms after it | tap at 1796575692763 ms: the first sound 358 ms after it | tap at 1796575696062 ms: the first sound 310 ms after it | tap at 1796575699294 ms: the first sound 329 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796575668838.0 ms by the reads' lowest (1796575669079.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 345 reads, 320 flips | 10 of 10 events paired: the sound 59.7 ms after its picture at the median, from 38.3 to 85.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796575671592.1, 6.0), (1796575675563.6, 9.3), (1796575706155.0, 12.3), (1796575709145.0, 9.2), (1796575723232.7, 13.6), (1796575724653.8, 16.9), (1796575724841.7, 20.4), (1796575724873.5, 28.9)] | without the sink's latency: from 38.3 to 85.6 | a tap's first changed picture 47.0 ms after it at the median, 95.4 at most | {"tap": 1796575670470.0, "picture_wait": 95.4, "sound_wait": 165.3, "offset": 69.9, "offset_mixed": 69.9} | {"tap": 1796575673526.0, "picture_wait": 44.9, "sound_wait": 89.3, 
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 38.3 ms against its picture without the sink's latency (38.3 with it), the median 59.7 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 85.6 ms after its picture, the median 59.7 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 47.0 ms after it at the median, 95.4 at most (at most 250)

### mochi / flash-sync-app-piano — pass

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 18-rect m
    WAIT ok 19-still m
    WAIT ok 21-still m
    CHECK ok 34-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 43-plugin: plugin-container 6189: alive (state S, cpu ticks 430 to 445)
    SOUND sound: 35.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 6 | onsets at ms: 1796575791935 1796575795147 1796575798449 1796575801467 1796575804858 1796575808153 | tap at 1796575791745 ms: the first sound 190 ms after it | tap at 1796575794999 ms: the first sound 148 ms after it | tap at 1796575798294 ms: the first sound 155 ms after it | tap at 1796575801318 ms: the first sound 149 ms after it | tap at 1796575804690 ms: the first sound 168 ms after it | tap at 1796575808004 ms: the first sound 149 ms after it
    CHECK ok 36-sound-onsets-min: 6 sounds begin (at least 6)
    CHECK ok 37-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 38-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796575790278.6 ms by the reads' lowest (1796575790302.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 6 sounds, 259 reads, 255 flips | 6 of 6 events paired: the sound 78.6 ms after its picture at the median, from 55.9 to 102.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796575796725.9, 4.1), (1796575825213.8, 11.8), (1796575825265.4, 17.5), (1796575825295.3, 21.0)] | without the sink's latency: from 55.9 to 102.4 | a tap's first changed picture 57.2 ms after it at the median, 69.6 at most | {"tap": 1796575791745.0, "picture_wait": 64.7, "sound_wait": 167.1, "offset": 102.4, "offset_mixed": 102.4} | {"tap": 1796575794999.0, "picture_wait": 69.6, "sound_wait": 125.5, "offset": 55.9, "offset_mixed": 55.9} | {"tap": 1796575798294.0, "picture_wait": 52.7, "sound_wa
    CHECK ok 39-av-sync-events-min: 6 of 6 events with a sound and a picture (at least 5)
    CHECK ok 40-av-sync-early-max: the earliest sound 55.9 ms against its picture without the sink's latency (55.9 with it), the median 78.6 (at most 45 early)
    CHECK ok 41-av-sync-late-max: the latest sound 102.4 ms after its picture, the median 78.6 (at most 125 late)
    CHECK ok 42-av-sync-picture-wait-max: a tap's first changed picture 57.2 ms after it at the median, 69.6 at most (at most 250)

### mochi / flash-sync-video-h264 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 8 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 10711: alive (state S, cpu ticks 2607 to 2629)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796575882656 1796575884361 1796575885740 1796575888570 1796575889949 1796575892236 1796575893866 1796575896573 1796575898074 1796575900449 1796575902157 1796575904736 1796575906238 1796575908657
    CHECK ok 22-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796575882125.8 ms by the reads' lowest (1796575882129.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1095 reads, 1093 flips | 13 of 13 events paired: the sound 59.7 ms after its picture at the median, from 44.7 to 79.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796575883001.8, 4.8), (1796575886347.3, 9.5), (1796575893144.5, 6.3), (1796575897417.9, 9.8), (1796575897933.3, 5.9), (1796575909607.2, 12.2), (1796575910136.5, 30.7), (1796575910163.1, 34.1)] | without the sink's latency: from 44.7 to 79.4 | {"picture": 1796575884305.0, "sound": 1796575884363.2, "offset": 58.2, "offset_mixed": 58.2} | {"picture": 1796575885688.8, "sound": 1796575885742.8, "offset": 54.0, "offset_mixed": 54.0} | {"picture": 1796575888516.9, "sound": 1796575888573.0, "offset
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound 44.7 ms against its picture without the sink's latency (44.7 with it), the median 59.7 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 79.4 ms after its picture, the median 59.7 (at most 125 late)

### mochi / flash-sync-video-spark — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +9 s, 11 content fr
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 14410: alive (state S, cpu ticks 791 to 810)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796575973861 1796575975241 1796575978070 1796575979449 1796575981737 1796575983366 1796575986073 1796575987574 1796575989949 1796575991658 1796575994236 1796575995738 1796575998158
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796575972606.9 ms by the reads' lowest (1796575972614.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 675 reads, 672 flips | 13 of 13 events paired: the sound -2.7 ms after its picture at the median, from -19.6 to 39.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796575973155.8, 3.6), (1796575974133.1, 7.1), (1796575981100.7, 11.1), (1796576000416.8, 15.6), (1796576000444.4, 19.1), (1796576000634.2, 24.0)] | without the sink's latency: from -19.6 to 39.4 | {"picture": 1796575973819.1, "sound": 1796575973858.5, "offset": 39.4, "offset_mixed": 39.4} | {"picture": 1796575975207.6, "sound": 1796575975240.8, "offset": 33.2, "offset_mixed": 33.2} | {"picture": 1796575978076.3, "sound": 1796575978071.6, "offset": -4.8, "offset_mixed": -4.8} | {"picture": 17
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -19.6 ms against its picture without the sink's latency (-19.6 with it), the median -2.7 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 39.4 ms after its picture, the median -2.7 (at most 125 late)

### mochi / flash-video-controls — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +1 s, load done at +9 s, 10 content
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=2.272 dropped=11 fps=24.539877300613497]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 1292 rms 245 frames 45056 hz 139 env 207,591,870,1292,1085,716, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=7.444]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=7.444]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 8401 rms 1654 frames 45056 hz 435 env 6235,5426,8401,5474,4543,3418, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=13.541]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=41.665 dropped=22 fps=23.923444976076556]
    CHECK ok 34-number: vseekms = 424 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 40.583 (wanted 37..46)
    CHECK ok 36-number: vtime = 42.631 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.833 dropped=64 fps=23.58490566037736 58 ms before]
    CHECK ok 38-number: vendtime = 86.833 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 18079: alive (state S, cpu ticks 2323 to 2342)

### mojo / flash-sync-app-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 6 content frames at +9 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 24441: alive (state S, cpu ticks 417 to 432)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796576197007 1796576200258 1796576203486 1796576206783 1796576210034 1796576213354 1796576216582 1796576219856 1796576223060 1796576226288 | tap at 1796576196655 ms: the first sound 352 ms after it | tap at 1796576199924 ms: the first sound 334 ms after it | tap at 1796576203163 ms: the first sound 323 ms after it | tap at 1796576206467 ms: the first sound 316 ms after it | tap at 1796576209714 ms: the first sound 320 ms after it | tap at 1796576213006 ms: the first sound 348 ms after it | tap at 1796576216244 ms: the first sound 338 ms after it | tap at 1796576219513 ms: the first sound 343 ms after it | tap at 1796576222740 ms: the first sound 320 ms after it | tap at 1796576225958 ms: the first sound 330 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796576195033.4 ms by the reads' lowest (1796576195271.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 355 reads, 340 flips | 10 of 10 events paired: the sound 54.1 ms after its picture at the median, from -27.4 to 67.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796576197625.2, 4.5), (1796576205075.2, 8.7), (1796576251007.6, 14.1), (1796576251035.0, 18.3), (1796576251067.5, 27.6)] | without the sink's latency: from -27.4 to 67.6 | a tap's first changed picture 44.6 ms after it at the median, 142.2 at most | {"tap": 1796576196655.0, "picture_wait": 142.2, "sound_wait": 114.9, "offset": -27.4, "offset_mixed": -27.4} | {"tap": 1796576199924.0, "picture_wait": 38.8, "sound_wait": 103.2, "offset": 64.5, "offset_mixed": 64.5} | {"tap": 1796576203163.0, "p
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -27.4 ms against its picture without the sink's latency (-27.4 with it), the median 54.1 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 67.6 ms after its picture, the median 54.1 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 44.6 ms after it at the median, 142.2 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 18-rect m
    WAIT ok 19-still m
    WAIT ok 21-still m
    CHECK ok 34-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 43-plugin: plugin-container 29140: alive (state S, cpu ticks 420 to 436)
    SOUND sound: 35.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 6 | onsets at ms: 1796576318095 1796576321423 1796576324841 1796576328207 1796576331529 1796576334848 | tap at 1796576317922 ms: the first sound 173 ms after it | tap at 1796576321247 ms: the first sound 176 ms after it | tap at 1796576324694 ms: the first sound 147 ms after it | tap at 1796576328060 ms: the first sound 147 ms after it | tap at 1796576331377 ms: the first sound 152 ms after it | tap at 1796576334670 ms: the first sound 178 ms after it
    CHECK ok 36-sound-onsets-min: 6 sounds begin (at least 6)
    CHECK ok 37-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 38-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796576316456.1 ms by the reads' lowest (1796576316481.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 6 sounds, 261 reads, 256 flips | 6 of 6 events paired: the sound 71.2 ms after its picture at the median, from 57.8 to 94.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796576323195.7, 3.8), (1796576351415.3, 13.2), (1796576351446.5, 17.1), (1796576351500.1, 28.3)] | without the sink's latency: from 57.8 to 94.4 | a tap's first changed picture 58.0 ms after it at the median, 84.4 at most | {"tap": 1796576317922.0, "picture_wait": 57.4, "sound_wait": 148.4, "offset": 91.0, "offset_mixed": 91.0} | {"tap": 1796576321247.0, "picture_wait": 58.6, "sound_wait": 153.0, "offset": 94.4, "offset_mixed": 94.4} | {"tap": 1796576324694.0, "picture_wait": 52.5, "sound_wait":
    CHECK ok 39-av-sync-events-min: 6 of 6 events with a sound and a picture (at least 5)
    CHECK ok 40-av-sync-early-max: the earliest sound 57.8 ms against its picture without the sink's latency (57.8 with it), the median 71.2 (at most 45 early)
    CHECK ok 41-av-sync-late-max: the latest sound 94.4 ms after its picture, the median 71.2 (at most 125 late)
    CHECK ok 42-av-sync-picture-wait-max: a tap's first changed picture 58.0 ms after it at the median, 84.4 at most (at most 250)

### mojo / flash-sync-video-h264 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 7 content frame
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 1102: alive (state S, cpu ticks 2627 to 2649)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796576408948 1796576410328 1796576413157 1796576414536 1796576416823 1796576418453 1796576421160 1796576422661 1796576425036 1796576426745 1796576429323 1796576430825 1796576433245
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796576407472.2 ms by the reads' lowest (1796576407478.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 1080 reads, 1076 flips | 13 of 13 events paired: the sound 63.7 ms after its picture at the median, from 41.2 to 78.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796576407698.6, 7.3), (1796576410751.1, 11.5), (1796576418374.6, 14.8), (1796576420706.0, 11.3), (1796576435472.7, 20.5), (1796576435504.3, 28.9)] | without the sink's latency: from 41.2 to 78.0 | {"picture": 1796576408901.5, "sound": 1796576408949.4, "offset": 47.9, "offset_mixed": 47.9} | {"picture": 1796576410264.4, "sound": 1796576410329.0, "offset": 64.5, "offset_mixed": 64.5} | {"picture": 1796576413102.1, "sound": 1796576413162.4, "offset": 60.3, "offset_mixed": 60.3} | {"picture": 1
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound 41.2 ms against its picture without the sink's latency (41.2 with it), the median 63.7 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 78.0 ms after its picture, the median 63.7 (at most 125 late)

### mojo / flash-sync-video-spark — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +7 s, 5 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 4996: alive (state S, cpu ticks 760 to 779)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796576489667 1796576491372 1796576492751 1796576495581 1796576496960 1796576499247 1796576500876 1796576503583 1796576505085 1796576507460 1796576509168 1796576511747 1796576513249 1796576515668
    CHECK ok 22-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796576489467.0 ms by the reads' lowest (1796576489470.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 687 reads, 684 flips | 13 of 13 events paired: the sound -1.4 ms after its picture at the median, from -22.4 to 47.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796576490803.2, 3.9), (1796576494013.6, 7.1), (1796576502065.1, 10.1), (1796576517146.4, 14.0), (1796576517443.4, 17.0), (1796576517494.5, 24.3)] | without the sink's latency: from -22.4 to 47.0 | {"picture": 1796576491335.4, "sound": 1796576491371.9, "offset": 36.5, "offset_mixed": 36.5} | {"picture": 1796576492706.0, "sound": 1796576492753.0, "offset": 47.0, "offset_mixed": 47.0} | {"picture": 1796576495591.2, "sound": 1796576495583.5, "offset": -7.6, "offset_mixed": -7.6} | {"picture": 17
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -22.4 ms against its picture without the sink's latency (-22.4 with it), the median -1.4 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 47.0 ms after its picture, the median -1.4 (at most 125 late)

### mojo / flash-video-controls — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +1 s, load done at +8 s, 10 content 
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=0.862 dropped=0 fps=20.72538860103627]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 1292 rms 234 frames 45056 hz 130 env 200,591,870,1292,1176,1076, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=7.523]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=7.523]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 8401 rms 1650 frames 45056 hz 434 env 6235,5661,8183,8401,4820,4238, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=14.106]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=41.848 dropped=38 fps=24.311183144246353]
    CHECK ok 34-number: vseekms = 338 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 40.583 (wanted 37..46)
    CHECK ok 36-number: vtime = 42.84 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=85.875 dropped=96 fps=24.271844660194176 1002 ms before]
    CHECK ok 38-number: vendtime = 85.875 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 8756: alive (state S, cpu ticks 2369 to 2391)

