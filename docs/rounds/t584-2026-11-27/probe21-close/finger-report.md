# Finger suite report — 2026-12-01T06:12:58

Shells: enyo, mochi, mojo. Scripts: 5. 1290 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 11500: alive (state R, cpu ticks 282 to 309) | cavekit-flash.md R3 |
| enyo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,284: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 66 p90 91 max 209 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| enyo | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| enyo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2057 frames 45056 hz 440 env 2956,2939,2950,2955,2943,2907, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 45.2 ms after it at the median, 109.1 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 31590: alive (state S, cpu ticks 278 to 307) | cavekit-flash.md R3 |
| mochi | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,278: 3.0 s, flips 40 (13.3/s), changes 0 (0.0/s), reads 41, distinct 1, spacing median 69 p90 154 max 165 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mochi | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| mochi | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2951,2948,2956,2950,2948,2940, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mochi | flash-sync-app-keys | **fail** | 9 ok, 2 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -117.7 ms against its picture without the sink's latency (-117.7 with it), the median 62.3 (at most 45 early) / CHECK FAIL 45-av-sync-picture-wait-max: a tap's first changed picture 47.2 ms after it at the median, 270.4 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 18987: alive (state S, cpu ticks 281 to 310) | cavekit-flash.md R3 |
| mojo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,275: 3.0 s, flips 40 (13.3/s), changes 0 (0.0/s), reads 41, distinct 1, spacing median 67 p90 144 max 161 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mojo | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| mojo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2948,2938,2951,2938,2956,2935, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mojo | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -53.4 ms against its picture without the sink's latency (-53.4 with it), the median 55.8 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (154627/445483682) jihad (start) running, process 29984
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (154632/156560125) jihad-mochi (start) running, process 17606
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (154637/178421606) jihad-mojo (start) running, process 5104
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

### enyo / flash-lane-beside — pass

    enyo card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 17]
    CHECK ok 14-flash-rate: content 40,123-440,421: 3.0 s, flips 57 (19.0/s), changes 35 (11.7/s), reads 58, distinct 36, spacing median 52 p90 84 max 102 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,463-340,611: 3.0 s, flips 56 (18.7/s), changes 56 (18.7/s), reads 57, distinct 57, spacing median 55 p90 85 max 105 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,643-340,791: 3.0 s, flips 56 (18.7/s), changes 12 (4.0/s), reads 57, distinct 4, spacing median 54 p90 79 max 89 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,123-440,421: 3.0 s, flips 57 (19.0/s), changes 38 (12.7/s), reads 58, distinct 39, spacing median 52 p90 82 max 92 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 11500: alive (state R, cpu ticks 282 to 309)

### enyo / flash-lane — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +2 s, load done at +9 s, 12 content frames at +9 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,123-440,421: 3.0 s, flips 45 (15.0/s), changes 42 (14.0/s), reads 47, distinct 43, spacing median 67 p90 113 max 214 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,123-440,421: 3.0 s, flips 39 (13.0/s), changes 0 (0.0/s), reads 40, distinct 1, spacing median 66 p90 146 max 185 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,123-440,421: 3.0 s, flips 46 (15.3/s), changes 43 (14.3/s), reads 47, distinct 44, spacing median 69 p90 100 max 120 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 138
    CHECK ok 16-flash-rate: content 40,1-440,284: 3.0 s, flips 49 (16.3/s), changes 30 (10.0/s), reads 50, distinct 31, spacing median 67 p90 96 max 125 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,284: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 66 p90 91 max 209 ms (wanted 0..4/s)

