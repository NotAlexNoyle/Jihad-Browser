# Finger suite report — 2026-12-01T19:42:09

Shells: enyo, mochi, mojo. Scripts: 7. 2103 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 5075: alive (state S, cpu ticks 250 to 276) | cavekit-flash.md R3 |
| enyo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,282: 3.0 s, flips 39 (13.0/s), changes 0 (0.0/s), reads 40, distinct 1, spacing median 68 p90 146 max 187 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| enyo | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| enyo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2057 frames 45056 hz 440 env 2938,2956,2950,2945,2955,2913, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 44.7 ms after it at the median, 139.6 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **fail** | 9 ok, 2 failed | CHECK FAIL 33-av-sync-early-max: the earliest sound -87.9 ms against its picture without the sink's latency (-87.9 with it), the median 50.6 (at most 45 early) / CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 74.5 ms after it at the median, 428.3 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 28554: alive (state S, cpu ticks 2371 to 2474); frames: kept/enyo-flash-two-cards-second_.jpg, kept/enyo-flash-two-cards-cardview_-screen.jpg, kept/enyo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mochi | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 1395: alive (state S, cpu ticks 270 to 297) | cavekit-flash.md R3 |
| mochi | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,283: 3.0 s, flips 39 (13.0/s), changes 0 (0.0/s), reads 40, distinct 1, spacing median 69 p90 149 max 174 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mochi | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| mochi | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2955 rms 2057 frames 45056 hz 440 env 2935,2950,2955,2943,2942,2951, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mochi | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 56.5 ms after it at the median, 134.1 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 70.0 ms after it at the median, 283.9 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 25074: alive (state S, cpu ticks 2539 to 2635); frames: kept/mochi-flash-two-cards-second_.jpg, kept/mochi-flash-two-cards-cardview_-screen.jpg, kept/mochi-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mojo | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 30214: alive (state S, cpu ticks 295 to 323) | cavekit-flash.md R3 |
| mojo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,278: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 68 p90 152 max 270 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mojo | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| mojo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2951,2948,2956,2950,2945,2940, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mojo | flash-sync-app-keys | **fail** | 9 ok, 2 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -124.4 ms against its picture without the sink's latency (-124.4 with it), the median 52.5 (at most 45 early) / CHECK FAIL 45-av-sync-picture-wait-max: a tap's first changed picture 51.5 ms after it at the median, 256.3 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 59.6 ms after it at the median, 148.1 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 21043: alive (state S, cpu ticks 2824 to 2951); frames: kept/mojo-flash-two-cards-second_.jpg, kept/mojo-flash-two-cards-cardview_-screen.jpg, kept/mojo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (203965/742350271) jihad (start) running, process 32441
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (203977/751142861) jihad-mochi (start) running, process 28810
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (203991/623779896) jihad-mojo (start) running, process 24547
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

### enyo / flash-lane-beside — pass

    enyo card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 12]
    CHECK ok 14-flash-rate: content 40,123-440,421: 3.0 s, flips 53 (17.7/s), changes 33 (11.0/s), reads 54, distinct 34, spacing median 56 p90 82 max 145 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,463-340,611: 3.0 s, flips 54 (18.0/s), changes 53 (17.7/s), reads 55, distinct 49, spacing median 53 p90 91 max 117 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,643-340,791: 3.0 s, flips 53 (17.7/s), changes 12 (4.0/s), reads 54, distinct 4, spacing median 59 p90 86 max 108 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,123-440,421: 3.0 s, flips 56 (18.7/s), changes 38 (12.7/s), reads 57, distinct 39, spacing median 52 p90 88 max 109 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 5075: alive (state S, cpu ticks 250 to 276)

### enyo / flash-lane — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +2 s, load done at +9 s, 15 content frames at +9 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,123-440,421: 3.0 s, flips 42 (14.0/s), changes 40 (13.3/s), reads 44, distinct 41, spacing median 55 p90 127 max 212 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,123-440,421: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 67 p90 114 max 145 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,123-440,421: 3.0 s, flips 46 (15.3/s), changes 43 (14.3/s), reads 47, distinct 44, spacing median 58 p90 102 max 162 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 140
    CHECK ok 16-flash-rate: content 40,1-440,282: 3.0 s, flips 45 (15.0/s), changes 25 (8.3/s), reads 46, distinct 26, spacing median 67 p90 99 max 143 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,282: 3.0 s, flips 39 (13.0/s), changes 0 (0.0/s), reads 40, distinct 1, spacing median 68 p90 146 max 187 ms (wanted 0..4/s)

