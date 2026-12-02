# Finger suite report — 2026-12-01T20:31:30

Shells: enyo, mochi, mojo. Scripts: 8. 2369 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| enyo | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 1441: alive (state S, cpu ticks 294 to 322) | cavekit-flash.md R3 |
| enyo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,284: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 64 p90 91 max 181 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| enyo | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| enyo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2955 rms 2057 frames 45056 hz 440 env 2939,2950,2955,2943,2938,2929, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 48.8 ms after it at the median, 104.2 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 67.7 ms after it at the median, 105.5 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 25299: alive (state R, cpu ticks 2176 to 2287); frames: kept/enyo-flash-two-cards-second_.jpg, kept/enyo-flash-two-cards-cardview_-screen.jpg, kept/enyo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mochi | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| mochi | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 2460: alive (state S, cpu ticks 248 to 275) | cavekit-flash.md R3 |
| mochi | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,280: 3.0 s, flips 37 (12.3/s), changes 0 (0.0/s), reads 39, distinct 1, spacing median 67 p90 163 max 207 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mochi | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| mochi | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2059 frames 45056 hz 440 env 2955,2942,2951,2938,2956,2929, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mochi | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 54.5 ms after it at the median, 203.2 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 74.2 ms after it at the median, 490.1 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 26053: alive (state S, cpu ticks 2357 to 2480); frames: kept/mochi-flash-two-cards-second_.jpg, kept/mochi-flash-two-cards-cardview_-screen.jpg, kept/mochi-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mojo | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| mojo | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 2630: alive (state S, cpu ticks 261 to 288) | cavekit-flash.md R3 |
| mojo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,275: 3.0 s, flips 40 (13.3/s), changes 0 (0.0/s), reads 41, distinct 1, spacing median 67 p90 143 max 177 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mojo | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| mojo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2938,2951,2938,2956,2950,2934, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mojo | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -47.5 ms against its picture without the sink's latency (-47.5 with it), the median 61.9 (at most 45 early) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 69.1 ms after it at the median, 200.1 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 26106: alive (state S, cpu ticks 2643 to 2763); frames: kept/mojo-flash-two-cards-second_.jpg, kept/mojo-flash-two-cards-cardview_-screen.jpg, kept/mojo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (207195/187857201) jihad (start) running, process 29332
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (207205/887041940) jihad-mochi (start) running, process 29567
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (207219/833429197) jihad-mojo (start) running, process 29581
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 12 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,123-440,421: 3.0 s, flips 71 (23.7/s), changes 71 (23.7/s), reads 72, distinct 72, spacing median 39 p90 60 max 125 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,123-440,421: 2.0 s, flips 44 (22.0/s), changes 44 (22.0/s), reads 45, distinct 45, spacing median 39 p90 57 max 120 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### enyo / flash-lane-beside — pass

    enyo card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +2 s, load done at +9 s, 3 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 24]
    CHECK ok 14-flash-rate: content 40,123-440,421: 3.0 s, flips 55 (18.3/s), changes 35 (11.7/s), reads 56, distinct 36, spacing median 54 p90 97 max 107 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,463-340,611: 3.0 s, flips 54 (18.0/s), changes 54 (18.0/s), reads 55, distinct 48, spacing median 51 p90 88 max 115 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,643-340,791: 3.0 s, flips 55 (18.3/s), changes 12 (4.0/s), reads 56, distinct 4, spacing median 53 p90 95 max 100 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,123-440,421: 3.0 s, flips 54 (18.0/s), changes 38 (12.7/s), reads 55, distinct 39, spacing median 53 p90 87 max 101 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 1441: alive (state S, cpu ticks 294 to 322)

### enyo / flash-lane — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +2 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off th
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,123-440,421: 3.0 s, flips 47 (15.7/s), changes 44 (14.7/s), reads 48, distinct 45, spacing median 55 p90 111 max 150 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,123-440,421: 3.0 s, flips 44 (14.7/s), changes 0 (0.0/s), reads 45, distinct 1, spacing median 65 p90 121 max 162 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,123-440,421: 3.0 s, flips 48 (16.0/s), changes 44 (14.7/s), reads 49, distinct 45, spacing median 66 p90 95 max 135 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 138
    CHECK ok 16-flash-rate: content 40,1-440,284: 3.0 s, flips 48 (16.0/s), changes 44 (14.7/s), reads 49, distinct 44, spacing median 67 p90 98 max 127 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,284: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 64 p90 91 max 181 ms (wanted 0..4/s)

