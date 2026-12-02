# Finger suite report — 2026-12-01T23:54:32

Shells: enyo, mochi, mojo. Scripts: 4. 1135 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,287: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 67 p90 134 max 169 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| enyo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2006 frames 45056 hz 418 env 2956,2950,2945,2955,2934,2938, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 50.3 ms after it at the median, 120.9 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 67.4 ms after it at the median, 109.1 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,283: 3.0 s, flips 40 (13.3/s), changes 0 (0.0/s), reads 41, distinct 1, spacing median 66 p90 148 max 198 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mochi | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2942,2937,2951,2956,2939,2910, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mochi | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -62.9 ms against its picture without the sink's latency (-62.9 with it), the median 66.1 (at most 45 early) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 99.0 ms after it at the median, 786.0 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,273: 3.0 s, flips 40 (13.3/s), changes 0 (0.0/s), reads 41, distinct 1, spacing median 69 p90 125 max 169 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mojo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2951,2956,2939,2950,2955,2937, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mojo | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -81.5 ms against its picture without the sink's latency (-81.5 with it), the median 51.6 (at most 45 early) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 65.4 ms after it at the median, 149.5 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (218164/972395372) jihad (start) running, process 5803
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (218169/293745891) jihad-mochi (start) running, process 22463
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (218174/783280556) jihad-mojo (start) running, process 6813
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

### enyo / flash-lane — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +2 s, load done at +10 s, 12 content frames at +10 s; the GPU path, frames off
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,123-440,421: 3.0 s, flips 47 (15.7/s), changes 44 (14.7/s), reads 48, distinct 45, spacing median 52 p90 126 max 151 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,123-440,421: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 67 p90 124 max 158 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,123-440,421: 3.0 s, flips 44 (14.7/s), changes 41 (13.7/s), reads 45, distinct 42, spacing median 58 p90 128 max 162 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 135
    CHECK ok 16-flash-rate: content 40,1-440,287: 3.0 s, flips 45 (15.0/s), changes 24 (8.0/s), reads 47, distinct 25, spacing median 56 p90 127 max 238 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,287: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 67 p90 134 max 169 ms (wanted 0..4/s)

