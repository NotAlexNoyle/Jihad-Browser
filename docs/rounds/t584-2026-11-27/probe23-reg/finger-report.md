# Finger suite report — 2026-12-01T07:30:16

Shells: enyo, mochi, mojo. Scripts: 8. 2508 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| enyo | flash-lane-beside | **fail** | 6 ok, 1 failed | CHECK FAIL 14-flash-rate: content 40,123-440,421: 3.0 s, flips 45 (15.0/s), changes 19 (6.3/s), reads 47, distinct 20, spacing median 63 p90 101 max 266 ms (wanted 8..100/s); frames: kept/enyo-flash-lane-beside-14-flash-rate_.jpg | cavekit-flash.md R3 |
| enyo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,287: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 68 p90 100 max 144 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| enyo | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| enyo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2942,2951,2948,2956,2950,2914, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 54.5 ms after it at the median, 114.8 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 66.8 ms after it at the median, 128.2 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 16952: alive (state R, cpu ticks 2729 to 2858); frames: kept/enyo-flash-two-cards-second_.jpg, kept/enyo-flash-two-cards-cardview_-screen.jpg, kept/enyo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mochi | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| mochi | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 25735: alive (state S, cpu ticks 274 to 303) | cavekit-flash.md R3 |
| mochi | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,278: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 45, distinct 1, spacing median 66 p90 108 max 206 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mochi | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| mochi | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2957 rms 2057 frames 45056 hz 440 env 2950,2955,2943,2942,2951,2957, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mochi | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 47.8 ms after it at the median, 76.8 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 62.3 ms after it at the median, 300.6 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 16564: alive (state S, cpu ticks 2874 to 2999); frames: kept/mochi-flash-two-cards-second_.jpg, kept/mochi-flash-two-cards-cardview_-screen.jpg, kept/mochi-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mojo | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| mojo | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 25543: alive (state S, cpu ticks 262 to 289) | cavekit-flash.md R3 |
| mojo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,275: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 68 p90 93 max 180 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mojo | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| mojo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2951,2948,2956,2950,2948,2940, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mojo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 45.7 ms after it at the median, 154.3 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 64.2 ms after it at the median, 141.7 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 17005: alive (state R, cpu ticks 3188 to 3315); frames: kept/mojo-flash-two-cards-second_.jpg, kept/mojo-flash-two-cards-cardview_-screen.jpg, kept/mojo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (160459/78450996) jihad (start) running, process 20400
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (160471/310970254) jihad-mochi (start) running, process 19930
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (160484/824275583) jihad-mojo (start) running, process 20517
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 6 content frames at +9
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,123-440,421: 3.0 s, flips 52 (17.3/s), changes 52 (17.3/s), reads 54, distinct 53, spacing median 41 p90 112 max 247 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,123-440,421: 2.0 s, flips 38 (19.0/s), changes 38 (19.0/s), reads 40, distinct 39, spacing median 36 p90 98 max 280 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### enyo / flash-lane-beside — fail

    enyo card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +2 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 20]
    CHECK FAIL 14-flash-rate: content 40,123-440,421: 3.0 s, flips 45 (15.0/s), changes 19 (6.3/s), reads 47, distinct 20, spacing median 63 p90 101 max 266 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,463-340,611: 3.0 s, flips 57 (19.0/s), changes 56 (18.7/s), reads 58, distinct 53, spacing median 51 p90 81 max 168 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,643-340,791: 3.0 s, flips 58 (19.3/s), changes 12 (4.0/s), reads 59, distinct 4, spacing median 52 p90 80 max 94 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,123-440,421: 3.0 s, flips 58 (19.3/s), changes 33 (11.0/s), reads 59, distinct 34, spacing median 49 p90 84 max 133 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 26235: alive (state S, cpu ticks 231 to 260)

### enyo / flash-lane — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off th
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,123-440,421: 3.0 s, flips 46 (15.3/s), changes 41 (13.7/s), reads 48, distinct 42, spacing median 68 p90 100 max 207 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,123-440,421: 3.0 s, flips 39 (13.0/s), changes 0 (0.0/s), reads 40, distinct 1, spacing median 68 p90 142 max 173 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,123-440,421: 3.0 s, flips 47 (15.7/s), changes 43 (14.3/s), reads 48, distinct 44, spacing median 53 p90 112 max 168 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 135
    CHECK ok 16-flash-rate: content 40,1-440,287: 3.0 s, flips 47 (15.7/s), changes 30 (10.0/s), reads 48, distinct 31, spacing median 60 p90 105 max 129 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,287: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 68 p90 100 max 144 ms (wanted 0..4/s)