### enyo / flash-sound-close — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (779 779 ) are gone within 2 s; open now: none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### enyo / flash-sound — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 19 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31144 rms 21986 frames 45056 hz 440 env 31134,31144,31139,31133,31135,31128, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2057 frames 45056 hz 440 env 2938,2956,2950,2945,2955,2913, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### enyo / flash-sync-app-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 19531: alive (state S, cpu ticks 422 to 437)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796172480710 1796172484449 1796172487909 1796172491763 1796172495478 1796172499310 1796172502909 1796172506415 1796172509968 1796172513822 | tap at 1796172480296 ms: the first sound 414 ms after it | tap at 1796172484116 ms: the first sound 333 ms after it | tap at 1796172487605 ms: the first sound 304 ms after it | tap at 1796172491417 ms: the first sound 346 ms after it | tap at 1796172495157 ms: the first sound 321 ms after it | tap at 1796172498978 ms: the first sound 332 ms after it | tap at 1796172502553 ms: the first sound 356 ms after it | tap at 1796172506074 ms: the first sound 341 ms after it | tap at 1796172509649 ms: the first sound 319 ms after it | tap at 1796172513472 ms: the first sound 350 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796172478400.8 ms by the reads' lowest (1796172478641.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 367 reads, 345 flips | 10 of 10 events paired: the sound 57.7 ms after its picture at the median, from 26.3 to 79.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796172481154.1, 4.4), (1796172483054.1, 7.8), (1796172532795.4, 11.6), (1796172534403.8, 19.6), (1796172534436.3, 29.0)] | without the sink's latency: from 26.3 to 79.3 | a tap's first changed picture 44.7 ms after it at the median, 139.6 at most | {"tap": 1796172480296.0, "picture_wait": 139.6, "sound_wait": 174.2, "offset": 34.7, "offset_mixed": 34.7} | {"tap": 1796172484116.0, "picture_wait": 42.3, "sound_wait": 100.4, "offset": 58.1, "offset_mixed": 58.1} | {"tap": 1796172487605.0, "pictu
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 26.3 ms against its picture without the sink's latency (26.3 with it), the median 57.7 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 79.3 ms after its picture, the median 57.7 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 44.7 ms after it at the median, 139.6 at most (at most 250)

### enyo / flash-sync-app-piano — fail

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 13 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 24295: alive (state S, cpu ticks 410 to 431)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796172609307 1796172613166 1796172616579 1796172620504 1796172624519 | tap at 1796172605172 ms: the first sound 4135 ms after it | tap at 1796172609107 ms: the first sound 200 ms after it | tap at 1796172612802 ms: the first sound 364 ms after it | tap at 1796172616420 ms: the first sound 159 ms after it | tap at 1796172620371 ms: the first sound 133 ms after it | tap at 1796172624390 ms: the first sound 129 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796172603258.3 ms by the reads' lowest (1796172603283.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 275 reads, 238 flips | 5 of 6 events paired: the sound 50.6 ms after its picture at the median, from -87.9 to 107.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796172607985.8, 3.2), (1796172638188.2, 7.0), (1796172638216.7, 12.4), (1796172638246.4, 15.8), (1796172638296.3, 22.3)] | without the sink's latency: from -87.9 to 107.3 | a tap's first changed picture 74.5 ms after it at the median, 428.3 at most | {"tap": 1796172605172.0, "picture_wait": 95.4, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796172609107.0, "picture_wait": 71.0, "sound_wait": 178.4, "offset": 107.3, "offset_mixed": 107.3} | {"tap": 1796172612802.0, "pict
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK FAIL 33-av-sync-early-max: the earliest sound -87.9 ms against its picture without the sink's latency (-87.9 with it), the median 50.6 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 107.3 ms after its picture, the median 50.6 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 74.5 ms after it at the median, 428.3 at most (at most 250)

### enyo / flash-two-cards — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s, 7 content frames at +8
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,123-440,421: 3.0 s, flips 53 (17.7/s), changes 52 (17.3/s), reads 56, distinct 53, spacing median 42 p90 103 max 211 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 28554:S (at most 1)
    CHECK ok 23-flash-rate: content 40,123-440,421: 3.0 s, flips 31 (10.3/s), changes 26 (8.7/s), reads 32, distinct 27, spacing median 88 p90 164 max 183 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,123-440,421: 3.0 s, flips 44 (14.7/s), changes 43 (14.3/s), reads 45, distinct 44, spacing median 55 p90 115 max 168 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 28554:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,123-440,421: 3.0 s, flips 33 (11.0/s), changes 31 (10.3/s), reads 34, distinct 32, spacing median 79 p90 139 max 187 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 28554:R (at most 1)
    CHECK ok 52-plugin: plugin-container 28554: alive (state S, cpu ticks 2371 to 2474)

