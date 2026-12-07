# Finger suite report — 2026-12-06T00:47:37

Shells: enyo, mochi, mojo. Scripts: 9. 2815 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-fullscreen | **pass** | 8 ok, 0 failed | CHECK ok 20-flash-behind: the colour 00ff00 in 180 of 192 cells (wanted yes); frames: kept/enyo-flash-fullscreen-fullscreen_.jpg | cavekit-flash.md R4 |
| enyo | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 6903: alive (state S, cpu ticks 240 to 268) | cavekit-flash.md R3 |
| enyo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,284: 3.0 s, flips 40 (13.3/s), changes 0 (0.0/s), reads 41, distinct 1, spacing median 67 p90 128 max 194 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 41.8 ms after it at the median, 115.1 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 34-av-sync-late-max: the latest sound 132.2 ms after its picture, the median 110.4 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-sync-video-h264 | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 97.4 ms after its picture, the median 71.0 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 44.8 ms after its picture, the median 1.9 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 31078: alive (state S, cpu ticks 2032 to 2170); frames: kept/enyo-flash-two-cards-second_.jpg, kept/enyo-flash-two-cards-cardview_-screen.jpg, kept/enyo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| enyo | flash-video-controls | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 3753: alive (state S, cpu ticks 2363 to 2378) | cavekit-flash.md R8 |
| mochi | flash-fullscreen | **pass** | 8 ok, 0 failed | CHECK ok 20-flash-behind: the colour 00ff00 in 180 of 192 cells (wanted yes); frames: kept/mochi-flash-fullscreen-fullscreen_.jpg | cavekit-flash.md R4 |
| mochi | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 15376: alive (state S, cpu ticks 245 to 273) | cavekit-flash.md R3 |
| mochi | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,280: 3.0 s, flips 44 (14.7/s), changes 0 (0.0/s), reads 45, distinct 1, spacing median 63 p90 97 max 191 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mochi | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 45-av-sync-picture-wait-max: a tap's first changed picture 44.5 ms after it at the median, 289.6 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 66.0 ms after it at the median, 247.3 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-video-h264 | **fail** | 9 ok, 1 failed | CHECK FAIL 27-av-sync-late-max: the latest sound 143.8 ms after its picture, the median 66.2 (at most 125 late) | cavekit-flash.md R14 |
| mochi | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 31.6 ms after its picture, the median 2.6 (at most 125 late) | cavekit-flash.md R14 |
| mochi | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 7480: alive (state S, cpu ticks 1998 to 2133); frames: kept/mochi-flash-two-cards-second_.jpg, kept/mochi-flash-two-cards-cardview_-screen.jpg, kept/mochi-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mochi | flash-video-controls | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 12640: alive (state S, cpu ticks 2345 to 2364) | cavekit-flash.md R8 |
| mojo | flash-fullscreen | **pass** | 8 ok, 0 failed | CHECK ok 20-flash-behind: the colour 00ff00 in 192 of 192 cells (wanted yes); frames: kept/mojo-flash-fullscreen-fullscreen_.jpg | cavekit-flash.md R4 |
| mojo | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 23788: alive (state S, cpu ticks 242 to 271) | cavekit-flash.md R3 |
| mojo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,275: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 67 p90 106 max 179 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mojo | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -53.0 ms against its picture without the sink's latency (-53.0 with it), the median 66.7 (at most 45 early) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 63.1 ms after it at the median, 145.8 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-video-h264 | **fail** | 9 ok, 1 failed | CHECK FAIL 27-av-sync-late-max: the latest sound 134.4 ms after its picture, the median 66.1 (at most 125 late) | cavekit-flash.md R14 |
| mojo | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 51.0 ms after its picture, the median 2.3 (at most 125 late) | cavekit-flash.md R14 |
| mojo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 16427: alive (state S, cpu ticks 2007 to 2136); frames: kept/mojo-flash-two-cards-second_.jpg, kept/mojo-flash-two-cards-cardview_-screen.jpg, kept/mojo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mojo | flash-video-controls | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 21639: alive (state S, cpu ticks 2423 to 2440) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (568608/136478745) jihad (start) running, process 9191
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (568618/982523928) jihad-mochi (start) running, process 17428
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (568630/818957851) jihad-mojo (start) running, process 27206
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
DEVICE ok overall: 2% of /tmp used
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