### enyo / flash-sound-close — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 5 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (494 494 ) are gone within 2 s; open now: none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### enyo / flash-sound — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31138 rms 21983 frames 45056 hz 440 env 31134,31137,31132,31132,31138,31128, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2942,2951,2948,2956,2950,2914, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### enyo / flash-sync-app-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 8354: alive (state S, cpu ticks 445 to 464)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796128668586 1796128672487 1796128676133 1796128679987 1796128683958 1796128687673 1796128691644 1796128695359 1796128699422 1796128703463 | tap at 1796128668246 ms: the first sound 340 ms after it | tap at 1796128672151 ms: the first sound 336 ms after it | tap at 1796128675792 ms: the first sound 341 ms after it | tap at 1796128679664 ms: the first sound 323 ms after it | tap at 1796128683656 ms: the first sound 302 ms after it | tap at 1796128687346 ms: the first sound 327 ms after it | tap at 1796128691298 ms: the first sound 346 ms after it | tap at 1796128695008 ms: the first sound 351 ms after it | tap at 1796128699054 ms: the first sound 368 ms after it | tap at 1796128703107 ms: the first sound 356 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796128665263.0 ms by the reads' lowest (1796128665498.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 367 reads, 345 flips | 10 of 10 events paired: the sound 49.3 ms after its picture at the median, from -9.5 to 74.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796128665521.3, 83.9), (1796128665794.5, 8.8), (1796128675788.7, 3.4), (1796128679599.0, 6.4), (1796128682159.2, 3.0), (1796128721071.9, 6.6), (1796128721259.4, 13.1), (1796128721289.3, 19.8)] | without the sink's latency: from -9.5 to 74.9 | a tap's first changed picture 54.5 ms after it at the median, 114.8 at most | {"tap": 1796128668246.0, "picture_wait": 114.8, "sound_wait": 105.2, "offset": -9.5, "offset_mixed": -9.5} | {"tap": 1796128672151.0, "picture_wait": 42.8, "sound_wait": 101.9,
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -9.5 ms against its picture without the sink's latency (-9.5 with it), the median 49.3 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 74.9 ms after its picture, the median 49.3 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 54.5 ms after it at the median, 114.8 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 12845: alive (state S, cpu ticks 399 to 417)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796128798527 1796128802665 1796128806751 1796128810770 1796128814854 | tap at 1796128794321 ms: the first sound 4206 ms after it | tap at 1796128798396 ms: the first sound 131 ms after it | tap at 1796128802492 ms: the first sound 173 ms after it | tap at 1796128806572 ms: the first sound 179 ms after it | tap at 1796128810626 ms: the first sound 144 ms after it | tap at 1796128814681 ms: the first sound 173 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796128791841.3 ms by the reads' lowest (1796128791864.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 261 reads, 253 flips | 5 of 6 events paired: the sound 87.0 ms after its picture at the median, from 37.2 to 98.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796128808867.1, 3.4), (1796128826609.3, 7.7), (1796128826637.0, 12.2), (1796128826668.1, 16.0), (1796128826856.3, 21.0)] | without the sink's latency: from 37.2 to 98.8 | a tap's first changed picture 66.8 ms after it at the median, 128.2 at most | {"tap": 1796128794321.0, "picture_wait": 128.2, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796128798396.0, "picture_wait": 71.6, "sound_wait": 108.8, "offset": 37.2, "offset_mixed": 37.2} | {"tap": 1796128802492.0, "picture_w
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 37.2 ms against its picture without the sink's latency (37.2 with it), the median 87.0 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 98.8 ms after its picture, the median 87.0 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 66.8 ms after it at the median, 128.2 at most (at most 250)

### enyo / flash-two-cards — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 8 content frames at +9
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,123-440,421: 3.0 s, flips 50 (16.7/s), changes 49 (16.3/s), reads 53, distinct 50, spacing median 46 p90 105 max 244 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 16952:S (at most 1)
    CHECK ok 23-flash-rate: content 40,123-440,421: 3.0 s, flips 38 (12.7/s), changes 38 (12.7/s), reads 39, distinct 39, spacing median 65 p90 141 max 164 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,123-440,421: 3.0 s, flips 50 (16.7/s), changes 48 (16.0/s), reads 51, distinct 49, spacing median 50 p90 92 max 125 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 16952:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,123-440,421: 3.0 s, flips 43 (14.3/s), changes 42 (14.0/s), reads 44, distinct 43, spacing median 57 p90 104 max 144 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 16952:S (at most 1)
    CHECK ok 52-plugin: plugin-container 16952: alive (state R, cpu ticks 2729 to 2858)

### mochi / flash-background-card — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +11 s, 11 content frames at
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,119-440,417: 3.0 s, flips 66 (22.0/s), changes 65 (21.7/s), reads 67, distinct 66, spacing median 40 p90 76 max 171 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,119-440,417: 2.0 s, flips 37 (18.5/s), changes 37 (18.5/s), reads 38, distinct 38, spacing median 37 p90 112 max 150 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### mochi / flash-lane-beside — pass

    mochi card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +2 s, load done at +10 s, 10 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 21]
    CHECK ok 14-flash-rate: content 40,119-440,417: 3.0 s, flips 57 (19.0/s), changes 37 (12.3/s), reads 58, distinct 38, spacing median 46 p90 87 max 110 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,459-340,607: 3.0 s, flips 56 (18.7/s), changes 56 (18.7/s), reads 57, distinct 53, spacing median 53 p90 81 max 117 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,639-340,787: 3.0 s, flips 56 (18.7/s), changes 12 (4.0/s), reads 57, distinct 4, spacing median 47 p90 95 max 135 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,119-440,417: 3.0 s, flips 55 (18.3/s), changes 38 (12.7/s), reads 56, distinct 39, spacing median 53 p90 85 max 154 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 25735: alive (state S, cpu ticks 274 to 303)

