# Finger suite report — 2026-12-06T04:28:42

Shells: enyo, mochi, mojo. Scripts: 10. 3045 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-focus-field | **pass** | 12 ok, 0 failed | CHECK ok 33-plugin: plugin-container 12098: alive (state R, cpu ticks 938 to 1022) | cavekit-flash.md R10 |
| enyo | flash-input-keys | **pass** | 13 ok, 0 failed | CHECK ok 31-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused) | cavekit-flash.md R5 |
| enyo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,282: 3.0 s, flips 44 (14.7/s), changes 0 (0.0/s), reads 45, distinct 1, spacing median 66 p90 91 max 162 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 43.5 ms after it at the median, 99.6 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 12 ok, 0 failed | CHECK ok 42-av-sync-picture-wait-max: a tap's first changed picture 58.0 ms after it at the median, 81.2 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-video-h264 | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 79.5 ms after its picture, the median 64.4 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 43.1 ms after its picture, the median -0.1 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 9014: alive (state S, cpu ticks 2021 to 2153); frames: kept/enyo-flash-two-cards-second_.jpg, kept/enyo-flash-two-cards-cardview_-screen.jpg, kept/enyo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| enyo | flash-video-controls | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 14222: alive (state S, cpu ticks 2343 to 2357) | cavekit-flash.md R8 |
| enyo | flash-video-h264-480 | **pass** | 14 ok, 0 failed | CHECK ok 29-plugin: plugin-container 20437: alive (state S, cpu ticks 1495 to 1512) | cavekit-flash.md R8 |
| mochi | flash-focus-field | **pass** | 12 ok, 0 failed | CHECK ok 33-plugin: plugin-container 24437: alive (state S, cpu ticks 856 to 942) | cavekit-flash.md R10 |
| mochi | flash-input-keys | **pass** | 13 ok, 0 failed | CHECK ok 31-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused) | cavekit-flash.md R5 |
| mochi | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,280: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 68 p90 145 max 169 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mochi | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 45.5 ms after it at the median, 92.2 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 11 ok, 1 failed | CHECK FAIL 41-av-sync-late-max: the latest sound 128.9 ms after its picture, the median 91.2 (at most 125 late) | cavekit-flash.md R14 |
| mochi | flash-sync-video-h264 | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 89.5 ms after its picture, the median 56.1 (at most 125 late) | cavekit-flash.md R14 |
| mochi | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 38.0 ms after its picture, the median 0.3 (at most 125 late) | cavekit-flash.md R14 |
| mochi | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 21293: alive (state S, cpu ticks 2055 to 2172); frames: kept/mochi-flash-two-cards-second_.jpg, kept/mochi-flash-two-cards-cardview_-screen.jpg, kept/mochi-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mochi | flash-video-controls | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 27069: alive (state S, cpu ticks 2327 to 2343) | cavekit-flash.md R8 |
| mochi | flash-video-h264-480 | **fail** | 13 ok, 1 failed | CHECK FAIL 18-flash-rate: content 40,119-440,417: 6.0 s, flips 60 (10.0/s), changes 55 (9.2/s), reads 63, distinct 52, spacing median 97 p90 160 max 270 ms (wanted 9.3..40/s); frames: kept/mochi-flash-video-h264-480-18-flash-rate_.jpg | cavekit-flash.md R8 |
| mojo | flash-focus-field | **pass** | 12 ok, 0 failed | CHECK ok 33-plugin: plugin-container 5662: alive (state S, cpu ticks 903 to 989) | cavekit-flash.md R10 |
| mojo | flash-input-keys | **pass** | 13 ok, 0 failed | CHECK ok 31-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused) | cavekit-flash.md R5 |
| mojo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,275: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 65 p90 133 max 191 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mojo | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -50.6 ms against its picture without the sink's latency (-50.6 with it), the median 54.4 (at most 45 early) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 12 ok, 0 failed | CHECK ok 42-av-sync-picture-wait-max: a tap's first changed picture 60.9 ms after it at the median, 77.3 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-video-h264 | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 94.8 ms after its picture, the median 48.8 (at most 125 late) | cavekit-flash.md R14 |
| mojo | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 46.5 ms after its picture, the median 0.9 (at most 125 late) | cavekit-flash.md R14 |
| mojo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 2745: alive (state S, cpu ticks 1981 to 2110); frames: kept/mojo-flash-two-cards-second_.jpg, kept/mojo-flash-two-cards-cardview_-screen.jpg, kept/mojo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mojo | flash-video-controls | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 8393: alive (state S, cpu ticks 2385 to 2402) | cavekit-flash.md R8 |
| mojo | flash-video-h264-480 | **pass** | 14 ok, 0 failed | CHECK ok 29-plugin: plugin-container 15407: alive (state S, cpu ticks 1503 to 1520) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (582106/366456575) jihad (start) running, process 23013
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (582115/137501759) jihad-mochi (start) running, process 4131
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (582124/190819980) jihad-mojo (start) running, process 17871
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

