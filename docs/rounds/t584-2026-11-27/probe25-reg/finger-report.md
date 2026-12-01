# Finger suite report — 2026-12-01T08:41:16

Shells: enyo, mochi, mojo. Scripts: 8. 2388 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| enyo | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 30207: alive (state S, cpu ticks 279 to 307) | cavekit-flash.md R3 |
| enyo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,284: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 67 p90 118 max 196 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| enyo | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| enyo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2942,2951,2948,2956,2935,2927, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 44.7 ms after it at the median, 120.1 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 65.6 ms after it at the median, 93.2 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 21570: alive (state R, cpu ticks 2554 to 2683); frames: kept/enyo-flash-two-cards-second_.jpg, kept/enyo-flash-two-cards-cardview_-screen.jpg, kept/enyo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mochi | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| mochi | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 30082: alive (state S, cpu ticks 268 to 295) | cavekit-flash.md R3 |
| mochi | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,280: 3.0 s, flips 39 (13.0/s), changes 0 (0.0/s), reads 40, distinct 1, spacing median 67 p90 148 max 188 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mochi | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| mochi | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2955 rms 2057 frames 45056 hz 440 env 2939,2950,2955,2943,2938,2929, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mochi | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 48.5 ms after it at the median, 81.6 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 65.0 ms after it at the median, 280.1 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 21407: alive (state R, cpu ticks 2931 to 3050); frames: kept/mochi-flash-two-cards-second_.jpg, kept/mochi-flash-two-cards-cardview_-screen.jpg, kept/mochi-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mojo | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| mojo | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 30318: alive (state S, cpu ticks 297 to 325) | cavekit-flash.md R3 |
| mojo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,278: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 67 p90 139 max 161 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mojo | flash-sound-close | **pass** | 11 ok, 0 failed | CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0 | cavekit-flash.md R9 |
| mojo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2942,2951,2938,2956,2950,2936, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mojo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 46.8 ms after it at the median, 133.1 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 65.4 ms after it at the median, 175.4 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 21373: alive (state S, cpu ticks 3036 to 3159); frames: kept/mojo-flash-two-cards-second_.jpg, kept/mojo-flash-two-cards-cardview_-screen.jpg, kept/mojo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (164618/669306932) jihad (start) running, process 24909
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (164626/64399967) jihad-mochi (start) running, process 24852
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (164632/305689743) jihad-mojo (start) running, process 24871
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 7 content frames at +9
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,123-440,421: 3.0 s, flips 65 (21.7/s), changes 64 (21.3/s), reads 66, distinct 64, spacing median 44 p90 79 max 109 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,123-440,421: 2.0 s, flips 48 (24.0/s), changes 48 (24.0/s), reads 49, distinct 49, spacing median 41 p90 54 max 101 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### enyo / flash-lane-beside — pass

    enyo card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +2 s, load done at +9 s, 15 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 17]
    CHECK ok 14-flash-rate: content 40,123-440,421: 3.0 s, flips 57 (19.0/s), changes 39 (13.0/s), reads 58, distinct 40, spacing median 52 p90 76 max 111 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,463-340,611: 3.0 s, flips 57 (19.0/s), changes 57 (19.0/s), reads 58, distinct 54, spacing median 53 p90 77 max 107 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,643-340,791: 3.0 s, flips 58 (19.3/s), changes 12 (4.0/s), reads 59, distinct 4, spacing median 51 p90 82 max 102 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,123-440,421: 3.0 s, flips 56 (18.7/s), changes 37 (12.3/s), reads 57, distinct 38, spacing median 51 p90 79 max 134 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 30207: alive (state S, cpu ticks 279 to 307)

### enyo / flash-lane — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off th
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,123-440,421: 3.0 s, flips 48 (16.0/s), changes 45 (15.0/s), reads 49, distinct 46, spacing median 51 p90 107 max 131 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,123-440,421: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 67 p90 106 max 162 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,123-440,421: 3.0 s, flips 49 (16.3/s), changes 45 (15.0/s), reads 50, distinct 46, spacing median 66 p90 101 max 133 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 138
    CHECK ok 16-flash-rate: content 40,1-440,284: 3.0 s, flips 48 (16.0/s), changes 32 (10.7/s), reads 49, distinct 33, spacing median 55 p90 112 max 171 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,284: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 67 p90 118 max 196 ms (wanted 0..4/s)

