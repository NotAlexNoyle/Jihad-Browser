# Finger suite report — 2026-12-01T02:46:54

Shells: enyo, mochi, mojo. Scripts: 10. 2634 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-app-drums | **pass** | 6 ok, 0 failed | CHECK ok 22-flash-drawn: drawn: region 51,338-222,449: colours 72 hash 244f02bb rows 111 uniform 37 light 375-448 blue none; frames: kept/enyo-flash-app-drums-players_.jpg | cavekit-flash.md R7 |
| enyo | flash-app-mp3 | **pass** | 5 ok, 0 failed | CHECK ok 19-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 | cavekit-flash.md R7 |
| enyo | flash-sound-background | **pass** | 7 ok, 0 failed | CHECK ok 20-sound: sound at the output sink: peak 31138 rms 21984 frames 45056 hz 440 env 31135,31137,31138,31131,31133,31137, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-flash.md R9 |
| enyo | flash-sound-close | **fail** | 9 ok, 2 failed | CHECK FAIL 14-audio: the movie's audio: open running, wanted closed / CHECK FAIL 23-audio: the movie's audio: open running, wanted closed; frames: kept/enyo-flash-sound-close-14-audio_.jpg, kept/enyo-flash-sound-close-23-audio_.jpg | cavekit-flash.md R9 |
| enyo | flash-sound-read | **pass** | 12 ok, 0 failed | CHECK ok 28-sound-cuts: cuts 0 in 10.008 s (at most 0) | cavekit-flash.md R14 |
| enyo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2007 frames 45056 hz 418 env 2938,2951,2933,2956,2950,2936, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 47.0 ms after it at the median, 103.7 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 66.7 ms after it at the median, 81.5 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-video-h264 | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 77.8 ms after its picture, the median 41.0 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-sync-video-spark | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -46.2 ms against its picture without the sink's latency (-46.2 with it), the median -0.9 (at most 45 early) | cavekit-flash.md R14 |
| mochi | flash-app-drums | **pass** | 6 ok, 0 failed | CHECK ok 22-flash-drawn: drawn: region 51,334-222,445: colours 104 hash 8b560440 rows 111 uniform 37 light 371-444 blue none; frames: kept/mochi-flash-app-drums-players_.jpg | cavekit-flash.md R7 |
| mochi | flash-app-mp3 | **pass** | 5 ok, 0 failed | CHECK ok 19-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 | cavekit-flash.md R7 |
| mochi | flash-sound-background | **pass** | 7 ok, 0 failed | CHECK ok 20-sound: sound at the output sink: peak 31141 rms 21985 frames 45056 hz 440 env 31133,31133,31137,31141,31139,31132, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-flash.md R9 |
| mochi | flash-sound-close | **fail** | 9 ok, 2 failed | CHECK FAIL 14-audio: the movie's audio: open running, wanted closed / CHECK FAIL 23-audio: the movie's audio: open running, wanted closed; frames: kept/mochi-flash-sound-close-14-audio_.jpg, kept/mochi-flash-sound-close-23-audio_.jpg | cavekit-flash.md R9 |
| mochi | flash-sound-read | **pass** | 12 ok, 0 failed | CHECK ok 28-sound-cuts: cuts 0 in 10.008 s (at most 0) | cavekit-flash.md R14 |
| mochi | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2957 rms 2057 frames 45056 hz 440 env 2950,2955,2943,2951,2957,2917, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mochi | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 47.8 ms after it at the median, 90.3 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 64.8 ms after it at the median, 249.1 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-video-h264 | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 92.4 ms after its picture, the median 28.6 (at most 125 late) | cavekit-flash.md R14 |
| mochi | flash-sync-video-spark | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -101.0 ms against its picture without the sink's latency (-101.0 with it), the median -5.6 (at most 45 early) | cavekit-flash.md R14 |
| mojo | flash-app-drums | **pass** | 6 ok, 0 failed | CHECK ok 22-flash-drawn: drawn: region 51,329-222,440: colours 70 hash c94d1e19 rows 111 uniform 37 light 366-439 blue none; frames: kept/mojo-flash-app-drums-players_.jpg | cavekit-flash.md R7 |
| mojo | flash-app-mp3 | **pass** | 5 ok, 0 failed | CHECK ok 19-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 | cavekit-flash.md R7 |
| mojo | flash-sound-background | **pass** | 7 ok, 0 failed | CHECK ok 20-sound: sound at the output sink: peak 31139 rms 21983 frames 45056 hz 440 env 31134,31135,31139,31134,31128,31128, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-flash.md R9 |
| mojo | flash-sound-close | **fail** | 9 ok, 2 failed | CHECK FAIL 14-audio: the movie's audio: open running, wanted closed / CHECK FAIL 23-audio: the movie's audio: open running, wanted closed; frames: kept/mojo-flash-sound-close-14-audio_.jpg, kept/mojo-flash-sound-close-23-audio_.jpg | cavekit-flash.md R9 |
| mojo | flash-sound-read | **pass** | 12 ok, 0 failed | CHECK ok 28-sound-cuts: cuts 0 in 10.008 s (at most 0) | cavekit-flash.md R14 |
| mojo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2057 frames 45056 hz 440 env 2956,2939,2950,2955,2943,2907, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mojo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 47.9 ms after it at the median, 179.5 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 62.4 ms after it at the median, 176.3 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-video-h264 | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -72.7 ms against its picture without the sink's latency (-72.7 with it), the median -11.9 (at most 45 early) | cavekit-flash.md R14 |
| mojo | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 1.9 ms after its picture, the median -5.1 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (143607/442648482) jihad (start) running, process 16735
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (143611/931285074) jihad-mochi (start) running, process 24833
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (143617/802367444) jihad-mojo (start) running, process 916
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