### enyo / flash-sound-close — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 21 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (808 808 ) are gone within 2 s; open now: none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### enyo / flash-sound — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 21 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31137 rms 21985 frames 45056 hz 440 env 31136,31137,31136,31135,31133,31132, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2955 rms 2057 frames 45056 hz 440 env 2939,2950,2955,2943,2938,2929, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### enyo / flash-sync-app-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 16770: alive (state S, cpu ticks 426 to 441)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796175581304 1796175586342 1796175591567 1796175596745 1796175602155 1796175607217 1796175612442 1796175617666 1796175622682 1796175627581 | tap at 1796175580953 ms: the first sound 351 ms after it | tap at 1796175585993 ms: the first sound 349 ms after it | tap at 1796175591188 ms: the first sound 379 ms after it | tap at 1796175596436 ms: the first sound 309 ms after it | tap at 1796175601816 ms: the first sound 339 ms after it | tap at 1796175606892 ms: the first sound 325 ms after it | tap at 1796175612104 ms: the first sound 338 ms after it | tap at 1796175617356 ms: the first sound 310 ms after it | tap at 1796175622323 ms: the first sound 359 ms after it | tap at 1796175627245 ms: the first sound 336 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796175577684.0 ms by the reads' lowest (1796175577916.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 383 reads, 336 flips | 10 of 10 events paired: the sound 58.0 ms after its picture at the median, from 14.3 to 101.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796175577939.9, 81.1), (1796175578524.3, 39.9), (1796175578558.5, 3.2), (1796175633489.7, 8.2), (1796175633680.2, 13.0), (1796175633710.5, 20.0)] | without the sink's latency: from 14.3 to 101.4 | a tap's first changed picture 48.8 ms after it at the median, 104.2 at most | {"tap": 1796175580953.0, "picture_wait": 104.2, "sound_wait": 118.6, "offset": 14.3, "offset_mixed": 14.3} | {"tap": 1796175585993.0, "picture_wait": 46.4, "sound_wait": 117.9, "offset": 71.4, "offset_mixed": 71.4} | {"ta
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 14.3 ms against its picture without the sink's latency (14.3 with it), the median 58.0 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 101.4 ms after its picture, the median 58.0 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 48.8 ms after it at the median, 104.2 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 21218: alive (state S, cpu ticks 427 to 447)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796175714597 1796175720035 1796175725375 1796175730648 1796175735870 | tap at 1796175708763 ms: the first sound 5834 ms after it | tap at 1796175714455 ms: the first sound 142 ms after it | tap at 1796175719901 ms: the first sound 134 ms after it | tap at 1796175725218 ms: the first sound 157 ms after it | tap at 1796175730509 ms: the first sound 139 ms after it | tap at 1796175735744 ms: the first sound 126 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796175705570.9 ms by the reads' lowest (1796175705597.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 283 reads, 260 flips | 5 of 6 events paired: the sound 48.6 ms after its picture at the median, from 27.2 to 67.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796175716281.2, 3.2), (1796175740502.7, 9.0), (1796175740534.2, 17.3), (1796175740612.8, 26.2)] | without the sink's latency: from 27.2 to 67.8 | a tap's first changed picture 67.7 ms after it at the median, 105.5 at most | {"tap": 1796175708763.0, "picture_wait": 105.5, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796175714455.0, "picture_wait": 71.0, "sound_wait": 117.2, "offset": 46.1, "offset_mixed": 46.1} | {"tap": 1796175719901.0, "picture_wait": 57.1, "sound_wait":
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 27.2 ms against its picture without the sink's latency (27.2 with it), the median 48.6 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 67.8 ms after its picture, the median 48.6 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 67.7 ms after it at the median, 105.5 at most (at most 250)

### enyo / flash-two-cards — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s, 4 content frames at +8
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,123-440,421: 3.0 s, flips 53 (17.7/s), changes 53 (17.7/s), reads 54, distinct 54, spacing median 45 p90 96 max 184 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 25299:S (at most 1)
    CHECK ok 23-flash-rate: content 40,123-440,421: 3.0 s, flips 30 (10.0/s), changes 28 (9.3/s), reads 33, distinct 29, spacing median 84 p90 190 max 301 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,123-440,421: 3.0 s, flips 42 (14.0/s), changes 42 (14.0/s), reads 43, distinct 43, spacing median 62 p90 97 max 164 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 25299:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,123-440,421: 3.0 s, flips 45 (15.0/s), changes 44 (14.7/s), reads 47, distinct 45, spacing median 55 p90 102 max 233 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 25299:S (at most 1)
    CHECK ok 52-plugin: plugin-container 25299: alive (state R, cpu ticks 2176 to 2287)

### mochi / flash-background-card — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +11 s, 7 content frames at 
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,119-440,417: 3.0 s, flips 59 (19.7/s), changes 57 (19.0/s), reads 60, distinct 58, spacing median 40 p90 87 max 160 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,119-440,417: 2.0 s, flips 44 (22.0/s), changes 44 (22.0/s), reads 45, distinct 45, spacing median 40 p90 63 max 208 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### mochi / flash-lane-beside — pass

    mochi card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +2 s, load done at +9 s, 4 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 14]
    CHECK ok 14-flash-rate: content 40,119-440,417: 3.0 s, flips 47 (15.7/s), changes 26 (8.7/s), reads 50, distinct 27, spacing median 55 p90 86 max 110 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,459-340,607: 3.0 s, flips 55 (18.3/s), changes 55 (18.3/s), reads 56, distinct 53, spacing median 53 p90 88 max 103 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,639-340,787: 3.0 s, flips 53 (17.7/s), changes 12 (4.0/s), reads 54, distinct 4, spacing median 53 p90 94 max 166 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,119-440,417: 3.0 s, flips 53 (17.7/s), changes 33 (11.0/s), reads 54, distinct 34, spacing median 53 p90 101 max 119 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 2460: alive (state S, cpu ticks 248 to 275)