### enyo / flash-sound — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 13 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31139 rms 21985 frames 45056 hz 440 env 31134,31139,31130,31134,31128,31128, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2006 frames 45056 hz 418 env 2956,2950,2945,2955,2934,2938, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### enyo / flash-sync-app-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 30224: alive (state S, cpu ticks 445 to 459)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796187470488 1796187473901 1796187477175 1796187480379 1796187483607 1796187486904 1796187490132 1796187493383 1796187496587 1796187499861 | tap at 1796187470151 ms: the first sound 337 ms after it | tap at 1796187473562 ms: the first sound 339 ms after it | tap at 1796187476790 ms: the first sound 385 ms after it | tap at 1796187480062 ms: the first sound 317 ms after it | tap at 1796187483268 ms: the first sound 339 ms after it | tap at 1796187486566 ms: the first sound 338 ms after it | tap at 1796187489768 ms: the first sound 364 ms after it | tap at 1796187493024 ms: the first sound 359 ms after it | tap at 1796187496287 ms: the first sound 300 ms after it | tap at 1796187499542 ms: the first sound 319 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796187467867.0 ms by the reads' lowest (1796187468107.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 364 reads, 339 flips | 10 of 10 events paired: the sound 57.0 ms after its picture at the median, from -24.2 to 82.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796187470620.7, 3.1), (1796187473177.8, 7.0), (1796187482370.0, 10.2), (1796187490428.6, 7.1), (1796187523846.3, 17.9), (1796187523898.9, 25.4)] | without the sink's latency: from -24.2 to 82.4 | a tap's first changed picture 50.3 ms after it at the median, 120.9 at most | {"tap": 1796187470151.0, "picture_wait": 120.9, "sound_wait": 96.7, "offset": -24.2, "offset_mixed": -24.2} | {"tap": 1796187473562.0, "picture_wait": 48.9, "sound_wait": 106.1, "offset": 57.2, "offset_mixed": 57.2} | {"ta
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -24.2 ms against its picture without the sink's latency (-24.2 with it), the median 57.0 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 82.4 ms after its picture, the median 57.0 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 50.3 ms after it at the median, 120.9 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 3026: alive (state S, cpu ticks 404 to 424)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796187599240 1796187602518 1796187605838 1796187609207 1796187612525 | tap at 1796187595659 ms: the first sound 3581 ms after it | tap at 1796187599066 ms: the first sound 174 ms after it | tap at 1796187602333 ms: the first sound 185 ms after it | tap at 1796187605666 ms: the first sound 172 ms after it | tap at 1796187609047 ms: the first sound 160 ms after it | tap at 1796187612350 ms: the first sound 175 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796187594240.6 ms by the reads' lowest (1796187594266.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 265 reads, 254 flips | 5 of 6 events paired: the sound 82.0 ms after its picture at the median, from 71.9 to 98.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796187603868.3, 3.3), (1796187629171.7, 8.2), (1796187629199.0, 12.4), (1796187629228.3, 15.9), (1796187629280.2, 23.9)] | without the sink's latency: from 71.9 to 98.4 | a tap's first changed picture 67.4 ms after it at the median, 109.1 at most | {"tap": 1796187595659.0, "picture_wait": 109.1, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796187599066.0, "picture_wait": 65.0, "sound_wait": 149.1, "offset": 84.2, "offset_mixed": 84.2} | {"tap": 1796187602333.0, "picture_w
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 71.9 ms against its picture without the sink's latency (71.9 with it), the median 82.0 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 98.4 ms after its picture, the median 82.0 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 67.4 ms after it at the median, 109.1 at most (at most 250)

### mochi / flash-lane — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +3 s, load done at +12 s, 20 content frames at +12 s; the GPU path, frames of
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,119-440,417: 3.0 s, flips 43 (14.3/s), changes 40 (13.3/s), reads 44, distinct 41, spacing median 64 p90 132 max 160 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,119-440,417: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 67 p90 131 max 174 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,119-440,417: 3.0 s, flips 47 (15.7/s), changes 43 (14.3/s), reads 48, distinct 44, spacing median 55 p90 117 max 133 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 135
    CHECK ok 16-flash-rate: content 40,1-440,283: 3.0 s, flips 45 (15.0/s), changes 37 (12.3/s), reads 46, distinct 38, spacing median 57 p90 116 max 168 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,283: 3.0 s, flips 40 (13.3/s), changes 0 (0.0/s), reads 41, distinct 1, spacing median 66 p90 148 max 198 ms (wanted 0..4/s)

### mochi / flash-sound — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31139 rms 21986 frames 45056 hz 440 env 31136,31138,31132,31134,31139,31129, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2942,2937,2951,2956,2939,2910, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mochi / flash-sync-app-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 15053: alive (state S, cpu ticks 449 to 465)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796187838674 1796187841972 1796187845269 1796187848566 1796187851654 1796187854882 1796187858179 1796187861523 1796187864774 1796187868048 | tap at 1796187838346 ms: the first sound 328 ms after it | tap at 1796187841630 ms: the first sound 342 ms after it | tap at 1796187844961 ms: the first sound 308 ms after it | tap at 1796187848215 ms: the first sound 351 ms after it | tap at 1796187851279 ms: the first sound 375 ms after it | tap at 1796187854548 ms: the first sound 334 ms after it | tap at 1796187857859 ms: the first sound 320 ms after it | tap at 1796187861151 ms: the first sound 372 ms after it | tap at 1796187864406 ms: the first sound 368 ms after it | tap at 1796187867680 ms: the first sound 368 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796187836693.2 ms by the reads' lowest (1796187836937.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 350 reads, 325 flips | 10 of 10 events paired: the sound 66.1 ms after its picture at the median, from -62.9 to 86.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796187839448.4, 7.8), (1796187843421.7, 10.9), (1796187850278.1, 14.5), (1796187853762.0, 11.0), (1796187886029.5, 14.1), (1796187888540.9, 10.3), (1796187891089.2, 13.8), (1796187892698.2, 21.7)] | without the sink's latency: from -62.9 to 86.7 | a tap's first changed picture 55.8 ms after it at the median, 146.6 at most | {"tap": 1796187838346.0, "picture_wait": 146.6, "sound_wait": 83.6, "offset": -62.9, "offset_mixed": -62.9} | {"tap": 1796187841630.0, "picture_wait": 45.3, "sound_wait":
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -62.9 ms against its picture without the sink's latency (-62.9 with it), the median 66.1 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 86.7 ms after its picture, the median 66.1 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 55.8 ms after it at the median, 146.6 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 19694: alive (state S, cpu ticks 391 to 411)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796187970838 1796187974998 1796187977668 1796187980944 1796187984355 | tap at 1796187967293 ms: the first sound 3545 ms after it | tap at 1796187970691 ms: the first sound 147 ms after it | tap at 1796187974135 ms: the first sound 863 ms after it | tap at 1796187977486 ms: the first sound 182 ms after it | tap at 1796187980778 ms: the first sound 166 ms after it | tap at 1796187984187 ms: the first sound 168 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796187965833.7 ms by the reads' lowest (1796187965833.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 266 reads, 224 flips | 5 of 6 events paired: the sound 80.2 ms after its picture at the median, from 65.7 to 104.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796187966580.9, 3.2), (1796188000797.6, 14.1), (1796188000849.2, 23.0), (1796188000876.8, 27.3)] | without the sink's latency: from 65.7 to 104.6 | a tap's first changed picture 99.0 ms after it at the median, 786.0 at most | {"tap": 1796187967293.0, "picture_wait": 643.4, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796187970691.0, "picture_wait": 79.0, "sound_wait": 148.8, "offset": 69.7, "offset_mixed": 69.7} | {"tap": 1796187974135.0, "picture_wait": 786.0, "sound_wa
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 65.7 ms against its picture without the sink's latency (65.7 with it), the median 80.2 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 104.6 ms after its picture, the median 80.2 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 99.0 ms after it at the median, 786.0 at most (at most 250)

### mojo / flash-lane — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off th
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,114-440,412: 3.0 s, flips 41 (13.7/s), changes 39 (13.0/s), reads 42, distinct 40, spacing median 62 p90 129 max 198 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,114-440,412: 3.0 s, flips 40 (13.3/s), changes 0 (0.0/s), reads 41, distinct 1, spacing median 66 p90 137 max 153 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,114-440,412: 3.0 s, flips 44 (14.7/s), changes 41 (13.7/s), reads 45, distinct 42, spacing median 65 p90 106 max 163 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 95
    CHECK ok 16-flash-rate: content 40,1-440,273: 3.0 s, flips 47 (15.7/s), changes 46 (15.3/s), reads 48, distinct 47, spacing median 64 p90 96 max 172 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,273: 3.0 s, flips 40 (13.3/s), changes 0 (0.0/s), reads 41, distinct 1, spacing median 69 p90 125 max 169 ms (wanted 0..4/s)

### mojo / flash-sound — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +3 s, load done at +10 s, 11 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31139 rms 21985 frames 45056 hz 440 env 31133,31134,31135,31139,31134,31127, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2951,2956,2939,2950,2955,2937, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mojo / flash-sync-app-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 31615: alive (state S, cpu ticks 455 to 477)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796188214879 1796188218107 1796188221358 1796188224585 1796188227882 1796188231226 1796188234268 1796188237588 1796188240793 1796188244090 | tap at 1796188214537 ms: the first sound 342 ms after it | tap at 1796188217761 ms: the first sound 346 ms after it | tap at 1796188221049 ms: the first sound 309 ms after it | tap at 1796188224257 ms: the first sound 328 ms after it | tap at 1796188227568 ms: the first sound 314 ms after it | tap at 1796188230879 ms: the first sound 347 ms after it | tap at 1796188233931 ms: the first sound 337 ms after it | tap at 1796188237213 ms: the first sound 375 ms after it | tap at 1796188240457 ms: the first sound 336 ms after it | tap at 1796188243771 ms: the first sound 319 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796188212928.8 ms by the reads' lowest (1796188213170.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 360 reads, 335 flips | 10 of 10 events paired: the sound 51.6 ms after its picture at the median, from -81.5 to 87.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796188215683.9, 7.3), (1796188219652.3, 10.9), (1796188267815.1, 14.5), (1796188268473.5, 18.6), (1796188268962.0, 26.7)] | without the sink's latency: from -81.5 to 87.6 | a tap's first changed picture 51.8 ms after it at the median, 182.6 at most | {"tap": 1796188214537.0, "picture_wait": 182.6, "sound_wait": 101.0, "offset": -81.5, "offset_mixed": -81.5} | {"tap": 1796188217761.0, "picture_wait": 46.5, "sound_wait": 114.6, "offset": 68.1, "offset_mixed": 68.1} | {"tap": 1796188221049.0, "
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -81.5 ms against its picture without the sink's latency (-81.5 with it), the median 51.6 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 87.6 ms after its picture, the median 51.6 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 51.8 ms after it at the median, 182.6 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 10 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 3987: alive (state S, cpu ticks 408 to 426)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796188335433 1796188338688 1796188341683 1796188345122 1796188348463 | tap at 1796188331887 ms: the first sound 3546 ms after it | tap at 1796188335242 ms: the first sound 191 ms after it | tap at 1796188338537 ms: the first sound 151 ms after it | tap at 1796188341522 ms: the first sound 161 ms after it | tap at 1796188344954 ms: the first sound 168 ms after it | tap at 1796188348305 ms: the first sound 158 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796188330304.7 ms by the reads' lowest (1796188330328.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 263 reads, 241 flips | 5 of 6 events paired: the sound 77.6 ms after its picture at the median, from 69.8 to 100.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796188331171.4, 4.9), (1796188365103.3, 13.7), (1796188365293.9, 19.9), (1796188365320.4, 23.2), (1796188365351.9, 31.5)] | without the sink's latency: from 69.8 to 100.8 | a tap's first changed picture 65.4 ms after it at the median, 149.5 at most | {"tap": 1796188331887.0, "picture_wait": 149.5, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796188335242.0, "picture_wait": 70.5, "sound_wait": 171.3, "offset": 100.8, "offset_mixed": 100.8} | {"tap": 1796188338537.0, "pict
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 69.8 ms against its picture without the sink's latency (69.8 with it), the median 77.6 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 100.8 ms after its picture, the median 77.6 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 65.4 ms after it at the median, 149.5 at most (at most 250)