### enyo / flash-fullscreen — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-instr-features.swf&vars=fs=1: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off the main 
    WAIT ok 8-text ready = [ready features ver=WEB 10,3,185,65 stage=400x300]
    WAIT ok 9-text kid = [kid w=376]
    WAIT ok 11-text fs = [fs fullScreen]
    WAIT ok 14-text fs = [fs normal]
    WAIT ok 17-text fs = [fs fullScreen]
    WAIT ok 18-launch: load done
    WAIT ok 19-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 20-flash-behind: the colour 00ff00 in 180 of 192 cells (wanted yes)

### enyo / flash-lane-beside — pass

    enyo card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +2 s, load done at +10 s, 13 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 13]
    CHECK ok 14-flash-rate: content 40,123-440,421: 3.0 s, flips 59 (19.7/s), changes 39 (13.0/s), reads 60, distinct 40, spacing median 48 p90 80 max 96 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,463-340,611: 3.0 s, flips 61 (20.3/s), changes 61 (20.3/s), reads 62, distinct 57, spacing median 48 p90 82 max 102 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,643-340,791: 3.0 s, flips 57 (19.0/s), changes 11 (3.7/s), reads 58, distinct 4, spacing median 50 p90 81 max 125 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,123-440,421: 3.0 s, flips 61 (20.3/s), changes 39 (13.0/s), reads 62, distinct 40, spacing median 47 p90 83 max 101 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 6903: alive (state S, cpu ticks 240 to 268)

### enyo / flash-lane — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +2 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,123-440,421: 3.0 s, flips 44 (14.7/s), changes 40 (13.3/s), reads 45, distinct 41, spacing median 58 p90 152 max 180 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,123-440,421: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 68 p90 115 max 155 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,123-440,421: 3.0 s, flips 48 (16.0/s), changes 44 (14.7/s), reads 49, distinct 45, spacing median 56 p90 120 max 164 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 138
    CHECK ok 16-flash-rate: content 40,1-440,284: 3.0 s, flips 48 (16.0/s), changes 28 (9.3/s), reads 49, distinct 29, spacing median 68 p90 97 max 140 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,284: 3.0 s, flips 40 (13.3/s), changes 0 (0.0/s), reads 41, distinct 1, spacing median 67 p90 128 max 194 ms (wanted 0..4/s)

### enyo / flash-sync-app-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +3 s, load done at +10 s, 10 content frames at +10 s; the GPU path, frames o
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 14676: alive (state S, cpu ticks 432 to 448)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796536381038 1796536384289 1796536387214 1796536390442 1796536393600 1796536396850 1796536399846 1796536403050 1796536406301 1796536409529 | tap at 1796536380680 ms: the first sound 358 ms after it | tap at 1796536383940 ms: the first sound 349 ms after it | tap at 1796536386879 ms: the first sound 335 ms after it | tap at 1796536390074 ms: the first sound 368 ms after it | tap at 1796536393289 ms: the first sound 311 ms after it | tap at 1796536396513 ms: the first sound 337 ms after it | tap at 1796536399534 ms: the first sound 312 ms after it | tap at 1796536402749 ms: the first sound 301 ms after it | tap at 1796536406006 ms: the first sound 295 ms after it | tap at 1796536409233 ms: the first sound 296 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796536379067.4 ms by the reads' lowest (1796536379310.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 368 reads, 337 flips | 10 of 10 events paired: the sound 38.1 ms after its picture at the median, from -0.0 to 91.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796536381336.1, 4.9), (1796536382802.8, 9.6), (1796536398636.5, 13.5), (1796536401632.7, 10.4), (1796536433953.8, 14.7), (1796536435072.5, 21.8), (1796536435102.6, 28.7)] | without the sink's latency: from -0.0 to 91.1 | a tap's first changed picture 41.8 ms after it at the median, 115.1 at most | {"tap": 1796536380680.0, "picture_wait": 115.1, "sound_wait": 115.1, "offset": -0.0, "offset_mixed": -0.0} | {"tap": 1796536383940.0, "picture_wait": 41.0, "sound_wait": 115.6, "offset": 74.7, "offs
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -0.0 ms against its picture without the sink's latency (-0.0 with it), the median 38.1 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 91.1 ms after its picture, the median 38.1 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 41.8 ms after it at the median, 115.1 at most (at most 250)