### enyo / flash-focus-field — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=3&movie=avm2&clip=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +3 s, load done at +9 s, 7 content f
    WAIT ok 17-rect sel:embed
    CHECK ok 18-flash-rate: content 40,123-440,421: 3.0 s, flips 56 (18.7/s), changes 53 (17.7/s), reads 57, distinct 54, spacing median 44 p90 88 max 187 ms (wanted 12..100/s)
    WAIT ok 20-text down = [down 101 100]
    CHECK ok 21-flash-rate: content 40,123-440,421: 3.0 s, flips 76 (25.3/s), changes 69 (23.0/s), reads 77, distinct 69, spacing median 36 p90 74 max 138 ms (wanted 12..100/s)
    CHECK ok 23-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 25-text pfv = [pf ab]
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 28-flash-rate: content 40,123-440,421: 5.0 s, flips 95 (19.0/s), changes 93 (18.6/s), reads 97, distinct 93, spacing median 47 p90 88 max 221 ms (wanted 12..100/s)
    CHECK ok 29-audio: the movie's audio: open running audible
    CHECK ok 31-number: n-down = 2 (wanted 2..2)
    CHECK ok 32-flash-rate: content 40,123-440,421: 3.0 s, flips 62 (20.7/s), changes 50 (16.7/s), reads 64, distinct 50, spacing median 43 p90 71 max 213 ms (wanted 12..100/s)
    CHECK ok 33-plugin: plugin-container 12098: alive (state R, cpu ticks 938 to 1022)

### enyo / flash-input-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +2 s, load done at +9 s, 12 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 15-text keydown = [keydown 65 97]
    WAIT ok 17-text keydown = [keydown 49 49]
    WAIT ok 19-text keydown = [keydown 32 32]
    CHECK ok 20-card-scroll: the card's scroll y 0 (want 0 within 5); the engine's 0
    WAIT ok 22-text keydown = [keydown 38 0]
    WAIT ok 24-text keydown = [keydown 39 0]
    WAIT ok 26-text keydown = [keydown 40 0]
    WAIT ok 28-text keydown = [keydown 37 0]
    CHECK ok 29-card-scroll: the card's scroll y 0 (want 0 within 5); the engine's 0
    CHECK ok 31-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)

### enyo / flash-lane — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +2 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,123-440,421: 3.0 s, flips 47 (15.7/s), changes 43 (14.3/s), reads 48, distinct 44, spacing median 66 p90 94 max 156 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,123-440,421: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 67 p90 140 max 177 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,123-440,421: 3.0 s, flips 45 (15.0/s), changes 42 (14.0/s), reads 46, distinct 43, spacing median 62 p90 128 max 164 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 140
    CHECK ok 16-flash-rate: content 40,1-440,282: 3.0 s, flips 48 (16.0/s), changes 31 (10.3/s), reads 49, distinct 32, spacing median 52 p90 127 max 152 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,282: 3.0 s, flips 44 (14.7/s), changes 0 (0.0/s), reads 45, distinct 1, spacing median 66 p90 91 max 162 ms (wanted 0..4/s)

### enyo / flash-sync-app-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 24554: alive (state S, cpu ticks 430 to 444)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796549619438 1796549622735 1796549626009 1796549629306 1796549632534 1796549635692 1796549638641 1796549641915 1796549645212 1796549648486 | tap at 1796549619105 ms: the first sound 333 ms after it | tap at 1796549622420 ms: the first sound 315 ms after it | tap at 1796549625655 ms: the first sound 354 ms after it | tap at 1796549628967 ms: the first sound 339 ms after it | tap at 1796549632151 ms: the first sound 383 ms after it | tap at 1796549635338 ms: the first sound 354 ms after it | tap at 1796549638324 ms: the first sound 317 ms after it | tap at 1796549641556 ms: the first sound 359 ms after it | tap at 1796549644894 ms: the first sound 318 ms after it | tap at 1796549648145 ms: the first sound 341 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796549617468.3 ms by the reads' lowest (1796549617710.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 374 reads, 343 flips | 10 of 10 events paired: the sound 63.1 ms after its picture at the median, from -8.7 to 103.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796549620223.8, 5.5), (1796549622781.4, 9.1), (1796549670122.0, 12.6), (1796549673281.7, 15.7), (1796549673470.9, 19.4), (1796549673501.2, 26.4)] | without the sink's latency: from -8.7 to 103.7 | a tap's first changed picture 43.5 ms after it at the median, 99.6 at most | {"tap": 1796549619105.0, "picture_wait": 99.6, "sound_wait": 90.9, "offset": -8.7, "offset_mixed": -8.7} | {"tap": 1796549622420.0, "picture_wait": 41.0, "sound_wait": 78.9, "offset": 37.9, "offset_mixed": 37.9} | {"tap": 
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -8.7 ms against its picture without the sink's latency (-8.7 with it), the median 63.1 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 103.7 ms after its picture, the median 63.1 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 43.5 ms after it at the median, 99.6 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 18-rect m
    WAIT ok 19-still m
    WAIT ok 21-still m
    CHECK ok 34-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 43-plugin: plugin-container 29203: alive (state S, cpu ticks 409 to 423)
    SOUND sound: 35.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 6 | onsets at ms: 1796549742985 1796549746197 1796549749290 1796549752540 1796549755932 1796549759134 | tap at 1796549742792 ms: the first sound 193 ms after it | tap at 1796549745999 ms: the first sound 198 ms after it | tap at 1796549749093 ms: the first sound 197 ms after it | tap at 1796549752368 ms: the first sound 172 ms after it | tap at 1796549755744 ms: the first sound 188 ms after it | tap at 1796549758952 ms: the first sound 182 ms after it
    CHECK ok 36-sound-onsets-min: 6 sounds begin (at least 6)
    CHECK ok 37-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 38-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796549741334.9 ms by the reads' lowest (1796549741365.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 6 sounds, 268 reads, 260 flips | 6 of 6 events paired: the sound 103.1 ms after its picture at the median, from 72.8 to 120.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796549775777.4, 4.2), (1796549776267.7, 9.9), (1796549776296.2, 15.3), (1796549776328.0, 19.3), (1796549776377.5, 26.9)] | without the sink's latency: from 72.8 to 120.7 | a tap's first changed picture 58.0 ms after it at the median, 81.2 at most | {"tap": 1796549742792.0, "picture_wait": 61.6, "sound_wait": 162.8, "offset": 101.2, "offset_mixed": 101.2} | {"tap": 1796549745999.0, "picture_wait": 49.9, "sound_wait": 170.6, "offset": 120.7, "offset_mixed": 120.7} | {"tap": 1796549749093.0, "pic
    CHECK ok 39-av-sync-events-min: 6 of 6 events with a sound and a picture (at least 5)
    CHECK ok 40-av-sync-early-max: the earliest sound 72.8 ms against its picture without the sink's latency (72.8 with it), the median 103.1 (at most 45 early)
    CHECK ok 41-av-sync-late-max: the latest sound 120.7 ms after its picture, the median 103.1 (at most 125 late)
    CHECK ok 42-av-sync-picture-wait-max: a tap's first changed picture 58.0 ms after it at the median, 81.2 at most (at most 250)

