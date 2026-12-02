# Finger suite report — 2026-12-02T00:58:59

Shells: enyo, mochi, mojo. Scripts: 5. 1526 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 6174: alive (state S, cpu ticks 260 to 287) | cavekit-flash.md R3 |
| enyo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,282: 3.0 s, flips 45 (15.0/s), changes 0 (0.0/s), reads 47, distinct 1, spacing median 63 p90 85 max 211 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 49.5 ms after it at the median, 113.4 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 72.6 ms after it at the median, 100.4 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 22860: alive (state S, cpu ticks 1925 to 2045); frames: kept/enyo-flash-two-cards-second_.jpg, kept/enyo-flash-two-cards-cardview_-screen.jpg, kept/enyo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mochi | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 28622: alive (state S, cpu ticks 252 to 279) | cavekit-flash.md R3 |
| mochi | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,278: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 67 p90 148 max 183 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mochi | flash-sync-app-keys | **fail** | 9 ok, 2 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -49.8 ms against its picture without the sink's latency (-49.8 with it), the median 41.0 (at most 45 early) / CHECK FAIL 45-av-sync-picture-wait-max: a tap's first changed picture 56.6 ms after it at the median, 259.2 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 72.8 ms after it at the median, 335.6 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 12905: alive (state S, cpu ticks 1988 to 2112); frames: kept/mochi-flash-two-cards-second_.jpg, kept/mochi-flash-two-cards-cardview_-screen.jpg, kept/mochi-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mojo | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 18196: alive (state S, cpu ticks 237 to 264) | cavekit-flash.md R3 |
| mojo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,278: 3.0 s, flips 39 (13.0/s), changes 0 (0.0/s), reads 41, distinct 1, spacing median 68 p90 161 max 240 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mojo | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -59.8 ms against its picture without the sink's latency (-59.8 with it), the median 56.1 (at most 45 early) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 86.2 ms after it at the median, 193.2 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 2440: alive (state R, cpu ticks 2014 to 2138); frames: kept/mojo-flash-two-cards-second_.jpg, kept/mojo-flash-two-cards-cardview_-screen.jpg, kept/mojo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (222414/27163141) jihad (start) running, process 27052
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (222422/138418399) jihad-mochi (start) running, process 16698
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (222430/267188324) jihad-mojo (start) running, process 6262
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

    enyo card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +3 s, load done at +10 s, 16 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 15]
    CHECK ok 14-flash-rate: content 40,123-440,421: 3.0 s, flips 53 (17.7/s), changes 36 (12.0/s), reads 54, distinct 37, spacing median 56 p90 83 max 117 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,463-340,611: 3.0 s, flips 55 (18.3/s), changes 55 (18.3/s), reads 56, distinct 55, spacing median 54 p90 87 max 114 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,643-340,791: 3.0 s, flips 52 (17.3/s), changes 12 (4.0/s), reads 53, distinct 4, spacing median 53 p90 89 max 123 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,123-440,421: 3.0 s, flips 55 (18.3/s), changes 34 (11.3/s), reads 56, distinct 35, spacing median 54 p90 88 max 112 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 6174: alive (state S, cpu ticks 260 to 287)

### enyo / flash-lane — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +2 s, load done at +9 s, 16 content frames at +9 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,123-440,421: 3.0 s, flips 46 (15.3/s), changes 43 (14.3/s), reads 47, distinct 43, spacing median 68 p90 98 max 159 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,123-440,421: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 67 p90 91 max 175 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,123-440,421: 3.0 s, flips 48 (16.0/s), changes 45 (15.0/s), reads 49, distinct 46, spacing median 67 p90 94 max 105 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 140
    CHECK ok 16-flash-rate: content 40,1-440,282: 3.0 s, flips 47 (15.7/s), changes 26 (8.7/s), reads 48, distinct 27, spacing median 67 p90 99 max 116 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,282: 3.0 s, flips 45 (15.0/s), changes 0 (0.0/s), reads 47, distinct 1, spacing median 63 p90 85 max 211 ms (wanted 0..4/s)

