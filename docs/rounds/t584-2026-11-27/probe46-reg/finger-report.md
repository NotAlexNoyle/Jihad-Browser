# Finger suite report — 2026-12-01T21:33:57

Shells: enyo, mochi, mojo. Scripts: 8. 2342 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| enyo | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 30174: alive (state S, cpu ticks 298 to 325) | cavekit-flash.md R3 |
| enyo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,282: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 67 p90 108 max 180 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| enyo | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| enyo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2957 rms 2057 frames 45056 hz 440 env 2934,2951,2957,2944,2952,2926, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| enyo | flash-sync-app-keys | **fail** | 9 ok, 2 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -269.9 ms against its picture without the sink's latency (-269.9 with it), the median 56.8 (at most 45 early) / CHECK FAIL 45-av-sync-picture-wait-max: a tap's first changed picture 51.2 ms after it at the median, 397.7 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 64.3 ms after it at the median, 142.8 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 21499: alive (state S, cpu ticks 3633 to 3755); frames: kept/enyo-flash-two-cards-second_.jpg, kept/enyo-flash-two-cards-cardview_-screen.jpg, kept/enyo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mochi | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| mochi | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 30493: alive (state S, cpu ticks 253 to 281) | cavekit-flash.md R3 |
| mochi | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,283: 3.0 s, flips 44 (14.7/s), changes 0 (0.0/s), reads 46, distinct 1, spacing median 66 p90 92 max 207 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mochi | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| mochi | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2942,2951,2948,2956,2950,2914, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mochi | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 52.5 ms after it at the median, 107.8 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 78.1 ms after it at the median, 506.4 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 21287: alive (state S, cpu ticks 2322 to 2444); frames: kept/mochi-flash-two-cards-second_.jpg, kept/mochi-flash-two-cards-cardview_-screen.jpg, kept/mochi-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mojo | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| mojo | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 29959: alive (state S, cpu ticks 260 to 288) | cavekit-flash.md R3 |
| mojo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,275: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 66 p90 107 max 179 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mojo | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| mojo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2948,2942,2951,2938,2956,2935, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mojo | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -45.8 ms against its picture without the sink's latency (-45.8 with it), the median 48.8 (at most 45 early) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 76.2 ms after it at the median, 168.6 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 21090: alive (state R, cpu ticks 2688 to 2810); frames: kept/mojo-flash-two-cards-second_.jpg, kept/mojo-flash-two-cards-cardview_-screen.jpg, kept/mojo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (210920/378640628) jihad (start) running, process 25186
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (210931/852000773) jihad-mochi (start) running, process 24682
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (210942/868882698) jihad-mojo (start) running, process 24555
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 8 content frames at +9
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,123-440,421: 3.0 s, flips 64 (21.3/s), changes 64 (21.3/s), reads 65, distinct 65, spacing median 41 p90 68 max 161 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,123-440,421: 2.0 s, flips 48 (24.0/s), changes 48 (24.0/s), reads 49, distinct 49, spacing median 40 p90 55 max 120 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### enyo / flash-lane-beside — pass

    enyo card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +2 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 25]
    CHECK ok 14-flash-rate: content 40,123-440,421: 3.0 s, flips 54 (18.0/s), changes 32 (10.7/s), reads 55, distinct 33, spacing median 52 p90 84 max 97 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,463-340,611: 3.0 s, flips 54 (18.0/s), changes 54 (18.0/s), reads 55, distinct 49, spacing median 55 p90 92 max 151 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,643-340,791: 3.0 s, flips 57 (19.0/s), changes 12 (4.0/s), reads 58, distinct 4, spacing median 52 p90 91 max 110 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,123-440,421: 3.0 s, flips 55 (18.3/s), changes 38 (12.7/s), reads 56, distinct 39, spacing median 55 p90 86 max 114 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 30174: alive (state S, cpu ticks 298 to 325)

### enyo / flash-lane — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +2 s, load done at +9 s, 15 content frames at +9 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,123-440,421: 3.0 s, flips 46 (15.3/s), changes 43 (14.3/s), reads 47, distinct 44, spacing median 55 p90 121 max 134 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,123-440,421: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 66 p90 129 max 168 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,123-440,421: 3.0 s, flips 48 (16.0/s), changes 45 (15.0/s), reads 49, distinct 46, spacing median 66 p90 95 max 131 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 140
    CHECK ok 16-flash-rate: content 40,1-440,282: 3.0 s, flips 48 (16.0/s), changes 28 (9.3/s), reads 49, distinct 29, spacing median 65 p90 93 max 114 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,282: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 67 p90 108 max 180 ms (wanted 0..4/s)