### enyo / flash-sync-video-h264 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +3 s, load done at +11 s, 9 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 1151: alive (state S, cpu ticks 2407 to 2428)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796549840793 1796549842173 1796549845002 1796549846382 1796549848669 1796549850298 1796549853005 1796549854506 1796549856881 1796549858590 1796549861169 1796549862671 1796549865101
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796549839118.8 ms by the reads' lowest (1796549839126.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 1028 reads, 1023 flips | 13 of 13 events paired: the sound 64.4 ms after its picture at the median, from 16.0 to 79.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796549842191.0, 3.8), (1796549850654.6, 8.3), (1796549851253.5, 5.2), (1796549866002.2, 8.6), (1796549867089.5, 13.9), (1796549867115.9, 17.0)] | without the sink's latency: from 16.0 to 79.5 | {"picture": 1796549840715.8, "sound": 1796549840788.6, "offset": 72.8, "offset_mixed": 72.8} | {"picture": 1796549842090.2, "sound": 1796549842169.7, "offset": 79.5, "offset_mixed": 79.5} | {"picture": 1796549844935.1, "sound": 1796549844999.5, "offset": 64.4, "offset_mixed": 64.4} | {"picture": 1796
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound 16.0 ms against its picture without the sink's latency (16.0 with it), the median 64.4 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 79.5 ms after its picture, the median 64.4 (at most 125 late)

### enyo / flash-sync-video-spark — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +10 s, 23 content fr
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 5144: alive (state S, cpu ticks 779 to 799)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796549932479 1796549933859 1796549936688 1796549938067 1796549940355 1796549941984 1796549944691 1796549946192 1796549948567 1796549950276 1796549952854 1796549954357 1796549956776
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796549932429.2 ms by the reads' lowest (1796549932429.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 660 reads, 655 flips | 12 of 12 events paired: the sound -0.1 ms after its picture at the median, from -20.1 to 43.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796549932992.7, 3.6), (1796549939962.3, 7.1), (1796549951993.3, 4.0), (1796549954553.2, 7.1), (1796549960402.3, 15.6), (1796549960453.8, 21.3)] | without the sink's latency: from -20.1 to 43.1 | {"picture": 1796549933819.6, "sound": 1796549933862.7, "offset": 43.1, "offset_mixed": 43.1} | {"picture": 1796549936694.1, "sound": 1796549936693.1, "offset": -0.9, "offset_mixed": -0.9} | {"picture": 1796549938068.9, "sound": 1796549938072.7, "offset": 3.8, "offset_mixed": 3.8} | {"picture": 179654
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -20.1 ms against its picture without the sink's latency (-20.1 with it), the median -0.1 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 43.1 ms after its picture, the median -0.1 (at most 125 late)

### enyo / flash-two-cards — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 6 content frames at +9
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,123-440,421: 3.0 s, flips 63 (21.0/s), changes 62 (20.7/s), reads 64, distinct 62, spacing median 42 p90 77 max 149 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 9014:S (at most 1)
    CHECK ok 23-flash-rate: content 40,123-440,421: 3.0 s, flips 31 (10.3/s), changes 29 (9.7/s), reads 34, distinct 30, spacing median 86 p90 178 max 232 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,123-440,421: 3.0 s, flips 51 (17.0/s), changes 50 (16.7/s), reads 52, distinct 51, spacing median 50 p90 82 max 169 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 9014:R (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,123-440,421: 3.0 s, flips 46 (15.3/s), changes 46 (15.3/s), reads 47, distinct 47, spacing median 58 p90 104 max 154 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 9014:S (at most 1)
    CHECK ok 52-plugin: plugin-container 9014: alive (state S, cpu ticks 2021 to 2153)

### enyo / flash-video-controls — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +2 s, load done at +10 s, 10 content
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=2.977 dropped=43 fps=30.828516377649326]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 1400 rms 303 frames 45056 hz 158 env 591,870,1292,1085,1400,1255, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=7.81]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=7.81]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 8401 rms 1652 frames 45056 hz 433 env 6235,5661,8183,8401,4820,4238, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=13.897]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=41.064 dropped=57 fps=24.311183144246353]
    CHECK ok 34-number: vseekms = 892 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 41.064 (wanted 37..46)
    CHECK ok 36-number: vtime = 43.102 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.073 dropped=133 fps=25.039123630672925 928 ms before]
    CHECK ok 38-number: vendtime = 86.073 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 14222: alive (state S, cpu ticks 2343 to 2357)