### mochi / flash-lane — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +2 s, load done at +10 s, 16 content frames at +10 s; the GPU path, frames of
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,119-440,417: 3.0 s, flips 46 (15.3/s), changes 43 (14.3/s), reads 47, distinct 44, spacing median 53 p90 131 max 156 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,119-440,417: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 68 p90 129 max 151 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,119-440,417: 3.0 s, flips 47 (15.7/s), changes 44 (14.7/s), reads 48, distinct 45, spacing median 67 p90 90 max 102 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 140
    CHECK ok 16-flash-rate: content 40,1-440,278: 3.0 s, flips 49 (16.3/s), changes 40 (13.3/s), reads 50, distinct 41, spacing median 66 p90 100 max 124 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,278: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 45, distinct 1, spacing median 66 p90 108 max 206 ms (wanted 0..4/s)

### mochi / flash-sound-close — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (503 503 ) are gone within 2 s; open now:  
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### mochi / flash-sound — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 12 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31144 rms 21987 frames 45056 hz 440 env 31144,31139,31133,31135,31134,31124, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2957 rms 2057 frames 45056 hz 440 env 2950,2955,2943,2942,2951,2957, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mochi / flash-sync-app-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 7968: alive (state S, cpu ticks 444 to 464)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796129477048 1796129481274 1796129485685 1796129489819 1796129494184 1796129498642 1796129503100 1796129507117 1796129511599 1796129515941 | tap at 1796129476700 ms: the first sound 348 ms after it | tap at 1796129480961 ms: the first sound 313 ms after it | tap at 1796129485348 ms: the first sound 337 ms after it | tap at 1796129489473 ms: the first sound 346 ms after it | tap at 1796129493850 ms: the first sound 334 ms after it | tap at 1796129498285 ms: the first sound 357 ms after it | tap at 1796129502756 ms: the first sound 344 ms after it | tap at 1796129506787 ms: the first sound 330 ms after it | tap at 1796129511234 ms: the first sound 365 ms after it | tap at 1796129515626 ms: the first sound 315 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796129473939.5 ms by the reads' lowest (1796129474177.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 345 reads, 330 flips | 10 of 10 events paired: the sound 53.8 ms after its picture at the median, from 29.1 to 86.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796129474200.4, 82.6), (1796129474252.1, 20.5), (1796129474327.2, 7.0), (1796129479247.4, 3.6), (1796129489098.0, 6.6), (1796129496497.5, 3.6), (1796129529476.8, 9.9), (1796129529937.0, 14.3)] | without the sink's latency: from 29.1 to 86.7 | a tap's first changed picture 47.8 ms after it at the median, 76.8 at most | {"tap": 1796129476700.0, "picture_wait": 76.8, "sound_wait": 110.0, "offset": 33.1, "offset_mixed": 33.1} | {"tap": 1796129480961.0, "picture_wait": 47.9, "sound_wait": 77.0, "o
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 29.1 ms against its picture without the sink's latency (29.1 with it), the median 53.8 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 86.7 ms after its picture, the median 53.8 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 47.8 ms after it at the median, 76.8 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 12528: alive (state S, cpu ticks 410 to 430)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796129609556 1796129614065 1796129618197 1796129622379 1796129626556 | tap at 1796129605174 ms: the first sound 4382 ms after it | tap at 1796129609365 ms: the first sound 191 ms after it | tap at 1796129613871 ms: the first sound 194 ms after it | tap at 1796129618010 ms: the first sound 187 ms after it | tap at 1796129622222 ms: the first sound 157 ms after it | tap at 1796129626413 ms: the first sound 143 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796129602523.2 ms by the reads' lowest (1796129602545.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 252 reads, 244 flips | 5 of 6 events paired: the sound 105.0 ms after its picture at the median, from 42.9 to 115.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796129603387.7, 3.4), (1796129637127.7, 6.7), (1796129637155.3, 11.1), (1796129637485.6, 16.2), (1796129637535.6, 19.9), (1796129637567.7, 28.7)] | without the sink's latency: from 42.9 to 115.8 | a tap's first changed picture 62.3 ms after it at the median, 300.6 at most | {"tap": 1796129605174.0, "picture_wait": 300.6, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796129609365.0, "picture_wait": 64.1, "sound_wait": 169.1, "offset": 105.0, "offset_mixed": 105.0} | {"tap
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 42.9 ms against its picture without the sink's latency (42.9 with it), the median 105.0 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 115.8 ms after its picture, the median 105.0 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 62.3 ms after it at the median, 300.6 at most (at most 250)

### mochi / flash-two-cards — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 10 content frames at 
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,119-440,417: 3.0 s, flips 65 (21.7/s), changes 65 (21.7/s), reads 67, distinct 66, spacing median 40 p90 81 max 229 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 16564:S (at most 1)
    CHECK ok 23-flash-rate: content 40,119-440,417: 3.0 s, flips 47 (15.7/s), changes 44 (14.7/s), reads 48, distinct 45, spacing median 56 p90 108 max 144 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,119-440,417: 3.0 s, flips 48 (16.0/s), changes 48 (16.0/s), reads 50, distinct 49, spacing median 50 p90 105 max 222 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 16564:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,119-440,417: 3.0 s, flips 42 (14.0/s), changes 42 (14.0/s), reads 43, distinct 43, spacing median 52 p90 121 max 199 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 16564:S (at most 1)
    CHECK ok 52-plugin: plugin-container 16564: alive (state S, cpu ticks 2874 to 2999)

### mojo / flash-background-card — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +9 s, 4 content frames at +9
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,114-440,412: 3.0 s, flips 59 (19.7/s), changes 59 (19.7/s), reads 60, distinct 60, spacing median 49 p90 85 max 169 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,114-440,412: 2.0 s, flips 38 (19.0/s), changes 38 (19.0/s), reads 39, distinct 39, spacing median 29 p90 117 max 198 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### mojo / flash-lane-beside — pass

    mojo card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +1 s, load done at +8 s, 14 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 28]
    CHECK ok 14-flash-rate: content 40,114-440,412: 3.0 s, flips 58 (19.3/s), changes 38 (12.7/s), reads 59, distinct 39, spacing median 51 p90 71 max 175 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,454-340,602: 3.0 s, flips 57 (19.0/s), changes 57 (19.0/s), reads 58, distinct 55, spacing median 51 p90 81 max 111 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,634-340,782: 3.0 s, flips 58 (19.3/s), changes 12 (4.0/s), reads 59, distinct 4, spacing median 49 p90 85 max 141 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,114-440,412: 3.0 s, flips 56 (18.7/s), changes 39 (13.0/s), reads 57, distinct 40, spacing median 51 p90 83 max 104 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 25543: alive (state S, cpu ticks 262 to 289)