### mochi / flash-lane — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +2 s, load done at +9 s, 15 content frames at +9 s; the GPU path, frames off 
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,119-440,417: 3.0 s, flips 42 (14.0/s), changes 40 (13.3/s), reads 43, distinct 41, spacing median 53 p90 128 max 175 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,119-440,417: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 67 p90 134 max 174 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,119-440,417: 3.0 s, flips 48 (16.0/s), changes 43 (14.3/s), reads 49, distinct 44, spacing median 56 p90 95 max 163 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 138
    CHECK ok 16-flash-rate: content 40,1-440,280: 3.0 s, flips 47 (15.7/s), changes 27 (9.0/s), reads 49, distinct 28, spacing median 58 p90 123 max 206 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,280: 3.0 s, flips 37 (12.3/s), changes 0 (0.0/s), reads 39, distinct 1, spacing median 67 p90 163 max 207 ms (wanted 0..4/s)

### mochi / flash-sound-close — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +9 s, 15 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (817 817 ) are gone within 2 s; open now: none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### mochi / flash-sound — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31139 rms 21983 frames 45056 hz 440 env 31134,31139,31130,31134,31128,31128, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2059 frames 45056 hz 440 env 2955,2942,2951,2938,2956,2929, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mochi / flash-sync-app-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 17299: alive (state S, cpu ticks 441 to 456)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796176331940 1796176335632 1796176339045 1796176342853 1796176346545 1796176350028 1796176353511 1796176357319 1796176361150 1796176364912 | tap at 1796176331523 ms: the first sound 417 ms after it | tap at 1796176335263 ms: the first sound 369 ms after it | tap at 1796176338724 ms: the first sound 321 ms after it | tap at 1796176342505 ms: the first sound 348 ms after it | tap at 1796176346207 ms: the first sound 338 ms after it | tap at 1796176349706 ms: the first sound 322 ms after it | tap at 1796176353196 ms: the first sound 315 ms after it | tap at 1796176357002 ms: the first sound 317 ms after it | tap at 1796176360801 ms: the first sound 349 ms after it | tap at 1796176364565 ms: the first sound 347 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796176329474.8 ms by the reads' lowest (1796176329707.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 344 reads, 325 flips | 10 of 10 events paired: the sound 49.2 ms after its picture at the median, from -18.7 to 85.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796176335271.4, 3.4), (1796176384984.9, 6.9), (1796176385472.6, 14.5), (1796176385501.9, 20.6)] | without the sink's latency: from -18.7 to 85.9 | a tap's first changed picture 54.5 ms after it at the median, 203.2 at most | {"tap": 1796176331523.0, "picture_wait": 203.2, "sound_wait": 184.5, "offset": -18.7, "offset_mixed": -18.7} | {"tap": 1796176335263.0, "picture_wait": 52.7, "sound_wait": 138.6, "offset": 85.9, "offset_mixed": 85.9} | {"tap": 1796176338724.0, "picture_wait": 46.0, "soun
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -18.7 ms against its picture without the sink's latency (-18.7 with it), the median 49.2 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 85.9 ms after its picture, the median 49.2 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 54.5 ms after it at the median, 203.2 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 21936: alive (state S, cpu ticks 412 to 431)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796176462704 1796176466423 1796176470022 1796176473599 1796176477080 | tap at 1796176459001 ms: the first sound 3703 ms after it | tap at 1796176462525 ms: the first sound 179 ms after it | tap at 1796176466273 ms: the first sound 150 ms after it | tap at 1796176469861 ms: the first sound 161 ms after it | tap at 1796176473425 ms: the first sound 174 ms after it | tap at 1796176476922 ms: the first sound 158 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796176457350.2 ms by the reads' lowest (1796176457381.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 259 reads, 242 flips | 5 of 6 events paired: the sound 63.0 ms after its picture at the median, from 55.9 to 68.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796176471519.9, 3.6), (1796176492310.1, 16.1), (1796176492389.7, 23.8)] | without the sink's latency: from 55.9 to 68.7 | a tap's first changed picture 74.2 ms after it at the median, 490.1 at most | {"tap": 1796176459001.0, "picture_wait": 490.1, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796176462525.0, "picture_wait": 81.7, "sound_wait": 149.8, "offset": 68.1, "offset_mixed": 68.1} | {"tap": 1796176466273.0, "picture_wait": 62.7, "sound_wait": 121.0, "offset": 58.3, 
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 55.9 ms against its picture without the sink's latency (55.9 with it), the median 63.0 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 68.7 ms after its picture, the median 63.0 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 74.2 ms after it at the median, 490.1 at most (at most 250)

### mochi / flash-two-cards — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 8 content frames at +
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,119-440,417: 3.0 s, flips 47 (15.7/s), changes 45 (15.0/s), reads 49, distinct 46, spacing median 55 p90 108 max 235 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 26053:S (at most 1)
    CHECK ok 23-flash-rate: content 40,119-440,417: 3.0 s, flips 26 (8.7/s), changes 22 (7.3/s), reads 30, distinct 23, spacing median 94 p90 206 max 358 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,119-440,417: 3.0 s, flips 39 (13.0/s), changes 38 (12.7/s), reads 41, distinct 39, spacing median 62 p90 143 max 216 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 26053:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,119-440,417: 3.0 s, flips 45 (15.0/s), changes 41 (13.7/s), reads 46, distinct 42, spacing median 56 p90 119 max 142 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 26053:S (at most 1)
    CHECK ok 52-plugin: plugin-container 26053: alive (state S, cpu ticks 2357 to 2480)

### mojo / flash-background-card — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +9 s, 4 content frames at +1
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,114-440,412: 3.0 s, flips 62 (20.7/s), changes 62 (20.7/s), reads 64, distinct 63, spacing median 41 p90 85 max 225 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,114-440,412: 2.0 s, flips 48 (24.0/s), changes 48 (24.0/s), reads 49, distinct 49, spacing median 39 p90 56 max 120 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### mojo / flash-lane-beside — pass

    mojo card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 17]
    CHECK ok 14-flash-rate: content 40,114-440,412: 3.0 s, flips 54 (18.0/s), changes 31 (10.3/s), reads 55, distinct 32, spacing median 52 p90 87 max 140 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,454-340,602: 3.0 s, flips 55 (18.3/s), changes 55 (18.3/s), reads 56, distinct 51, spacing median 55 p90 83 max 96 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,634-340,782: 3.0 s, flips 56 (18.7/s), changes 12 (4.0/s), reads 57, distinct 4, spacing median 51 p90 84 max 96 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,114-440,412: 3.0 s, flips 54 (18.0/s), changes 36 (12.0/s), reads 55, distinct 37, spacing median 50 p90 89 max 131 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 2630: alive (state S, cpu ticks 261 to 288)