### enyo / flash-video-h264-480 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-480.flv: connected at +2 s, load done at +9 s, 8 content frames at +9 s
    WAIT ok 15-text vmeta = [vmeta codec=7 w=854 h=480 d=20.025]
    WAIT ok 16-text video = [video t=2.299 dropped=11 fps=45.45454545454545]
    CHECK ok 18-flash-rate: content 40,123-440,421: 6.0 s, flips 85 (14.2/s), changes 75 (12.5/s), reads 86, distinct 76, spacing median 62 p90 143 max 200 ms (wanted 9.3..40/s)
    CHECK ok 19-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 20-flash-drawn: drawn: region 40,123-440,421: colours 3427 hash 0c3bf19f rows 298 uniform 0 light none blue 123-420
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 22-sound: sound at the output sink: peak 3898 rms 2750 frames 45056 hz 440 env 3897,3895,3895,3898,3894,3892, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 23-flash-drawn: drawn: region 40,123-440,421: colours 3098 hash f0e78b83 rows 298 uniform 0 light none blue 123-420
    WAIT ok 24-text vend = [vend NetStream.Play.Stop t=19.983 after video t=19.905 dropped=77 fps=38.16793893129771 290 ms before]
    CHECK ok 25-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 26-number: vendtime = 19.905 (wanted 17.5..20.5)
    CHECK ok 27-number: venddropped = 77 (wanted 0..288)
    CHECK ok 28-flash-drawn: drawn: region 40,123-440,421: colours 3453 hash 9b0abca1 rows 298 uniform 0 light none blue 123-420
    CHECK ok 29-plugin: plugin-container 20437: alive (state S, cpu ticks 1495 to 1512)

### mochi / flash-focus-field — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=3&movie=avm2&clip=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 8 content 
    WAIT ok 17-rect sel:embed
    CHECK ok 18-flash-rate: content 40,119-440,417: 3.0 s, flips 55 (18.3/s), changes 54 (18.0/s), reads 56, distinct 55, spacing median 54 p90 103 max 131 ms (wanted 12..100/s)
    WAIT ok 20-text down = [down 101 100]
    CHECK ok 21-flash-rate: content 40,119-440,417: 3.0 s, flips 69 (23.0/s), changes 69 (23.0/s), reads 70, distinct 69, spacing median 32 p90 96 max 148 ms (wanted 12..100/s)
    CHECK ok 23-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 25-text pfv = [pf ab]
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 28-flash-rate: content 40,119-440,417: 5.0 s, flips 114 (22.8/s), changes 113 (22.6/s), reads 115, distinct 112, spacing median 37 p90 93 max 126 ms (wanted 12..100/s)
    CHECK ok 29-audio: the movie's audio: open running audible
    CHECK ok 31-number: n-down = 2 (wanted 2..2)
    CHECK ok 32-flash-rate: content 40,119-440,417: 3.0 s, flips 61 (20.3/s), changes 58 (19.3/s), reads 62, distinct 59, spacing median 38 p90 96 max 153 ms (wanted 12..100/s)
    CHECK ok 33-plugin: plugin-container 24437: alive (state S, cpu ticks 856 to 942)

### mochi / flash-input-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +3 s, load done at +11 s, 12 content frames at +11 s; the GPU path, frames off the main thread (the express lane
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 15-text keydown = [keydown 65 97]
    WAIT ok 17-text keydown = [keydown 49 49]
    WAIT ok 19-text keydown = [keydown 32 32]
    CHECK ok 20-card-scroll: the card's scroll y 0 (want 0 within 5); the engine's 0
    WAIT ok 22-text keydown = [keydown 38 0]
    WAIT ok 24-text keydown = [keydown 39 0]
    WAIT ok 26-text keydown = [keydown 40 0]
    WAIT ok 28-text keydown = [keydown 37 0]
    CHECK ok 29-card-scroll: the card's scroll y 0 (want 0 within 5); the engine's 0
    CHECK ok 31-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)

### mochi / flash-lane — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off 
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,119-440,417: 3.0 s, flips 47 (15.7/s), changes 43 (14.3/s), reads 48, distinct 44, spacing median 59 p90 119 max 165 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,119-440,417: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 68 p90 112 max 139 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,119-440,417: 3.0 s, flips 45 (15.0/s), changes 41 (13.7/s), reads 46, distinct 42, spacing median 63 p90 108 max 140 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 138
    CHECK ok 16-flash-rate: content 40,1-440,280: 3.0 s, flips 45 (15.0/s), changes 25 (8.3/s), reads 46, distinct 26, spacing median 56 p90 119 max 151 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,280: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 68 p90 145 max 169 ms (wanted 0..4/s)

