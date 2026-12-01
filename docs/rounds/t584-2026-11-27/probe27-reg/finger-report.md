# Finger suite report — 2026-12-01T13:40:28

Shells: enyo, mochi, mojo. Scripts: 8. 2365 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| enyo | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 30227: alive (state S, cpu ticks 255 to 282) | cavekit-flash.md R3 |
| enyo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,282: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 66 p90 108 max 179 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| enyo | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| enyo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2057 frames 45056 hz 440 env 2938,2956,2950,2945,2955,2909, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| enyo | flash-sync-app-keys | **fail** | 9 ok, 2 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -63.7 ms against its picture without the sink's latency (-63.7 with it), the median 58.7 (at most 45 early) / CHECK FAIL 44-av-sync-late-max: the latest sound 217.4 ms after its picture, the median 58.7 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 63.4 ms after it at the median, 89.8 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 22064: alive (state S, cpu ticks 2639 to 2761); frames: kept/enyo-flash-two-cards-second_.jpg, kept/enyo-flash-two-cards-cardview_-screen.jpg, kept/enyo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mochi | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| mochi | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 30909: alive (state S, cpu ticks 279 to 308) | cavekit-flash.md R3 |
| mochi | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,280: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 67 p90 114 max 164 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mochi | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| mochi | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2951,2956,2939,2950,2955,2919, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mochi | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 54.0 ms after it at the median, 126.1 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 67.9 ms after it at the median, 285.5 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 22615: alive (state S, cpu ticks 2679 to 2806); frames: kept/mochi-flash-two-cards-second_.jpg, kept/mochi-flash-two-cards-cardview_-screen.jpg, kept/mochi-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mojo | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| mojo | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 31633: alive (state S, cpu ticks 288 to 315) | cavekit-flash.md R3 |
| mojo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,273: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 66 p90 144 max 218 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mojo | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| mojo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2057 frames 45056 hz 440 env 2956,2950,2945,2955,2938,2931, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mojo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 48.4 ms after it at the median, 155.6 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **fail** | 9 ok, 2 failed | CHECK FAIL 33-av-sync-early-max: the earliest sound -166.9 ms against its picture without the sink's latency (-166.9 with it), the median 60.7 (at most 45 early) / CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 71.8 ms after it at the median, 380.0 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 23070: alive (state S, cpu ticks 3276 to 3405); frames: kept/mojo-flash-two-cards-second_.jpg, kept/mojo-flash-two-cards-cardview_-screen.jpg, kept/mojo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (182532/230131313) jihad (start) running, process 25714
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (182542/925784347) jihad-mochi (start) running, process 26173
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (182557/423865678) jihad-mojo (start) running, process 26599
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

### enyo / flash-background-card — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s, 7 content frames at +8
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,123-440,421: 3.0 s, flips 62 (20.7/s), changes 62 (20.7/s), reads 63, distinct 63, spacing median 42 p90 91 max 186 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,123-440,421: 2.0 s, flips 50 (25.0/s), changes 50 (25.0/s), reads 51, distinct 51, spacing median 38 p90 63 max 96 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### enyo / flash-lane-beside — pass

    enyo card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +2 s, load done at +9 s, 15 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 15]
    CHECK ok 14-flash-rate: content 40,123-440,421: 3.0 s, flips 57 (19.0/s), changes 31 (10.3/s), reads 58, distinct 32, spacing median 51 p90 85 max 107 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,463-340,611: 3.0 s, flips 57 (19.0/s), changes 57 (19.0/s), reads 58, distinct 53, spacing median 54 p90 83 max 107 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,643-340,791: 3.0 s, flips 57 (19.0/s), changes 13 (4.3/s), reads 58, distinct 4, spacing median 53 p90 81 max 109 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,123-440,421: 3.0 s, flips 57 (19.0/s), changes 35 (11.7/s), reads 58, distinct 36, spacing median 52 p90 86 max 98 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 30227: alive (state S, cpu ticks 255 to 282)

### enyo / flash-lane — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +9 s, 15 content frames at +9 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,123-440,421: 3.0 s, flips 46 (15.3/s), changes 43 (14.3/s), reads 47, distinct 44, spacing median 67 p90 108 max 169 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,123-440,421: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 67 p90 83 max 165 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,123-440,421: 3.0 s, flips 48 (16.0/s), changes 44 (14.7/s), reads 49, distinct 45, spacing median 55 p90 98 max 150 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 140
    CHECK ok 16-flash-rate: content 40,1-440,282: 3.0 s, flips 48 (16.0/s), changes 27 (9.0/s), reads 49, distinct 28, spacing median 68 p90 98 max 105 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,282: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 66 p90 108 max 179 ms (wanted 0..4/s)