### mochi / flash-lane-beside — pass

    mochi card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +2 s, load done at +11 s, 3 content frames at +11 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 19]
    CHECK ok 14-flash-rate: content 40,119-440,417: 3.0 s, flips 53 (17.7/s), changes 33 (11.0/s), reads 54, distinct 34, spacing median 54 p90 95 max 152 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,459-340,607: 3.0 s, flips 55 (18.3/s), changes 53 (17.7/s), reads 56, distinct 51, spacing median 53 p90 90 max 126 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,639-340,787: 3.0 s, flips 54 (18.0/s), changes 12 (4.0/s), reads 55, distinct 4, spacing median 52 p90 94 max 105 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,119-440,417: 3.0 s, flips 52 (17.3/s), changes 37 (12.3/s), reads 53, distinct 38, spacing median 55 p90 83 max 100 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 1395: alive (state S, cpu ticks 270 to 297)

### mochi / flash-lane — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +2 s, load done at +9 s, 6 content frames at +9 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,119-440,417: 3.0 s, flips 43 (14.3/s), changes 40 (13.3/s), reads 45, distinct 41, spacing median 61 p90 136 max 208 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,119-440,417: 3.0 s, flips 44 (14.7/s), changes 0 (0.0/s), reads 45, distinct 1, spacing median 66 p90 89 max 150 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,119-440,417: 3.0 s, flips 48 (16.0/s), changes 44 (14.7/s), reads 49, distinct 45, spacing median 64 p90 100 max 146 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 135
    CHECK ok 16-flash-rate: content 40,1-440,283: 3.0 s, flips 47 (15.7/s), changes 26 (8.7/s), reads 48, distinct 27, spacing median 68 p90 95 max 130 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,283: 3.0 s, flips 39 (13.0/s), changes 0 (0.0/s), reads 40, distinct 1, spacing median 69 p90 149 max 174 ms (wanted 0..4/s)

