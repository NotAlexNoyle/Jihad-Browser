# Finger suite report — 2026-12-01T10:30:04

Shells: enyo, mochi, mojo. Scripts: 8. 2338 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| enyo | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 14546: alive (state S, cpu ticks 318 to 346) | cavekit-flash.md R3 |
| enyo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,282: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 68 p90 145 max 193 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| enyo | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| enyo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2955 rms 2056 frames 45056 hz 440 env 2950,2955,2943,2938,2951,2900, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 44.2 ms after it at the median, 97.0 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 74.2 ms after it at the median, 128.9 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 6090: alive (state S, cpu ticks 3566 to 3692); frames: kept/enyo-flash-two-cards-second_.jpg, kept/enyo-flash-two-cards-cardview_-screen.jpg, kept/enyo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mochi | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| mochi | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 14935: alive (state S, cpu ticks 312 to 340) | cavekit-flash.md R3 |
| mochi | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,280: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 66 p90 109 max 175 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mochi | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| mochi | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2059 frames 45056 hz 440 env 2955,2942,2951,2948,2956,2918, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mochi | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -125.4 ms against its picture without the sink's latency (-125.4 with it), the median 46.6 (at most 45 early) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 65.8 ms after it at the median, 278.0 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 7429: alive (state S, cpu ticks 2236 to 2358); frames: kept/mochi-flash-two-cards-second_.jpg, kept/mochi-flash-two-cards-cardview_-screen.jpg, kept/mochi-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mojo | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| mojo | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 16111: alive (state S, cpu ticks 256 to 283) | cavekit-flash.md R3 |
| mojo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,275: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 68 p90 115 max 145 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mojo | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| mojo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2951,2956,2939,2950,2955,2919, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mojo | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -61.0 ms against its picture without the sink's latency (-61.0 with it), the median 48.8 (at most 45 early) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 66.2 ms after it at the median, 133.6 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 8020: alive (state S, cpu ticks 2322 to 2448); frames: kept/mojo-flash-two-cards-second_.jpg, kept/mojo-flash-two-cards-cardview_-screen.jpg, kept/mojo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (171086/84585826) jihad (start) running, process 9785
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (171095/790326417) jihad-mochi (start) running, process 10960
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (171105/802241674) jihad-mojo (start) running, process 11499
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 13 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,123-440,421: 3.0 s, flips 67 (22.3/s), changes 67 (22.3/s), reads 68, distinct 68, spacing median 42 p90 67 max 116 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,123-440,421: 2.0 s, flips 47 (23.5/s), changes 47 (23.5/s), reads 48, distinct 48, spacing median 40 p90 65 max 100 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### enyo / flash-lane-beside — pass

    enyo card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +2 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 20]
    CHECK ok 14-flash-rate: content 40,123-440,421: 3.0 s, flips 56 (18.7/s), changes 36 (12.0/s), reads 57, distinct 37, spacing median 49 p90 83 max 107 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,463-340,611: 3.0 s, flips 58 (19.3/s), changes 58 (19.3/s), reads 59, distinct 55, spacing median 52 p90 81 max 89 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,643-340,791: 3.0 s, flips 58 (19.3/s), changes 12 (4.0/s), reads 59, distinct 4, spacing median 46 p90 90 max 113 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,123-440,421: 3.0 s, flips 57 (19.0/s), changes 37 (12.3/s), reads 58, distinct 38, spacing median 51 p90 79 max 99 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 14546: alive (state S, cpu ticks 318 to 346)

### enyo / flash-lane — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +2 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,123-440,421: 3.0 s, flips 45 (15.0/s), changes 41 (13.7/s), reads 46, distinct 42, spacing median 60 p90 110 max 153 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,123-440,421: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 67 p90 135 max 160 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,123-440,421: 3.0 s, flips 49 (16.3/s), changes 45 (15.0/s), reads 50, distinct 46, spacing median 67 p90 99 max 131 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 140
    CHECK ok 16-flash-rate: content 40,1-440,282: 3.0 s, flips 46 (15.3/s), changes 27 (9.0/s), reads 47, distinct 28, spacing median 68 p90 96 max 169 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,282: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 68 p90 145 max 193 ms (wanted 0..4/s)

