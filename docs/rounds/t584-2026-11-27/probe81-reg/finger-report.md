# Finger suite report — 2026-12-06T02:17:22

Shells: enyo, mochi, mojo. Scripts: 5. 1577 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 44.2 ms after it at the median, 104.4 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 58.6 ms after it at the median, 84.0 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-video-h264 | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 85.2 ms after its picture, the median 60.0 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 44.5 ms after its picture, the median -5.2 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-video-controls | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 20089: alive (state S, cpu ticks 2398 to 2413) | cavekit-flash.md R8 |
| mochi | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 45.5 ms after it at the median, 82.2 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 62.4 ms after it at the median, 237.8 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-video-h264 | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 79.2 ms after its picture, the median 64.1 (at most 125 late) | cavekit-flash.md R14 |
| mochi | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 49.1 ms after its picture, the median 1.0 (at most 125 late) | cavekit-flash.md R14 |
| mochi | flash-video-controls | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 11074: alive (state S, cpu ticks 2372 to 2388) | cavekit-flash.md R8 |
| mojo | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -63.3 ms against its picture without the sink's latency (-63.3 with it), the median 39.5 (at most 45 early) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 56.7 ms after it at the median, 125.4 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-video-h264 | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 80.0 ms after its picture, the median 64.1 (at most 125 late) | cavekit-flash.md R14 |
| mojo | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 54.1 ms after its picture, the median -1.5 (at most 125 late) | cavekit-flash.md R14 |
| mojo | flash-video-controls | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 1529: alive (state S, cpu ticks 2417 to 2435) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (572769/948334976) jihad (start) running, process 25397
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (572775/569318531) jihad-mochi (start) running, process 16367
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (572780/910683271) jihad-mojo (start) running, process 6475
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 3774: alive (state S, cpu ticks 457 to 472)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796541481987 1796541485307 1796541488558 1796541491785 1796541494990 1796541498217 1796541501468 1796541504696 1796541507946 1796541510942 | tap at 1796541481642 ms: the first sound 345 ms after it | tap at 1796541484987 ms: the first sound 320 ms after it | tap at 1796541488189 ms: the first sound 369 ms after it | tap at 1796541491425 ms: the first sound 360 ms after it | tap at 1796541494667 ms: the first sound 323 ms after it | tap at 1796541497874 ms: the first sound 343 ms after it | tap at 1796541501111 ms: the first sound 357 ms after it | tap at 1796541504317 ms: the first sound 379 ms after it | tap at 1796541507612 ms: the first sound 334 ms after it | tap at 1796541510607 ms: the first sound 335 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796541480250.7 ms by the reads' lowest (1796541480495.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 366 reads, 345 flips | 10 of 10 events paired: the sound 58.7 ms after its picture at the median, from -4.1 to 96.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796541483006.6, 7.4), (1796541487626.9, 11.0), (1796541536225.5, 20.2), (1796541536285.5, 28.3)] | without the sink's latency: from -4.1 to 96.4 | a tap's first changed picture 44.2 ms after it at the median, 104.4 at most | {"tap": 1796541481642.0, "picture_wait": 104.4, "sound_wait": 100.3, "offset": -4.1, "offset_mixed": -4.1} | {"tap": 1796541484987.0, "picture_wait": 43.1, "sound_wait": 83.7, "offset": 40.6, "offset_mixed": 40.6} | {"tap": 1796541488189.0, "picture_wait": 101.0, "sound_w
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -4.1 ms against its picture without the sink's latency (-4.1 with it), the median 58.7 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 96.4 ms after its picture, the median 58.7 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 44.2 ms after it at the median, 104.4 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 8410: alive (state S, cpu ticks 395 to 414)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796541606134 1796541609343 1796541612570 1796541615799 1796541619025 | tap at 1796541602717 ms: the first sound 3417 ms after it | tap at 1796541605930 ms: the first sound 204 ms after it | tap at 1796541609203 ms: the first sound 140 ms after it | tap at 1796541612414 ms: the first sound 156 ms after it | tap at 1796541615621 ms: the first sound 178 ms after it | tap at 1796541618816 ms: the first sound 209 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796541601250.1 ms by the reads' lowest (1796541601282.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 272 reads, 267 flips | 5 of 6 events paired: the sound 92.3 ms after its picture at the median, from 55.2 to 118.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796541604973.7, 3.2), (1796541636052.6, 15.1), (1796541636241.0, 19.8), (1796541636291.4, 25.6)] | without the sink's latency: from 55.2 to 118.6 | a tap's first changed picture 58.6 ms after it at the median, 84.0 at most | {"tap": 1796541602717.0, "picture_wait": 82.5, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796541605930.0, "picture_wait": 84.0, "sound_wait": 176.2, "offset": 92.3, "offset_mixed": 92.3} | {"tap": 1796541609203.0, "picture_wait": 56.2, "sound_wait"
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 55.2 ms against its picture without the sink's latency (55.2 with it), the median 92.3 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 118.6 ms after its picture, the median 92.3 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 58.6 ms after it at the median, 84.0 at most (at most 250)

### enyo / flash-sync-video-h264 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +9 s, 11 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 12614: alive (state S, cpu ticks 2497 to 2522)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796541699349 1796541700729 1796541703558 1796541704937 1796541707224 1796541708854 1796541711561 1796541713062 1796541715437 1796541717146 1796541719724 1796541721226 1796541723646
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796541698938.6 ms by the reads' lowest (1796541698969.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 1050 reads, 1048 flips | 12 of 12 events paired: the sound 60.0 ms after its picture at the median, from 26.5 to 85.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796541703776.3, 5.0), (1796541725987.6, 9.6), (1796541726933.5, 14.9), (1796541726962.8, 20.9)] | without the sink's latency: from 26.5 to 85.2 | {"picture": 1796541700615.6, "sound": 1796541700700.7, "offset": 85.2, "offset_mixed": 85.2} | {"picture": 1796541703467.2, "sound": 1796541703529.9, "offset": 62.7, "offset_mixed": 62.7} | {"picture": 1796541704886.2, "sound": 1796541704912.6, "offset": 26.5, "offset_mixed": 26.5} | {"picture": 1796541707127.4, "sound": 1796541707198.9, "offset":
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound 26.5 ms against its picture without the sink's latency (26.5 with it), the median 60.0 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 85.2 ms after its picture, the median 60.0 (at most 125 late)

### enyo / flash-sync-video-spark — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +9 s, 10 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 16276: alive (state S, cpu ticks 774 to 795)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796541789285 1796541790664 1796541793493 1796541794873 1796541797160 1796541798789 1796541801496 1796541802998 1796541805373 1796541807081 1796541809660 1796541811162 1796541813581
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796541788902.8 ms by the reads' lowest (1796541788935.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 661 reads, 657 flips | 12 of 12 events paired: the sound -5.2 ms after its picture at the median, from -25.5 to 44.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796541789765.5, 3.3), (1796541796304.4, 6.3), (1796541816735.5, 15.2), (1796541816927.6, 21.5)] | without the sink's latency: from -25.5 to 44.5 | {"picture": 1796541790591.5, "sound": 1796541790635.9, "offset": 44.5, "offset_mixed": 44.5} | {"picture": 1796541793471.5, "sound": 1796541793465.8, "offset": -5.6, "offset_mixed": -5.6} | {"picture": 1796541794853.8, "sound": 1796541794846.8, "offset": -7.0, "offset_mixed": -7.0} | {"picture": 1796541797135.7, "sound": 1796541797133.7, "offset":
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -25.5 ms against its picture without the sink's latency (-25.5 with it), the median -5.2 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 44.5 ms after its picture, the median -5.2 (at most 125 late)

### enyo / flash-video-controls — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +3 s, load done at +10 s, 12 content
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=2.115 dropped=33 fps=7.7332044465925565]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 2795 rms 685 frames 45056 hz 157 env 1400,2065,2795,2398,2769,1698, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=8.62]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=8.62]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 5093 rms 1202 frames 45056 hz 506 env 4433,5093,4786,3977,3539,2960, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=15.412]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=41.142 dropped=60 fps=26.229508196721312]
    CHECK ok 34-number: vseekms = 740 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 41.142 (wanted 37..46)
    CHECK ok 36-number: vtime = 42.208 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=85.968 dropped=128 fps=24.429967426710096 946 ms before]
    CHECK ok 38-number: vendtime = 85.968 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 20089: alive (state S, cpu ticks 2398 to 2413)