### enyo / flash-sound-close — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +3 s, load done at +9 s, 17 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (646 646 ) are gone within 2 s; open now: none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### enyo / flash-sound — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +10 s, 18 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31144 rms 21986 frames 45056 hz 440 env 31144,31137,31134,31135,31134,31126, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2057 frames 45056 hz 440 env 2938,2956,2950,2945,2955,2909, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### enyo / flash-sync-app-keys — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +8 s, 13 content frames at +8 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 12720: alive (state S, cpu ticks 430 to 444)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796150861589 1796150865235 1796150868881 1796150872851 1796150876706 1796150880607 1796150884531 1796150888455 1796150892263 1796150895932 | tap at 1796150861039 ms: the first sound 550 ms after it | tap at 1796150864900 ms: the first sound 335 ms after it | tap at 1796150868516 ms: the first sound 365 ms after it | tap at 1796150872521 ms: the first sound 330 ms after it | tap at 1796150876360 ms: the first sound 346 ms after it | tap at 1796150880272 ms: the first sound 335 ms after it | tap at 1796150884188 ms: the first sound 343 ms after it | tap at 1796150888095 ms: the first sound 360 ms after it | tap at 1796150891905 ms: the first sound 358 ms after it | tap at 1796150895607 ms: the first sound 325 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796150859138.0 ms by the reads' lowest (1796150859384.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 362 reads, 343 flips | 10 of 10 events paired: the sound 58.7 ms after its picture at the median, from -63.7 to 217.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796150861892.5, 8.2), (1796150866512.4, 12.0), (1796150914681.4, 16.4), (1796150914982.3, 21.1), (1796150915172.1, 27.6)] | without the sink's latency: from -63.7 to 217.4 | a tap's first changed picture 47.8 ms after it at the median, 185.4 at most | {"tap": 1796150861039.0, "picture_wait": 87.1, "sound_wait": 304.5, "offset": 217.4, "offset_mixed": 217.4} | {"tap": 1796150864900.0, "picture_wait": 60.9, "sound_wait": 98.0, "offset": 37.1, "offset_mixed": 37.1} | {"tap": 1796150868516.0, "
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -63.7 ms against its picture without the sink's latency (-63.7 with it), the median 58.7 (at most 45 early)
    CHECK FAIL 44-av-sync-late-max: the latest sound 217.4 ms after its picture, the median 58.7 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 47.8 ms after it at the median, 185.4 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 17807: alive (state S, cpu ticks 395 to 406)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796150984469 1796150988444 1796150992530 1796150996595 1796151000355 | tap at 1796150979837 ms: the first sound 4632 ms after it | tap at 1796150984301 ms: the first sound 168 ms after it | tap at 1796150988259 ms: the first sound 185 ms after it | tap at 1796150992329 ms: the first sound 201 ms after it | tap at 1796150996434 ms: the first sound 161 ms after it | tap at 1796151000194 ms: the first sound 161 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796150977774.3 ms by the reads' lowest (1796150977804.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 283 reads, 267 flips | 5 of 6 events paired: the sound 81.1 ms after its picture at the median, from 71.6 to 98.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796150985985.3, 3.6), (1796151012406.5, 11.3), (1796151012736.2, 15.9), (1796151012786.3, 19.5), (1796151012817.8, 27.8)] | without the sink's latency: from 71.6 to 98.9 | a tap's first changed picture 63.4 ms after it at the median, 89.8 at most | {"tap": 1796150979837.0, "picture_wait": 89.8, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796150984301.0, "picture_wait": 68.6, "sound_wait": 140.2, "offset": 71.6, "offset_mixed": 71.6} | {"tap": 1796150988259.0, "picture_wa
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 71.6 ms against its picture without the sink's latency (71.6 with it), the median 81.1 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 98.9 ms after its picture, the median 81.1 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 63.4 ms after it at the median, 89.8 at most (at most 250)