### mochi / flash-sync-app-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 4668: alive (state S, cpu ticks 413 to 425)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796550613659 1796550616887 1796550620114 1796550623458 1796550626685 1796550629936 1796550633140 1796550636368 1796550639572 1796550642800 | tap at 1796550613325 ms: the first sound 334 ms after it | tap at 1796550616521 ms: the first sound 366 ms after it | tap at 1796550619765 ms: the first sound 349 ms after it | tap at 1796550623131 ms: the first sound 327 ms after it | tap at 1796550626343 ms: the first sound 342 ms after it | tap at 1796550629559 ms: the first sound 377 ms after it | tap at 1796550632826 ms: the first sound 314 ms after it | tap at 1796550636020 ms: the first sound 348 ms after it | tap at 1796550639238 ms: the first sound 334 ms after it | tap at 1796550642457 ms: the first sound 343 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796550611661.4 ms by the reads' lowest (1796550611903.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 340 reads, 326 flips | 10 of 10 events paired: the sound 58.8 ms after its picture at the median, from 19.3 to 85.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796550614422.9, 8.1), (1796550631240.8, 12.3), (1796550667477.9, 16.0), (1796550667665.4, 20.7), (1796550667697.5, 29.6)] | without the sink's latency: from 19.3 to 85.4 | a tap's first changed picture 45.5 ms after it at the median, 92.2 at most | {"tap": 1796550613325.0, "picture_wait": 72.0, "sound_wait": 91.2, "offset": 19.3, "offset_mixed": 19.3} | {"tap": 1796550616521.0, "picture_wait": 45.8, "sound_wait": 131.2, "offset": 85.4, "offset_mixed": 85.4} | {"tap": 1796550619765.0, "picture
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 19.3 ms against its picture without the sink's latency (19.3 with it), the median 58.8 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 85.4 ms after its picture, the median 58.8 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 45.5 ms after it at the median, 92.2 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +9 s, 6 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 18-rect m
    WAIT ok 19-still m
    WAIT ok 21-still m
    CHECK ok 34-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 43-plugin: plugin-container 9435: alive (state S, cpu ticks 409 to 424)
    SOUND sound: 35.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 6 | onsets at ms: 1796550735112 1796550738347 1796550741602 1796550744806 1796550748128 1796550751400 | tap at 1796550734905 ms: the first sound 207 ms after it | tap at 1796550738183 ms: the first sound 164 ms after it | tap at 1796550741411 ms: the first sound 191 ms after it | tap at 1796550744660 ms: the first sound 146 ms after it | tap at 1796550747922 ms: the first sound 206 ms after it | tap at 1796550751232 ms: the first sound 168 ms after it
    CHECK ok 36-sound-onsets-min: 6 sounds begin (at least 6)
    CHECK ok 37-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 38-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796550733410.6 ms by the reads' lowest (1796550733431.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 6 sounds, 258 reads, 252 flips | 6 of 6 events paired: the sound 91.2 ms after its picture at the median, from 72.4 to 128.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796550737484.3, 3.4), (1796550768373.3, 14.7), (1796550768423.4, 20.3), (1796550768453.0, 26.7)] | without the sink's latency: from 72.4 to 128.9 | a tap's first changed picture 64.3 ms after it at the median, 98.5 at most | {"tap": 1796550734905.0, "picture_wait": 98.5, "sound_wait": 187.0, "offset": 88.5, "offset_mixed": 88.5} | {"tap": 1796550738183.0, "picture_wait": 52.4, "sound_wait": 146.2, "offset": 93.9, "offset_mixed": 93.9} | {"tap": 1796550741411.0, "picture_wait": 69.5, "sound_wait
    CHECK ok 39-av-sync-events-min: 6 of 6 events with a sound and a picture (at least 5)
    CHECK ok 40-av-sync-early-max: the earliest sound 72.4 ms against its picture without the sink's latency (72.4 with it), the median 91.2 (at most 45 early)
    CHECK FAIL 41-av-sync-late-max: the latest sound 128.9 ms after its picture, the median 91.2 (at most 125 late)
    CHECK ok 42-av-sync-picture-wait-max: a tap's first changed picture 64.3 ms after it at the median, 98.5 at most (at most 250)

### mochi / flash-sync-video-h264 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +10 s, 5 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 13920: alive (state S, cpu ticks 2569 to 2589)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796550835101 1796550836481 1796550839310 1796550840689 1796550842977 1796550844606 1796550847313 1796550848814 1796550851189 1796550852898 1796550855476 1796550856979 1796550859398
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796550834983.5 ms by the reads' lowest (1796550835019.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 999 reads, 996 flips | 12 of 12 events paired: the sound 56.1 ms after its picture at the median, from 41.2 to 89.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796550836337.3, 4.1), (1796550853009.6, 7.2), (1796550853763.1, 3.1), (1796550862974.1, 10.5), (1796550863004.6, 17.8)] | without the sink's latency: from 41.2 to 89.5 | {"picture": 1796550836386.8, "sound": 1796550836449.4, "offset": 62.5, "offset_mixed": 62.5} | {"picture": 1796550839220.7, "sound": 1796550839276.1, "offset": 55.4, "offset_mixed": 55.4} | {"picture": 1796550840612.7, "sound": 1796550840655.3, "offset": 42.6, "offset_mixed": 42.6} | {"picture": 1796550842885.9, "sound": 1796
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound 41.2 ms against its picture without the sink's latency (41.2 with it), the median 56.1 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 89.5 ms after its picture, the median 56.1 (at most 125 late)

### mochi / flash-sync-video-spark — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +9 s, 6 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 17523: alive (state S, cpu ticks 770 to 789)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796550924786 1796550926166 1796550928995 1796550930374 1796550932662 1796550934291 1796550936998 1796550938499 1796550940874 1796550942583 1796550945161 1796550946663 1796550949083
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796550923395.0 ms by the reads' lowest (1796550923403.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 682 reads, 680 flips | 13 of 13 events paired: the sound 0.3 ms after its picture at the median, from -20.4 to 38.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796550924106.9, 4.9), (1796550926664.4, 10.9), (1796550936155.2, 7.4), (1796550940921.0, 10.6), (1796550951368.9, 17.0), (1796550951395.2, 20.1), (1796550951426.6, 28.3)] | without the sink's latency: from -20.4 to 38.0 | {"picture": 1796550924746.3, "sound": 1796550924784.3, "offset": 38.0, "offset_mixed": 38.0} | {"picture": 1796550926147.9, "sound": 1796550926163.9, "offset": 16.0, "offset_mixed": 16.0} | {"picture": 1796550929015.4, "sound": 1796550928995.0, "offset": -20.4, "offset_mixed
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -20.4 ms against its picture without the sink's latency (-20.4 with it), the median 0.3 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 38.0 ms after its picture, the median 0.3 (at most 125 late)

### mochi / flash-two-cards — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 5 content frames at +
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,119-440,417: 3.0 s, flips 63 (21.0/s), changes 62 (20.7/s), reads 65, distinct 61, spacing median 42 p90 76 max 251 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 21293:R (at most 1)
    CHECK ok 23-flash-rate: content 40,119-440,417: 3.0 s, flips 24 (8.0/s), changes 20 (6.7/s), reads 29, distinct 21, spacing median 96 p90 262 max 326 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,119-440,417: 3.0 s, flips 47 (15.7/s), changes 46 (15.3/s), reads 48, distinct 47, spacing median 54 p90 106 max 183 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 21293:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,119-440,417: 3.0 s, flips 22 (7.3/s), changes 21 (7.0/s), reads 28, distinct 22, spacing median 102 p90 235 max 256 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 21293:S (at most 1)
    CHECK ok 52-plugin: plugin-container 21293: alive (state S, cpu ticks 2055 to 2172)

### mochi / flash-video-controls — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +1 s, load done at +8 s, 4 content 
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=0.705 dropped=1 fps=0]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 1292 rms 251 frames 45056 hz 146 env 278,735,870,1292,1085,1132, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=7.366]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=7.366]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 8401 rms 1641 frames 45056 hz 441 env 4705,6235,5196,8183,8401,4820, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=14.341]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=42.422 dropped=32 fps=25.31645569620253]
    CHECK ok 34-number: vseekms = 106 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 40.28 (wanted 37..46)
    CHECK ok 36-number: vtime = 42.422 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.778 dropped=113 fps=23.923444976076556 164 ms before]
    CHECK ok 38-number: vendtime = 86.778 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 27069: alive (state S, cpu ticks 2327 to 2343)

