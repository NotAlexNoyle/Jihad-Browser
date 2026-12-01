# Finger suite report — 2026-12-01T05:00:07

Shells: enyo, mochi, mojo. Scripts: 9. 2486 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-app-drums | **pass** | 6 ok, 0 failed | CHECK ok 22-flash-drawn: drawn: region 51,338-222,449: colours 73 hash fb889955 rows 111 uniform 37 light 375-448 blue none; frames: kept/enyo-flash-app-drums-players_.jpg | cavekit-flash.md R7 |
| enyo | flash-app-mp3 | **pass** | 5 ok, 0 failed | CHECK ok 19-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 | cavekit-flash.md R7 |
| enyo | flash-sound-background | **pass** | 7 ok, 0 failed | CHECK ok 20-sound: sound at the output sink: peak 31136 rms 21985 frames 45056 hz 440 env 31136,31135,31133,31136,31135,31124, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-flash.md R9 |
| enyo | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| enyo | flash-sound-read | **pass** | 12 ok, 0 failed | CHECK ok 28-sound-cuts: cuts 0 in 10.008 s (at most 0) | cavekit-flash.md R14 |
| enyo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2951,2938,2956,2950,2955,2924, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 49.2 ms after it at the median, 132.6 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 68.5 ms after it at the median, 109.4 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 11933: alive (state S, cpu ticks 2548 to 2679); frames: kept/enyo-flash-two-cards-second_.jpg, kept/enyo-flash-two-cards-cardview_-screen.jpg, kept/enyo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mochi | flash-app-drums | **pass** | 6 ok, 0 failed | CHECK ok 22-flash-drawn: drawn: region 51,334-222,445: colours 104 hash 8b560440 rows 111 uniform 37 light 371-444 blue none; frames: kept/mochi-flash-app-drums-players_.jpg | cavekit-flash.md R7 |
| mochi | flash-app-mp3 | **pass** | 5 ok, 0 failed | CHECK ok 19-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 | cavekit-flash.md R7 |
| mochi | flash-sound-background | **pass** | 7 ok, 0 failed | CHECK ok 20-sound: sound at the output sink: peak 31139 rms 21985 frames 45056 hz 440 env 31139,31136,31136,31138,31134,31125, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-flash.md R9 |
| mochi | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| mochi | flash-sound-read | **pass** | 12 ok, 0 failed | CHECK ok 28-sound-cuts: cuts 0 in 10.008 s (at most 0) | cavekit-flash.md R14 |
| mochi | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2955 rms 2056 frames 45056 hz 440 env 2939,2950,2955,2943,2938,2931, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mochi | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -53.8 ms against its picture without the sink's latency (-53.8 with it), the median 69.3 (at most 45 early) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 9 ok, 2 failed | CHECK FAIL 34-av-sync-late-max: the latest sound 125.4 ms after its picture, the median 72.9 (at most 125 late) / CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 61.8 ms after it at the median, 273.9 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 16910: alive (state S, cpu ticks 2987 to 3114); frames: kept/mochi-flash-two-cards-second_.jpg, kept/mochi-flash-two-cards-cardview_-screen.jpg, kept/mochi-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mojo | flash-app-drums | **pass** | 6 ok, 0 failed | CHECK ok 22-flash-drawn: drawn: region 51,329-222,440: colours 70 hash c94d1e19 rows 111 uniform 37 light 366-439 blue none; frames: kept/mojo-flash-app-drums-players_.jpg | cavekit-flash.md R7 |
| mojo | flash-app-mp3 | **pass** | 5 ok, 0 failed | CHECK ok 19-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 | cavekit-flash.md R7 |
| mojo | flash-sound-background | **pass** | 7 ok, 0 failed | CHECK ok 20-sound: sound at the output sink: peak 31141 rms 21985 frames 45056 hz 440 env 31141,31136,31134,31138,31134,31123, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-flash.md R9 |
| mojo | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| mojo | flash-sound-read | **pass** | 12 ok, 0 failed | CHECK ok 28-sound-cuts: cuts 0 in 10.008 s (at most 0) | cavekit-flash.md R14 |
| mojo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2951,2956,2939,2950,2955,2937, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mojo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 48.2 ms after it at the median, 147.3 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 79.3 ms after it at the median, 119.3 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 21670: alive (state R, cpu ticks 3430 to 3562); frames: kept/mojo-flash-two-cards-second_.jpg, kept/mojo-flash-two-cards-cardview_-screen.jpg, kept/mojo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (151443/693112299) jihad (start) running, process 15217
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (151451/531010074) jihad-mochi (start) running, process 20284
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (151461/503318961) jihad-mojo (start) running, process 25151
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