### mochi / flash-sync-app-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 12 content frames at +9 s; the GPU path, frames of
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 26861: alive (state S, cpu ticks 427 to 445)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796542007277 1796542010575 1796542013825 1796542017030 1796542020374 1796542023555 1796542026782 1796542029987 1796542033237 1796542036465 | tap at 1796542006931 ms: the first sound 346 ms after it | tap at 1796542010240 ms: the first sound 335 ms after it | tap at 1796542013484 ms: the first sound 341 ms after it | tap at 1796542016710 ms: the first sound 320 ms after it | tap at 1796542019981 ms: the first sound 393 ms after it | tap at 1796542023206 ms: the first sound 349 ms after it | tap at 1796542026442 ms: the first sound 340 ms after it | tap at 1796542029664 ms: the first sound 323 ms after it | tap at 1796542032887 ms: the first sound 350 ms after it | tap at 1796542036115 ms: the first sound 350 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796542005332.6 ms by the reads' lowest (1796542005577.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 341 reads, 330 flips | 10 of 10 events paired: the sound 61.3 ms after its picture at the median, from 19.9 to 105.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796542008086.0, 6.8), (1796542011789.4, 10.4), (1796542061309.8, 17.1), (1796542061338.4, 22.5), (1796542061369.6, 30.5)] | without the sink's latency: from 19.9 to 105.4 | a tap's first changed picture 45.5 ms after it at the median, 82.2 at most | {"tap": 1796542006931.0, "picture_wait": 82.2, "sound_wait": 102.0, "offset": 19.9, "offset_mixed": 19.9} | {"tap": 1796542010240.0, "picture_wait": 50.4, "sound_wait": 97.5, "offset": 47.1, "offset_mixed": 47.1} | {"tap": 1796542013484.0, "pictu
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 19.9 ms against its picture without the sink's latency (19.9 with it), the median 61.3 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 105.4 ms after its picture, the median 61.3 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 45.5 ms after it at the median, 82.2 at most (at most 250)