### enyo / flash-sound-close — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 6 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (847 847 ) are gone within 2 s; open now: none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### enyo / flash-sound — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 16 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31137 rms 21985 frames 45056 hz 440 env 31136,31137,31134,31136,31133,31133, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2957 rms 2057 frames 45056 hz 440 env 2934,2951,2957,2944,2952,2926, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### enyo / flash-sync-app-keys — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 12816: alive (state S, cpu ticks 429 to 443)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796179307789 1796179313107 1796179318238 1796179323463 1796179328293 1796179333494 1796179338370 1796179343432 1796179348773 1796179353695 | tap at 1796179307435 ms: the first sound 354 ms after it | tap at 1796179312793 ms: the first sound 314 ms after it | tap at 1796179317905 ms: the first sound 333 ms after it | tap at 1796179323087 ms: the first sound 376 ms after it | tap at 1796179327944 ms: the first sound 349 ms after it | tap at 1796179333146 ms: the first sound 348 ms after it | tap at 1796179338011 ms: the first sound 359 ms after it | tap at 1796179343087 ms: the first sound 345 ms after it | tap at 1796179348397 ms: the first sound 376 ms after it | tap at 1796179353363 ms: the first sound 332 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796179304303.1 ms by the reads' lowest (1796179304538.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 363 reads, 345 flips | 10 of 10 events paired: the sound 56.8 ms after its picture at the median, from -269.9 to 96.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796179304561.3, 84.6), (1796179305015.1, 7.3), (1796179319570.0, 3.3), (1796179360109.8, 8.2), (1796179360298.9, 12.4), (1796179360329.2, 19.6)] | without the sink's latency: from -269.9 to 96.0 | a tap's first changed picture 51.2 ms after it at the median, 397.7 at most | {"tap": 1796179307435.0, "picture_wait": 113.7, "sound_wait": 119.6, "offset": 5.8, "offset_mixed": 5.8} | {"tap": 1796179312793.0, "picture_wait": 69.2, "sound_wait": 81.4, "offset": 12.2, "offset_mixed": 12.2} | {"tap"
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -269.9 ms against its picture without the sink's latency (-269.9 with it), the median 56.8 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 96.0 ms after its picture, the median 56.8 (at most 125 late)
    CHECK FAIL 45-av-sync-picture-wait-max: a tap's first changed picture 51.2 ms after it at the median, 397.7 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 17355: alive (state S, cpu ticks 413 to 432)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796179449510 1796179454390 1796179459661 1796179464956 1796179470225 | tap at 1796179443779 ms: the first sound 5731 ms after it | tap at 1796179449339 ms: the first sound 171 ms after it | tap at 1796179454239 ms: the first sound 151 ms after it | tap at 1796179459496 ms: the first sound 165 ms after it | tap at 1796179464801 ms: the first sound 155 ms after it | tap at 1796179470064 ms: the first sound 161 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796179440499.2 ms by the reads' lowest (1796179440519.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 268 reads, 254 flips | 5 of 6 events paired: the sound 73.4 ms after its picture at the median, from 38.8 to 90.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796179442372.2, 3.8), (1796179475463.1, 14.6), (1796179475514.7, 23.1), (1796179475542.3, 27.4)] | without the sink's latency: from 38.8 to 90.4 | a tap's first changed picture 64.3 ms after it at the median, 142.8 at most | {"tap": 1796179443779.0, "picture_wait": 142.8, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796179449339.0, "picture_wait": 60.5, "sound_wait": 150.9, "offset": 90.4, "offset_mixed": 90.4} | {"tap": 1796179454239.0, "picture_wait": 60.4, "sound_wait"
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 38.8 ms against its picture without the sink's latency (38.8 with it), the median 73.4 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 90.4 ms after its picture, the median 73.4 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 64.3 ms after it at the median, 142.8 at most (at most 250)

### enyo / flash-two-cards — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 5 content frames at +8
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,123-440,421: 3.0 s, flips 69 (23.0/s), changes 68 (22.7/s), reads 70, distinct 68, spacing median 41 p90 74 max 143 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 21499:S (at most 1)
    CHECK ok 23-flash-rate: content 40,123-440,421: 3.0 s, flips 38 (12.7/s), changes 35 (11.7/s), reads 41, distinct 36, spacing median 57 p90 121 max 208 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,123-440,421: 3.0 s, flips 39 (13.0/s), changes 37 (12.3/s), reads 41, distinct 38, spacing median 62 p90 126 max 211 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 21499:R (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,123-440,421: 3.0 s, flips 40 (13.3/s), changes 38 (12.7/s), reads 42, distinct 39, spacing median 58 p90 112 max 272 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 21499:S (at most 1)
    CHECK ok 52-plugin: plugin-container 21499: alive (state S, cpu ticks 3633 to 3755)

### mochi / flash-background-card — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +11 s, 6 content frames at 
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,119-440,417: 3.0 s, flips 49 (16.3/s), changes 48 (16.0/s), reads 52, distinct 49, spacing median 46 p90 131 max 212 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,119-440,417: 2.0 s, flips 48 (24.0/s), changes 48 (24.0/s), reads 49, distinct 49, spacing median 38 p90 68 max 110 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### mochi / flash-lane-beside — pass

    mochi card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +1 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 15]
    CHECK ok 14-flash-rate: content 40,119-440,417: 3.0 s, flips 51 (17.0/s), changes 32 (10.7/s), reads 52, distinct 33, spacing median 56 p90 89 max 109 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,459-340,607: 3.0 s, flips 54 (18.0/s), changes 53 (17.7/s), reads 55, distinct 50, spacing median 55 p90 85 max 142 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,639-340,787: 3.0 s, flips 53 (17.7/s), changes 12 (4.0/s), reads 54, distinct 4, spacing median 54 p90 92 max 147 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,119-440,417: 3.0 s, flips 53 (17.7/s), changes 36 (12.0/s), reads 54, distinct 37, spacing median 58 p90 85 max 119 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 30493: alive (state S, cpu ticks 253 to 281)

### mochi / flash-lane — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,119-440,417: 3.0 s, flips 47 (15.7/s), changes 44 (14.7/s), reads 48, distinct 45, spacing median 66 p90 98 max 148 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,119-440,417: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 66 p90 88 max 179 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,119-440,417: 3.0 s, flips 44 (14.7/s), changes 41 (13.7/s), reads 45, distinct 42, spacing median 61 p90 132 max 171 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 135
    CHECK ok 16-flash-rate: content 40,1-440,283: 3.0 s, flips 47 (15.7/s), changes 31 (10.3/s), reads 48, distinct 32, spacing median 67 p90 96 max 115 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,283: 3.0 s, flips 44 (14.7/s), changes 0 (0.0/s), reads 46, distinct 1, spacing median 66 p90 92 max 207 ms (wanted 0..4/s)

### mochi / flash-sound-close — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (856 856 ) are gone within 2 s; open now: none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### mochi / flash-sound — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31139 rms 21985 frames 45056 hz 440 env 31134,31135,31139,31131,31134,31123, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2942,2951,2948,2956,2950,2914, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mochi / flash-sync-app-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 12692: alive (state S, cpu ticks 444 to 462)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796180084062 1796180087707 1796180091353 1796180094743 1796180098365 1796180102034 1796180105471 1796180109093 1796180112808 1796180116198 | tap at 1796180083728 ms: the first sound 334 ms after it | tap at 1796180087367 ms: the first sound 340 ms after it | tap at 1796180091001 ms: the first sound 352 ms after it | tap at 1796180094374 ms: the first sound 369 ms after it | tap at 1796180098024 ms: the first sound 341 ms after it | tap at 1796180101699 ms: the first sound 335 ms after it | tap at 1796180105097 ms: the first sound 374 ms after it | tap at 1796180108749 ms: the first sound 344 ms after it | tap at 1796180112479 ms: the first sound 329 ms after it | tap at 1796180115862 ms: the first sound 336 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796180082057.6 ms by the reads' lowest (1796180082297.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 343 reads, 327 flips | 10 of 10 events paired: the sound 54.0 ms after its picture at the median, from -14.5 to 93.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796180084810.5, 6.0), (1796180087873.2, 9.7), (1796180131391.7, 12.8), (1796180133902.5, 8.6), (1796180136451.5, 12.5), (1796180138063.0, 22.1), (1796180138092.2, 28.0)] | without the sink's latency: from -14.5 to 93.9 | a tap's first changed picture 52.5 ms after it at the median, 107.8 at most | {"tap": 1796180083728.0, "picture_wait": 107.8, "sound_wait": 93.3, "offset": -14.5, "offset_mixed": -14.5} | {"tap": 1796180087367.0, "picture_wait": 55.8, "sound_wait": 108.8, "offset": 53.0, "of
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -14.5 ms against its picture without the sink's latency (-14.5 with it), the median 54.0 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 93.9 ms after its picture, the median 54.0 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 52.5 ms after it at the median, 107.8 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 17213: alive (state S, cpu ticks 405 to 424)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796180211134 1796180214947 1796180218847 1796180222123 1796180225882 | tap at 1796180207449 ms: the first sound 3685 ms after it | tap at 1796180210968 ms: the first sound 166 ms after it | tap at 1796180214774 ms: the first sound 173 ms after it | tap at 1796180218535 ms: the first sound 312 ms after it | tap at 1796180221966 ms: the first sound 157 ms after it | tap at 1796180225730 ms: the first sound 152 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796180205498.2 ms by the reads' lowest (1796180205523.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 258 reads, 227 flips | 5 of 6 events paired: the sound 61.7 ms after its picture at the median, from 18.5 to 73.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796180218145.3, 3.6), (1796180240298.7, 7.8), (1796180240457.1, 12.9), (1796180240485.1, 17.6), (1796180240515.4, 21.4)] | without the sink's latency: from 18.5 to 73.8 | a tap's first changed picture 78.1 ms after it at the median, 506.4 at most | {"tap": 1796180207449.0, "picture_wait": 506.4, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796180210968.0, "picture_wait": 81.1, "sound_wait": 142.3, "offset": 61.2, "offset_mixed": 61.2} | {"tap": 1796180214774.0, "picture_w
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 18.5 ms against its picture without the sink's latency (18.5 with it), the median 61.7 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 73.8 ms after its picture, the median 61.7 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 78.1 ms after it at the median, 506.4 at most (at most 250)

### mochi / flash-two-cards — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 6 content frames at +
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,119-440,417: 3.0 s, flips 48 (16.0/s), changes 47 (15.7/s), reads 50, distinct 48, spacing median 47 p90 102 max 307 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 21287:S (at most 1)
    CHECK ok 23-flash-rate: content 40,119-440,417: 3.0 s, flips 28 (9.3/s), changes 26 (8.7/s), reads 32, distinct 27, spacing median 76 p90 205 max 360 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,119-440,417: 3.0 s, flips 44 (14.7/s), changes 42 (14.0/s), reads 46, distinct 43, spacing median 61 p90 107 max 236 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 21287:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,119-440,417: 3.0 s, flips 44 (14.7/s), changes 41 (13.7/s), reads 46, distinct 42, spacing median 55 p90 111 max 231 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 21287:R (at most 1)
    CHECK ok 52-plugin: plugin-container 21287: alive (state S, cpu ticks 2322 to 2444)

### mojo / flash-background-card — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +10 s, 9 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,114-440,412: 3.0 s, flips 54 (18.0/s), changes 53 (17.7/s), reads 55, distinct 54, spacing median 46 p90 96 max 141 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,114-440,412: 2.0 s, flips 46 (23.0/s), changes 46 (23.0/s), reads 47, distinct 47, spacing median 39 p90 84 max 135 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### mojo / flash-lane-beside — pass

    mojo card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +1 s, load done at +8 s, 13 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 17]
    CHECK ok 14-flash-rate: content 40,114-440,412: 3.0 s, flips 51 (17.0/s), changes 33 (11.0/s), reads 52, distinct 34, spacing median 54 p90 100 max 123 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,454-340,602: 3.0 s, flips 53 (17.7/s), changes 53 (17.7/s), reads 54, distinct 50, spacing median 56 p90 80 max 106 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,634-340,782: 3.0 s, flips 53 (17.7/s), changes 12 (4.0/s), reads 54, distinct 4, spacing median 54 p90 82 max 98 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,114-440,412: 3.0 s, flips 54 (18.0/s), changes 36 (12.0/s), reads 55, distinct 37, spacing median 51 p90 89 max 111 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 29959: alive (state S, cpu ticks 260 to 288)