### enyo / flash-two-cards — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 5 content frames at +8
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,123-440,421: 3.0 s, flips 60 (20.0/s), changes 60 (20.0/s), reads 61, distinct 61, spacing median 41 p90 98 max 186 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 22064:S (at most 1)
    CHECK ok 23-flash-rate: content 40,123-440,421: 3.0 s, flips 17 (5.7/s), changes 13 (4.3/s), reads 24, distinct 14, spacing median 120 p90 440 max 548 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,123-440,421: 3.0 s, flips 19 (6.3/s), changes 18 (6.0/s), reads 27, distinct 19, spacing median 105 p90 242 max 413 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 22064:R (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,123-440,421: 3.0 s, flips 40 (13.3/s), changes 38 (12.7/s), reads 41, distinct 39, spacing median 63 p90 122 max 165 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 22064:S (at most 1)
    CHECK ok 52-plugin: plugin-container 22064: alive (state S, cpu ticks 2639 to 2761)

### mochi / flash-background-card — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +10 s, 9 content frames at 
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,119-440,417: 3.0 s, flips 65 (21.7/s), changes 65 (21.7/s), reads 66, distinct 66, spacing median 42 p90 81 max 162 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,119-440,417: 2.0 s, flips 49 (24.5/s), changes 49 (24.5/s), reads 50, distinct 50, spacing median 39 p90 59 max 105 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### mochi / flash-lane-beside — pass

    mochi card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +1 s, load done at +8 s, 15 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 22]
    CHECK ok 14-flash-rate: content 40,119-440,417: 3.0 s, flips 54 (18.0/s), changes 33 (11.0/s), reads 55, distinct 34, spacing median 50 p90 92 max 114 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,459-340,607: 3.0 s, flips 57 (19.0/s), changes 56 (18.7/s), reads 58, distinct 55, spacing median 51 p90 87 max 101 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,639-340,787: 3.0 s, flips 56 (18.7/s), changes 11 (3.7/s), reads 57, distinct 4, spacing median 53 p90 85 max 121 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,119-440,417: 3.0 s, flips 56 (18.7/s), changes 37 (12.3/s), reads 57, distinct 38, spacing median 54 p90 87 max 97 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 30909: alive (state S, cpu ticks 279 to 308)

### mochi / flash-lane — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off 
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,119-440,417: 3.0 s, flips 45 (15.0/s), changes 38 (12.7/s), reads 46, distinct 39, spacing median 66 p90 112 max 164 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,119-440,417: 3.0 s, flips 44 (14.7/s), changes 0 (0.0/s), reads 45, distinct 1, spacing median 65 p90 99 max 135 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,119-440,417: 3.0 s, flips 48 (16.0/s), changes 45 (15.0/s), reads 49, distinct 46, spacing median 67 p90 94 max 118 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 138
    CHECK ok 16-flash-rate: content 40,1-440,280: 3.0 s, flips 48 (16.0/s), changes 27 (9.0/s), reads 49, distinct 28, spacing median 67 p90 89 max 103 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,280: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 67 p90 114 max 164 ms (wanted 0..4/s)