### mochi / flash-sync-app-piano — pass

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 31488: alive (state R, cpu ticks 443 to 461)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796542125983 1796542129262 1796542132558 1796542135904 1796542139199 | tap at 1796542122517 ms: the first sound 3466 ms after it | tap at 1796542125828 ms: the first sound 155 ms after it | tap at 1796542129080 ms: the first sound 182 ms after it | tap at 1796542132417 ms: the first sound 141 ms after it | tap at 1796542135718 ms: the first sound 186 ms after it | tap at 1796542139058 ms: the first sound 141 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796542121053.4 ms by the reads' lowest (1796542121078.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 253 reads, 243 flips | 5 of 6 events paired: the sound 70.4 ms after its picture at the median, from 52.6 to 103.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796542122572.1, 3.1)] | without the sink's latency: from 52.6 to 103.1 | a tap's first changed picture 62.4 ms after it at the median, 237.8 at most | {"tap": 1796542122517.0, "picture_wait": 237.8, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796542125828.0, "picture_wait": 62.6, "sound_wait": 133.0, "offset": 70.4, "offset_mixed": 70.4} | {"tap": 1796542129080.0, "picture_wait": 56.2, "sound_wait": 159.3, "offset": 103.1, "offset_mixed": 103.1}
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 52.6 ms against its picture without the sink's latency (52.6 with it), the median 70.4 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 103.1 ms after its picture, the median 70.4 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 62.4 ms after it at the median, 237.8 at most (at most 250)