### mojo / flash-lane — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +8 s, 17 content frames at +8 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,114-440,412: 3.0 s, flips 44 (14.7/s), changes 40 (13.3/s), reads 45, distinct 41, spacing median 60 p90 113 max 175 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,114-440,412: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 68 p90 100 max 153 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,114-440,412: 3.0 s, flips 47 (15.7/s), changes 43 (14.3/s), reads 48, distinct 44, spacing median 67 p90 96 max 128 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 93
    CHECK ok 16-flash-rate: content 40,1-440,275: 3.0 s, flips 49 (16.3/s), changes 39 (13.0/s), reads 50, distinct 40, spacing median 68 p90 92 max 104 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,275: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 66 p90 107 max 179 ms (wanted 0..4/s)

### mojo / flash-sound-close — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (865 865 ) are gone within 2 s; open now:  
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### mojo / flash-sound — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31139 rms 21984 frames 45056 hz 440 env 31134,31138,31134,31135,31139,31127, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2948,2942,2951,2938,2956,2935, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mojo / flash-sync-app-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 12676: alive (state S, cpu ticks 447 to 465)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796180825171 1796180829049 1796180832973 1796180836898 1796180840868 1796180844792 1796180848438 1796180852408 1796180856379 1796180860373 | tap at 1796180824799 ms: the first sound 372 ms after it | tap at 1796180828722 ms: the first sound 327 ms after it | tap at 1796180832635 ms: the first sound 338 ms after it | tap at 1796180836562 ms: the first sound 336 ms after it | tap at 1796180840509 ms: the first sound 359 ms after it | tap at 1796180844425 ms: the first sound 367 ms after it | tap at 1796180848102 ms: the first sound 336 ms after it | tap at 1796180852083 ms: the first sound 325 ms after it | tap at 1796180856046 ms: the first sound 333 ms after it | tap at 1796180860028 ms: the first sound 345 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796180822805.3 ms by the reads' lowest (1796180823054.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 361 reads, 331 flips | 10 of 10 events paired: the sound 48.8 ms after its picture at the median, from -45.8 to 76.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796180825559.9, 8.3), (1796180831272.2, 12.6), (1796180878623.4, 15.7), (1796180878809.9, 21.3), (1796180878841.5, 29.7)] | without the sink's latency: from -45.8 to 76.6 | a tap's first changed picture 52.0 ms after it at the median, 169.5 at most | {"tap": 1796180824799.0, "picture_wait": 169.5, "sound_wait": 123.7, "offset": -45.8, "offset_mixed": -45.8} | {"tap": 1796180828722.0, "picture_wait": 70.3, "sound_wait": 88.9, "offset": 18.6, "offset_mixed": 18.6} | {"tap": 1796180832635.0, "p
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -45.8 ms against its picture without the sink's latency (-45.8 with it), the median 48.8 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 76.6 ms after its picture, the median 48.8 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 52.0 ms after it at the median, 169.5 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 17095: alive (state S, cpu ticks 409 to 427)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796180949467 1796180953233 1796180957040 1796180961129 1796180964981 | tap at 1796180945510 ms: the first sound 3957 ms after it | tap at 1796180949275 ms: the first sound 192 ms after it | tap at 1796180953041 ms: the first sound 192 ms after it | tap at 1796180956871 ms: the first sound 169 ms after it | tap at 1796180960974 ms: the first sound 155 ms after it | tap at 1796180964822 ms: the first sound 159 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796180943347.8 ms by the reads' lowest (1796180943371.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 265 reads, 241 flips | 5 of 6 events paired: the sound 90.8 ms after its picture at the median, from 55.7 to 96.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796180949787.3, 4.4), (1796180978306.2, 12.4), (1796180978334.5, 17.5), (1796180978364.2, 23.2)] | without the sink's latency: from 55.7 to 96.8 | a tap's first changed picture 76.2 ms after it at the median, 168.6 at most | {"tap": 1796180945510.0, "picture_wait": 168.6, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796180949275.0, "picture_wait": 74.8, "sound_wait": 170.3, "offset": 95.6, "offset_mixed": 95.6} | {"tap": 1796180953041.0, "picture_wait": 72.5, "sound_wait"
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 55.7 ms against its picture without the sink's latency (55.7 with it), the median 90.8 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 96.8 ms after its picture, the median 90.8 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 76.2 ms after it at the median, 168.6 at most (at most 250)

### mojo / flash-two-cards — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +7 s, 5 content frames at +7
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,114-440,412: 3.0 s, flips 59 (19.7/s), changes 59 (19.7/s), reads 61, distinct 60, spacing median 42 p90 86 max 216 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 21090:S (at most 1)
    CHECK ok 23-flash-rate: content 40,114-440,412: 3.0 s, flips 35 (11.7/s), changes 34 (11.3/s), reads 36, distinct 35, spacing median 74 p90 153 max 201 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,114-440,412: 3.0 s, flips 40 (13.3/s), changes 40 (13.3/s), reads 41, distinct 41, spacing median 60 p90 118 max 153 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 21090:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,114-440,412: 3.0 s, flips 43 (14.3/s), changes 43 (14.3/s), reads 46, distinct 44, spacing median 56 p90 85 max 302 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 21090:R (at most 1)
    CHECK ok 52-plugin: plugin-container 21090: alive (state R, cpu ticks 2688 to 2810)