### mochi / flash-sound-close — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (787 787 ) are gone within 2 s; open now: none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### mochi / flash-sound — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 5 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31139 rms 21984 frames 45056 hz 440 env 31138,31133,31134,31135,31139,31130, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2955 rms 2057 frames 45056 hz 440 env 2935,2950,2955,2943,2942,2951, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mochi / flash-sync-app-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 16240: alive (state S, cpu ticks 434 to 453)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796173173939 1796173177793 1796173181717 1796173185595 1796173189821 1796173193792 1796173197716 1796173201896 1796173205936 1796173210278 | tap at 1796173173583 ms: the first sound 356 ms after it | tap at 1796173177432 ms: the first sound 361 ms after it | tap at 1796173181357 ms: the first sound 360 ms after it | tap at 1796173185231 ms: the first sound 364 ms after it | tap at 1796173189474 ms: the first sound 347 ms after it | tap at 1796173193444 ms: the first sound 348 ms after it | tap at 1796173197345 ms: the first sound 371 ms after it | tap at 1796173201564 ms: the first sound 332 ms after it | tap at 1796173205601 ms: the first sound 335 ms after it | tap at 1796173209934 ms: the first sound 344 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796173171048.5 ms by the reads' lowest (1796173171286.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 346 reads, 329 flips | 10 of 10 events paired: the sound 53.8 ms after its picture at the median, from -15.8 to 91.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796173171309.7, 8.2), (1796173171618.5, 4.7), (1796173227017.2, 8.6), (1796173227045.4, 13.5), (1796173227076.1, 21.0)] | without the sink's latency: from -15.8 to 91.7 | a tap's first changed picture 56.5 ms after it at the median, 134.1 at most | {"tap": 1796173173583.0, "picture_wait": 134.1, "sound_wait": 118.4, "offset": -15.8, "offset_mixed": -15.8} | {"tap": 1796173177432.0, "picture_wait": 62.2, "sound_wait": 127.6, "offset": 65.3, "offset_mixed": 65.3} | {"tap": 1796173181357.0, "pi
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -15.8 ms against its picture without the sink's latency (-15.8 with it), the median 53.8 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 91.7 ms after its picture, the median 53.8 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 56.5 ms after it at the median, 134.1 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 20689: alive (state S, cpu ticks 405 to 423)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796173298020 1796173302297 1796173306662 1796173310681 1796173315114 | tap at 1796173293599 ms: the first sound 4421 ms after it | tap at 1796173297815 ms: the first sound 205 ms after it | tap at 1796173302145 ms: the first sound 152 ms after it | tap at 1796173306521 ms: the first sound 141 ms after it | tap at 1796173310530 ms: the first sound 151 ms after it | tap at 1796173314910 ms: the first sound 204 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796173291095.5 ms by the reads' lowest (1796173291120.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 257 reads, 244 flips | 5 of 6 events paired: the sound 71.7 ms after its picture at the median, from 38.1 to 122.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796173295172.4, 3.8), (1796173326054.5, 12.9), (1796173326082.8, 18.0), (1796173326115.4, 24.5)] | without the sink's latency: from 38.1 to 122.9 | a tap's first changed picture 70.0 ms after it at the median, 283.9 at most | {"tap": 1796173293599.0, "picture_wait": 283.9, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796173297815.0, "picture_wait": 59.2, "sound_wait": 182.0, "offset": 122.9, "offset_mixed": 122.9} | {"tap": 1796173302145.0, "picture_wait": 57.7, "sound_w
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 38.1 ms against its picture without the sink's latency (38.1 with it), the median 71.7 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 122.9 ms after its picture, the median 71.7 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 70.0 ms after it at the median, 283.9 at most (at most 250)

### mochi / flash-two-cards — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 7 content frames at +
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,119-440,417: 3.0 s, flips 64 (21.3/s), changes 64 (21.3/s), reads 65, distinct 65, spacing median 40 p90 84 max 197 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 25074:S (at most 1)
    CHECK ok 23-flash-rate: content 40,119-440,417: 3.0 s, flips 39 (13.0/s), changes 34 (11.3/s), reads 41, distinct 35, spacing median 66 p90 129 max 324 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,119-440,417: 3.0 s, flips 39 (13.0/s), changes 39 (13.0/s), reads 40, distinct 40, spacing median 58 p90 136 max 200 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 25074:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,119-440,417: 3.0 s, flips 30 (10.0/s), changes 29 (9.7/s), reads 33, distinct 30, spacing median 79 p90 193 max 217 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 25074:S (at most 1)
    CHECK ok 52-plugin: plugin-container 25074: alive (state S, cpu ticks 2539 to 2635)

### mojo / flash-lane-beside — pass

    mojo card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +1 s, load done at +11 s, 16 content frames at +11 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 24]
    CHECK ok 14-flash-rate: content 40,114-440,412: 3.0 s, flips 53 (17.7/s), changes 34 (11.3/s), reads 54, distinct 35, spacing median 55 p90 85 max 97 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,454-340,602: 3.0 s, flips 51 (17.0/s), changes 51 (17.0/s), reads 52, distinct 49, spacing median 58 p90 84 max 137 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,634-340,782: 3.0 s, flips 52 (17.3/s), changes 12 (4.0/s), reads 53, distinct 4, spacing median 57 p90 90 max 103 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,114-440,412: 3.0 s, flips 54 (18.0/s), changes 34 (11.3/s), reads 55, distinct 35, spacing median 55 p90 86 max 203 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 30214: alive (state S, cpu ticks 295 to 323)

### mojo / flash-lane — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off th
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,114-440,412: 3.0 s, flips 46 (15.3/s), changes 44 (14.7/s), reads 47, distinct 45, spacing median 60 p90 127 max 156 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,114-440,412: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 67 p90 109 max 165 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,114-440,412: 3.0 s, flips 48 (16.0/s), changes 44 (14.7/s), reads 49, distinct 45, spacing median 66 p90 102 max 131 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 90
    CHECK ok 16-flash-rate: content 40,1-440,278: 3.0 s, flips 48 (16.0/s), changes 37 (12.3/s), reads 49, distinct 38, spacing median 67 p90 92 max 169 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,278: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 68 p90 152 max 270 ms (wanted 0..4/s)