### mojo / flash-lane — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off th
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,114-440,412: 3.0 s, flips 45 (15.0/s), changes 43 (14.3/s), reads 46, distinct 44, spacing median 62 p90 104 max 141 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,114-440,412: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 66 p90 129 max 180 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,114-440,412: 3.0 s, flips 47 (15.7/s), changes 44 (14.7/s), reads 48, distinct 45, spacing median 67 p90 92 max 131 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 93
    CHECK ok 16-flash-rate: content 40,1-440,275: 3.0 s, flips 47 (15.7/s), changes 40 (13.3/s), reads 48, distinct 41, spacing median 67 p90 97 max 151 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,275: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 68 p90 93 max 180 ms (wanted 0..4/s)

### mojo / flash-sound-close — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (512 512 ) are gone within 2 s; open now: none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### mojo / flash-sound — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31136 rms 21987 frames 45056 hz 440 env 31134,31136,31133,31133,31136,31134, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2951,2948,2956,2950,2948,2940, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mojo / flash-sync-app-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 8297: alive (state S, cpu ticks 439 to 457)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796130319662 1796130324399 1796130328857 1796130333269 1796130338006 1796130342534 1796130347248 1796130351845 1796130356350 1796130361203 | tap at 1796130319292 ms: the first sound 370 ms after it | tap at 1796130324062 ms: the first sound 337 ms after it | tap at 1796130328513 ms: the first sound 344 ms after it | tap at 1796130332929 ms: the first sound 340 ms after it | tap at 1796130337683 ms: the first sound 323 ms after it | tap at 1796130342166 ms: the first sound 368 ms after it | tap at 1796130346924 ms: the first sound 324 ms after it | tap at 1796130351496 ms: the first sound 349 ms after it | tap at 1796130356009 ms: the first sound 341 ms after it | tap at 1796130360850 ms: the first sound 353 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796130316410.8 ms by the reads' lowest (1796130316647.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 354 reads, 337 flips | 10 of 10 events paired: the sound 63.3 ms after its picture at the median, from -20.1 to 92.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796130316671.0, 83.1), (1796130316901.9, 63.2), (1796130316933.9, 24.5), (1796130316950.9, 10.5), (1796130316981.6, 3.9), (1796130372218.8, 8.1), (1796130372410.1, 16.0), (1796130372438.2, 20.9)] | without the sink's latency: from -20.1 to 92.4 | a tap's first changed picture 45.7 ms after it at the median, 154.3 at most | {"tap": 1796130319292.0, "picture_wait": 154.3, "sound_wait": 134.2, "offset": -20.1, "offset_mixed": -20.1} | {"tap": 1796130324062.0, "picture_wait": 40.6, "sound_wait":
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -20.1 ms against its picture without the sink's latency (-20.1 with it), the median 63.3 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 92.4 ms after its picture, the median 63.3 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 45.7 ms after it at the median, 154.3 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 13030: alive (state S, cpu ticks 416 to 435)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796130459151 1796130463962 1796130468744 1796130473692 1796130478450 | tap at 1796130454159 ms: the first sound 4992 ms after it | tap at 1796130458995 ms: the first sound 156 ms after it | tap at 1796130463797 ms: the first sound 165 ms after it | tap at 1796130468578 ms: the first sound 166 ms after it | tap at 1796130473541 ms: the first sound 151 ms after it | tap at 1796130478284 ms: the first sound 166 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796130451056.5 ms by the reads' lowest (1796130451084.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 257 reads, 250 flips | 5 of 6 events paired: the sound 64.5 ms after its picture at the median, from 54.0 to 80.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796130485499.3, 4.9), (1796130485988.4, 9.1), (1796130486022.7, 14.8), (1796130486074.1, 25.0)] | without the sink's latency: from 54.0 to 80.5 | a tap's first changed picture 64.2 ms after it at the median, 141.7 at most | {"tap": 1796130454159.0, "picture_wait": 141.7, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796130458995.0, "picture_wait": 64.6, "sound_wait": 129.2, "offset": 64.5, "offset_mixed": 64.5} | {"tap": 1796130463797.0, "picture_wait": 63.2, "sound_wait":
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 54.0 ms against its picture without the sink's latency (54.0 with it), the median 64.5 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 80.5 ms after its picture, the median 64.5 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 64.2 ms after it at the median, 141.7 at most (at most 250)

### mojo / flash-two-cards — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 6 content frames at +8
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,114-440,412: 3.0 s, flips 67 (22.3/s), changes 67 (22.3/s), reads 68, distinct 68, spacing median 42 p90 73 max 148 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 17005:S (at most 1)
    CHECK ok 23-flash-rate: content 40,114-440,412: 3.0 s, flips 41 (13.7/s), changes 41 (13.7/s), reads 43, distinct 42, spacing median 56 p90 137 max 233 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,114-440,412: 3.0 s, flips 43 (14.3/s), changes 42 (14.0/s), reads 46, distinct 43, spacing median 53 p90 108 max 230 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 17005:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,114-440,412: 3.0 s, flips 46 (15.3/s), changes 45 (15.0/s), reads 47, distinct 46, spacing median 55 p90 97 max 195 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 17005:S (at most 1)
    CHECK ok 52-plugin: plugin-container 17005: alive (state R, cpu ticks 3188 to 3315)