### enyo / flash-sync-app-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +3 s, load done at +10 s, 10 content frames at +10 s; the GPU path, frames o
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 14059: alive (state R, cpu ticks 444 to 461)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796191340186 1796191343483 1796191346757 1796191349962 1796191353236 1796191356486 1796191359784 1796191363127 1796191366471 1796191369768 | tap at 1796191339839 ms: the first sound 347 ms after it | tap at 1796191343163 ms: the first sound 320 ms after it | tap at 1796191346446 ms: the first sound 311 ms after it | tap at 1796191349660 ms: the first sound 302 ms after it | tap at 1796191352904 ms: the first sound 332 ms after it | tap at 1796191356168 ms: the first sound 318 ms after it | tap at 1796191359431 ms: the first sound 353 ms after it | tap at 1796191362806 ms: the first sound 321 ms after it | tap at 1796191366100 ms: the first sound 371 ms after it | tap at 1796191369469 ms: the first sound 299 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796191338165.9 ms by the reads' lowest (1796191338404.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 367 reads, 342 flips | 10 of 10 events paired: the sound 38.2 ms after its picture at the median, from -4.4 to 91.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796191340919.8, 5.5), (1796191344620.8, 8.9), (1796191394141.2, 19.5), (1796191394200.2, 27.8)] | without the sink's latency: from -4.4 to 91.5 | a tap's first changed picture 49.5 ms after it at the median, 113.4 at most | {"tap": 1796191339839.0, "picture_wait": 113.4, "sound_wait": 109.0, "offset": -4.4, "offset_mixed": -4.4} | {"tap": 1796191343163.0, "picture_wait": 50.3, "sound_wait": 90.3, "offset": 40.0, "offset_mixed": 40.0} | {"tap": 1796191346446.0, "picture_wait": 44.8, "sound_wai
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -4.4 ms against its picture without the sink's latency (-4.4 with it), the median 38.2 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 91.5 ms after its picture, the median 38.2 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 49.5 ms after it at the median, 113.4 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 18674: alive (state S, cpu ticks 420 to 436)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796191466505 1796191469714 1796191473149 1796191476472 1796191479767 | tap at 1796191462925 ms: the first sound 3580 ms after it | tap at 1796191466318 ms: the first sound 187 ms after it | tap at 1796191469554 ms: the first sound 160 ms after it | tap at 1796191472944 ms: the first sound 205 ms after it | tap at 1796191476300 ms: the first sound 172 ms after it | tap at 1796191479583 ms: the first sound 184 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796191461167.3 ms by the reads' lowest (1796191461195.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 265 reads, 249 flips | 5 of 6 events paired: the sound 96.9 ms after its picture at the median, from 35.1 to 101.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796191462058.5, 3.4), (1796191469488.2, 6.5), (1796191476647.8, 3.0), (1796191496103.6, 13.4), (1796191496158.8, 18.8), (1796191496210.7, 27.7)] | without the sink's latency: from 35.1 to 101.9 | a tap's first changed picture 72.6 ms after it at the median, 100.4 at most | {"tap": 1796191462925.0, "picture_wait": 97.7, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796191466318.0, "picture_wait": 65.8, "sound_wait": 162.6, "offset": 96.9, "offset_mixed": 96.9} | {"tap": 17
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 35.1 ms against its picture without the sink's latency (35.1 with it), the median 96.9 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 101.9 ms after its picture, the median 96.9 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 72.6 ms after it at the median, 100.4 at most (at most 250)

### enyo / flash-two-cards — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s, 7 content frames at +8
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,123-440,421: 3.0 s, flips 48 (16.0/s), changes 47 (15.7/s), reads 50, distinct 46, spacing median 49 p90 93 max 322 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 22860:S (at most 1)
    CHECK ok 23-flash-rate: content 40,123-440,421: 3.0 s, flips 30 (10.0/s), changes 10 (3.3/s), reads 34, distinct 11, spacing median 79 p90 210 max 349 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,123-440,421: 3.0 s, flips 41 (13.7/s), changes 40 (13.3/s), reads 42, distinct 41, spacing median 65 p90 108 max 143 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 22860:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,123-440,421: 3.0 s, flips 43 (14.3/s), changes 40 (13.3/s), reads 44, distinct 41, spacing median 67 p90 96 max 117 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 22860:S (at most 1)
    CHECK ok 52-plugin: plugin-container 22860: alive (state S, cpu ticks 1925 to 2045)

### mochi / flash-lane-beside — pass

    mochi card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +1 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 14]
    CHECK ok 14-flash-rate: content 40,119-440,417: 3.0 s, flips 51 (17.0/s), changes 29 (9.7/s), reads 52, distinct 30, spacing median 54 p90 92 max 109 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,459-340,607: 3.0 s, flips 46 (15.3/s), changes 46 (15.3/s), reads 47, distinct 42, spacing median 63 p90 101 max 154 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,639-340,787: 3.0 s, flips 50 (16.7/s), changes 11 (3.7/s), reads 51, distinct 4, spacing median 60 p90 89 max 108 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,119-440,417: 3.0 s, flips 51 (17.0/s), changes 34 (11.3/s), reads 52, distinct 35, spacing median 56 p90 92 max 116 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 28622: alive (state S, cpu ticks 252 to 279)