### mochi / flash-video-h264-480 — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-480.flv: connected at +1 s, load done at +8 s, 8 content frames at +8 
    WAIT ok 15-text vmeta = [vmeta codec=7 w=854 h=480 d=20.025]
    WAIT ok 16-text video = [video t=0.731 dropped=0 fps=45.73170731707317]
    CHECK FAIL 18-flash-rate: content 40,119-440,417: 6.0 s, flips 60 (10.0/s), changes 55 (9.2/s), reads 63, distinct 52, spacing median 97 p90 160 max 270 ms (wanted 9.3..40/s)
    CHECK ok 19-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 20-flash-drawn: drawn: region 40,119-440,417: colours 3317 hash 60870ab5 rows 298 uniform 0 light none blue 119-416
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 22-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3896,3895,3897,3895,3895,3893, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 23-flash-drawn: drawn: region 40,119-440,417: colours 3099 hash 50a62b8b rows 298 uniform 0 light none blue 119-416
    WAIT ok 24-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.025 dropped=126 fps=40.106951871657756 1092 ms before]
    CHECK ok 25-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 26-number: vendtime = 19.025 (wanted 17.5..20.5)
    CHECK ok 27-number: venddropped = 126 (wanted 0..288)
    CHECK ok 28-flash-drawn: drawn: region 40,119-440,417: colours 3453 hash 9b0abca1 rows 298 uniform 0 light none blue 119-416
    CHECK ok 29-plugin: plugin-container 1366: alive (state S, cpu ticks 1365 to 1381)

### mojo / flash-focus-field — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=3&movie=avm2&clip=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +10 s, 10 content
    WAIT ok 17-rect sel:embed
    CHECK ok 18-flash-rate: content 40,114-440,412: 3.0 s, flips 60 (20.0/s), changes 59 (19.7/s), reads 61, distinct 60, spacing median 38 p90 107 max 143 ms (wanted 12..100/s)
    WAIT ok 20-text down = [down 101 100]
    CHECK ok 21-flash-rate: content 40,114-440,412: 3.0 s, flips 64 (21.3/s), changes 64 (21.3/s), reads 65, distinct 65, spacing median 39 p90 83 max 111 ms (wanted 12..100/s)
    CHECK ok 23-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 25-text pfv = [pf ab]
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 28-flash-rate: content 40,114-440,412: 5.0 s, flips 108 (21.6/s), changes 104 (20.8/s), reads 109, distinct 102, spacing median 36 p90 94 max 179 ms (wanted 12..100/s)
    CHECK ok 29-audio: the movie's audio: open running audible
    CHECK ok 31-number: n-down = 2 (wanted 2..2)
    CHECK ok 32-flash-rate: content 40,114-440,412: 3.0 s, flips 52 (17.3/s), changes 50 (16.7/s), reads 53, distinct 51, spacing median 44 p90 103 max 187 ms (wanted 12..100/s)
    CHECK ok 33-plugin: plugin-container 5662: alive (state S, cpu ticks 903 to 989)

### mojo / flash-input-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 15-text keydown = [keydown 65 97]
    WAIT ok 17-text keydown = [keydown 49 49]
    WAIT ok 19-text keydown = [keydown 32 32]
    CHECK ok 20-card-scroll: the card's scroll y 0 (want 0 within 5); the engine's 0
    WAIT ok 22-text keydown = [keydown 38 0]
    WAIT ok 24-text keydown = [keydown 39 0]
    WAIT ok 26-text keydown = [keydown 40 0]
    WAIT ok 28-text keydown = [keydown 37 0]
    CHECK ok 29-card-scroll: the card's scroll y 0 (want 0 within 5); the engine's 0
    CHECK ok 31-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)