### enyo / flash-app-drums — pass

    enyo card on http://192.168.1.245:8097/title/drum-machine: connected at +2 s, load done at +10 s, 53 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 10-rect m
    WAIT ok 11-still m@900,450:60,300,260,430
    CHECK ok 12-flash-drawn: reported not drawn, as it should be: region 51,338-222,449: colours 1 hash a2e425f4 rows 111 uniform 111 light 338-448 blue none
    WAIT ok 20-differs m@900,450:60,300,260,430
    CHECK ok 21-sound-watched: sound at the output sink over the gesture: peak 9529 rms 1842 frames 397312 hz 1034 env 3387,4378,5943,7361,7700,9238,9529,7686,7881,6252,6182,7646,7352,4667,3324,4639,4700,7869,5940,7307,6666,6182,5269,7296,6871,4921,3870,2954,2026,3312,3436,2841,2419,2410,3307,4129,4945,3864,3745,2990,3627,2523,1815,1694,1505,793, the speaker amp on, the media volume 23
    CHECK ok 22-flash-drawn: drawn: region 51,338-222,449: colours 73 hash fb889955 rows 111 uniform 37 light 375-448 blue none

### enyo / flash-app-mp3 — pass

    enyo card on http://192.168.1.245:8097/title/mp3-player-multi: connected at +2 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 9-rect m
    WAIT ok 10-still m
    CHECK ok 12-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    CHECK ok 15-sound-watched: sound at the output sink over the gesture: peak 1820 rms 207 frames 353280 hz 393 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,502,509,265,363,1131,1757,1761,1531,1203,1257,930,1537,1106,938,1155,820,605,959,1820,1196,1694,72,674,1127,1126,1068,400, the speaker amp on, the media volume 23
    CHECK ok 19-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0

### enyo / flash-sound-background — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 12 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect sel:embed
    CHECK ok 13-audio: the movie's audio: open running audible
    CHECK ok 14-sound: sound at the output sink: peak 31138 rms 21984 frames 45056 hz 440 env 31136,31134,31138,31134,31135,31132, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-sound: sound at the output sink: peak 31138 rms 21983 frames 45056 hz 440 env 31137,31132,31138,31136,31130,31137, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-sound: sound at the output sink: peak 31136 rms 21985 frames 45056 hz 440 env 31136,31135,31133,31136,31135,31124, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### enyo / flash-sound-close — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 6 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (404 404 ) are gone within 2 s; open now: none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### enyo / flash-sound-read — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 18 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    WAIT ok 18-launch: load done
    WAIT ok 19-rect sel:embed
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 22-quiet: no line FATAL SIGNAL for 11 s
    CHECK ok 29-plugin: plugin-container 27615: alive (state S, cpu ticks 396 to 443)
    SOUND sound: 10.0 s, peak 31144: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 0
    CHECK ok 24-sound-seconds-min: 10.008 s recorded, peak 31144 (at least 9.5)
    CHECK ok 25-sound-peak-min: peak 31144 (at least 500)
    CHECK ok 26-sound-dropouts: dropouts 0 in 10.008 s (at most 0)
    CHECK ok 27-sound-clicks: clicks 0 in 10.008 s (at most 0)
    CHECK ok 28-sound-cuts: cuts 0 in 10.008 s (at most 0)