### enyo / flash-sound-close — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +3 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (452 452 ) are gone within 2 s; open now: none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### enyo / flash-sound — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 14 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31139 rms 21984 frames 45056 hz 440 env 31134,31135,31139,31130,31134,31128, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2057 frames 45056 hz 440 env 2956,2939,2950,2955,2943,2907, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### enyo / flash-sync-app-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 26210: alive (state S, cpu ticks 415 to 429)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796123918133 1796123922081 1796123925959 1796123929581 1796123933528 1796123937011 1796123940982 1796123945115 1796123948784 1796123952755 | tap at 1796123917720 ms: the first sound 413 ms after it | tap at 1796123921770 ms: the first sound 311 ms after it | tap at 1796123925588 ms: the first sound 371 ms after it | tap at 1796123929259 ms: the first sound 322 ms after it | tap at 1796123933136 ms: the first sound 392 ms after it | tap at 1796123936675 ms: the first sound 336 ms after it | tap at 1796123940681 ms: the first sound 301 ms after it | tap at 1796123944781 ms: the first sound 334 ms after it | tap at 1796123948457 ms: the first sound 327 ms after it | tap at 1796123952426 ms: the first sound 329 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796123915683.8 ms by the reads' lowest (1796123915928.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 367 reads, 341 flips | 10 of 10 events paired: the sound 48.3 ms after its picture at the median, from 24.5 to 92.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796123918437.5, 6.3), (1796123921487.0, 9.9), (1796123959468.1, 13.0), (1796123960890.5, 10.0), (1796123964098.0, 13.1), (1796123967530.4, 9.9), (1796123971497.7, 19.6), (1796123971721.6, 31.3)] | without the sink's latency: from 24.5 to 92.9 | a tap's first changed picture 45.2 ms after it at the median, 109.1 at most | {"tap": 1796123917720.0, "picture_wait": 109.1, "sound_wait": 169.3, "offset": 60.1, "offset_mixed": 60.1} | {"tap": 1796123921770.0, "picture_wait": 42.9, "sound_wait": 76.0
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 24.5 ms against its picture without the sink's latency (24.5 with it), the median 48.3 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 92.9 ms after its picture, the median 48.3 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 45.2 ms after it at the median, 109.1 at most (at most 250)

### mochi / flash-lane-beside — pass

    mochi card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +3 s, load done at +9 s, 18 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 19]
    CHECK ok 14-flash-rate: content 40,119-440,417: 3.0 s, flips 58 (19.3/s), changes 35 (11.7/s), reads 59, distinct 36, spacing median 49 p90 86 max 97 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,459-340,607: 3.0 s, flips 56 (18.7/s), changes 56 (18.7/s), reads 57, distinct 51, spacing median 54 p90 86 max 122 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,639-340,787: 3.0 s, flips 59 (19.7/s), changes 13 (4.3/s), reads 60, distinct 4, spacing median 52 p90 92 max 104 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,119-440,417: 3.0 s, flips 56 (18.7/s), changes 36 (12.0/s), reads 57, distinct 37, spacing median 52 p90 82 max 125 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 31590: alive (state S, cpu ticks 278 to 307)

### mochi / flash-lane — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +9 s, 12 content frames at +9 s; the GPU path, frames off 
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,119-440,417: 3.0 s, flips 45 (15.0/s), changes 41 (13.7/s), reads 46, distinct 42, spacing median 65 p90 107 max 174 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,119-440,417: 3.0 s, flips 44 (14.7/s), changes 0 (0.0/s), reads 45, distinct 1, spacing median 64 p90 125 max 155 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,119-440,417: 3.0 s, flips 46 (15.3/s), changes 42 (14.0/s), reads 47, distinct 43, spacing median 68 p90 96 max 175 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 140
    CHECK ok 16-flash-rate: content 40,1-440,278: 3.0 s, flips 47 (15.7/s), changes 43 (14.3/s), reads 48, distinct 44, spacing median 55 p90 138 max 153 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,278: 3.0 s, flips 40 (13.3/s), changes 0 (0.0/s), reads 41, distinct 1, spacing median 69 p90 154 max 165 ms (wanted 0..4/s)

### mochi / flash-sound-close — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +9 s, 12 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (458 458 ) are gone within 2 s; open now: none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### mochi / flash-sound — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31139 rms 21985 frames 45056 hz 440 env 31134,31135,31139,31131,31134,31123, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2951,2948,2956,2950,2948,2940, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mochi / flash-sync-app-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 14038: alive (state S, cpu ticks 431 to 445)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796124343704 1796124347713 1796124351800 1796124355585 1796124359602 1796124363480 1796124367497 1796124371584 1796124375438 1796124379827 | tap at 1796124343308 ms: the first sound 396 ms after it | tap at 1796124347341 ms: the first sound 372 ms after it | tap at 1796124351449 ms: the first sound 351 ms after it | tap at 1796124355234 ms: the first sound 351 ms after it | tap at 1796124359298 ms: the first sound 304 ms after it | tap at 1796124363133 ms: the first sound 347 ms after it | tap at 1796124367196 ms: the first sound 301 ms after it | tap at 1796124371239 ms: the first sound 345 ms after it | tap at 1796124375124 ms: the first sound 314 ms after it | tap at 1796124379462 ms: the first sound 365 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796124340954.4 ms by the reads' lowest (1796124341198.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 352 reads, 327 flips | 10 of 10 events paired: the sound 62.3 ms after its picture at the median, from -117.7 to 89.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796124343707.6, 4.8), (1796124346267.0, 9.0), (1796124354544.7, 12.1), (1796124367488.9, 9.0), (1796124390949.5, 12.2), (1796124396958.4, 20.7), (1796124396988.1, 27.2)] | without the sink's latency: from -117.7 to 89.8 | a tap's first changed picture 47.2 ms after it at the median, 270.4 at most | {"tap": 1796124343308.0, "picture_wait": 270.4, "sound_wait": 152.7, "offset": -117.7, "offset_mixed": -117.7} | {"tap": 1796124347341.0, "picture_wait": 67.2, "sound_wait": 137.7, "offset": 70.5
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -117.7 ms against its picture without the sink's latency (-117.7 with it), the median 62.3 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 89.8 ms after its picture, the median 62.3 (at most 125 late)
    CHECK FAIL 45-av-sync-picture-wait-max: a tap's first changed picture 47.2 ms after it at the median, 270.4 at most (at most 250)