### enyo / flash-sound-close — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +10 s, 11 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (531 531 ) are gone within 2 s; open now: none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### enyo / flash-sound — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31144 rms 21985 frames 45056 hz 440 env 31139,31130,31134,31128,31144,31128, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2942,2951,2948,2956,2935,2927, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### enyo / flash-sync-app-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 12842: alive (state S, cpu ticks 427 to 446)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796132918822 1796132922630 1796132926136 1796132929944 1796132933729 1796132937259 1796132941136 1796132944642 1796132948451 1796132952398 | tap at 1796132918415 ms: the first sound 407 ms after it | tap at 1796132922293 ms: the first sound 337 ms after it | tap at 1796132925801 ms: the first sound 335 ms after it | tap at 1796132929609 ms: the first sound 335 ms after it | tap at 1796132933409 ms: the first sound 320 ms after it | tap at 1796132936917 ms: the first sound 342 ms after it | tap at 1796132940753 ms: the first sound 383 ms after it | tap at 1796132944310 ms: the first sound 332 ms after it | tap at 1796132948112 ms: the first sound 339 ms after it | tap at 1796132952047 ms: the first sound 351 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796132916308.3 ms by the reads' lowest (1796132916550.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 357 reads, 347 flips | 10 of 10 events paired: the sound 58.6 ms after its picture at the median, from 44.0 to 101.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796132919061.2, 4.1), (1796132921622.4, 8.0), (1796132972284.9, 16.4), (1796132972340.8, 26.0)] | without the sink's latency: from 44.0 to 101.8 | a tap's first changed picture 44.7 ms after it at the median, 120.1 at most | {"tap": 1796132918415.0, "picture_wait": 120.1, "sound_wait": 165.2, "offset": 45.1, "offset_mixed": 45.1} | {"tap": 1796132922293.0, "picture_wait": 43.2, "sound_wait": 103.7, "offset": 60.5, "offset_mixed": 60.5} | {"tap": 1796132925801.0, "picture_wait": 46.6, "sound_
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 44.0 ms against its picture without the sink's latency (44.0 with it), the median 58.6 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 101.8 ms after its picture, the median 58.6 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 44.7 ms after it at the median, 120.1 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +10 s, 13 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 17473: alive (state S, cpu ticks 409 to 427)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796133048094 1796133051697 1796133055667 1796133059709 1796133063631 | tap at 1796133044274 ms: the first sound 3820 ms after it | tap at 1796133047937 ms: the first sound 157 ms after it | tap at 1796133051554 ms: the first sound 143 ms after it | tap at 1796133055517 ms: the first sound 150 ms after it | tap at 1796133059541 ms: the first sound 168 ms after it | tap at 1796133063465 ms: the first sound 166 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796133042220.1 ms by the reads' lowest (1796133042247.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 273 reads, 265 flips | 5 of 6 events paired: the sound 63.7 ms after its picture at the median, from 52.6 to 87.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796133058651.1, 3.6), (1796133077154.1, 11.3), (1796133077230.6, 18.0), (1796133077261.3, 25.5)] | without the sink's latency: from 52.6 to 87.6 | a tap's first changed picture 65.6 ms after it at the median, 93.2 at most | {"tap": 1796133044274.0, "picture_wait": 93.2, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796133047937.0, "picture_wait": 70.7, "sound_wait": 131.1, "offset": 60.4, "offset_mixed": 60.4} | {"tap": 1796133051554.0, "picture_wait": 64.9, "sound_wait": 
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 52.6 ms against its picture without the sink's latency (52.6 with it), the median 63.7 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 87.6 ms after its picture, the median 63.7 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 65.6 ms after it at the median, 93.2 at most (at most 250)

### enyo / flash-two-cards — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s, 5 content frames at +8
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,123-440,421: 3.0 s, flips 68 (22.7/s), changes 65 (21.7/s), reads 69, distinct 65, spacing median 40 p90 75 max 187 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 21570:S (at most 1)
    CHECK ok 23-flash-rate: content 40,123-440,421: 3.0 s, flips 34 (11.3/s), changes 33 (11.0/s), reads 38, distinct 34, spacing median 57 p90 188 max 420 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,123-440,421: 3.0 s, flips 45 (15.0/s), changes 45 (15.0/s), reads 46, distinct 46, spacing median 55 p90 115 max 215 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 21570:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,123-440,421: 3.0 s, flips 40 (13.3/s), changes 40 (13.3/s), reads 42, distinct 41, spacing median 53 p90 118 max 336 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 21570:R (at most 1)
    CHECK ok 52-plugin: plugin-container 21570: alive (state R, cpu ticks 2554 to 2683)

### mochi / flash-background-card — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +10 s, 12 content frames at
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,119-440,417: 3.0 s, flips 61 (20.3/s), changes 61 (20.3/s), reads 62, distinct 61, spacing median 43 p90 88 max 168 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,119-440,417: 2.0 s, flips 49 (24.5/s), changes 49 (24.5/s), reads 50, distinct 49, spacing median 39 p90 60 max 107 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### mochi / flash-lane-beside — pass

    mochi card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +1 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 15]
    CHECK ok 14-flash-rate: content 40,119-440,417: 3.0 s, flips 56 (18.7/s), changes 36 (12.0/s), reads 57, distinct 37, spacing median 54 p90 93 max 118 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,459-340,607: 3.0 s, flips 57 (19.0/s), changes 57 (19.0/s), reads 58, distinct 53, spacing median 52 p90 87 max 113 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,639-340,787: 3.0 s, flips 57 (19.0/s), changes 13 (4.3/s), reads 58, distinct 4, spacing median 53 p90 86 max 93 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,119-440,417: 3.0 s, flips 58 (19.3/s), changes 32 (10.7/s), reads 59, distinct 33, spacing median 51 p90 86 max 113 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 30082: alive (state S, cpu ticks 268 to 295)