### enyo / flash-sync-app-piano — fail

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +10 s, 11 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 19301: alive (state S, cpu ticks 401 to 418)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796536508309 1796536511332 1796536514582 1796536517788 1796536521036 | tap at 1796536504851 ms: the first sound 3458 ms after it | tap at 1796536508145 ms: the first sound 164 ms after it | tap at 1796536511118 ms: the first sound 214 ms after it | tap at 1796536514386 ms: the first sound 196 ms after it | tap at 1796536517617 ms: the first sound 171 ms after it | tap at 1796536520849 ms: the first sound 187 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796536503386.3 ms by the reads' lowest (1796536503412.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 266 reads, 265 flips | 5 of 6 events paired: the sound 110.4 ms after its picture at the median, from 81.5 to 132.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796536507296.4, 4.4), (1796536538347.2, 14.8), (1796536538375.6, 20.0), (1796536538427.0, 25.0)] | without the sink's latency: from 81.5 to 132.2 | a tap's first changed picture 56.9 ms after it at the median, 86.8 at most | {"tap": 1796536504851.0, "picture_wait": 86.8, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796536508145.0, "picture_wait": 57.3, "sound_wait": 138.8, "offset": 81.5, "offset_mixed": 81.5} | {"tap": 1796536511118.0, "picture_wait": 56.5, "sound_wait
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 81.5 ms against its picture without the sink's latency (81.5 with it), the median 110.4 (at most 45 early)
    CHECK FAIL 34-av-sync-late-max: the latest sound 132.2 ms after its picture, the median 110.4 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 56.9 ms after it at the median, 86.8 at most (at most 250)

### enyo / flash-sync-video-h264 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +3 s, load done at +9 s, 8 content frame
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 23463: alive (state R, cpu ticks 2505 to 2524)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796536597919 1796536599624 1796536601004 1796536603833 1796536605212 1796536607500 1796536609129 1796536611836 1796536613337 1796536615712 1796536617421 1796536619999 1796536621502 1796536623921
    CHECK ok 22-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796536597574.2 ms by the reads' lowest (1796536597583.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1087 reads, 1085 flips | 13 of 13 events paired: the sound 71.0 ms after its picture at the median, from 43.4 to 97.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796536599072.9, 5.0), (1796536604785.5, 10.7), (1796536625428.8, 24.7), (1796536625594.1, 39.5)] | without the sink's latency: from 43.4 to 97.4 | {"picture": 1796536599577.2, "sound": 1796536599620.6, "offset": 43.4, "offset_mixed": 43.4} | {"picture": 1796536600917.0, "sound": 1796536601000.9, "offset": 84.0, "offset_mixed": 84.0} | {"picture": 1796536603769.3, "sound": 1796536603832.3, "offset": 63.0, "offset_mixed": 63.0} | {"picture": 1796536605169.4, "sound": 1796536605214.3, "offset"
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound 43.4 ms against its picture without the sink's latency (43.4 with it), the median 71.0 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 97.4 ms after its picture, the median 71.0 (at most 125 late)

### enyo / flash-sync-video-spark — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +9 s, 11 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 27146: alive (state S, cpu ticks 775 to 792)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796536680538 1796536681918 1796536684747 1796536686126 1796536688414 1796536690043 1796536692750 1796536694251 1796536696626 1796536698335 1796536700913 1796536702415 1796536704835
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796536679724.1 ms by the reads' lowest (1796536679753.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 673 reads, 669 flips | 13 of 13 events paired: the sound 1.9 ms after its picture at the median, from -12.5 to 44.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796536680435.9, 6.7), (1796536685660.6, 10.4), (1796536707698.0, 17.1), (1796536707726.3, 22.1), (1796536707755.4, 28.0)] | without the sink's latency: from -12.5 to 44.8 | {"picture": 1796536680471.0, "sound": 1796536680515.9, "offset": 44.8, "offset_mixed": 44.8} | {"picture": 1796536681851.7, "sound": 1796536681896.0, "offset": 44.3, "offset_mixed": 44.3} | {"picture": 1796536684737.7, "sound": 1796536684725.2, "offset": -12.5, "offset_mixed": -12.5} | {"picture": 1796536686102.9, "sound":
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -12.5 ms against its picture without the sink's latency (-12.5 with it), the median 1.9 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 44.8 ms after its picture, the median 1.9 (at most 125 late)

### enyo / flash-two-cards — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 10 content frames at +
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,123-440,421: 3.0 s, flips 68 (22.7/s), changes 68 (22.7/s), reads 69, distinct 69, spacing median 41 p90 76 max 102 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 31078:S (at most 1)
    CHECK ok 23-flash-rate: content 40,123-440,421: 3.0 s, flips 39 (13.0/s), changes 14 (4.7/s), reads 43, distinct 15, spacing median 51 p90 181 max 479 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,123-440,421: 3.0 s, flips 47 (15.7/s), changes 46 (15.3/s), reads 48, distinct 47, spacing median 50 p90 113 max 201 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 31078:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,123-440,421: 3.0 s, flips 49 (16.3/s), changes 47 (15.7/s), reads 50, distinct 48, spacing median 57 p90 92 max 127 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 31078:R (at most 1)
    CHECK ok 52-plugin: plugin-container 31078: alive (state S, cpu ticks 2032 to 2170)

### enyo / flash-video-controls — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +2 s, load done at +9 s, 8 content f
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=2.416 dropped=33 fps=27.210884353741495]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 2795 rms 633 frames 45056 hz 173 env 1132,2065,2342,2795,2406,2325, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=8.411]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=8.411]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 8401 rms 1631 frames 45056 hz 439 env 6162,7320,8401,5262,4647,3632, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=14.158]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=41.534 dropped=55 fps=25.236593059936908]
    CHECK ok 34-number: vseekms = 124 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 40.5 (wanted 37..46)
    CHECK ok 36-number: vtime = 42.458 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=85.759 dropped=95 fps=23.696682464454977 1028 ms before]
    CHECK ok 38-number: vendtime = 85.759 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 3753: alive (state S, cpu ticks 2363 to 2378)