### mochi / flash-lane — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off 
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,119-440,417: 3.0 s, flips 45 (15.0/s), changes 40 (13.3/s), reads 46, distinct 41, spacing median 68 p90 99 max 196 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,119-440,417: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 67 p90 128 max 160 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,119-440,417: 3.0 s, flips 49 (16.3/s), changes 45 (15.0/s), reads 50, distinct 46, spacing median 66 p90 94 max 106 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 140
    CHECK ok 16-flash-rate: content 40,1-440,278: 3.0 s, flips 47 (15.7/s), changes 42 (14.0/s), reads 49, distinct 43, spacing median 56 p90 125 max 206 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,278: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 67 p90 148 max 183 ms (wanted 0..4/s)

### mochi / flash-sync-app-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 3967: alive (state S, cpu ticks 436 to 454)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796191850228 1796191853154 1796191856451 1796191859632 1796191862952 1796191866273 1796191869593 1796191872867 1796191876211 1796191879392 | tap at 1796191849776 ms: the first sound 452 ms after it | tap at 1796191852811 ms: the first sound 343 ms after it | tap at 1796191856079 ms: the first sound 372 ms after it | tap at 1796191859307 ms: the first sound 325 ms after it | tap at 1796191862606 ms: the first sound 346 ms after it | tap at 1796191865911 ms: the first sound 362 ms after it | tap at 1796191869270 ms: the first sound 323 ms after it | tap at 1796191872530 ms: the first sound 337 ms after it | tap at 1796191875833 ms: the first sound 378 ms after it | tap at 1796191879080 ms: the first sound 312 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796191847997.6 ms by the reads' lowest (1796191848239.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 345 reads, 325 flips | 10 of 10 events paired: the sound 41.0 ms after its picture at the median, from -49.8 to 81.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796191850751.9, 6.7), (1796191853313.9, 10.5), (1796191902395.2, 13.5), (1796191903814.1, 17.0), (1796191904003.6, 22.7), (1796191904034.2, 30.1)] | without the sink's latency: from -49.8 to 81.5 | a tap's first changed picture 56.6 ms after it at the median, 259.2 at most | {"tap": 1796191849776.0, "picture_wait": 259.2, "sound_wait": 209.4, "offset": -49.8, "offset_mixed": -49.8} | {"tap": 1796191852811.0, "picture_wait": 51.1, "sound_wait": 108.4, "offset": 57.3, "offset_mixed": 57.3} | {
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -49.8 ms against its picture without the sink's latency (-49.8 with it), the median 41.0 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 81.5 ms after its picture, the median 41.0 (at most 125 late)
    CHECK FAIL 45-av-sync-picture-wait-max: a tap's first changed picture 56.6 ms after it at the median, 259.2 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 6 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 8704: alive (state S, cpu ticks 409 to 430)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796191972870 1796191976149 1796191979562 1796191982837 1796191986202 | tap at 1796191969391 ms: the first sound 3479 ms after it | tap at 1796191972734 ms: the first sound 136 ms after it | tap at 1796191976024 ms: the first sound 125 ms after it | tap at 1796191979409 ms: the first sound 153 ms after it | tap at 1796191982695 ms: the first sound 142 ms after it | tap at 1796191986050 ms: the first sound 152 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796191968195.7 ms by the reads' lowest (1796191968195.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 259 reads, 242 flips | 5 of 6 events paired: the sound 73.9 ms after its picture at the median, from 67.6 to 82.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796191974969.7, 3.4), (1796192003158.3, 15.1), (1796192003209.9, 21.8), (1796192003238.4, 27.0)] | without the sink's latency: from 67.6 to 82.4 | a tap's first changed picture 72.8 ms after it at the median, 335.6 at most | {"tap": 1796191969391.0, "picture_wait": 335.6, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796191972734.0, "picture_wait": 65.4, "sound_wait": 139.3, "offset": 73.9, "offset_mixed": 73.9} | {"tap": 1796191976024.0, "picture_wait": 60.8, "sound_wait"
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 67.6 ms against its picture without the sink's latency (67.6 with it), the median 73.9 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 82.4 ms after its picture, the median 73.9 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 72.8 ms after it at the median, 335.6 at most (at most 250)

### mochi / flash-two-cards — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 7 content frames at +
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,119-440,417: 3.0 s, flips 44 (14.7/s), changes 44 (14.7/s), reads 46, distinct 45, spacing median 49 p90 126 max 257 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 12905:S (at most 1)
    CHECK ok 23-flash-rate: content 40,119-440,417: 3.0 s, flips 30 (10.0/s), changes 21 (7.0/s), reads 34, distinct 22, spacing median 78 p90 211 max 284 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,119-440,417: 3.0 s, flips 42 (14.0/s), changes 42 (14.0/s), reads 44, distinct 43, spacing median 61 p90 107 max 211 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 12905:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,119-440,417: 3.0 s, flips 42 (14.0/s), changes 41 (13.7/s), reads 44, distinct 42, spacing median 59 p90 99 max 220 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 12905:R (at most 1)
    CHECK ok 52-plugin: plugin-container 12905: alive (state S, cpu ticks 1988 to 2112)

### mojo / flash-lane-beside — pass

    mojo card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +1 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 13]
    CHECK ok 14-flash-rate: content 40,114-440,412: 3.0 s, flips 50 (16.7/s), changes 35 (11.7/s), reads 51, distinct 36, spacing median 55 p90 88 max 113 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,454-340,602: 3.0 s, flips 51 (17.0/s), changes 50 (16.7/s), reads 52, distinct 47, spacing median 60 p90 90 max 104 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,634-340,782: 3.0 s, flips 51 (17.0/s), changes 12 (4.0/s), reads 52, distinct 4, spacing median 58 p90 89 max 102 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,114-440,412: 3.0 s, flips 53 (17.7/s), changes 34 (11.3/s), reads 54, distinct 35, spacing median 57 p90 87 max 96 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 18196: alive (state S, cpu ticks 237 to 264)