### mojo / flash-lane — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +9 s, 20 content frames at +9 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,114-440,412: 3.0 s, flips 46 (15.3/s), changes 44 (14.7/s), reads 47, distinct 45, spacing median 60 p90 113 max 128 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,114-440,412: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 66 p90 92 max 166 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,114-440,412: 3.0 s, flips 48 (16.0/s), changes 44 (14.7/s), reads 49, distinct 45, spacing median 67 p90 94 max 109 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 93
    CHECK ok 16-flash-rate: content 40,1-440,275: 3.0 s, flips 46 (15.3/s), changes 36 (12.0/s), reads 47, distinct 37, spacing median 67 p90 93 max 138 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,275: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 65 p90 133 max 191 ms (wanted 0..4/s)

### mojo / flash-sync-app-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 18294: alive (state S, cpu ticks 429 to 442)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796551622493 1796551625720 1796551628646 1796551631665 1796551634869 1796551638143 1796551641394 1796551644598 1796551647756 1796551651007 | tap at 1796551622156 ms: the first sound 337 ms after it | tap at 1796551625369 ms: the first sound 351 ms after it | tap at 1796551628321 ms: the first sound 325 ms after it | tap at 1796551631328 ms: the first sound 337 ms after it | tap at 1796551634545 ms: the first sound 324 ms after it | tap at 1796551637805 ms: the first sound 338 ms after it | tap at 1796551641038 ms: the first sound 356 ms after it | tap at 1796551644246 ms: the first sound 352 ms after it | tap at 1796551647439 ms: the first sound 317 ms after it | tap at 1796551650686 ms: the first sound 321 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796551620389.7 ms by the reads' lowest (1796551620629.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 369 reads, 331 flips | 10 of 10 events paired: the sound 54.4 ms after its picture at the median, from -50.6 to 78.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796551622654.9, 4.9), (1796551622984.6, 8.5), (1796551627766.6, 12.4), (1796551676366.5, 16.7), (1796551676395.0, 22.0), (1796551676425.4, 29.1)] | without the sink's latency: from -50.6 to 78.7 | a tap's first changed picture 46.0 ms after it at the median, 148.0 at most | {"tap": 1796551622156.0, "picture_wait": 148.0, "sound_wait": 97.4, "offset": -50.6, "offset_mixed": -50.6} | {"tap": 1796551625369.0, "picture_wait": 46.3, "sound_wait": 123.3, "offset": 77.0, "offset_mixed": 77.0} | {"t
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -50.6 ms against its picture without the sink's latency (-50.6 with it), the median 54.4 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 78.7 ms after its picture, the median 54.4 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 46.0 ms after it at the median, 148.0 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 18-rect m
    WAIT ok 19-still m
    WAIT ok 21-still m
    CHECK ok 34-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 43-plugin: plugin-container 22966: alive (state S, cpu ticks 433 to 447)
    SOUND sound: 35.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 6 | onsets at ms: 1796551749542 1796551752685 1796551755685 1796551758935 1796551762141 1796551765250 | tap at 1796551749352 ms: the first sound 190 ms after it | tap at 1796551752549 ms: the first sound 136 ms after it | tap at 1796551755541 ms: the first sound 144 ms after it | tap at 1796551758768 ms: the first sound 167 ms after it | tap at 1796551761996 ms: the first sound 145 ms after it | tap at 1796551765115 ms: the first sound 135 ms after it
    CHECK ok 36-sound-onsets-min: 6 sounds begin (at least 6)
    CHECK ok 37-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 38-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796551748088.2 ms by the reads' lowest (1796551748111.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 6 sounds, 267 reads, 255 flips | 6 of 6 events paired: the sound 62.2 ms after its picture at the median, from 50.6 to 95.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796551752135.9, 3.7), (1796551782724.5, 9.0), (1796551783076.3, 18.9)] | without the sink's latency: from 50.6 to 95.3 | a tap's first changed picture 60.9 ms after it at the median, 77.3 at most | {"tap": 1796551749352.0, "picture_wait": 77.3, "sound_wait": 169.0, "offset": 91.7, "offset_mixed": 91.7} | {"tap": 1796551752549.0, "picture_wait": 54.6, "sound_wait": 114.6, "offset": 60.0, "offset_mixed": 60.0} | {"tap": 1796551755541.0, "picture_wait": 59.0, "sound_wait": 123.4, "offset": 64.4, "o
    CHECK ok 39-av-sync-events-min: 6 of 6 events with a sound and a picture (at least 5)
    CHECK ok 40-av-sync-early-max: the earliest sound 50.6 ms against its picture without the sink's latency (50.6 with it), the median 62.2 (at most 45 early)
    CHECK ok 41-av-sync-late-max: the latest sound 95.3 ms after its picture, the median 62.2 (at most 125 late)
    CHECK ok 42-av-sync-picture-wait-max: a tap's first changed picture 60.9 ms after it at the median, 77.3 at most (at most 250)