### mochi / flash-fullscreen — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-instr-features.swf&vars=fs=1: connected at +2 s, load done at +11 s, 9 content frames at +11 s; the GPU path, frames off the ma
    WAIT ok 8-text ready = [ready features ver=WEB 10,3,185,65 stage=400x300]
    WAIT ok 9-text kid = [kid w=376]
    WAIT ok 11-text fs = [fs fullScreen]
    WAIT ok 14-text fs = [fs normal]
    WAIT ok 17-text fs = [fs fullScreen]
    WAIT ok 18-launch: load done
    WAIT ok 19-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 20-flash-behind: the colour 00ff00 in 180 of 192 cells (wanted yes)

### mochi / flash-lane-beside — pass

    mochi card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +2 s, load done at +9 s, 6 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 11]
    CHECK ok 14-flash-rate: content 40,119-440,417: 3.0 s, flips 60 (20.0/s), changes 39 (13.0/s), reads 61, distinct 40, spacing median 49 p90 81 max 113 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,459-340,607: 3.0 s, flips 59 (19.7/s), changes 59 (19.7/s), reads 60, distinct 53, spacing median 50 p90 85 max 106 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,639-340,787: 3.0 s, flips 61 (20.3/s), changes 11 (3.7/s), reads 62, distinct 4, spacing median 49 p90 79 max 89 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,119-440,417: 3.0 s, flips 58 (19.3/s), changes 37 (12.3/s), reads 59, distinct 38, spacing median 49 p90 87 max 102 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 15376: alive (state S, cpu ticks 245 to 273)

### mochi / flash-lane — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +9 s, 13 content frames at +9 s; the GPU path, frames off 
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,119-440,417: 3.0 s, flips 47 (15.7/s), changes 46 (15.3/s), reads 48, distinct 47, spacing median 62 p90 108 max 148 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,119-440,417: 3.0 s, flips 44 (14.7/s), changes 0 (0.0/s), reads 45, distinct 1, spacing median 66 p90 124 max 129 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,119-440,417: 3.0 s, flips 46 (15.3/s), changes 44 (14.7/s), reads 47, distinct 45, spacing median 54 p90 112 max 165 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 138
    CHECK ok 16-flash-rate: content 40,1-440,280: 3.0 s, flips 48 (16.0/s), changes 29 (9.7/s), reads 49, distinct 30, spacing median 67 p90 89 max 142 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,280: 3.0 s, flips 44 (14.7/s), changes 0 (0.0/s), reads 45, distinct 1, spacing median 63 p90 97 max 191 ms (wanted 0..4/s)