### mochi / flash-sound-close — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (655 655 ) are gone within 2 s; open now: none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### mochi / flash-sound — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 10 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31144 rms 21985 frames 45056 hz 440 env 31134,31137,31144,31137,31134,31135, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2951,2956,2939,2950,2955,2919, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mochi / flash-sync-app-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 13457: alive (state S, cpu ticks 427 to 440)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796151634360 1796151638540 1796151642789 1796151646969 1796151650986 1796151655374 1796151659670 1796151664012 1796151668076 1796151672116 | tap at 1796151634004 ms: the first sound 356 ms after it | tap at 1796151638170 ms: the first sound 370 ms after it | tap at 1796151642446 ms: the first sound 343 ms after it | tap at 1796151646628 ms: the first sound 341 ms after it | tap at 1796151650637 ms: the first sound 349 ms after it | tap at 1796151655029 ms: the first sound 345 ms after it | tap at 1796151659294 ms: the first sound 376 ms after it | tap at 1796151663671 ms: the first sound 341 ms after it | tap at 1796151667730 ms: the first sound 346 ms after it | tap at 1796151671794 ms: the first sound 322 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796151631413.4 ms by the reads' lowest (1796151631653.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 358 reads, 326 flips | 10 of 10 events paired: the sound 58.1 ms after its picture at the median, from -7.4 to 67.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796151634973.7, 3.5), (1796151645912.0, 7.5), (1796151648427.5, 3.7), (1796151669646.7, 7.7), (1796151687411.8, 15.1), (1796151687442.0, 22.1)] | without the sink's latency: from -7.4 to 67.6 | a tap's first changed picture 54.0 ms after it at the median, 126.1 at most | {"tap": 1796151634004.0, "picture_wait": 126.1, "sound_wait": 118.7, "offset": -7.4, "offset_mixed": -7.4} | {"tap": 1796151638170.0, "picture_wait": 75.6, "sound_wait": 133.4, "offset": 57.8, "offset_mixed": 57.8} | {"tap": 
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -7.4 ms against its picture without the sink's latency (-7.4 with it), the median 58.1 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 67.6 ms after its picture, the median 58.1 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 54.0 ms after it at the median, 126.1 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 18389: alive (state S, cpu ticks 394 to 408)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796151759445 1796151763582 1796151767761 1796151772430 1796151776910 | tap at 1796151754908 ms: the first sound 4537 ms after it | tap at 1796151759254 ms: the first sound 191 ms after it | tap at 1796151763405 ms: the first sound 177 ms after it | tap at 1796151767575 ms: the first sound 186 ms after it | tap at 1796151772263 ms: the first sound 167 ms after it | tap at 1796151776730 ms: the first sound 180 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796151752572.3 ms by the reads' lowest (1796151752593.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 261 reads, 241 flips | 5 of 6 events paired: the sound 89.0 ms after its picture at the median, from 83.7 to 103.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796151765628.4, 3.6), (1796151787366.2, 10.5), (1796151787397.8, 17.6), (1796151787586.4, 21.6), (1796151787618.5, 30.5)] | without the sink's latency: from 83.7 to 103.9 | a tap's first changed picture 67.9 ms after it at the median, 285.5 at most | {"tap": 1796151754908.0, "picture_wait": 285.5, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796151759254.0, "picture_wait": 67.7, "sound_wait": 171.6, "offset": 103.9, "offset_mixed": 103.9} | {"tap": 1796151763405.0, "pict
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 83.7 ms against its picture without the sink's latency (83.7 with it), the median 89.0 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 103.9 ms after its picture, the median 89.0 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 67.9 ms after it at the median, 285.5 at most (at most 250)

### mochi / flash-two-cards — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 8 content frames at +
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,119-440,417: 3.0 s, flips 66 (22.0/s), changes 66 (22.0/s), reads 67, distinct 67, spacing median 39 p90 88 max 176 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 22615:R (at most 1)
    CHECK ok 23-flash-rate: content 40,119-440,417: 3.0 s, flips 34 (11.3/s), changes 32 (10.7/s), reads 38, distinct 33, spacing median 55 p90 144 max 768 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,119-440,417: 3.0 s, flips 40 (13.3/s), changes 40 (13.3/s), reads 41, distinct 41, spacing median 59 p90 150 max 168 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 22615:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,119-440,417: 3.0 s, flips 39 (13.0/s), changes 36 (12.0/s), reads 40, distinct 37, spacing median 69 p90 130 max 211 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 22615:S (at most 1)
    CHECK ok 52-plugin: plugin-container 22615: alive (state S, cpu ticks 2679 to 2806)

### mojo / flash-background-card — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +9 s, 6 content frames at +9
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,114-440,412: 3.0 s, flips 64 (21.3/s), changes 64 (21.3/s), reads 65, distinct 65, spacing median 40 p90 79 max 179 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,114-440,412: 2.0 s, flips 52 (26.0/s), changes 52 (26.0/s), reads 53, distinct 52, spacing median 36 p90 57 max 106 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### mojo / flash-lane-beside — pass

    mojo card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 22]
    CHECK ok 14-flash-rate: content 40,114-440,412: 3.0 s, flips 54 (18.0/s), changes 39 (13.0/s), reads 55, distinct 40, spacing median 49 p90 92 max 126 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,454-340,602: 3.0 s, flips 55 (18.3/s), changes 55 (18.3/s), reads 56, distinct 53, spacing median 53 p90 86 max 101 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,634-340,782: 3.0 s, flips 57 (19.0/s), changes 13 (4.3/s), reads 58, distinct 4, spacing median 56 p90 88 max 114 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,114-440,412: 3.0 s, flips 55 (18.3/s), changes 34 (11.3/s), reads 56, distinct 35, spacing median 56 p90 84 max 111 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 31633: alive (state S, cpu ticks 288 to 315)

### mojo / flash-lane — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +8 s, 14 content frames at +8 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,114-440,412: 3.0 s, flips 47 (15.7/s), changes 43 (14.3/s), reads 48, distinct 44, spacing median 61 p90 120 max 158 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,114-440,412: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 67 p90 133 max 162 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,114-440,412: 3.0 s, flips 48 (16.0/s), changes 44 (14.7/s), reads 49, distinct 45, spacing median 67 p90 84 max 120 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 95
    CHECK ok 16-flash-rate: content 40,1-440,273: 3.0 s, flips 47 (15.7/s), changes 40 (13.3/s), reads 48, distinct 41, spacing median 66 p90 89 max 126 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,273: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 66 p90 144 max 218 ms (wanted 0..4/s)