### enyo / flash-sound-close — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (597 597 ) are gone within 2 s; open now: none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### enyo / flash-sound — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 17 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31138 rms 21985 frames 45056 hz 440 env 31137,31132,31138,31136,31137,31133, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2955 rms 2056 frames 45056 hz 440 env 2950,2955,2943,2938,2951,2900, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### enyo / flash-sync-app-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 29261: alive (state S, cpu ticks 410 to 428)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796139466376 1796139471136 1796139476291 1796139481260 1796139486159 1796139490989 1796139495958 1796139500904 1796139505919 1796139511028 | tap at 1796139465948 ms: the first sound 428 ms after it | tap at 1796139470782 ms: the first sound 354 ms after it | tap at 1796139475964 ms: the first sound 327 ms after it | tap at 1796139480917 ms: the first sound 343 ms after it | tap at 1796139485817 ms: the first sound 342 ms after it | tap at 1796139490676 ms: the first sound 313 ms after it | tap at 1796139495604 ms: the first sound 354 ms after it | tap at 1796139500592 ms: the first sound 312 ms after it | tap at 1796139505572 ms: the first sound 347 ms after it | tap at 1796139510711 ms: the first sound 317 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796139462603.1 ms by the reads' lowest (1796139462837.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 366 reads, 344 flips | 10 of 10 events paired: the sound 58.6 ms after its picture at the median, from 33.9 to 96.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796139462860.2, 79.1), (1796139463530.8, 13.7), (1796139463618.2, 6.2), (1796139472971.6, 3.2), (1796139518410.9, 8.9), (1796139518599.3, 12.8), (1796139518630.5, 20.8)] | without the sink's latency: from 33.9 to 96.9 | a tap's first changed picture 44.2 ms after it at the median, 97.0 at most | {"tap": 1796139465948.0, "picture_wait": 97.0, "sound_wait": 193.9, "offset": 96.9, "offset_mixed": 96.9} | {"tap": 1796139470782.0, "picture_wait": 42.8, "sound_wait": 122.3, "offset": 79.5, "offset_
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 33.9 ms against its picture without the sink's latency (33.9 with it), the median 58.6 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 96.9 ms after its picture, the median 58.6 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 44.2 ms after it at the median, 97.0 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 1606: alive (state S, cpu ticks 463 to 477)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796139588529 1796139593642 1796139598610 1796139603720 1796139608757 | tap at 1796139582924 ms: the first sound 5605 ms after it | tap at 1796139588384 ms: the first sound 145 ms after it | tap at 1796139593467 ms: the first sound 175 ms after it | tap at 1796139598412 ms: the first sound 198 ms after it | tap at 1796139603525 ms: the first sound 195 ms after it | tap at 1796139608595 ms: the first sound 162 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796139579986.6 ms by the reads' lowest (1796139580005.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 279 reads, 256 flips | 5 of 6 events paired: the sound 100.1 ms after its picture at the median, from -1.3 to 109.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796139603517.9, 3.6), (1796139614619.2, 11.6), (1796139614947.9, 15.2), (1796139614975.9, 20.0), (1796139615029.8, 27.5)] | without the sink's latency: from -1.3 to 109.2 | a tap's first changed picture 74.2 ms after it at the median, 128.9 at most | {"tap": 1796139582924.0, "picture_wait": 87.7, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796139588384.0, "picture_wait": 128.9, "sound_wait": 127.6, "offset": -1.3, "offset_mixed": -1.3} | {"tap": 1796139593467.0, "pictu
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound -1.3 ms against its picture without the sink's latency (-1.3 with it), the median 100.1 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 109.2 ms after its picture, the median 100.1 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 74.2 ms after it at the median, 128.9 at most (at most 250)

### enyo / flash-two-cards — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 7 content frames at +9
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,123-440,421: 3.0 s, flips 62 (20.7/s), changes 62 (20.7/s), reads 63, distinct 63, spacing median 41 p90 72 max 193 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 6090:S (at most 1)
    CHECK ok 23-flash-rate: content 40,123-440,421: 3.0 s, flips 36 (12.0/s), changes 34 (11.3/s), reads 38, distinct 35, spacing median 78 p90 128 max 207 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,123-440,421: 3.0 s, flips 47 (15.7/s), changes 47 (15.7/s), reads 48, distinct 48, spacing median 50 p90 91 max 209 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 6090:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,123-440,421: 3.0 s, flips 45 (15.0/s), changes 45 (15.0/s), reads 46, distinct 46, spacing median 56 p90 88 max 188 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 6090:S (at most 1)
    CHECK ok 52-plugin: plugin-container 6090: alive (state S, cpu ticks 3566 to 3692)

### mochi / flash-background-card — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +10 s, 8 content frames at 
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,119-440,417: 3.0 s, flips 71 (23.7/s), changes 71 (23.7/s), reads 72, distinct 72, spacing median 40 p90 57 max 129 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,119-440,417: 2.0 s, flips 50 (25.0/s), changes 50 (25.0/s), reads 51, distinct 51, spacing median 38 p90 63 max 98 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### mochi / flash-lane-beside — pass

    mochi card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +2 s, load done at +9 s, 5 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 29]
    CHECK ok 14-flash-rate: content 40,119-440,417: 3.0 s, flips 57 (19.0/s), changes 34 (11.3/s), reads 58, distinct 35, spacing median 50 p90 91 max 104 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,459-340,607: 3.0 s, flips 54 (18.0/s), changes 54 (18.0/s), reads 55, distinct 50, spacing median 51 p90 93 max 127 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,639-340,787: 3.0 s, flips 58 (19.3/s), changes 13 (4.3/s), reads 59, distinct 4, spacing median 50 p90 87 max 110 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,119-440,417: 3.0 s, flips 56 (18.7/s), changes 36 (12.0/s), reads 57, distinct 37, spacing median 53 p90 90 max 99 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 14935: alive (state S, cpu ticks 312 to 340)