### mochi / flash-sync-app-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 23210: alive (state S, cpu ticks 423 to 438)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796537306527 1796537309499 1796537312680 1796537315978 1796537319205 1796537322433 1796537325614 1796537328934 1796537332162 1796537335366 | tap at 1796537305966 ms: the first sound 561 ms after it | tap at 1796537309177 ms: the first sound 322 ms after it | tap at 1796537312380 ms: the first sound 300 ms after it | tap at 1796537315630 ms: the first sound 348 ms after it | tap at 1796537318853 ms: the first sound 352 ms after it | tap at 1796537322086 ms: the first sound 347 ms after it | tap at 1796537325290 ms: the first sound 324 ms after it | tap at 1796537328588 ms: the first sound 346 ms after it | tap at 1796537331805 ms: the first sound 357 ms after it | tap at 1796537335043 ms: the first sound 323 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796537304292.6 ms by the reads' lowest (1796537304530.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 351 reads, 322 flips | 10 of 10 events paired: the sound 58.9 ms after its picture at the median, from 27.5 to 84.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796537306885.4, 5.8), (1796537310745.8, 9.3), (1796537336537.3, 12.3), (1796537338396.9, 9.1), (1796537359348.2, 12.4), (1796537360295.9, 20.0), (1796537360329.8, 30.7)] | without the sink's latency: from 27.5 to 84.8 | a tap's first changed picture 44.5 ms after it at the median, 289.6 at most | {"tap": 1796537305966.0, "picture_wait": 289.6, "sound_wait": 323.8, "offset": 34.2, "offset_mixed": 34.2} | {"tap": 1796537309177.0, "picture_wait": 41.5, "sound_wait": 93.4, "offset": 52.0, "offset
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 27.5 ms against its picture without the sink's latency (27.5 with it), the median 58.9 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 84.8 ms after its picture, the median 58.9 (at most 125 late)
    CHECK FAIL 45-av-sync-picture-wait-max: a tap's first changed picture 44.5 ms after it at the median, 289.6 at most (at most 250)

### mochi / flash-sync-app-piano — pass

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 27919: alive (state S, cpu ticks 387 to 406)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796537430839 1796537434094 1796537437484 1796537440667 1796537443962 | tap at 1796537427396 ms: the first sound 3443 ms after it | tap at 1796537430662 ms: the first sound 177 ms after it | tap at 1796537433943 ms: the first sound 151 ms after it | tap at 1796537437273 ms: the first sound 211 ms after it | tap at 1796537440529 ms: the first sound 138 ms after it | tap at 1796537443796 ms: the first sound 166 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796537425925.0 ms by the reads' lowest (1796537425955.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 252 reads, 246 flips | 5 of 6 events paired: the sound 67.1 ms after its picture at the median, from 42.3 to 119.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796537429678.7, 3.6), (1796537460369.0, 7.7), (1796537460859.8, 12.0), (1796537460889.0, 16.3), (1796537460938.2, 20.7), (1796537460970.2, 29.6)] | without the sink's latency: from 42.3 to 119.8 | a tap's first changed picture 66.0 ms after it at the median, 247.3 at most | {"tap": 1796537427396.0, "picture_wait": 247.3, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796537430662.0, "picture_wait": 55.7, "sound_wait": 150.8, "offset": 95.2, "offset_mixed": 95.2} | {"tap": 
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 42.3 ms against its picture without the sink's latency (42.3 with it), the median 67.1 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 119.8 ms after its picture, the median 67.1 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 66.0 ms after it at the median, 247.3 at most (at most 250)