### enyo / flash-sound — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 12 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31139 rms 21985 frames 45056 hz 440 env 31138,31134,31135,31139,31130,31131, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2951,2938,2956,2950,2955,2924, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### enyo / flash-sync-app-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +3 s, load done at +10 s, 10 content frames at +10 s; the GPU path, frames o
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 2329: alive (state S, cpu ticks 404 to 415)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796119686999 1796119690506 1796119694360 1796119698238 1796119701999 1796119706179 1796119709987 1796119713911 1796119717882 1796119721690 | tap at 1796119686565 ms: the first sound 434 ms after it | tap at 1796119690150 ms: the first sound 356 ms after it | tap at 1796119694038 ms: the first sound 322 ms after it | tap at 1796119697908 ms: the first sound 330 ms after it | tap at 1796119701664 ms: the first sound 335 ms after it | tap at 1796119705854 ms: the first sound 325 ms after it | tap at 1796119709638 ms: the first sound 349 ms after it | tap at 1796119713576 ms: the first sound 335 ms after it | tap at 1796119717520 ms: the first sound 362 ms after it | tap at 1796119721364 ms: the first sound 326 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796119684354.7 ms by the reads' lowest (1796119684594.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 373 reads, 346 flips | 10 of 10 events paired: the sound 51.5 ms after its picture at the median, from 36.9 to 78.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796119687107.4, 6.5), (1796119690812.5, 10.4), (1796119739240.7, 13.7), (1796119740357.6, 19.6), (1796119740388.6, 27.3)] | without the sink's latency: from 36.9 to 78.9 | a tap's first changed picture 49.2 ms after it at the median, 132.6 at most | {"tap": 1796119686565.0, "picture_wait": 132.6, "sound_wait": 195.0, "offset": 62.4, "offset_mixed": 62.4} | {"tap": 1796119690150.0, "picture_wait": 67.1, "sound_wait": 124.6, "offset": 57.6, "offset_mixed": 57.6} | {"tap": 1796119694038.0, "pict
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 36.9 ms against its picture without the sink's latency (36.9 with it), the median 51.5 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 78.9 ms after its picture, the median 51.5 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 49.2 ms after it at the median, 132.6 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 7366: alive (state S, cpu ticks 383 to 397)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796119807305 1796119811442 1796119815203 1796119819222 1796119823306 | tap at 1796119802851 ms: the first sound 4454 ms after it | tap at 1796119807144 ms: the first sound 161 ms after it | tap at 1796119811295 ms: the first sound 147 ms after it | tap at 1796119815060 ms: the first sound 143 ms after it | tap at 1796119819061 ms: the first sound 161 ms after it | tap at 1796119823130 ms: the first sound 176 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796119800993.0 ms by the reads' lowest (1796119801016.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 280 reads, 261 flips | 5 of 6 events paired: the sound 58.2 ms after its picture at the median, from 31.2 to 94.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796119803598.7, 4.2), (1796119835760.5, 7.2), (1796119835788.3, 11.8), (1796119835821.0, 14.8), (1796119835981.0, 18.7), (1796119836008.1, 22.6), (1796119836039.8, 31.0)] | without the sink's latency: from 31.2 to 94.9 | a tap's first changed picture 68.5 ms after it at the median, 109.4 at most | {"tap": 1796119802851.0, "picture_wait": 86.5, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796119807144.0, "picture_wait": 109.4, "sound_wait": 140.7, "offset": 31.2, "offset_m
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 31.2 ms against its picture without the sink's latency (31.2 with it), the median 58.2 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 94.9 ms after its picture, the median 58.2 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 68.5 ms after it at the median, 109.4 at most (at most 250)

### enyo / flash-two-cards — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 10 content frames at +
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,123-440,421: 3.0 s, flips 71 (23.7/s), changes 71 (23.7/s), reads 72, distinct 72, spacing median 40 p90 61 max 154 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 11933:S (at most 1)
    CHECK ok 23-flash-rate: content 40,123-440,421: 3.0 s, flips 28 (9.3/s), changes 25 (8.3/s), reads 31, distinct 26, spacing median 96 p90 204 max 297 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,123-440,421: 3.0 s, flips 50 (16.7/s), changes 49 (16.3/s), reads 51, distinct 50, spacing median 51 p90 86 max 175 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 11933:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,123-440,421: 3.0 s, flips 45 (15.0/s), changes 43 (14.3/s), reads 46, distinct 44, spacing median 59 p90 95 max 156 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 11933:S (at most 1)
    CHECK ok 52-plugin: plugin-container 11933: alive (state S, cpu ticks 2548 to 2679)

### mochi / flash-app-drums — pass

    mochi card on http://192.168.1.245:8097/title/drum-machine: connected at +2 s, load done at +12 s, 70 content frames at +12 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect m
    WAIT ok 11-still m@900,450:60,300,260,430
    CHECK ok 12-flash-drawn: reported not drawn, as it should be: region 51,334-222,445: colours 1 hash a2e425f4 rows 111 uniform 111 light 334-444 blue none
    WAIT ok 20-differs m@900,450:60,300,260,430
    CHECK ok 21-sound-watched: sound at the output sink over the gesture: peak 7020 rms 850 frames 397312 hz 996 env 3312,3436,2841,2732,2273,2874,4129,4945,4501,3745,2990,3627,2523,1815,1694,1505,1171,837,611,372,268,185,160,92,92,56,31,25,19,12,11,8,7,8,7,6,7,8,7,1687,2031,3548,7020,5801,6262,5643, the speaker amp on, the media volume 23
    CHECK ok 22-flash-drawn: drawn: region 51,334-222,445: colours 104 hash 8b560440 rows 111 uniform 37 light 371-444 blue none

### mochi / flash-app-mp3 — pass

    mochi card on http://192.168.1.245:8097/title/mp3-player-multi: connected at +2 s, load done at +9 s, 4 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 9-rect m
    WAIT ok 10-still m
    CHECK ok 12-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    CHECK ok 15-sound-watched: sound at the output sink over the gesture: peak 1820 rms 200 frames 353280 hz 272 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,289,502,509,265,1131,1757,1746,1761,1203,1257,1066,1023,1537,1106,1155,1052,820,959,1820,1196,1694,1348,151,1127,1126,734, the speaker amp on, the media volume 23
    CHECK ok 19-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0

### mochi / flash-sound-background — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 12 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect sel:embed
    CHECK ok 13-audio: the movie's audio: open running audible
    CHECK ok 14-sound: sound at the output sink: peak 31144 rms 21986 frames 45056 hz 440 env 31134,31128,31144,31137,31134,31127, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-sound: sound at the output sink: peak 31138 rms 21984 frames 45056 hz 440 env 31137,31138,31131,31137,31132,31131, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-sound: sound at the output sink: peak 31139 rms 21985 frames 45056 hz 440 env 31139,31136,31136,31138,31134,31125, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mochi / flash-sound-close — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (417 417 ) are gone within 2 s; open now: none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### mochi / flash-sound-read — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    WAIT ok 18-launch: load done
    WAIT ok 19-rect sel:embed
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 22-quiet: no line FATAL SIGNAL for 11 s
    CHECK ok 29-plugin: plugin-container 32375: alive (state R, cpu ticks 428 to 479)
    SOUND sound: 10.0 s, peak 31144: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 0
    CHECK ok 24-sound-seconds-min: 10.008 s recorded, peak 31144 (at least 9.5)
    CHECK ok 25-sound-peak-min: peak 31144 (at least 500)
    CHECK ok 26-sound-dropouts: dropouts 0 in 10.008 s (at most 0)
    CHECK ok 27-sound-clicks: clicks 0 in 10.008 s (at most 0)
    CHECK ok 28-sound-cuts: cuts 0 in 10.008 s (at most 0)

### mochi / flash-sound — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31144 rms 21985 frames 45056 hz 440 env 31139,31130,31134,31128,31144,31139, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2955 rms 2056 frames 45056 hz 440 env 2939,2950,2955,2943,2938,2931, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mochi / flash-sync-app-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 7177: alive (state S, cpu ticks 395 to 407)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796120502324 1796120506759 1796120511055 1796120515467 1796120520041 1796120524012 1796120528656 1796120532998 1796120537085 1796120541729 | tap at 1796120501909 ms: the first sound 415 ms after it | tap at 1796120506403 ms: the first sound 356 ms after it | tap at 1796120510729 ms: the first sound 326 ms after it | tap at 1796120515126 ms: the first sound 341 ms after it | tap at 1796120519691 ms: the first sound 350 ms after it | tap at 1796120523689 ms: the first sound 323 ms after it | tap at 1796120528284 ms: the first sound 372 ms after it | tap at 1796120532614 ms: the first sound 384 ms after it | tap at 1796120536726 ms: the first sound 359 ms after it | tap at 1796120541430 ms: the first sound 299 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796120499263.3 ms by the reads' lowest (1796120499493.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 357 reads, 325 flips | 10 of 10 events paired: the sound 69.3 ms after its picture at the median, from -53.8 to 92.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796120499516.7, 12.1), (1796120499625.9, 3.4), (1796120554800.4, 9.6), (1796120555262.1, 15.4), (1796120555291.5, 21.6)] | without the sink's latency: from -53.8 to 92.4 | a tap's first changed picture 49.9 ms after it at the median, 209.7 at most | {"tap": 1796120501909.0, "picture_wait": 103.6, "sound_wait": 185.6, "offset": 82.0, "offset_mixed": 82.0} | {"tap": 1796120506403.0, "picture_wait": 57.0, "sound_wait": 127.8, "offset": 70.9, "offset_mixed": 70.9} | {"tap": 1796120510729.0, "pic
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -53.8 ms against its picture without the sink's latency (-53.8 with it), the median 69.3 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 92.4 ms after its picture, the median 69.3 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 49.9 ms after it at the median, 209.7 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 12439: alive (state S, cpu ticks 396 to 409)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796120627046 1796120631207 1796120635340 1796120639962 1796120644511 | tap at 1796120622815 ms: the first sound 4231 ms after it | tap at 1796120626893 ms: the first sound 153 ms after it | tap at 1796120631012 ms: the first sound 195 ms after it | tap at 1796120635187 ms: the first sound 153 ms after it | tap at 1796120639772 ms: the first sound 190 ms after it | tap at 1796120644358 ms: the first sound 153 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796120620229.3 ms by the reads' lowest (1796120620252.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 259 reads, 241 flips | 5 of 6 events paired: the sound 72.9 ms after its picture at the median, from 31.2 to 125.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796120623354.4, 3.4), (1796120654696.7, 8.2), (1796120655165.8, 13.6), (1796120655215.2, 16.7), (1796120655246.9, 22.0)] | without the sink's latency: from 31.2 to 125.4 | a tap's first changed picture 61.8 ms after it at the median, 273.9 at most | {"tap": 1796120622815.0, "picture_wait": 273.9, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796120626893.0, "picture_wait": 101.5, "sound_wait": 132.7, "offset": 31.2, "offset_mixed": 31.2} | {"tap": 1796120631012.0, "pictur
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 31.2 ms against its picture without the sink's latency (31.2 with it), the median 72.9 (at most 45 early)
    CHECK FAIL 34-av-sync-late-max: the latest sound 125.4 ms after its picture, the median 72.9 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 61.8 ms after it at the median, 273.9 at most (at most 250)

### mochi / flash-two-cards — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 9 content frames at +
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,119-440,417: 3.0 s, flips 68 (22.7/s), changes 68 (22.7/s), reads 69, distinct 69, spacing median 40 p90 69 max 116 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 16910:R (at most 1)
    CHECK ok 23-flash-rate: content 40,119-440,417: 3.0 s, flips 43 (14.3/s), changes 40 (13.3/s), reads 44, distinct 41, spacing median 61 p90 116 max 172 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,119-440,417: 3.0 s, flips 46 (15.3/s), changes 45 (15.0/s), reads 47, distinct 46, spacing median 50 p90 90 max 164 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 16910:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,119-440,417: 3.0 s, flips 51 (17.0/s), changes 51 (17.0/s), reads 52, distinct 52, spacing median 49 p90 89 max 182 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 16910:S (at most 1)
    CHECK ok 52-plugin: plugin-container 16910: alive (state S, cpu ticks 2987 to 3114)

### mojo / flash-app-drums — pass

    mojo card on http://192.168.1.245:8097/title/drum-machine: connected at +1 s, load done at +11 s, 68 content frames at +11 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 10-rect m
    WAIT ok 11-still m@900,450:60,300,260,430
    CHECK ok 12-flash-drawn: reported not drawn, as it should be: region 51,329-222,440: colours 1 hash a2e425f4 rows 111 uniform 111 light 329-439 blue none
    WAIT ok 20-differs m@900,450:60,300,260,430
    CHECK ok 21-sound-watched: sound at the output sink over the gesture: peak 7608 rms 977 frames 397312 hz 922 env 3117,2732,2164,2874,4129,4945,4779,3745,2990,3627,2523,1777,1815,1505,1176,837,622,366,372,185,160,130,92,56,32,26,19,12,12,8,7,8,7,6,7,8,7,1659,1687,3290,6352,7020,6262,7249,7608,5804, the speaker amp on, the media volume 23
    CHECK ok 22-flash-drawn: drawn: region 51,329-222,440: colours 70 hash c94d1e19 rows 111 uniform 37 light 366-439 blue none

### mojo / flash-app-mp3 — pass

    mojo card on http://192.168.1.245:8097/title/mp3-player-multi: connected at +1 s, load done at +12 s, 16 content frames at +12 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 9-rect m
    WAIT ok 10-still m
    CHECK ok 12-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    CHECK ok 15-sound-watched: sound at the output sink over the gesture: peak 1820 rms 197 frames 353280 hz 329 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,502,509,242,265,1131,1757,1761,1638,1203,1257,919,1154,1537,938,1155,820,718,959,1820,1196,1694,91,323,1127,173, the speaker amp on, the media volume 23
    CHECK ok 19-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0

### mojo / flash-sound-background — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 10 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect sel:embed
    CHECK ok 13-audio: the movie's audio: open running audible
    CHECK ok 14-sound: sound at the output sink: peak 31144 rms 21984 frames 45056 hz 440 env 31130,31134,31137,31144,31137,31131, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-sound: sound at the output sink: peak 31138 rms 21985 frames 45056 hz 440 env 31136,31137,31138,31131,31137,31130, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-sound: sound at the output sink: peak 31141 rms 21985 frames 45056 hz 440 env 31141,31136,31134,31138,31134,31123, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mojo / flash-sound-close — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (430 430 ) are gone within 2 s; open now:  
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### mojo / flash-sound-read — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 10 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    WAIT ok 18-launch: load done
    WAIT ok 19-rect sel:embed
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 22-quiet: no line FATAL SIGNAL for 11 s
    CHECK ok 29-plugin: plugin-container 5364: alive (state S, cpu ticks 444 to 492)
    SOUND sound: 10.0 s, peak 31144: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 0
    CHECK ok 24-sound-seconds-min: 10.008 s recorded, peak 31144 (at least 9.5)
    CHECK ok 25-sound-peak-min: peak 31144 (at least 500)
    CHECK ok 26-sound-dropouts: dropouts 0 in 10.008 s (at most 0)
    CHECK ok 27-sound-clicks: clicks 0 in 10.008 s (at most 0)
    CHECK ok 28-sound-cuts: cuts 0 in 10.008 s (at most 0)

### mojo / flash-sound — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 22 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31144 rms 21987 frames 45056 hz 440 env 31144,31139,31134,31135,31134,31134, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2951,2956,2939,2950,2955,2937, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mojo / flash-sync-app-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 12396: alive (state S, cpu ticks 409 to 423)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796121336602 1796121341200 1796121346053 1796121350674 1796121355411 1796121359938 1796121364327 1796121368808 1796121373151 1796121378004 | tap at 1796121336191 ms: the first sound 411 ms after it | tap at 1796121340864 ms: the first sound 336 ms after it | tap at 1796121345700 ms: the first sound 353 ms after it | tap at 1796121350362 ms: the first sound 312 ms after it | tap at 1796121355069 ms: the first sound 342 ms after it | tap at 1796121359578 ms: the first sound 360 ms after it | tap at 1796121363995 ms: the first sound 332 ms after it | tap at 1796121368472 ms: the first sound 336 ms after it | tap at 1796121372835 ms: the first sound 316 ms after it | tap at 1796121377636 ms: the first sound 368 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796121333164.9 ms by the reads' lowest (1796121333396.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 359 reads, 337 flips | 10 of 10 events paired: the sound 63.5 ms after its picture at the median, from 21.7 to 81.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796121333419.2, 78.7), (1796121333849.0, 25.8), (1796121333931.1, 15.2), (1796121342111.2, 3.3), (1796121388702.7, 8.5), (1796121389161.1, 12.9), (1796121389192.7, 21.3)] | without the sink's latency: from 21.7 to 81.0 | a tap's first changed picture 48.2 ms after it at the median, 147.3 at most | {"tap": 1796121336191.0, "picture_wait": 147.3, "sound_wait": 180.3, "offset": 33.0, "offset_mixed": 33.0} | {"tap": 1796121340864.0, "picture_wait": 40.5, "sound_wait": 106.8, "offset": 66.3, "offs
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 21.7 ms against its picture without the sink's latency (21.7 with it), the median 63.5 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 81.0 ms after its picture, the median 63.5 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 48.2 ms after it at the median, 147.3 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 17339: alive (state S, cpu ticks 388 to 401)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796121458424 1796121463234 1796121468621 1796121473034 1796121478141 | tap at 1796121453653 ms: the first sound 4771 ms after it | tap at 1796121458260 ms: the first sound 164 ms after it | tap at 1796121463085 ms: the first sound 149 ms after it | tap at 1796121468409 ms: the first sound 212 ms after it | tap at 1796121472871 ms: the first sound 163 ms after it | tap at 1796121477987 ms: the first sound 154 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796121450606.0 ms by the reads' lowest (1796121450632.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 263 reads, 244 flips | 5 of 6 events paired: the sound 67.3 ms after its picture at the median, from 42.7 to 84.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796121457996.4, 3.4), (1796121485537.7, 8.9), (1796121485567.4, 15.3), (1796121485646.6, 24.9)] | without the sink's latency: from 42.7 to 84.8 | a tap's first changed picture 79.3 ms after it at the median, 119.3 at most | {"tap": 1796121453653.0, "picture_wait": 119.3, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796121458260.0, "picture_wait": 65.3, "sound_wait": 141.0, "offset": 75.8, "offset_mixed": 75.8} | {"tap": 1796121463085.0, "picture_wait": 71.1, "sound_wait":
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 42.7 ms against its picture without the sink's latency (42.7 with it), the median 67.3 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 84.8 ms after its picture, the median 67.3 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 79.3 ms after it at the median, 119.3 at most (at most 250)

### mojo / flash-two-cards — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 6 content frames at +8
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,114-440,412: 3.0 s, flips 71 (23.7/s), changes 71 (23.7/s), reads 72, distinct 72, spacing median 40 p90 63 max 109 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 21670:R (at most 1)
    CHECK ok 23-flash-rate: content 40,114-440,412: 3.0 s, flips 38 (12.7/s), changes 34 (11.3/s), reads 41, distinct 35, spacing median 66 p90 134 max 221 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,114-440,412: 3.0 s, flips 47 (15.7/s), changes 45 (15.0/s), reads 48, distinct 46, spacing median 53 p90 122 max 169 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 21670:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,114-440,412: 3.0 s, flips 45 (15.0/s), changes 43 (14.3/s), reads 46, distinct 44, spacing median 58 p90 89 max 175 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 21670:S (at most 1)
    CHECK ok 52-plugin: plugin-container 21670: alive (state R, cpu ticks 3430 to 3562)