### enyo / flash-app-drums — pass

    enyo card on http://192.168.1.245:8097/title/drum-machine: connected at +2 s, load done at +10 s, 36 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 10-rect m
    WAIT ok 11-still m@900,450:60,300,260,430
    CHECK ok 12-flash-drawn: reported not drawn, as it should be: region 51,338-222,449: colours 1 hash a2e425f4 rows 111 uniform 111 light 338-448 blue none
    WAIT ok 20-differs m@900,450:60,300,260,430
    CHECK ok 21-sound-watched: sound at the output sink over the gesture: peak 9529 rms 1805 frames 397312 hz 1009 env 7361,7700,9238,9529,8169,7567,7881,6243,7646,5866,7352,2957,4639,4347,7869,5541,5979,7307,5629,6182,5963,7296,4921,3870,3856,2951,3312,3436,2841,2732,2273,2874,4129,4945,4501,3745,2990,3627,2523,1815,1694,1505,1171,837,611,286, the speaker amp on, the media volume 23
    CHECK ok 22-flash-drawn: drawn: region 51,338-222,449: colours 72 hash 244f02bb rows 111 uniform 37 light 375-448 blue none

### enyo / flash-app-mp3 — pass

    enyo card on http://192.168.1.245:8097/title/mp3-player-multi: connected at +2 s, load done at +9 s, 19 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 9-rect m
    WAIT ok 10-still m
    CHECK ok 12-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    CHECK ok 15-sound-watched: sound at the output sink over the gesture: peak 1820 rms 207 frames 353280 hz 387 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,502,509,265,1131,1757,1746,1761,1531,1197,1257,930,1537,1106,938,1155,820,605,959,1820,1528,1694,72,710,1127,1126,970,567, the speaker amp on, the media volume 23
    CHECK ok 19-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0

### enyo / flash-sound-background — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 19 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect sel:embed
    CHECK ok 13-audio: the movie's audio: open running audible
    CHECK ok 14-sound: sound at the output sink: peak 31139 rms 21984 frames 45056 hz 440 env 31133,31134,31135,31139,31134,31126, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-sound: sound at the output sink: peak 31136 rms 21986 frames 45056 hz 440 env 31135,31133,31136,31135,31136,31136, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-sound: sound at the output sink: peak 31138 rms 21984 frames 45056 hz 440 env 31135,31137,31138,31131,31133,31137, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### enyo / flash-sound-close — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK FAIL 14-audio: the movie's audio: open running, wanted closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (323 323 ) are gone within 2 s; open now:  
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK FAIL 23-audio: the movie's audio: open running, wanted closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### enyo / flash-sound-read — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    WAIT ok 18-launch: load done
    WAIT ok 19-rect sel:embed
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 22-quiet: no line FATAL SIGNAL for 11 s
    CHECK ok 29-plugin: plugin-container 25626: alive (state S, cpu ticks 411 to 463)
    SOUND sound: 10.0 s, peak 31144: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 0
    CHECK ok 24-sound-seconds-min: 10.008 s recorded, peak 31144 (at least 9.5)
    CHECK ok 25-sound-peak-min: peak 31144 (at least 500)
    CHECK ok 26-sound-dropouts: dropouts 0 in 10.008 s (at most 0)
    CHECK ok 27-sound-clicks: clicks 0 in 10.008 s (at most 0)
    CHECK ok 28-sound-cuts: cuts 0 in 10.008 s (at most 0)