### mojo / flash-sync-video-h264 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +9 s, 3 content frame
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 27355: alive (state S, cpu ticks 2446 to 2466)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796551850126 1796551851506 1796551854335 1796551855714 1796551858002 1796551859631 1796551862338 1796551863839 1796551866214 1796551867923 1796551870501 1796551872003 1796551874423
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796551848618.5 ms by the reads' lowest (1796551848629.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 1008 reads, 1001 flips | 12 of 12 events paired: the sound 48.8 ms after its picture at the median, from 33.5 to 94.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796551849003.4, 6.8), (1796551849986.0, 10.3), (1796551862524.1, 14.6), (1796551872789.2, 10.2), (1796551875617.3, 15.3), (1796551876106.3, 18.6), (1796551876336.9, 23.0), (1796551876649.3, 27.5)] | without the sink's latency: from 33.5 to 94.8 | {"picture": 1796551851455.9, "sound": 1796551851504.8, "offset": 48.9, "offset_mixed": 48.9} | {"picture": 1796551854293.3, "sound": 1796551854334.0, "offset": 40.7, "offset_mixed": 40.7} | {"picture": 1796551855680.6, "sound": 1796551855714.1, "of
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound 33.5 ms against its picture without the sink's latency (33.5 with it), the median 48.8 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 94.8 ms after its picture, the median 48.8 (at most 125 late)

### mojo / flash-sync-video-spark — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +8 s, 5 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 31231: alive (state S, cpu ticks 763 to 782)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796551947494 1796551948874 1796551951703 1796551953082 1796551955370 1796551956999 1796551959706 1796551961207 1796551963582 1796551965291 1796551967869 1796551969371 1796551971791
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796551945803.4 ms by the reads' lowest (1796551945811.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 685 reads, 682 flips | 13 of 13 events paired: the sound 0.9 ms after its picture at the median, from -7.2 to 46.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796551946814.5, 5.8), (1796551949207.4, 10.4), (1796551960801.0, 14.1), (1796551973649.1, 19.0), (1796551973806.6, 26.1)] | without the sink's latency: from -7.2 to 46.5 | {"picture": 1796551947453.1, "sound": 1796551947493.9, "offset": 40.8, "offset_mixed": 40.8} | {"picture": 1796551948827.1, "sound": 1796551948873.7, "offset": 46.5, "offset_mixed": 46.5} | {"picture": 1796551951712.9, "sound": 1796551951706.3, "offset": -6.6, "offset_mixed": -6.6} | {"picture": 1796551953084.9, "sound": 179
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -7.2 ms against its picture without the sink's latency (-7.2 with it), the median 0.9 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 46.5 ms after its picture, the median 0.9 (at most 125 late)

### mojo / flash-two-cards — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 8 content frames at +8
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,114-440,412: 3.0 s, flips 52 (17.3/s), changes 52 (17.3/s), reads 53, distinct 53, spacing median 43 p90 116 max 194 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 2745:S (at most 1)
    CHECK ok 23-flash-rate: content 40,114-440,412: 3.0 s, flips 28 (9.3/s), changes 25 (8.3/s), reads 31, distinct 26, spacing median 86 p90 165 max 316 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,114-440,412: 3.0 s, flips 47 (15.7/s), changes 43 (14.3/s), reads 49, distinct 44, spacing median 50 p90 69 max 286 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 2745:R (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,114-440,412: 3.0 s, flips 46 (15.3/s), changes 45 (15.0/s), reads 48, distinct 46, spacing median 52 p90 95 max 206 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 2745:S (at most 1)
    CHECK ok 52-plugin: plugin-container 2745: alive (state S, cpu ticks 1981 to 2110)

### mojo / flash-video-controls — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +1 s, load done at +9 s, 9 content f
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=1.88 dropped=18 fps=27.027027027027028]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 1583 rms 345 frames 45056 hz 167 env 870,735,1292,1132,1489,1583, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=7.941]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=7.941]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 8401 rms 1658 frames 45056 hz 437 env 6235,5722,8401,5474,4543,4558, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=14.125]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=41.351 dropped=39 fps=25.356576862123614]
    CHECK ok 34-number: vseekms = 326 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 40.463 (wanted 37..46)
    CHECK ok 36-number: vtime = 43.441 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=85.838 dropped=85 fps=24.922118380062305 926 ms before]
    CHECK ok 38-number: vendtime = 85.838 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 8393: alive (state S, cpu ticks 2385 to 2402)

### mojo / flash-video-h264-480 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-480.flv: connected at +1 s, load done at +9 s, 10 content frames at +9 
    WAIT ok 15-text vmeta = [vmeta codec=7 w=854 h=480 d=20.025]
    WAIT ok 16-text video = [video t=2.025 dropped=6 fps=43.47826086956522]
    CHECK ok 18-flash-rate: content 40,114-440,412: 6.0 s, flips 92 (15.3/s), changes 73 (12.2/s), reads 96, distinct 72, spacing median 53 p90 122 max 258 ms (wanted 9.3..40/s)
    CHECK ok 19-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 20-flash-drawn: drawn: region 40,114-440,412: colours 3386 hash 39af9377 rows 298 uniform 0 light none blue 114-411
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 22-sound: sound at the output sink: peak 3898 rms 2750 frames 45056 hz 440 env 3897,3895,3895,3898,3896,3893, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 23-flash-drawn: drawn: region 40,114-440,412: colours 3071 hash 46d8082e rows 298 uniform 0 light none blue 114-411
    WAIT ok 24-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.025 dropped=75 fps=40.106951871657756 1026 ms before]
    CHECK ok 25-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 26-number: vendtime = 19.025 (wanted 17.5..20.5)
    CHECK ok 27-number: venddropped = 75 (wanted 0..288)
    CHECK ok 28-flash-drawn: drawn: region 40,114-440,412: colours 3450 hash 79aac307 rows 298 uniform 0 light none blue 114-411
    CHECK ok 29-plugin: plugin-container 15407: alive (state S, cpu ticks 1503 to 1520)