### mojo / flash-sound-close — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (795 795 ) are gone within 2 s; open now: none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### mojo / flash-sound — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 15 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31144 rms 21986 frames 45056 hz 440 env 31128,31144,31137,31134,31135,31131, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2951,2948,2956,2950,2945,2940, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mojo / flash-sync-app-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 13 content frames at +8 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 12491: alive (state S, cpu ticks 465 to 484)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796173865312 1796173869724 1796173874182 1796173878780 1796173883331 1796173887464 1796173891899 1796173896125 1796173900699 1796173904902 | tap at 1796173864946 ms: the first sound 366 ms after it | tap at 1796173869395 ms: the first sound 329 ms after it | tap at 1796173873855 ms: the first sound 327 ms after it | tap at 1796173878435 ms: the first sound 345 ms after it | tap at 1796173882990 ms: the first sound 341 ms after it | tap at 1796173887132 ms: the first sound 332 ms after it | tap at 1796173891545 ms: the first sound 354 ms after it | tap at 1796173895758 ms: the first sound 367 ms after it | tap at 1796173900347 ms: the first sound 352 ms after it | tap at 1796173904549 ms: the first sound 353 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796173862122.2 ms by the reads' lowest (1796173862360.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 355 reads, 335 flips | 10 of 10 events paired: the sound 52.5 ms after its picture at the median, from -124.4 to 73.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796173862383.2, 81.0), (1796173862511.2, 31.1), (1796173862562.8, 11.5), (1796173873469.6, 3.9), (1796173894359.5, 7.4), (1796173894499.9, 3.3), (1796173916999.5, 6.9), (1796173918121.7, 16.2)] | without the sink's latency: from -124.4 to 73.0 | a tap's first changed picture 51.5 ms after it at the median, 256.3 at most | {"tap": 1796173864946.0, "picture_wait": 171.7, "sound_wait": 128.4, "offset": -43.3, "offset_mixed": -43.3} | {"tap": 1796173869395.0, "picture_wait": 47.9, "sound_wait":
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -124.4 ms against its picture without the sink's latency (-124.4 with it), the median 52.5 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 73.0 ms after its picture, the median 52.5 (at most 125 late)
    CHECK FAIL 45-av-sync-picture-wait-max: a tap's first changed picture 51.5 ms after it at the median, 256.3 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 16971: alive (state S, cpu ticks 430 to 451)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796173991864 1796173996118 1796174000436 1796174004827 1796174009399 | tap at 1796173987119 ms: the first sound 4745 ms after it | tap at 1796173991728 ms: the first sound 136 ms after it | tap at 1796173995950 ms: the first sound 168 ms after it | tap at 1796174000267 ms: the first sound 169 ms after it | tap at 1796174004636 ms: the first sound 191 ms after it | tap at 1796174009242 ms: the first sound 157 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796173984333.5 ms by the reads' lowest (1796173984359.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 265 reads, 241 flips | 5 of 6 events paired: the sound 78.6 ms after its picture at the median, from 33.3 to 107.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796173998990.7, 3.0)] | without the sink's latency: from 33.3 to 107.8 | a tap's first changed picture 59.6 ms after it at the median, 148.1 at most | {"tap": 1796173987119.0, "picture_wait": 148.1, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796173991728.0, "picture_wait": 61.4, "sound_wait": 112.0, "offset": 50.6, "offset_mixed": 50.6} | {"tap": 1796173995950.0, "picture_wait": 110.3, "sound_wait": 143.6, "offset": 33.3, "offset_mixed": 33.3}
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 33.3 ms against its picture without the sink's latency (33.3 with it), the median 78.6 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 107.8 ms after its picture, the median 78.6 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 59.6 ms after it at the median, 148.1 at most (at most 250)

### mojo / flash-two-cards — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 8 content frames at +8
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,114-440,412: 3.0 s, flips 67 (22.3/s), changes 67 (22.3/s), reads 68, distinct 68, spacing median 38 p90 82 max 185 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 21043:S (at most 1)
    CHECK ok 23-flash-rate: content 40,114-440,412: 3.0 s, flips 36 (12.0/s), changes 34 (11.3/s), reads 38, distinct 35, spacing median 60 p90 141 max 376 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,114-440,412: 3.0 s, flips 42 (14.0/s), changes 41 (13.7/s), reads 44, distinct 42, spacing median 59 p90 101 max 208 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 21043:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,114-440,412: 3.0 s, flips 38 (12.7/s), changes 38 (12.7/s), reads 40, distinct 39, spacing median 62 p90 128 max 211 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 21043:R (at most 1)
    CHECK ok 52-plugin: plugin-container 21043: alive (state S, cpu ticks 2824 to 2951)