### mochi / flash-lane — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +2 s, load done at +9 s, 12 content frames at +9 s; the GPU path, frames off 
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,119-440,417: 3.0 s, flips 49 (16.3/s), changes 45 (15.0/s), reads 50, distinct 46, spacing median 68 p90 92 max 101 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,119-440,417: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 68 p90 129 max 176 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,119-440,417: 3.0 s, flips 48 (16.0/s), changes 44 (14.7/s), reads 49, distinct 45, spacing median 68 p90 94 max 116 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 138
    CHECK ok 16-flash-rate: content 40,1-440,280: 3.0 s, flips 46 (15.3/s), changes 26 (8.7/s), reads 47, distinct 27, spacing median 68 p90 95 max 128 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,280: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 66 p90 109 max 175 ms (wanted 0..4/s)

### mochi / flash-sound-close — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 3 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (606 606 ) are gone within 2 s; open now: none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### mochi / flash-sound — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 6 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31139 rms 21984 frames 45056 hz 440 env 31138,31133,31134,31135,31139,31127, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2059 frames 45056 hz 440 env 2955,2942,2951,2948,2956,2918, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mochi / flash-sync-app-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 29792: alive (state S, cpu ticks 401 to 412)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796140268282 1796140271997 1796140275202 1796140278545 1796140282005 1796140285163 1796140288809 1796140292291 1796140295774 1796140299095 | tap at 1796140267962 ms: the first sound 320 ms after it | tap at 1796140271677 ms: the first sound 320 ms after it | tap at 1796140274881 ms: the first sound 321 ms after it | tap at 1796140278212 ms: the first sound 333 ms after it | tap at 1796140281668 ms: the first sound 337 ms after it | tap at 1796140284846 ms: the first sound 317 ms after it | tap at 1796140288502 ms: the first sound 307 ms after it | tap at 1796140291961 ms: the first sound 330 ms after it | tap at 1796140295418 ms: the first sound 356 ms after it | tap at 1796140298765 ms: the first sound 330 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796140266395.2 ms by the reads' lowest (1796140266636.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 362 reads, 320 flips | 10 of 10 events paired: the sound 46.6 ms after its picture at the median, from -125.4 to 78.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796140268661.3, 7.9), (1796140271053.1, 12.2), (1796140310840.9, 15.4), (1796140312692.8, 12.4), (1796140322214.1, 18.0), (1796140322402.9, 24.4), (1796140322430.2, 28.5)] | without the sink's latency: from -125.4 to 78.7 | a tap's first changed picture 46.1 ms after it at the median, 204.7 at most | {"tap": 1796140267962.0, "picture_wait": 204.7, "sound_wait": 79.2, "offset": -125.4, "offset_mixed": -125.4} | {"tap": 1796140271677.0, "picture_wait": 43.9, "sound_wait": 90.9, "offset": 47.0
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -125.4 ms against its picture without the sink's latency (-125.4 with it), the median 46.6 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 78.7 ms after its picture, the median 46.6 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 46.1 ms after it at the median, 204.7 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 2838: alive (state S, cpu ticks 380 to 392)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796140391603 1796140395160 1796140398758 1796140402359 1796140406327 | tap at 1796140388099 ms: the first sound 3504 ms after it | tap at 1796140391445 ms: the first sound 158 ms after it | tap at 1796140395007 ms: the first sound 153 ms after it | tap at 1796140398616 ms: the first sound 142 ms after it | tap at 1796140402198 ms: the first sound 161 ms after it | tap at 1796140406147 ms: the first sound 180 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796140386671.4 ms by the reads' lowest (1796140386697.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 266 reads, 238 flips | 5 of 6 events paired: the sound 72.1 ms after its picture at the median, from 49.6 to 81.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796140391670.2, 3.3), (1796140421632.4, 15.0), (1796140421660.2, 18.2), (1796140421710.6, 23.4)] | without the sink's latency: from 49.6 to 81.7 | a tap's first changed picture 65.8 ms after it at the median, 278.0 at most | {"tap": 1796140388099.0, "picture_wait": 278.0, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796140391445.0, "picture_wait": 62.6, "sound_wait": 134.7, "offset": 72.1, "offset_mixed": 72.1} | {"tap": 1796140395007.0, "picture_wait": 57.8, "sound_wait"
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 49.6 ms against its picture without the sink's latency (49.6 with it), the median 72.1 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 81.7 ms after its picture, the median 72.1 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 65.8 ms after it at the median, 278.0 at most (at most 250)

### mochi / flash-two-cards — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +9 s, 9 content frames at +
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,119-440,417: 3.0 s, flips 59 (19.7/s), changes 58 (19.3/s), reads 60, distinct 59, spacing median 42 p90 103 max 169 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 7429:R (at most 1)
    CHECK ok 23-flash-rate: content 40,119-440,417: 3.0 s, flips 32 (10.7/s), changes 31 (10.3/s), reads 35, distinct 32, spacing median 71 p90 192 max 253 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,119-440,417: 3.0 s, flips 45 (15.0/s), changes 45 (15.0/s), reads 47, distinct 46, spacing median 53 p90 117 max 208 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 7429:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,119-440,417: 3.0 s, flips 42 (14.0/s), changes 40 (13.3/s), reads 43, distinct 41, spacing median 54 p90 104 max 164 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 7429:S (at most 1)
    CHECK ok 52-plugin: plugin-container 7429: alive (state S, cpu ticks 2236 to 2358)

### mojo / flash-background-card — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +10 s, 6 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,114-440,412: 3.0 s, flips 47 (15.7/s), changes 45 (15.0/s), reads 49, distinct 46, spacing median 40 p90 132 max 369 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,114-440,412: 2.0 s, flips 45 (22.5/s), changes 45 (22.5/s), reads 46, distinct 46, spacing median 40 p90 67 max 152 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### mojo / flash-lane-beside — pass

    mojo card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +1 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 14]
    CHECK ok 14-flash-rate: content 40,114-440,412: 3.0 s, flips 56 (18.7/s), changes 34 (11.3/s), reads 57, distinct 35, spacing median 52 p90 91 max 120 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,454-340,602: 3.0 s, flips 55 (18.3/s), changes 55 (18.3/s), reads 56, distinct 52, spacing median 53 p90 89 max 106 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,634-340,782: 3.0 s, flips 56 (18.7/s), changes 12 (4.0/s), reads 57, distinct 4, spacing median 52 p90 81 max 90 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,114-440,412: 3.0 s, flips 55 (18.3/s), changes 37 (12.3/s), reads 56, distinct 38, spacing median 48 p90 89 max 107 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 16111: alive (state S, cpu ticks 256 to 283)