### mojo / flash-lane — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,114-440,412: 3.0 s, flips 44 (14.7/s), changes 41 (13.7/s), reads 45, distinct 42, spacing median 61 p90 131 max 153 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,114-440,412: 3.0 s, flips 45 (15.0/s), changes 0 (0.0/s), reads 46, distinct 1, spacing median 65 p90 97 max 147 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,114-440,412: 3.0 s, flips 48 (16.0/s), changes 44 (14.7/s), reads 49, distinct 45, spacing median 66 p90 99 max 126 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 93
    CHECK ok 16-flash-rate: content 40,1-440,275: 3.0 s, flips 47 (15.7/s), changes 36 (12.0/s), reads 48, distinct 37, spacing median 67 p90 98 max 133 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,275: 3.0 s, flips 40 (13.3/s), changes 0 (0.0/s), reads 41, distinct 1, spacing median 67 p90 143 max 177 ms (wanted 0..4/s)

### mojo / flash-sound-close — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +8 s, 16 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (826 826 ) are gone within 2 s; open now: none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### mojo / flash-sound — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31139 rms 21985 frames 45056 hz 440 env 31138,31134,31135,31139,31130,31127, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2938,2951,2938,2956,2950,2934, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mojo / flash-sync-app-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 17320: alive (state S, cpu ticks 447 to 468)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796177092139 1796177095947 1796177100033 1796177103726 1796177107812 1796177111783 1796177115568 1796177119283 1796177123346 1796177127549 | tap at 1796177091787 ms: the first sound 352 ms after it | tap at 1796177095595 ms: the first sound 352 ms after it | tap at 1796177099687 ms: the first sound 346 ms after it | tap at 1796177103362 ms: the first sound 364 ms after it | tap at 1796177107431 ms: the first sound 381 ms after it | tap at 1796177111455 ms: the first sound 328 ms after it | tap at 1796177115213 ms: the first sound 355 ms after it | tap at 1796177118924 ms: the first sound 359 ms after it | tap at 1796177123046 ms: the first sound 300 ms after it | tap at 1796177127229 ms: the first sound 320 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796177089517.3 ms by the reads' lowest (1796177089757.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 357 reads, 337 flips | 10 of 10 events paired: the sound 61.9 ms after its picture at the median, from -47.5 to 95.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796177092273.2, 4.0), (1796177101788.6, 7.8), (1796177144399.7, 11.2), (1796177145518.6, 18.0), (1796177145549.1, 25.3)] | without the sink's latency: from -47.5 to 95.3 | a tap's first changed picture 52.2 ms after it at the median, 158.5 at most | {"tap": 1796177091787.0, "picture_wait": 158.5, "sound_wait": 111.0, "offset": -47.5, "offset_mixed": -47.5} | {"tap": 1796177095595.0, "picture_wait": 46.2, "sound_wait": 117.3, "offset": 71.1, "offset_mixed": 71.1} | {"tap": 1796177099687.0, "p
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -47.5 ms against its picture without the sink's latency (-47.5 with it), the median 61.9 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 95.3 ms after its picture, the median 61.9 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 52.2 ms after it at the median, 158.5 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 21862: alive (state S, cpu ticks 409 to 429)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796177219386 1796177223547 1796177227749 1796177231815 1796177235737 | tap at 1796177215360 ms: the first sound 4026 ms after it | tap at 1796177219184 ms: the first sound 202 ms after it | tap at 1796177223392 ms: the first sound 155 ms after it | tap at 1796177227580 ms: the first sound 169 ms after it | tap at 1796177231660 ms: the first sound 155 ms after it | tap at 1796177235591 ms: the first sound 146 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796177213311.7 ms by the reads' lowest (1796177213337.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 260 reads, 243 flips | 5 of 6 events paired: the sound 69.6 ms after its picture at the median, from 58.2 to 111.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796177218310.8, 3.7), (1796177248270.9, 13.1), (1796177248301.3, 20.4), (1796177248330.0, 25.8), (1796177248358.0, 30.5)] | without the sink's latency: from 58.2 to 111.6 | a tap's first changed picture 69.1 ms after it at the median, 200.1 at most | {"tap": 1796177215360.0, "picture_wait": 200.1, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796177219184.0, "picture_wait": 68.2, "sound_wait": 179.8, "offset": 111.6, "offset_mixed": 111.6} | {"tap": 1796177223392.0, "pict
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 58.2 ms against its picture without the sink's latency (58.2 with it), the median 69.6 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 111.6 ms after its picture, the median 69.6 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 69.1 ms after it at the median, 200.1 at most (at most 250)

### mojo / flash-two-cards — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +7 s, 6 content frames at +7
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,114-440,412: 3.0 s, flips 42 (14.0/s), changes 42 (14.0/s), reads 45, distinct 43, spacing median 57 p90 125 max 455 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 26106:S (at most 1)
    CHECK ok 23-flash-rate: content 40,114-440,412: 3.0 s, flips 35 (11.7/s), changes 32 (10.7/s), reads 37, distinct 33, spacing median 79 p90 122 max 232 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,114-440,412: 3.0 s, flips 45 (15.0/s), changes 41 (13.7/s), reads 46, distinct 42, spacing median 53 p90 121 max 188 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 26106:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,114-440,412: 3.0 s, flips 38 (12.7/s), changes 36 (12.0/s), reads 40, distinct 37, spacing median 60 p90 144 max 216 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 26106:S (at most 1)
    CHECK ok 52-plugin: plugin-container 26106: alive (state S, cpu ticks 2643 to 2763)