### mochi / flash-sync-video-h264 — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 8 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 32094: alive (state S, cpu ticks 2522 to 2541)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796537517705 1796537519410 1796537520789 1796537523619 1796537524998 1796537527285 1796537528914 1796537531621 1796537533123 1796537535498 1796537537206 1796537539785 1796537541287 1796537543706
    CHECK ok 22-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796537516516.7 ms by the reads' lowest (1796537516552.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1128 reads, 1127 flips | 14 of 14 events paired: the sound 66.2 ms after its picture at the median, from 19.0 to 143.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796537518650.3, 6.4), (1796537521037.9, 10.6), (1796537527077.6, 15.8), (1796537527199.0, 11.0), (1796537535483.4, 14.6), (1796537535819.3, 10.5), (1796537539758.6, 14.0), (1796537543743.9, 19.5)] | without the sink's latency: from 19.0 to 143.8 | {"picture": 1796537517614.0, "sound": 1796537517669.5, "offset": 55.5, "offset_mixed": 55.5} | {"picture": 1796537519237.0, "sound": 1796537519380.8, "offset": 143.8, "offset_mixed": 143.8} | {"picture": 1796537520683.1, "sound": 1796537520761.7,
    CHECK ok 25-av-sync-events-min: 14 of 14 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound 19.0 ms against its picture without the sink's latency (19.0 with it), the median 66.2 (at most 45 early)
    CHECK FAIL 27-av-sync-late-max: the latest sound 143.8 ms after its picture, the median 66.2 (at most 125 late)

### mochi / flash-sync-video-spark — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +9 s, 14 content fr
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 3570: alive (state S, cpu ticks 771 to 792)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796537602862 1796537604242 1796537607071 1796537608450 1796537610737 1796537612367 1796537615074 1796537616575 1796537618950 1796537620659 1796537623237 1796537624739 1796537627159
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796537602020.8 ms by the reads' lowest (1796537602023.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 671 reads, 668 flips | 13 of 13 events paired: the sound 2.6 ms after its picture at the median, from -4.5 to 31.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796537603676.6, 4.3), (1796537629689.9, 13.9), (1796537630019.2, 18.3)] | without the sink's latency: from -4.5 to 31.6 | {"picture": 1796537602829.8, "sound": 1796537602861.4, "offset": 31.6, "offset_mixed": 31.6} | {"picture": 1796537604219.4, "sound": 1796537604242.0, "offset": 22.6, "offset_mixed": 22.6} | {"picture": 1796537607076.8, "sound": 1796537607072.5, "offset": -4.3, "offset_mixed": -4.3} | {"picture": 1796537608445.1, "sound": 1796537608452.7, "offset": 7.5, "offset_mixed": 7.5}
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -4.5 ms against its picture without the sink's latency (-4.5 with it), the median 2.6 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 31.6 ms after its picture, the median 2.6 (at most 125 late)

### mochi / flash-two-cards — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 6 content frames at +
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,119-440,417: 3.0 s, flips 61 (20.3/s), changes 60 (20.0/s), reads 62, distinct 61, spacing median 43 p90 81 max 201 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 7480:S (at most 1)
    CHECK ok 23-flash-rate: content 40,119-440,417: 3.0 s, flips 37 (12.3/s), changes 35 (11.7/s), reads 39, distinct 36, spacing median 64 p90 126 max 284 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,119-440,417: 3.0 s, flips 41 (13.7/s), changes 41 (13.7/s), reads 43, distinct 42, spacing median 57 p90 113 max 228 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 7480:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,119-440,417: 3.0 s, flips 44 (14.7/s), changes 43 (14.3/s), reads 45, distinct 44, spacing median 55 p90 107 max 190 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 7480:S (at most 1)
    CHECK ok 52-plugin: plugin-container 7480: alive (state S, cpu ticks 1998 to 2133)

### mochi / flash-video-controls — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +2 s, load done at +11 s, 15 conten
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=2.742 dropped=22 fps=25.19685039370079]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 1292 rms 257 frames 45056 hz 151 env 395,870,858,1292,1132,1037, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=7.34]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=7.34]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 7320 rms 1472 frames 45056 hz 477 env 4567,4799,5724,6235,7320,6476, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=13.479]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=41.195 dropped=28 fps=25]
    CHECK ok 34-number: vseekms = 954 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 41.195 (wanted 37..46)
    CHECK ok 36-number: vtime = 43.18 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.413 dropped=69 fps=24.50980392156863 546 ms before]
    CHECK ok 38-number: vendtime = 86.413 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 12640: alive (state S, cpu ticks 2345 to 2364)

### mojo / flash-fullscreen — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-instr-features.swf&vars=fs=1: connected at +3 s, load done at +11 s, 5 content frames at +11 s; the GPU path, frames off the mai
    WAIT ok 8-text ready = [ready features ver=WEB 10,3,185,65 stage=400x300]
    WAIT ok 9-text kid = [kid w=376]
    WAIT ok 11-text fs = [fs fullScreen]
    WAIT ok 14-text fs = [fs normal]
    WAIT ok 17-text fs = [fs fullScreen]
    WAIT ok 18-launch: load done
    WAIT ok 19-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 20-flash-behind: the colour 00ff00 in 192 of 192 cells (wanted yes)

### mojo / flash-lane-beside — pass

    mojo card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +3 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 13]
    CHECK ok 14-flash-rate: content 40,114-440,412: 3.0 s, flips 56 (18.7/s), changes 37 (12.3/s), reads 57, distinct 38, spacing median 51 p90 85 max 159 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,454-340,602: 3.0 s, flips 60 (20.0/s), changes 60 (20.0/s), reads 61, distinct 56, spacing median 50 p90 80 max 106 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,634-340,782: 3.0 s, flips 59 (19.7/s), changes 12 (4.0/s), reads 60, distinct 4, spacing median 50 p90 79 max 139 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,114-440,412: 3.0 s, flips 57 (19.0/s), changes 40 (13.3/s), reads 58, distinct 41, spacing median 51 p90 77 max 142 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 23788: alive (state S, cpu ticks 242 to 271)