### mochi / flash-sync-video-h264 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +9 s, 3 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 3427: alive (state S, cpu ticks 2512 to 2532)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796542218583 1796542220288 1796542221668 1796542224497 1796542225876 1796542228164 1796542229793 1796542232500 1796542234001 1796542236376 1796542238085 1796542240663 1796542242166 1796542244585
    CHECK ok 22-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796542217147.5 ms by the reads' lowest (1796542217213.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1093 reads, 1092 flips | 14 of 14 events paired: the sound 64.1 ms after its picture at the median, from -10.3 to 79.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796542218948.4, 3.8), (1796542219761.0, 7.3), (1796542221824.4, 10.7), (1796542231325.5, 7.4), (1796542233854.1, 10.7), (1796542244038.4, 15.1), (1796542244986.3, 19.3), (1796542245175.3, 24.5)] | without the sink's latency: from -10.3 to 79.2 | {"picture": 1796542218522.6, "sound": 1796542218518.0, "offset": -4.7, "offset_mixed": -4.7} | {"picture": 1796542220240.5, "sound": 1796542220230.2, "offset": -10.3, "offset_mixed": -10.3} | {"picture": 1796542221546.6, "sound": 1796542221610.9, "
    CHECK ok 25-av-sync-events-min: 14 of 14 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -10.3 ms against its picture without the sink's latency (-10.3 with it), the median 64.1 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 79.2 ms after its picture, the median 64.1 (at most 125 late)

### mochi / flash-sync-video-spark — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +9 s, 12 content fr
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 7275: alive (state S, cpu ticks 775 to 796)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796542309599 1796542310979 1796542313808 1796542315187 1796542317475 1796542319104 1796542321811 1796542323312 1796542325687 1796542327396 1796542329974 1796542331477 1796542333896
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796542308304.5 ms by the reads' lowest (1796542308337.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 678 reads, 675 flips | 13 of 13 events paired: the sound 1.0 ms after its picture at the median, from -25.2 to 49.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796542308688.3, 4.5), (1796542310160.4, 8.4), (1796542317120.9, 11.8), (1796542336280.3, 19.0)] | without the sink's latency: from -25.2 to 49.1 | {"picture": 1796542309523.9, "sound": 1796542309573.0, "offset": 49.1, "offset_mixed": 49.1} | {"picture": 1796542310941.8, "sound": 1796542310954.8, "offset": 13.0, "offset_mixed": 13.0} | {"picture": 1796542313784.2, "sound": 1796542313785.8, "offset": 1.7, "offset_mixed": 1.7} | {"picture": 1796542315167.6, "sound": 1796542315165.9, "offset": -1
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -25.2 ms against its picture without the sink's latency (-25.2 with it), the median 1.0 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 49.1 ms after its picture, the median 1.0 (at most 125 late)

### mochi / flash-video-controls — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +1 s, load done at +9 s, 7 content 
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=1.959 dropped=24 fps=27.444253859348198]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 2065 rms 366 frames 45056 hz 160 env 870,735,1292,1132,2065,1867, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=7.958]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=7.958]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 8401 rms 1557 frames 45056 hz 446 env 5426,8401,5474,4543,4647,2923, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=14.21]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=41.299 dropped=35 fps=25.276461295418642]
    CHECK ok 34-number: vseekms = 774 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 41.299 (wanted 37..46)
    CHECK ok 36-number: vtime = 42.166 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=85.942 dropped=81 fps=24.427480916030536 936 ms before]
    CHECK ok 38-number: vendtime = 85.942 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 11074: alive (state S, cpu ticks 2372 to 2388)