### mojo / flash-lane — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off th
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,114-440,412: 3.0 s, flips 44 (14.7/s), changes 40 (13.3/s), reads 45, distinct 41, spacing median 59 p90 129 max 175 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,114-440,412: 3.0 s, flips 44 (14.7/s), changes 0 (0.0/s), reads 45, distinct 1, spacing median 66 p90 103 max 155 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,114-440,412: 3.0 s, flips 44 (14.7/s), changes 40 (13.3/s), reads 45, distinct 41, spacing median 55 p90 131 max 193 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 90
    CHECK ok 16-flash-rate: content 40,1-440,278: 3.0 s, flips 49 (16.3/s), changes 36 (12.0/s), reads 50, distinct 37, spacing median 66 p90 93 max 133 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,278: 3.0 s, flips 39 (13.0/s), changes 0 (0.0/s), reads 41, distinct 1, spacing median 68 p90 161 max 240 ms (wanted 0..4/s)

### mojo / flash-sync-app-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 26022: alive (state S, cpu ticks 439 to 457)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796192349417 1796192352667 1796192355895 1796192359123 1796192362397 1796192365671 1796192368921 1796192372149 1796192375469 1796192378511 | tap at 1796192349066 ms: the first sound 351 ms after it | tap at 1796192352326 ms: the first sound 341 ms after it | tap at 1796192355547 ms: the first sound 348 ms after it | tap at 1796192358771 ms: the first sound 352 ms after it | tap at 1796192362082 ms: the first sound 315 ms after it | tap at 1796192365313 ms: the first sound 358 ms after it | tap at 1796192368565 ms: the first sound 356 ms after it | tap at 1796192371817 ms: the first sound 332 ms after it | tap at 1796192375124 ms: the first sound 345 ms after it | tap at 1796192378146 ms: the first sound 365 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796192347545.4 ms by the reads' lowest (1796192347789.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 363 reads, 335 flips | 10 of 10 events paired: the sound 56.1 ms after its picture at the median, from -59.8 to 73.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796192350300.5, 7.5), (1796192351770.0, 10.9), (1796192396391.3, 14.1), (1796192403363.1, 18.6), (1796192403557.6, 28.9)] | without the sink's latency: from -59.8 to 73.5 | a tap's first changed picture 53.4 ms after it at the median, 166.8 at most | {"tap": 1796192349066.0, "picture_wait": 166.8, "sound_wait": 107.0, "offset": -59.8, "offset_mixed": -59.8} | {"tap": 1796192352326.0, "picture_wait": 76.1, "sound_wait": 107.2, "offset": 31.2, "offset_mixed": 31.2} | {"tap": 1796192355547.0, "
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -59.8 ms against its picture without the sink's latency (-59.8 with it), the median 56.1 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 73.5 ms after its picture, the median 56.1 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 53.4 ms after it at the median, 166.8 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 30693: alive (state S, cpu ticks 396 to 416)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796192465475 1796192469079 1796192472468 1796192475721 1796192479248 | tap at 1796192462265 ms: the first sound 3210 ms after it | tap at 1796192465313 ms: the first sound 162 ms after it | tap at 1796192468960 ms: the first sound 119 ms after it | tap at 1796192472290 ms: the first sound 178 ms after it | tap at 1796192475575 ms: the first sound 146 ms after it | tap at 1796192479100 ms: the first sound 148 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796192460801.4 ms by the reads' lowest (1796192460804.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 255 reads, 242 flips | 5 of 6 events paired: the sound 66.2 ms after its picture at the median, from 48.6 to 87.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796192467077.8, 4.7), (1796192495268.7, 8.2), (1796192495788.7, 18.1), (1796192495818.0, 24.1), (1796192495847.9, 30.8)] | without the sink's latency: from 48.6 to 87.6 | a tap's first changed picture 86.2 ms after it at the median, 193.2 at most | {"tap": 1796192462265.0, "picture_wait": 193.2, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796192465313.0, "picture_wait": 104.9, "sound_wait": 162.0, "offset": 57.1, "offset_mixed": 57.1} | {"tap": 1796192468960.0, "picture_
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 48.6 ms against its picture without the sink's latency (48.6 with it), the median 66.2 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 87.6 ms after its picture, the median 66.2 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 86.2 ms after it at the median, 193.2 at most (at most 250)

### mojo / flash-two-cards — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +7 s, 4 content frames at +7
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,114-440,412: 3.0 s, flips 55 (18.3/s), changes 55 (18.3/s), reads 56, distinct 56, spacing median 45 p90 91 max 207 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 2440:S (at most 1)
    CHECK ok 23-flash-rate: content 40,114-440,412: 3.0 s, flips 28 (9.3/s), changes 27 (9.0/s), reads 33, distinct 28, spacing median 78 p90 139 max 482 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,114-440,412: 3.0 s, flips 40 (13.3/s), changes 38 (12.7/s), reads 43, distinct 39, spacing median 56 p90 114 max 289 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 2440:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,114-440,412: 3.0 s, flips 41 (13.7/s), changes 41 (13.7/s), reads 42, distinct 42, spacing median 64 p90 115 max 149 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 2440:S (at most 1)
    CHECK ok 52-plugin: plugin-container 2440: alive (state R, cpu ticks 2014 to 2138)