### mochi / flash-lane — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +9 s, 13 content frames at +9 s; the GPU path, frames off 
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,119-440,417: 3.0 s, flips 47 (15.7/s), changes 43 (14.3/s), reads 48, distinct 44, spacing median 64 p90 102 max 152 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,119-440,417: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 66 p90 100 max 191 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,119-440,417: 3.0 s, flips 48 (16.0/s), changes 45 (15.0/s), reads 49, distinct 46, spacing median 66 p90 103 max 146 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 138
    CHECK ok 16-flash-rate: content 40,1-440,280: 3.0 s, flips 48 (16.0/s), changes 27 (9.0/s), reads 49, distinct 28, spacing median 68 p90 93 max 120 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,280: 3.0 s, flips 39 (13.0/s), changes 0 (0.0/s), reads 40, distinct 1, spacing median 67 p90 148 max 188 ms (wanted 0..4/s)

### mochi / flash-sound-close — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (540 540 ) are gone within 2 s; open now: none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### mochi / flash-sound — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31144 rms 21984 frames 45056 hz 440 env 31130,31134,31137,31144,31137,31132, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2955 rms 2057 frames 45056 hz 440 env 2939,2950,2955,2943,2938,2929, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mochi / flash-sync-app-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 12861: alive (state R, cpu ticks 428 to 446)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796133704254 1796133708410 1796133712265 1796133716212 1796133720485 1796133724780 1796133728705 1796133732629 1796133736646 1796133740733 | tap at 1796133703911 ms: the first sound 343 ms after it | tap at 1796133708034 ms: the first sound 376 ms after it | tap at 1796133711918 ms: the first sound 347 ms after it | tap at 1796133715883 ms: the first sound 329 ms after it | tap at 1796133720159 ms: the first sound 326 ms after it | tap at 1796133724452 ms: the first sound 328 ms after it | tap at 1796133728345 ms: the first sound 360 ms after it | tap at 1796133732308 ms: the first sound 321 ms after it | tap at 1796133736292 ms: the first sound 354 ms after it | tap at 1796133740372 ms: the first sound 361 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796133701606.4 ms by the reads' lowest (1796133701846.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 345 reads, 328 flips | 10 of 10 events paired: the sound 53.7 ms after its picture at the median, from 21.7 to 90.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796133704196.8, 3.5), (1796133707407.6, 6.7), (1796133757579.5, 13.0), (1796133757607.7, 17.9), (1796133757640.6, 27.6)] | without the sink's latency: from 21.7 to 90.2 | a tap's first changed picture 48.5 ms after it at the median, 81.6 at most | {"tap": 1796133703911.0, "picture_wait": 81.6, "sound_wait": 103.4, "offset": 21.7, "offset_mixed": 21.7} | {"tap": 1796133708034.0, "picture_wait": 53.4, "sound_wait": 143.6, "offset": 90.2, "offset_mixed": 90.2} | {"tap": 1796133711918.0, "picture
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 21.7 ms against its picture without the sink's latency (21.7 with it), the median 53.7 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 90.2 ms after its picture, the median 53.7 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 48.5 ms after it at the median, 81.6 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 17282: alive (state S, cpu ticks 425 to 447)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796133831770 1796133836070 1796133840040 1796133844430 1796133848468 | tap at 1796133827574 ms: the first sound 4196 ms after it | tap at 1796133831604 ms: the first sound 166 ms after it | tap at 1796133835890 ms: the first sound 180 ms after it | tap at 1796133839886 ms: the first sound 154 ms after it | tap at 1796133844240 ms: the first sound 190 ms after it | tap at 1796133848284 ms: the first sound 184 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796133824977.9 ms by the reads' lowest (1796133825015.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 252 reads, 243 flips | 5 of 6 events paired: the sound 74.8 ms after its picture at the median, from 62.6 to 89.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796133827284.1, 3.0), (1796133859941.0, 13.6), (1796133859991.1, 20.7), (1796133860019.6, 26.0)] | without the sink's latency: from 62.6 to 89.8 | a tap's first changed picture 65.0 ms after it at the median, 280.1 at most | {"tap": 1796133827574.0, "picture_wait": 280.1, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796133831604.0, "picture_wait": 64.2, "sound_wait": 131.3, "offset": 67.2, "offset_mixed": 67.2} | {"tap": 1796133835890.0, "picture_wait": 56.1, "sound_wait"
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 62.6 ms against its picture without the sink's latency (62.6 with it), the median 74.8 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 89.8 ms after its picture, the median 74.8 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 65.0 ms after it at the median, 280.1 at most (at most 250)

### mochi / flash-two-cards — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 5 content frames at +
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,119-440,417: 3.0 s, flips 65 (21.7/s), changes 65 (21.7/s), reads 66, distinct 66, spacing median 40 p90 79 max 178 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 21407:S (at most 1)
    CHECK ok 23-flash-rate: content 40,119-440,417: 3.0 s, flips 48 (16.0/s), changes 46 (15.3/s), reads 49, distinct 47, spacing median 50 p90 113 max 185 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,119-440,417: 3.0 s, flips 42 (14.0/s), changes 41 (13.7/s), reads 44, distinct 42, spacing median 54 p90 114 max 215 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 21407:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,119-440,417: 3.0 s, flips 46 (15.3/s), changes 46 (15.3/s), reads 48, distinct 47, spacing median 60 p90 85 max 247 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 21407:S (at most 1)
    CHECK ok 52-plugin: plugin-container 21407: alive (state R, cpu ticks 2931 to 3050)

### mojo / flash-background-card — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +9 s, 7 content frames at +9
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,114-440,412: 3.0 s, flips 66 (22.0/s), changes 66 (22.0/s), reads 67, distinct 67, spacing median 42 p90 69 max 195 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,114-440,412: 2.0 s, flips 50 (25.0/s), changes 50 (25.0/s), reads 51, distinct 51, spacing median 38 p90 54 max 155 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### mojo / flash-lane-beside — pass

    mojo card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +1 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 22]
    CHECK ok 14-flash-rate: content 40,114-440,412: 3.0 s, flips 55 (18.3/s), changes 35 (11.7/s), reads 56, distinct 36, spacing median 55 p90 94 max 115 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,454-340,602: 3.0 s, flips 56 (18.7/s), changes 56 (18.7/s), reads 57, distinct 54, spacing median 48 p90 85 max 172 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,634-340,782: 3.0 s, flips 54 (18.0/s), changes 12 (4.0/s), reads 55, distinct 4, spacing median 52 p90 82 max 131 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,114-440,412: 3.0 s, flips 57 (19.0/s), changes 38 (12.7/s), reads 58, distinct 39, spacing median 55 p90 80 max 101 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 30318: alive (state S, cpu ticks 297 to 325)