### mojo / flash-lane — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,114-440,412: 3.0 s, flips 41 (13.7/s), changes 37 (12.3/s), reads 42, distinct 38, spacing median 62 p90 131 max 165 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,114-440,412: 3.0 s, flips 44 (14.7/s), changes 0 (0.0/s), reads 45, distinct 1, spacing median 67 p90 100 max 176 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,114-440,412: 3.0 s, flips 46 (15.3/s), changes 44 (14.7/s), reads 47, distinct 45, spacing median 52 p90 127 max 175 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 93
    CHECK ok 16-flash-rate: content 40,1-440,275: 3.0 s, flips 47 (15.7/s), changes 36 (12.0/s), reads 48, distinct 37, spacing median 66 p90 98 max 151 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,275: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 67 p90 106 max 179 ms (wanted 0..4/s)

### mojo / flash-sync-app-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 31763: alive (state S, cpu ticks 459 to 474)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796538226354 1796538229536 1796538232809 1796538236084 1796538239381 1796538242608 1796538245859 1796538249203 1796538252407 1796538255658 | tap at 1796538226023 ms: the first sound 331 ms after it | tap at 1796538229208 ms: the first sound 328 ms after it | tap at 1796538232457 ms: the first sound 352 ms after it | tap at 1796538235735 ms: the first sound 349 ms after it | tap at 1796538239038 ms: the first sound 343 ms after it | tap at 1796538242281 ms: the first sound 327 ms after it | tap at 1796538245523 ms: the first sound 336 ms after it | tap at 1796538248831 ms: the first sound 372 ms after it | tap at 1796538252038 ms: the first sound 369 ms after it | tap at 1796538255327 ms: the first sound 331 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796538224650.1 ms by the reads' lowest (1796538224890.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 352 reads, 340 flips | 10 of 10 events paired: the sound 66.7 ms after its picture at the median, from -53.0 to 96.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796538226914.9, 4.7), (1796538227725.6, 8.8), (1796538229796.3, 13.0), (1796538253225.6, 9.6), (1796538255756.6, 14.2), (1796538275870.6, 10.7), (1796538279515.1, 13.7), (1796538280195.6, 17.6)] | without the sink's latency: from -53.0 to 96.8 | a tap's first changed picture 44.9 ms after it at the median, 144.4 at most | {"tap": 1796538226023.0, "picture_wait": 144.4, "sound_wait": 91.5, "offset": -53.0, "offset_mixed": -53.0} | {"tap": 1796538229208.0, "picture_wait": 42.9, "sound_wait": 9
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -53.0 ms against its picture without the sink's latency (-53.0 with it), the median 66.7 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 96.8 ms after its picture, the median 66.7 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 44.9 ms after it at the median, 144.4 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 13 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 4597: alive (state S, cpu ticks 388 to 406)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796538354098 1796538357330 1796538360719 1796538363925 1796538367174 | tap at 1796538350702 ms: the first sound 3396 ms after it | tap at 1796538353918 ms: the first sound 180 ms after it | tap at 1796538357177 ms: the first sound 153 ms after it | tap at 1796538360507 ms: the first sound 212 ms after it | tap at 1796538363763 ms: the first sound 162 ms after it | tap at 1796538367030 ms: the first sound 144 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796538349161.9 ms by the reads' lowest (1796538349195.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 265 reads, 235 flips | 5 of 6 events paired: the sound 78.7 ms after its picture at the median, from 60.5 to 106.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796538354485.2, 3.5), (1796538383770.5, 9.2), (1796538384126.3, 16.2), (1796538384175.4, 21.1), (1796538384204.6, 27.1)] | without the sink's latency: from 60.5 to 106.7 | a tap's first changed picture 63.1 ms after it at the median, 145.8 at most | {"tap": 1796538350702.0, "picture_wait": 145.8, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796538353918.0, "picture_wait": 64.3, "sound_wait": 148.4, "offset": 84.1, "offset_mixed": 84.1} | {"tap": 1796538357177.0, "picture
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 60.5 ms against its picture without the sink's latency (60.5 with it), the median 78.7 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 106.7 ms after its picture, the median 78.7 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 63.1 ms after it at the median, 145.8 at most (at most 250)

### mojo / flash-sync-video-h264 — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 10 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 8827: alive (state S, cpu ticks 2574 to 2596)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796538441868 1796538443573 1796538444952 1796538447782 1796538449161 1796538451448 1796538453077 1796538455785 1796538457286 1796538459661 1796538461369 1796538463948 1796538465450 1796538467869
    CHECK ok 22-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796538440732.8 ms by the reads' lowest (1796538440770.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1133 reads, 1132 flips | 14 of 14 events paired: the sound 66.1 ms after its picture at the median, from 37.6 to 134.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796538441583.3, 3.3), (1796538442855.5, 8.4), (1796538447016.5, 12.8), (1796538461577.3, 9.0), (1796538464110.5, 12.4), (1796538466806.1, 16.2), (1796538468553.0, 22.6)] | without the sink's latency: from 37.6 to 134.4 | {"picture": 1796538441786.3, "sound": 1796538441833.9, "offset": 47.7, "offset_mixed": 47.7} | {"picture": 1796538443470.5, "sound": 1796538443544.8, "offset": 74.3, "offset_mixed": 74.3} | {"picture": 1796538444850.4, "sound": 1796538444924.4, "offset": 73.9, "offset_mixe
    CHECK ok 25-av-sync-events-min: 14 of 14 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound 37.6 ms against its picture without the sink's latency (37.6 with it), the median 66.1 (at most 45 early)
    CHECK FAIL 27-av-sync-late-max: the latest sound 134.4 ms after its picture, the median 66.1 (at most 125 late)

### mojo / flash-sync-video-spark — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +8 s, 9 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 12714: alive (state S, cpu ticks 763 to 790)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796538533121 1796538534501 1796538537330 1796538538709 1796538540997 1796538542626 1796538545333 1796538546834 1796538549209 1796538550918 1796538553496 1796538554999 1796538557418
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796538532075.4 ms by the reads' lowest (1796538532092.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 674 reads, 670 flips | 13 of 13 events paired: the sound 2.3 ms after its picture at the median, from -19.1 to 51.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796538532785.0, 6.3), (1796538537410.3, 9.7), (1796538560045.3, 13.1), (1796538560076.2, 20.8), (1796538560107.6, 28.9)] | without the sink's latency: from -19.1 to 51.0 | {"picture": 1796538533060.4, "sound": 1796538533111.4, "offset": 51.0, "offset_mixed": 51.0} | {"picture": 1796538534463.3, "sound": 1796538534492.2, "offset": 28.9, "offset_mixed": 28.9} | {"picture": 1796538537336.6, "sound": 1796538537322.3, "offset": -14.3, "offset_mixed": -14.3} | {"picture": 1796538538701.7, "sound": 
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -19.1 ms against its picture without the sink's latency (-19.1 with it), the median 2.3 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 51.0 ms after its picture, the median 2.3 (at most 125 late)

### mojo / flash-two-cards — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +7 s, 7 content frames at +7
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,114-440,412: 3.0 s, flips 59 (19.7/s), changes 59 (19.7/s), reads 61, distinct 60, spacing median 43 p90 103 max 208 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 16427:S (at most 1)
    CHECK ok 23-flash-rate: content 40,114-440,412: 3.0 s, flips 13 (4.3/s), changes 11 (3.7/s), reads 24, distinct 12, spacing median 78 p90 139 max 275 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,114-440,412: 3.0 s, flips 48 (16.0/s), changes 47 (15.7/s), reads 49, distinct 48, spacing median 52 p90 97 max 205 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 16427:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,114-440,412: 3.0 s, flips 47 (15.7/s), changes 47 (15.7/s), reads 48, distinct 48, spacing median 55 p90 79 max 155 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 16427:R (at most 1)
    CHECK ok 52-plugin: plugin-container 16427: alive (state S, cpu ticks 2007 to 2136)

### mojo / flash-video-controls — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +1 s, load done at +9 s, 9 content f
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=2.559 dropped=14 fps=24.615384615384617]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 2065 rms 365 frames 45056 hz 161 env 870,735,1292,1132,2065,1867, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=8.208]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=8.208]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 5093 rms 1236 frames 45056 hz 500 env 4647,4617,5093,4286,3494,2846, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=15.412]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=40.698 dropped=24 fps=17.467248908296945]
    CHECK ok 34-number: vseekms = 630 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 40.698 (wanted 37..46)
    CHECK ok 36-number: vtime = 42.71 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.543 dropped=97 fps=25.276461295418642 856 ms before]
    CHECK ok 38-number: vendtime = 86.543 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 21639: alive (state S, cpu ticks 2423 to 2440)