### mojo / flash-sound-close — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (664 664 ) are gone within 2 s; open now:  
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### mojo / flash-sound — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31144 rms 21985 frames 45056 hz 440 env 31144,31139,31134,31135,31134,31134, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2057 frames 45056 hz 440 env 2956,2950,2945,2955,2938,2931, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mojo / flash-sync-app-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 14248: alive (state S, cpu ticks 439 to 454)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796152419419 1796152423715 1796152428080 1796152432655 1796152437090 1796152441432 1796152446006 1796152450418 1796152455201 1796152459683 | tap at 1796152419030 ms: the first sound 389 ms after it | tap at 1796152423372 ms: the first sound 343 ms after it | tap at 1796152427742 ms: the first sound 338 ms after it | tap at 1796152432325 ms: the first sound 330 ms after it | tap at 1796152436719 ms: the first sound 371 ms after it | tap at 1796152441094 ms: the first sound 338 ms after it | tap at 1796152445687 ms: the first sound 319 ms after it | tap at 1796152450090 ms: the first sound 328 ms after it | tap at 1796152454870 ms: the first sound 331 ms after it | tap at 1796152459314 ms: the first sound 369 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796152416412.6 ms by the reads' lowest (1796152416649.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 358 reads, 336 flips | 10 of 10 events paired: the sound 56.7 ms after its picture at the median, from -2.5 to 91.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796152416672.7, 9.3), (1796152416802.9, 3.4), (1796152430422.0, 6.6), (1796152445612.4, 3.1), (1796152451972.2, 6.3), (1796152472224.9, 10.6), (1796152472411.7, 15.8), (1796152472443.6, 24.4)] | without the sink's latency: from -2.5 to 91.0 | a tap's first changed picture 48.4 ms after it at the median, 155.6 at most | {"tap": 1796152419030.0, "picture_wait": 155.6, "sound_wait": 153.1, "offset": -2.5, "offset_mixed": -2.5} | {"tap": 1796152423372.0, "picture_wait": 48.8, "sound_wait": 110.4,
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -2.5 ms against its picture without the sink's latency (-2.5 with it), the median 56.7 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 91.0 ms after its picture, the median 56.7 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 48.4 ms after it at the median, 155.6 at most (at most 250)

### mojo / flash-sync-app-piano — fail

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 18678: alive (state S, cpu ticks 390 to 402)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796152547744 1796152552184 1796152556943 1796152561612 1796152566672 | tap at 1796152543184 ms: the first sound 4560 ms after it | tap at 1796152547574 ms: the first sound 170 ms after it | tap at 1796152552016 ms: the first sound 168 ms after it | tap at 1796152556736 ms: the first sound 207 ms after it | tap at 1796152561462 ms: the first sound 150 ms after it | tap at 1796152566429 ms: the first sound 243 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796152540515.9 ms by the reads' lowest (1796152540548.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 261 reads, 239 flips | 5 of 6 events paired: the sound 60.7 ms after its picture at the median, from -166.9 to 113.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796152545873.3, 3.2), (1796152575153.9, 6.9), (1796152575473.8, 11.8), (1796152575501.9, 16.7), (1796152575533.1, 22.6)] | without the sink's latency: from -166.9 to 113.3 | a tap's first changed picture 71.8 ms after it at the median, 380.0 at most | {"tap": 1796152543184.0, "picture_wait": 173.0, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796152547574.0, "picture_wait": 80.2, "sound_wait": 140.9, "offset": 60.7, "offset_mixed": 60.7} | {"tap": 1796152552016.0, "pic
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK FAIL 33-av-sync-early-max: the earliest sound -166.9 ms against its picture without the sink's latency (-166.9 with it), the median 60.7 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 113.3 ms after its picture, the median 60.7 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 71.8 ms after it at the median, 380.0 at most (at most 250)

### mojo / flash-two-cards — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 11 content frames at +
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,114-440,412: 3.0 s, flips 73 (24.3/s), changes 73 (24.3/s), reads 74, distinct 73, spacing median 39 p90 60 max 102 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 23070:S (at most 1)
    CHECK ok 23-flash-rate: content 40,114-440,412: 3.0 s, flips 37 (12.3/s), changes 37 (12.3/s), reads 39, distinct 38, spacing median 65 p90 112 max 150 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,114-440,412: 3.0 s, flips 45 (15.0/s), changes 43 (14.3/s), reads 46, distinct 44, spacing median 52 p90 113 max 140 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 23070:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,114-440,412: 3.0 s, flips 43 (14.3/s), changes 41 (13.7/s), reads 44, distinct 42, spacing median 57 p90 97 max 146 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 23070:S (at most 1)
    CHECK ok 52-plugin: plugin-container 23070: alive (state S, cpu ticks 3276 to 3405)