### mojo / flash-lane — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,114-440,412: 3.0 s, flips 44 (14.7/s), changes 40 (13.3/s), reads 45, distinct 41, spacing median 61 p90 116 max 153 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,114-440,412: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 67 p90 126 max 152 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,114-440,412: 3.0 s, flips 47 (15.7/s), changes 44 (14.7/s), reads 48, distinct 45, spacing median 68 p90 96 max 102 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 90
    CHECK ok 16-flash-rate: content 40,1-440,278: 3.0 s, flips 47 (15.7/s), changes 36 (12.0/s), reads 48, distinct 37, spacing median 68 p90 95 max 106 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,278: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 67 p90 139 max 161 ms (wanted 0..4/s)

### mojo / flash-sound-close — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 11-rect sel:embed
    CHECK ok 12-audio: the movie's audio: open running audible
    WAIT ok 13-launch: load done
    CHECK ok 14-audio: the movie's audio: closed
    WAIT ok 15-launch: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 20-audio-renewed: the marked streams (549 549 ) are gone within 2 s; open now: none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 23-audio: the movie's audio: closed
    CHECK ok 24-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0

### mojo / flash-sound — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31144 rms 21985 frames 45056 hz 440 env 31144,31139,31134,31135,31134,31134, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2942,2951,2938,2956,2950,2936, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mojo / flash-sync-app-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 13 content frames at +8 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 12871: alive (state R, cpu ticks 432 to 452)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796134503962 1796134508281 1796134512786 1796134517430 1796134521726 1796134526323 1796134530642 1796134535263 1796134539907 1796134544226 | tap at 1796134503611 ms: the first sound 351 ms after it | tap at 1796134507909 ms: the first sound 372 ms after it | tap at 1796134512446 ms: the first sound 340 ms after it | tap at 1796134517085 ms: the first sound 345 ms after it | tap at 1796134521370 ms: the first sound 356 ms after it | tap at 1796134525986 ms: the first sound 337 ms after it | tap at 1796134530293 ms: the first sound 349 ms after it | tap at 1796134534923 ms: the first sound 340 ms after it | tap at 1796134539574 ms: the first sound 333 ms after it | tap at 1796134543874 ms: the first sound 352 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796134500604.3 ms by the reads' lowest (1796134500838.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 356 reads, 337 flips | 10 of 10 events paired: the sound 64.1 ms after its picture at the median, from -15.5 to 92.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796134500861.5, 86.8), (1796134501205.6, 18.6), (1796134501364.3, 8.9), (1796134501478.7, 4.7), (1796134556141.1, 8.0), (1796134556601.1, 13.5), (1796134556632.5, 21.7)] | without the sink's latency: from -15.5 to 92.9 | a tap's first changed picture 46.8 ms after it at the median, 133.1 at most | {"tap": 1796134503611.0, "picture_wait": 133.1, "sound_wait": 117.5, "offset": -15.5, "offset_mixed": -15.5} | {"tap": 1796134507909.0, "picture_wait": 47.2, "sound_wait": 140.1, "offset": 92.9, "o
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -15.5 ms against its picture without the sink's latency (-15.5 with it), the median 64.1 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 92.9 ms after its picture, the median 64.1 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 46.8 ms after it at the median, 133.1 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 17295: alive (state S, cpu ticks 408 to 427)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796134631095 1796134635789 1796134640456 1796134645148 1796134649442 | tap at 1796134626389 ms: the first sound 4706 ms after it | tap at 1796134630926 ms: the first sound 169 ms after it | tap at 1796134635594 ms: the first sound 195 ms after it | tap at 1796134640291 ms: the first sound 165 ms after it | tap at 1796134644968 ms: the first sound 180 ms after it | tap at 1796134649284 ms: the first sound 158 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796134623552.5 ms by the reads' lowest (1796134623578.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 260 reads, 248 flips | 5 of 6 events paired: the sound 86.4 ms after its picture at the median, from 74.0 to 103.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796134629501.7, 3.5), (1796134658353.5, 11.1), (1796134658541.0, 18.2), (1796134658592.2, 24.0)] | without the sink's latency: from 74.0 to 103.8 | a tap's first changed picture 65.4 ms after it at the median, 175.4 at most | {"tap": 1796134626389.0, "picture_wait": 175.4, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796134630926.0, "picture_wait": 71.0, "sound_wait": 145.0, "offset": 74.0, "offset_mixed": 74.0} | {"tap": 1796134635594.0, "picture_wait": 66.1, "sound_wai
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 74.0 ms against its picture without the sink's latency (74.0 with it), the median 86.4 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 103.8 ms after its picture, the median 86.4 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 65.4 ms after it at the median, 175.4 at most (at most 250)

### mojo / flash-two-cards — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 4 content frames at +8
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,114-440,412: 3.0 s, flips 72 (24.0/s), changes 72 (24.0/s), reads 73, distinct 73, spacing median 39 p90 63 max 121 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 21373:S (at most 1)
    CHECK ok 23-flash-rate: content 40,114-440,412: 3.0 s, flips 39 (13.0/s), changes 36 (12.0/s), reads 41, distinct 37, spacing median 69 p90 118 max 208 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,114-440,412: 3.0 s, flips 42 (14.0/s), changes 42 (14.0/s), reads 43, distinct 43, spacing median 58 p90 97 max 169 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 21373:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,114-440,412: 3.0 s, flips 42 (14.0/s), changes 37 (12.3/s), reads 43, distinct 38, spacing median 57 p90 107 max 191 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 21373:S (at most 1)
    CHECK ok 52-plugin: plugin-container 21373: alive (state S, cpu ticks 3036 to 3159)