### mojo / flash-lane-beside — pass

    mojo card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 17]
    CHECK ok 14-flash-rate: content 40,114-440,412: 3.0 s, flips 56 (18.7/s), changes 35 (11.7/s), reads 57, distinct 36, spacing median 49 p90 85 max 147 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,454-340,602: 3.0 s, flips 59 (19.7/s), changes 59 (19.7/s), reads 60, distinct 53, spacing median 51 p90 89 max 103 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,634-340,782: 3.0 s, flips 59 (19.7/s), changes 12 (4.0/s), reads 60, distinct 4, spacing median 49 p90 80 max 129 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,114-440,412: 3.0 s, flips 56 (18.7/s), changes 35 (11.7/s), reads 57, distinct 36, spacing median 53 p90 83 max 127 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 18987: alive (state S, cpu ticks 281 to 310)

### mojo / flash-lane — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off th
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,114-440,412: 3.0 s, flips 48 (16.0/s), changes 44 (14.7/s), reads 49, distinct 45, spacing median 65 p90 120 max 142 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,114-440,412: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 67 p90 111 max 144 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,114-440,412: 3.0 s, flips 47 (15.7/s), changes 43 (14.3/s), reads 48, distinct 44, spacing median 65 p90 103 max 159 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 93
    CHECK ok 16-flash-rate: content 40,1-440,275: 3.0 s, flips 44 (14.7/s), changes 33 (11.0/s), reads 45, distinct 34, spacing median 66 p90 128 max 160 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,275: 3.0 s, flips 40 (13.3/s), changes 0 (0.0/s), reads 41, distinct 1, spacing median 67 p90 144 max 161 ms (wanted 0..4/s)

### mojo / flash-sound-close — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +7 s, 19 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (464 464 ) are gone within 2 s; open now: none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### mojo / flash-sound — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31144 rms 21986 frames 45056 hz 440 env 31134,31137,31144,31137,31135,31132, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2948,2938,2951,2938,2956,2935, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mojo / flash-sync-app-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 1309: alive (state S, cpu ticks 397 to 410)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796124773037 1796124777216 1796124781558 1796124786086 1796124790289 1796124794213 1796124798765 1796124803037 1796124807588 1796124811884 | tap at 1796124772693 ms: the first sound 344 ms after it | tap at 1796124776864 ms: the first sound 352 ms after it | tap at 1796124781230 ms: the first sound 328 ms after it | tap at 1796124785765 ms: the first sound 321 ms after it | tap at 1796124789955 ms: the first sound 334 ms after it | tap at 1796124793859 ms: the first sound 354 ms after it | tap at 1796124798447 ms: the first sound 318 ms after it | tap at 1796124802678 ms: the first sound 359 ms after it | tap at 1796124807255 ms: the first sound 333 ms after it | tap at 1796124811530 ms: the first sound 354 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796124770416.1 ms by the reads' lowest (1796124770656.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 356 reads, 335 flips | 10 of 10 events paired: the sound 55.8 ms after its picture at the median, from -53.4 to 83.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796124773170.3, 4.4), (1796124774150.1, 8.1), (1796124789981.0, 11.3), (1796124799620.9, 8.2), (1796124812459.0, 11.3), (1796124826230.6, 16.9), (1796124826421.1, 21.6), (1796124826450.8, 28.1)] | without the sink's latency: from -53.4 to 83.7 | a tap's first changed picture 49.7 ms after it at the median, 157.2 at most | {"tap": 1796124772693.0, "picture_wait": 157.2, "sound_wait": 103.8, "offset": -53.4, "offset_mixed": -53.4} | {"tap": 1796124776864.0, "picture_wait": 60.7, "sound_wait": 
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -53.4 ms against its picture without the sink's latency (-53.4 with it), the median 55.8 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 83.7 ms after its picture, the median 55.8 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 49.7 ms after it at the median, 157.2 at most (at most 250)