### mojo / flash-lane — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +8 s, 15 content frames at +8 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,114-440,412: 3.0 s, flips 46 (15.3/s), changes 44 (14.7/s), reads 47, distinct 45, spacing median 53 p90 124 max 196 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,114-440,412: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 66 p90 118 max 174 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,114-440,412: 3.0 s, flips 48 (16.0/s), changes 45 (15.0/s), reads 49, distinct 46, spacing median 68 p90 91 max 116 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 93
    CHECK ok 16-flash-rate: content 40,1-440,275: 3.0 s, flips 48 (16.0/s), changes 35 (11.7/s), reads 49, distinct 36, spacing median 68 p90 96 max 126 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,275: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 68 p90 115 max 145 ms (wanted 0..4/s)

### mojo / flash-sound-close — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 13 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (615 615 ) are gone within 2 s; open now: none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### mojo / flash-sound — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 17 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31139 rms 21983 frames 45056 hz 440 env 31134,31139,31130,31134,31128,31127, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2951,2956,2939,2950,2955,2919, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mojo / flash-sync-app-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 30741: alive (state S, cpu ticks 409 to 422)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796140997976 1796141001668 1796141005430 1796141008936 1796141012953 1796141016715 1796141020546 1796141024609 1796141028255 1796141032365 | tap at 1796140997638 ms: the first sound 338 ms after it | tap at 1796141001355 ms: the first sound 313 ms after it | tap at 1796141005129 ms: the first sound 301 ms after it | tap at 1796141008602 ms: the first sound 334 ms after it | tap at 1796141012599 ms: the first sound 354 ms after it | tap at 1796141016387 ms: the first sound 328 ms after it | tap at 1796141020210 ms: the first sound 336 ms after it | tap at 1796141024265 ms: the first sound 344 ms after it | tap at 1796141027916 ms: the first sound 339 ms after it | tap at 1796141032041 ms: the first sound 324 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796140995537.9 ms by the reads' lowest (1796140995777.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 367 reads, 331 flips | 10 of 10 events paired: the sound 48.8 ms after its picture at the median, from -61.0 to 79.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796140997805.1, 4.7), (1796140999761.3, 8.1), (1796141007812.4, 11.7), (1796141046752.3, 8.4), (1796141049934.8, 12.9), (1796141051083.9, 16.5), (1796141051541.9, 20.7), (1796141051577.2, 32.7)] | without the sink's latency: from -61.0 to 79.0 | a tap's first changed picture 48.8 ms after it at the median, 159.9 at most | {"tap": 1796140997638.0, "picture_wait": 159.9, "sound_wait": 99.0, "offset": -61.0, "offset_mixed": -61.0} | {"tap": 1796141001355.0, "picture_wait": 49.9, "sound_wait": 8
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -61.0 ms against its picture without the sink's latency (-61.0 with it), the median 48.8 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 79.0 ms after its picture, the median 48.8 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 48.8 ms after it at the median, 159.9 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 3602: alive (state S, cpu ticks 412 to 425)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796141123965 1796141127522 1796141131446 1796141135581 1796141139549 | tap at 1796141120158 ms: the first sound 3807 ms after it | tap at 1796141123778 ms: the first sound 187 ms after it | tap at 1796141127359 ms: the first sound 163 ms after it | tap at 1796141131264 ms: the first sound 182 ms after it | tap at 1796141135416 ms: the first sound 165 ms after it | tap at 1796141139414 ms: the first sound 135 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796141118378.0 ms by the reads' lowest (1796141118402.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 271 reads, 244 flips | 5 of 6 events paired: the sound 70.8 ms after its picture at the median, from 52.4 to 95.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796141123213.6, 3.1), (1796141152985.0, 7.0), (1796141153173.2, 11.7), (1796141153365.4, 18.1), (1796141153392.6, 22.2), (1796141153423.6, 29.9)] | without the sink's latency: from 52.4 to 95.3 | a tap's first changed picture 66.2 ms after it at the median, 133.6 at most | {"tap": 1796141120158.0, "picture_wait": 133.6, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796141123778.0, "picture_wait": 99.9, "sound_wait": 164.3, "offset": 64.3, "offset_mixed": 64.3} | {"tap": 17
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 52.4 ms against its picture without the sink's latency (52.4 with it), the median 70.8 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 95.3 ms after its picture, the median 70.8 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 66.2 ms after it at the median, 133.6 at most (at most 250)

### mojo / flash-two-cards — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 7 content frames at +8
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,114-440,412: 3.0 s, flips 51 (17.0/s), changes 51 (17.0/s), reads 54, distinct 52, spacing median 43 p90 117 max 320 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 8020:S (at most 1)
    CHECK ok 23-flash-rate: content 40,114-440,412: 3.0 s, flips 16 (5.3/s), changes 13 (4.3/s), reads 25, distinct 14, spacing median 77 p90 268 max 844 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,114-440,412: 3.0 s, flips 45 (15.0/s), changes 44 (14.7/s), reads 47, distinct 45, spacing median 54 p90 105 max 244 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 8020:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,114-440,412: 3.0 s, flips 42 (14.0/s), changes 42 (14.0/s), reads 43, distinct 43, spacing median 57 p90 99 max 167 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 8020:S (at most 1)
    CHECK ok 52-plugin: plugin-container 8020: alive (state S, cpu ticks 2322 to 2448)