### mojo / flash-sync-app-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 17785: alive (state S, cpu ticks 443 to 461)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796542530295 1796542533383 1796542537145 1796542540396 1796542543345 1796542546595 1796542549800 1796542553027 1796542556232 1796542559459 | tap at 1796542529950 ms: the first sound 345 ms after it | tap at 1796542533045 ms: the first sound 338 ms after it | tap at 1796542536795 ms: the first sound 350 ms after it | tap at 1796542540059 ms: the first sound 337 ms after it | tap at 1796542543017 ms: the first sound 328 ms after it | tap at 1796542546277 ms: the first sound 318 ms after it | tap at 1796542549475 ms: the first sound 325 ms after it | tap at 1796542552686 ms: the first sound 341 ms after it | tap at 1796542555905 ms: the first sound 327 ms after it | tap at 1796542559134 ms: the first sound 325 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796542528270.6 ms by the reads' lowest (1796542528513.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 362 reads, 309 flips | 10 of 10 events paired: the sound 39.5 ms after its picture at the median, from -63.3 to 64.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796542531023.6, 4.4), (1796542533413.9, 9.3), (1796542583153.7, 13.2), (1796542584273.2, 19.3), (1796542584304.6, 27.5)] | without the sink's latency: from -63.3 to 64.6 | a tap's first changed picture 58.9 ms after it at the median, 165.9 at most | {"tap": 1796542529950.0, "picture_wait": 165.9, "sound_wait": 102.6, "offset": -63.3, "offset_mixed": -63.3} | {"tap": 1796542533045.0, "picture_wait": 74.0, "sound_wait": 103.3, "offset": 29.2, "offset_mixed": 29.2} | {"tap": 1796542536795.0, "p
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -63.3 ms against its picture without the sink's latency (-63.3 with it), the median 39.5 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 64.6 ms after its picture, the median 39.5 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 58.9 ms after it at the median, 165.9 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 22443: alive (state S, cpu ticks 401 to 422)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796542654985 1796542658217 1796542661420 1796542664696 1796542667898 | tap at 1796542651663 ms: the first sound 3322 ms after it | tap at 1796542654858 ms: the first sound 127 ms after it | tap at 1796542658083 ms: the first sound 134 ms after it | tap at 1796542661288 ms: the first sound 132 ms after it | tap at 1796542664547 ms: the first sound 149 ms after it | tap at 1796542667731 ms: the first sound 167 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796542650200.2 ms by the reads' lowest (1796542650200.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 255 reads, 249 flips | 5 of 6 events paired: the sound 82.7 ms after its picture at the median, from 63.3 to 114.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796542651693.7, 3.5), (1796542657894.1, 6.6), (1796542673085.4, 3.3), (1796542683695.1, 7.1), (1796542685003.1, 15.8), (1796542685192.9, 20.5), (1796542685245.9, 30.0)] | without the sink's latency: from 63.3 to 114.0 | a tap's first changed picture 56.7 ms after it at the median, 125.4 at most | {"tap": 1796542651663.0, "picture_wait": 125.4, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796542654858.0, "picture_wait": 66.8, "sound_wait": 130.1, "offset": 63.3, "offset_m
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 63.3 ms against its picture without the sink's latency (63.3 with it), the median 82.7 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 114.0 ms after its picture, the median 82.7 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 56.7 ms after it at the median, 125.4 at most (at most 250)

### mojo / flash-sync-video-h264 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 6 content frame
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 26473: alive (state S, cpu ticks 2518 to 2539)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796542739483 1796542741188 1796542742568 1796542745397 1796542746776 1796542749064 1796542750693 1796542753400 1796542754901 1796542757276 1796542758989 1796542761568 1796542763070 1796542765489
    CHECK ok 22-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796542739164.7 ms by the reads' lowest (1796542739174.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1046 reads, 1045 flips | 13 of 13 events paired: the sound 64.1 ms after its picture at the median, from 43.9 to 80.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796542739357.8, 3.2), (1796542739684.1, 7.1), (1796542745914.1, 11.2), (1796542751766.0, 7.9), (1796542755746.7, 11.6), (1796542756668.6, 8.5), (1796542759219.4, 13.6), (1796542762113.8, 10.1)] | without the sink's latency: from 43.9 to 80.0 | {"picture": 1796542741109.7, "sound": 1796542741184.3, "offset": 74.6, "offset_mixed": 74.6} | {"picture": 1796542742498.6, "sound": 1796542742566.9, "offset": 68.3, "offset_mixed": 68.3} | {"picture": 1796542745353.5, "sound": 1796542745397.4, "offse
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound 43.9 ms against its picture without the sink's latency (43.9 with it), the median 64.1 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 80.0 ms after its picture, the median 64.1 (at most 125 late)

### mojo / flash-sync-video-spark — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +8 s, 7 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 30212: alive (state S, cpu ticks 767 to 795)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796542825168 1796542826547 1796542829376 1796542830756 1796542833043 1796542834672 1796542837379 1796542838881 1796542841256 1796542842964 1796542845543 1796542847045 1796542849464
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796542823777.6 ms by the reads' lowest (1796542823784.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 675 reads, 672 flips | 13 of 13 events paired: the sound -1.5 ms after its picture at the median, from -19.3 to 54.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796542824485.9, 4.0), (1796542829275.7, 7.3), (1796542837978.0, 10.6), (1796542839426.0, 7.2), (1796542845106.3, 10.6), (1796542848708.8, 6.4), (1796542851256.3, 9.4), (1796542851775.9, 18.2)] | without the sink's latency: from -19.3 to 54.1 | {"picture": 1796542825111.7, "sound": 1796542825165.8, "offset": 54.1, "offset_mixed": 54.1} | {"picture": 1796542826502.4, "sound": 1796542826546.7, "offset": 44.3, "offset_mixed": 44.3} | {"picture": 1796542829386.0, "sound": 1796542829377.5, "offset
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -19.3 ms against its picture without the sink's latency (-19.3 with it), the median -1.5 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 54.1 ms after its picture, the median -1.5 (at most 125 late)

### mojo / flash-video-controls — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +1 s, load done at +8 s, 6 content f
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=2.168 dropped=8 fps=24.316109422492403]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 2795 rms 520 frames 45056 hz 177 env 1292,1085,1400,2065,2795,2289, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=8.166]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=8.166]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 8401 rms 1547 frames 45056 hz 446 env 7320,8401,5262,4647,4433,4135, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=14.166]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=42.37 dropped=32 fps=25.039123630672925]
    CHECK ok 34-number: vseekms = 912 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 41.116 (wanted 37..46)
    CHECK ok 36-number: vtime = 43.363 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.833 dropped=80 fps=23.961661341853034 104 ms before]
    CHECK ok 38-number: vendtime = 86.833 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 1529: alive (state S, cpu ticks 2417 to 2435)