### enyo / flash-sound — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 20 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31144 rms 21984 frames 45056 hz 440 env 31139,31134,31128,31144,31139,31128, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2007 frames 45056 hz 418 env 2938,2951,2933,2956,2950,2936, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### enyo / flash-sync-app-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +4 s, load done at +11 s, 9 content frames at +11 s; the GPU path, frames of
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 32759: alive (state S, cpu ticks 401 to 413)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796111711365 1796111715359 1796111719330 1796111723324 1796111727596 1796111731729 1796111736095 1796111740297 1796111744036 1796111747844 | tap at 1796111710940 ms: the first sound 425 ms after it | tap at 1796111715002 ms: the first sound 357 ms after it | tap at 1796111719008 ms: the first sound 322 ms after it | tap at 1796111722954 ms: the first sound 370 ms after it | tap at 1796111727296 ms: the first sound 300 ms after it | tap at 1796111731435 ms: the first sound 294 ms after it | tap at 1796111735714 ms: the first sound 381 ms after it | tap at 1796111739932 ms: the first sound 365 ms after it | tap at 1796111743723 ms: the first sound 313 ms after it | tap at 1796111747506 ms: the first sound 338 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796111708681.3 ms by the reads' lowest (1796111708915.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 367 reads, 339 flips | 10 of 10 events paired: the sound 59.7 ms after its picture at the median, from 2.5 to 100.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796111712410.6, 4.2), (1796111722690.3, 7.2), (1796111725691.7, 3.7), (1796111728240.8, 7.0), (1796111763561.2, 11.0), (1796111764680.9, 16.2), (1796111764712.3, 24.4)] | without the sink's latency: from 2.5 to 100.9 | a tap's first changed picture 47.0 ms after it at the median, 103.7 at most | {"tap": 1796111710940.0, "picture_wait": 103.7, "sound_wait": 191.7, "offset": 88.0, "offset_mixed": 88.0} | {"tap": 1796111715002.0, "picture_wait": 49.7, "sound_wait": 127.6, "offset": 77.9, "offset
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 2.5 ms against its picture without the sink's latency (2.5 with it), the median 59.7 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 100.9 ms after its picture, the median 59.7 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 47.0 ms after it at the median, 103.7 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 5561: alive (state S, cpu ticks 380 to 393)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796111834543 1796111838843 1796111843300 1796111847621 1796111851775 | tap at 1796111830223 ms: the first sound 4320 ms after it | tap at 1796111834390 ms: the first sound 153 ms after it | tap at 1796111838671 ms: the first sound 172 ms after it | tap at 1796111843139 ms: the first sound 161 ms after it | tap at 1796111847425 ms: the first sound 196 ms after it | tap at 1796111851598 ms: the first sound 177 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796111827875.8 ms by the reads' lowest (1796111827904.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 280 reads, 257 flips | 4 of 6 events paired: the sound 78.7 ms after its picture at the median, from 52.9 to 92.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796111840200.0, 3.0), (1796111862837.4, 14.6), (1796111862887.8, 19.5), (1796111862918.6, 27.1)] | without the sink's latency: from 52.9 to 92.9 | taps whose picture was not timed: 1 moving (the picture changed by itself just before), 0 unread | a tap's first changed picture 66.7 ms after it at the median, 81.5 at most | {"tap": 1796111830223.0, "picture_wait": 81.5, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796111834390.0, "picture_wait": 74.6, "sound_wait": 127.5, "o
    CHECK ok 32-av-sync-events-min: 4 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 52.9 ms against its picture without the sink's latency (52.9 with it), the median 78.7 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 92.9 ms after its picture, the median 78.7 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 66.7 ms after it at the median, 81.5 at most (at most 250)

### enyo / flash-sync-video-h264 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +10 s, 8 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 10054: alive (state S, cpu ticks 2619 to 2632)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1796111926708 1796111928088 1796111930375 1796111932004 1796111934711 1796111936213 1796111938588 1796111940296 1796111942875 1796111944377 1796111946796
    CHECK ok 22-sound-onsets-min: 11 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796111925517.7 ms by the reads' lowest (1796111925549.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 883 reads, 876 flips | 10 of 10 events paired: the sound 41.0 ms after its picture at the median, from -5.6 to 77.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796111925572.3, 3.7), (1796111929927.5, 8.8), (1796111931658.7, 5.1), (1796111953509.6, 11.8), (1796111953541.5, 20.5)] | without the sink's latency: from -5.6 to 77.8 | {"picture": 1796111928033.0, "sound": 1796111928060.7, "offset": 27.8, "offset_mixed": 27.8} | {"picture": 1796111930329.0, "sound": 1796111930348.9, "offset": 19.9, "offset_mixed": 19.9} | {"picture": 1796111931936.8, "sound": 1796111931976.4, "offset": 39.5, "offset_mixed": 39.5} | {"picture": 1796111934609.2, "sound": 1796
    CHECK ok 25-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -5.6 ms against its picture without the sink's latency (-5.6 with it), the median 41.0 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 77.8 ms after its picture, the median 41.0 (at most 125 late)

### enyo / flash-sync-video-spark — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +9 s, 6 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 14097: alive (state S, cpu ticks 800 to 813)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796112018773 1796112021602 1796112022981 1796112025268 1796112026898 1796112029605 1796112031106 1796112033481 1796112035190 1796112037768 1796112039270 1796112041690
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796112017463.5 ms by the reads' lowest (1796112017464.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 649 reads, 642 flips | 12 of 12 events paired: the sound -0.9 ms after its picture at the median, from -46.2 to 33.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796112018199.4, 3.8), (1796112045299.5, 11.5), (1796112045459.7, 16.2), (1796112045487.2, 20.5)] | without the sink's latency: from -46.2 to 33.2 | {"picture": 1796112018742.7, "sound": 1796112018775.9, "offset": 33.2, "offset_mixed": 33.2} | {"picture": 1796112021616.3, "sound": 1796112021602.6, "offset": -13.7, "offset_mixed": -13.7} | {"picture": 1796112022982.7, "sound": 1796112022981.8, "offset": -0.9, "offset_mixed": -0.9} | {"picture": 1796112025269.7, "sound": 1796112025271.0, "offse
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -46.2 ms against its picture without the sink's latency (-46.2 with it), the median -0.9 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 33.2 ms after its picture, the median -0.9 (at most 125 late)

### mochi / flash-app-drums — pass

    mochi card on http://192.168.1.245:8097/title/drum-machine: connected at +2 s, load done at +11 s, 76 content frames at +11 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect m
    WAIT ok 11-still m@900,450:60,300,260,430
    CHECK ok 12-flash-drawn: reported not drawn, as it should be: region 51,334-222,445: colours 1 hash a2e425f4 rows 111 uniform 111 light 334-444 blue none
    WAIT ok 20-differs m@900,450:60,300,260,430
    CHECK ok 21-sound-watched: sound at the output sink over the gesture: peak 8526 rms 1092 frames 397312 hz 829 env 3539,4129,4945,3864,3175,3061,3627,2523,1815,1694,1505,1171,801,570,372,185,154,160,92,69,41,28,19,14,12,8,7,8,7,6,7,7,8,7,1687,3226,4072,7020,5535,7249,7608,6851,8526,7053,4870,4402, the speaker amp on, the media volume 23
    CHECK ok 22-flash-drawn: drawn: region 51,334-222,445: colours 104 hash 8b560440 rows 111 uniform 37 light 371-444 blue none

### mochi / flash-app-mp3 — pass

    mochi card on http://192.168.1.245:8097/title/mp3-player-multi: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 9-rect m
    WAIT ok 10-still m
    CHECK ok 12-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    CHECK ok 15-sound-watched: sound at the output sink over the gesture: peak 1820 rms 205 frames 353280 hz 399 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,289,502,509,265,1131,1757,1746,1761,1203,1257,919,1023,1537,1106,1155,1052,820,959,1820,1196,1694,601,151,1127,1126,1068,688, the speaker amp on, the media volume 23
    CHECK ok 19-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0

### mochi / flash-sound-background — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect sel:embed
    CHECK ok 13-audio: the movie's audio: open running audible
    CHECK ok 14-sound: sound at the output sink: peak 31144 rms 21985 frames 45056 hz 440 env 31139,31130,31134,31128,31144,31128, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-sound: sound at the output sink: peak 31138 rms 21984 frames 45056 hz 440 env 31132,31136,31136,31137,31138,31128, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-sound: sound at the output sink: peak 31141 rms 21985 frames 45056 hz 440 env 31133,31133,31137,31141,31139,31132, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mochi / flash-sound-close — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK FAIL 14-audio: the movie's audio: open running, wanted closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (337 337 ) are gone within 2 s; open now:  
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK FAIL 23-audio: the movie's audio: open running, wanted closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### mochi / flash-sound-read — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    WAIT ok 18-launch: load done
    WAIT ok 19-rect sel:embed
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 22-quiet: no line FATAL SIGNAL for 11 s
    CHECK ok 29-plugin: plugin-container 1394: alive (state S, cpu ticks 423 to 474)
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
    CHECK ok 12-sound: sound at the output sink: peak 31144 rms 21984 frames 45056 hz 440 env 31135,31139,31131,31134,31144,31131, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2957 rms 2057 frames 45056 hz 440 env 2950,2955,2943,2951,2957,2917, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mochi / flash-sync-app-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 8566: alive (state S, cpu ticks 432 to 449)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796112581888 1796112586323 1796112590526 1796112595216 1796112599721 1796112604156 1796112608382 1796112613049 1796112617531 1796112621803 | tap at 1796112581549 ms: the first sound 339 ms after it | tap at 1796112586005 ms: the first sound 318 ms after it | tap at 1796112590207 ms: the first sound 319 ms after it | tap at 1796112594855 ms: the first sound 361 ms after it | tap at 1796112599398 ms: the first sound 323 ms after it | tap at 1796112603785 ms: the first sound 371 ms after it | tap at 1796112608035 ms: the first sound 347 ms after it | tap at 1796112612721 ms: the first sound 328 ms after it | tap at 1796112617195 ms: the first sound 336 ms after it | tap at 1796112621452 ms: the first sound 351 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796112578837.2 ms by the reads' lowest (1796112579072.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 352 reads, 327 flips | 10 of 10 events paired: the sound 51.5 ms after its picture at the median, from 14.0 to 97.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796112579095.6, 82.7), (1796112579146.9, 13.8), (1796112579224.7, 5.3), (1796112634374.7, 10.7), (1796112634674.4, 14.9), (1796112634869.6, 25.8)] | without the sink's latency: from 14.0 to 97.1 | a tap's first changed picture 47.8 ms after it at the median, 90.3 at most | {"tap": 1796112581549.0, "picture_wait": 90.3, "sound_wait": 104.3, "offset": 14.0, "offset_mixed": 14.0} | {"tap": 1796112586005.0, "picture_wait": 43.2, "sound_wait": 86.3, "offset": 43.0, "offset_mixed": 43.0} | {"tap": 
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 14.0 ms against its picture without the sink's latency (14.0 with it), the median 51.5 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 97.1 ms after its picture, the median 51.5 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 47.8 ms after it at the median, 90.3 at most (at most 250)

### mochi / flash-sync-app-piano — pass

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 5 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 13723: alive (state S, cpu ticks 390 to 404)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796112709447 1796112713654 1796112718181 1796112722896 1796112727306 | tap at 1796112705059 ms: the first sound 4388 ms after it | tap at 1796112709270 ms: the first sound 177 ms after it | tap at 1796112713513 ms: the first sound 141 ms after it | tap at 1796112717986 ms: the first sound 195 ms after it | tap at 1796112722763 ms: the first sound 133 ms after it | tap at 1796112727123 ms: the first sound 183 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796112702249.1 ms by the reads' lowest (1796112702275.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 261 reads, 241 flips | 4 of 6 events paired: the sound 77.8 ms after its picture at the median, from 49.8 to 115.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796112704881.1, 3.9), (1796112737210.9, 15.7), (1796112737238.6, 20.1), (1796112737289.5, 24.6)] | without the sink's latency: from 49.8 to 115.6 | taps whose picture was not timed: 1 moving (the picture changed by itself just before), 0 unread | a tap's first changed picture 64.8 ms after it at the median, 249.1 at most | {"tap": 1796112705059.0, "picture_wait": 249.1, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796112709270.0, "picture_wait": 102.0, "sound_wait": 151.
    CHECK ok 32-av-sync-events-min: 4 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 49.8 ms against its picture without the sink's latency (49.8 with it), the median 77.8 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 115.6 ms after its picture, the median 77.8 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 64.8 ms after it at the median, 249.1 at most (at most 250)

### mochi / flash-sync-video-h264 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 8 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 18203: alive (state S, cpu ticks 2471 to 2484)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796112797361 1796112798741 1796112801570 1796112802949 1796112805237 1796112806866 1796112809573 1796112811074 1796112813449 1796112815158 1796112817736 1796112819238 1796112821658
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796112797094.8 ms by the reads' lowest (1796112797118.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 975 reads, 967 flips | 11 of 11 events paired: the sound 28.6 ms after its picture at the median, from 8.2 to 92.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796112797202.2, 4.2), (1796112810214.0, 7.7), (1796112822514.2, 4.3), (1796112825059.3, 7.6), (1796112825089.8, 15.0), (1796112825120.4, 22.3)] | without the sink's latency: from 8.2 to 92.4 | {"picture": 1796112801542.6, "sound": 1796112801551.5, "offset": 9.0, "offset_mixed": 9.0} | {"picture": 1796112802871.6, "sound": 1796112802932.0, "offset": 60.4, "offset_mixed": 60.4} | {"picture": 1796112805191.5, "sound": 1796112805219.4, "offset": 27.9, "offset_mixed": 27.9} | {"picture": 1796112806
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound 8.2 ms against its picture without the sink's latency (8.2 with it), the median 28.6 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 92.4 ms after its picture, the median 28.6 (at most 125 late)

### mochi / flash-sync-video-spark — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +8 s, 7 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 22011: alive (state S, cpu ticks 766 to 780)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796112885185 1796112886565 1796112889394 1796112890773 1796112893061 1796112894690 1796112897397 1796112898898 1796112901273 1796112902982 1796112905560 1796112907062 1796112909482
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796112885108.5 ms by the reads' lowest (1796112885108.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 633 reads, 627 flips | 11 of 11 events paired: the sound -5.6 ms after its picture at the median, from -101.0 to 29.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796112888832.5, 4.3), (1796112912778.7, 9.2), (1796112913128.8, 17.1)] | without the sink's latency: from -101.0 to 29.3 | {"picture": 1796112886538.0, "sound": 1796112886567.3, "offset": 29.3, "offset_mixed": 29.3} | {"picture": 1796112889432.9, "sound": 1796112889397.5, "offset": -35.3, "offset_mixed": -35.3} | {"picture": 1796112890786.0, "sound": 1796112890776.8, "offset": -9.2, "offset_mixed": -9.2} | {"picture": 1796112893165.2, "sound": 1796112893064.2, "offset": -101.0, "offset_mixe
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -101.0 ms against its picture without the sink's latency (-101.0 with it), the median -5.6 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 29.3 ms after its picture, the median -5.6 (at most 125 late)

### mojo / flash-app-drums — pass

    mojo card on http://192.168.1.245:8097/title/drum-machine: connected at +1 s, load done at +9 s, 24 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 10-rect m
    WAIT ok 11-still m@900,450:60,300,260,430
    CHECK ok 12-flash-drawn: reported not drawn, as it should be: region 51,329-222,440: colours 1 hash a2e425f4 rows 111 uniform 111 light 329-439 blue none
    WAIT ok 20-differs m@900,450:60,300,260,430
    CHECK ok 21-sound-watched: sound at the output sink over the gesture: peak 7608 rms 994 frames 397312 hz 913 env 2841,2419,2410,3307,4129,4945,3864,3745,2990,3627,2523,1815,1694,1505,1171,801,570,372,185,154,160,92,69,50,28,19,17,12,8,8,8,7,6,6,7,8,7,1687,2919,3799,7020,5535,7249,6881,7608,4760, the speaker amp on, the media volume 23
    CHECK ok 22-flash-drawn: drawn: region 51,329-222,440: colours 70 hash c94d1e19 rows 111 uniform 37 light 366-439 blue none

### mojo / flash-app-mp3 — pass

    mojo card on http://192.168.1.245:8097/title/mp3-player-multi: connected at +1 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 9-rect m
    WAIT ok 10-still m
    CHECK ok 12-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    CHECK ok 15-sound-watched: sound at the output sink over the gesture: peak 1820 rms 191 frames 353280 hz 477 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,289,502,509,265,1131,1757,1746,1761,1203,1257,919,1023,1537,1011,1155,751,820,959,1820,1196,1694,224,151,47, the speaker amp on, the media volume 23
    CHECK ok 19-sound-watched: no sound at the output sink over the gesture: peak 0 rms 0 frames 133120 hz 0 env 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0

### mojo / flash-sound-background — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 17 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect sel:embed
    CHECK ok 13-audio: the movie's audio: open running audible
    CHECK ok 14-sound: sound at the output sink: peak 31139 rms 21985 frames 45056 hz 440 env 31139,31134,31135,31133,31134,31125, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-sound: sound at the output sink: peak 31141 rms 21985 frames 45056 hz 440 env 31137,31141,31139,31136,31138,31131, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-sound: sound at the output sink: peak 31139 rms 21983 frames 45056 hz 440 env 31134,31135,31139,31134,31128,31128, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mojo / flash-sound-close — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK FAIL 14-audio: the movie's audio: open running, wanted closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (351 351 ) are gone within 2 s; open now:  
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK FAIL 23-audio: the movie's audio: open running, wanted closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### mojo / flash-sound-read — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 18 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    WAIT ok 18-launch: load done
    WAIT ok 19-rect sel:embed
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 22-quiet: no line FATAL SIGNAL for 11 s
    CHECK ok 29-plugin: plugin-container 10318: alive (state S, cpu ticks 458 to 508)
    SOUND sound: 10.0 s, peak 31144: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 0
    CHECK ok 24-sound-seconds-min: 10.008 s recorded, peak 31144 (at least 9.5)
    CHECK ok 25-sound-peak-min: peak 31144 (at least 500)
    CHECK ok 26-sound-dropouts: dropouts 0 in 10.008 s (at most 0)
    CHECK ok 27-sound-clicks: clicks 0 in 10.008 s (at most 0)
    CHECK ok 28-sound-cuts: cuts 0 in 10.008 s (at most 0)

### mojo / flash-sound — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31144 rms 21987 frames 45056 hz 440 env 31144,31139,31134,31135,31133,31134, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2057 frames 45056 hz 440 env 2956,2939,2950,2955,2943,2907, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mojo / flash-sync-app-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 17126: alive (state S, cpu ticks 398 to 411)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796113465878 1796113470313 1796113475119 1796113480181 1796113485336 1796113490421 1796113495344 1796113500127 1796113504841 1796113509787 | tap at 1796113465508 ms: the first sound 370 ms after it | tap at 1796113469981 ms: the first sound 332 ms after it | tap at 1796113474766 ms: the first sound 353 ms after it | tap at 1796113479823 ms: the first sound 358 ms after it | tap at 1796113485006 ms: the first sound 330 ms after it | tap at 1796113490110 ms: the first sound 311 ms after it | tap at 1796113494994 ms: the first sound 350 ms after it | tap at 1796113499775 ms: the first sound 352 ms after it | tap at 1796113504519 ms: the first sound 322 ms after it | tap at 1796113509442 ms: the first sound 345 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796113462610.5 ms by the reads' lowest (1796113462844.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 360 reads, 327 flips | 10 of 10 events paired: the sound 60.5 ms after its picture at the median, from -43.2 to 73.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796113462867.4, 88.4), (1796113463108.5, 16.4), (1796113463140.9, 10.6), (1796113463461.1, 3.8), (1796113476464.5, 7.0), (1796113476950.1, 3.9), (1796113518118.5, 10.1), (1796113518608.1, 14.3)] | without the sink's latency: from -43.2 to 73.1 | a tap's first changed picture 47.9 ms after it at the median, 179.5 at most | {"tap": 1796113465508.0, "picture_wait": 179.5, "sound_wait": 136.3, "offset": -43.2, "offset_mixed": -43.2} | {"tap": 1796113469981.0, "picture_wait": 42.2, "sound_wait": 
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -43.2 ms against its picture without the sink's latency (-43.2 with it), the median 60.5 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 73.1 ms after its picture, the median 60.5 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 47.9 ms after it at the median, 179.5 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 22163: alive (state S, cpu ticks 408 to 422)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796113594817 1796113599768 1796113604829 1796113609846 1796113615185 | tap at 1796113589702 ms: the first sound 5115 ms after it | tap at 1796113594632 ms: the first sound 185 ms after it | tap at 1796113599636 ms: the first sound 132 ms after it | tap at 1796113604642 ms: the first sound 187 ms after it | tap at 1796113609671 ms: the first sound 175 ms after it | tap at 1796113614977 ms: the first sound 208 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796113586601.9 ms by the reads' lowest (1796113586626.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 260 reads, 239 flips | 5 of 6 events paired: the sound 98.1 ms after its picture at the median, from 47.4 to 109.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796113594488.1, 3.0), (1796113621559.4, 11.5), (1796113621589.7, 15.2), (1796113621640.0, 22.3)] | without the sink's latency: from 47.4 to 109.7 | a tap's first changed picture 62.4 ms after it at the median, 176.3 at most | {"tap": 1796113589702.0, "picture_wait": 176.3, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796113594632.0, "picture_wait": 64.0, "sound_wait": 162.0, "offset": 98.1, "offset_mixed": 98.1} | {"tap": 1796113599636.0, "picture_wait": 60.8, "sound_wai
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 47.4 ms against its picture without the sink's latency (47.4 with it), the median 98.1 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 109.7 ms after its picture, the median 98.1 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 62.4 ms after it at the median, 176.3 at most (at most 250)

### mojo / flash-sync-video-h264 — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 8 content frame
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 26747: alive (state S, cpu ticks 2595 to 2611)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796113680691 1796113683520 1796113684899 1796113687187 1796113688816 1796113691523 1796113693024 1796113695399 1796113697108 1796113699686 1796113701189 1796113703608
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796113680167.8 ms by the reads' lowest (1796113680169.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 904 reads, 897 flips | 10 of 10 events paired: the sound -11.9 ms after its picture at the median, from -72.7 to 45.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796113680901.1, 3.7), (1796113686294.0, 7.0), (1796113686404.8, 3.8), (1796113708001.0, 11.2), (1796113708162.7, 14.9)] | without the sink's latency: from -72.7 to 45.1 | {"picture": 1796113683542.0, "sound": 1796113683523.9, "offset": -18.1, "offset_mixed": -18.1} | {"picture": 1796113684888.5, "sound": 1796113684901.9, "offset": 13.4, "offset_mixed": 13.4} | {"picture": 1796113687150.7, "sound": 1796113687189.3, "offset": 38.6, "offset_mixed": 38.6} | {"picture": 1796113688849.5, "sound":
    CHECK ok 25-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -72.7 ms against its picture without the sink's latency (-72.7 with it), the median -11.9 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 45.1 ms after its picture, the median -11.9 (at most 125 late)

### mojo / flash-sync-video-spark — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +7 s, 6 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 30618: alive (state S, cpu ticks 777 to 790)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796113775664 1796113778493 1796113779873 1796113782160 1796113783789 1796113786496 1796113787997 1796113790372 1796113792081 1796113794660 1796113796162 1796113798581
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796113774977.6 ms by the reads' lowest (1796113775011.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 610 reads, 603 flips | 11 of 11 events paired: the sound -5.1 ms after its picture at the median, from -36.3 to 1.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796113776468.5, 3.2), (1796113789639.7, 6.8), (1796113798352.6, 3.8), (1796113802920.1, 8.9), (1796113802947.7, 13.0), (1796113803002.9, 22.0)] | without the sink's latency: from -36.3 to 1.9 | {"picture": 1796113778468.2, "sound": 1796113778461.7, "offset": -6.5, "offset_mixed": -6.5} | {"picture": 1796113779871.5, "sound": 1796113779841.0, "offset": -30.5, "offset_mixed": -30.5} | {"picture": 1796113782130.9, "sound": 1796113782128.3, "offset": -2.6, "offset_mixed": -2.6} | {"picture": 1796
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -36.3 ms against its picture without the sink's latency (-36.3 with it), the median -5.1 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 1.9 ms after its picture, the median -5.1 (at most 125 late)

