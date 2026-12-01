# Finger suite report — 2026-12-01T01:15:30

Shells: enyo, mochi, mojo. Scripts: 8. 2177 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-input-cover | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-at: the movie reported down 201,150 for stage 200,150 (within 3) | cavekit-flash.md R5 |
| enyo | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 18377: alive (state S, cpu ticks 262 to 289) | cavekit-flash.md R3 |
| enyo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,284: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 66 p90 146 max 203 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 43.7 ms after it at the median, 103.7 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 59.2 ms after it at the median, 91.9 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-video-h264 | **fail** | 8 ok, 2 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -63.3 ms against its picture without the sink's latency (-63.3 with it), the median 50.7 (at most 45 early) / CHECK FAIL 27-av-sync-late-max: the latest sound 183.9 ms after its picture, the median 50.7 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-sync-video-spark | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -47.5 ms against its picture without the sink's latency (-47.5 with it), the median -1.4 (at most 45 early) | cavekit-flash.md R14 |
| enyo | flash-wmode | **pass** | 19 ok, 0 failed | CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3) | cavekit-flash.md R4 |
| mochi | flash-input-cover | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-at: the movie reported down 201,150 for stage 200,150 (within 3) | cavekit-flash.md R5 |
| mochi | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 18700: alive (state S, cpu ticks 261 to 290) | cavekit-flash.md R3 |
| mochi | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,278: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 60 p90 118 max 211 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mochi | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -90.3 ms against its picture without the sink's latency (-90.3 with it), the median 63.6 (at most 45 early) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 34-av-sync-late-max: the latest sound 128.6 ms after its picture, the median 94.8 (at most 125 late) | cavekit-flash.md R14 |
| mochi | flash-sync-video-h264 | **fail** | 9 ok, 1 failed | CHECK FAIL 27-av-sync-late-max: the latest sound 268.0 ms after its picture, the median 142.2 (at most 125 late) | cavekit-flash.md R14 |
| mochi | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 9.7 ms after its picture, the median -3.2 (at most 125 late) | cavekit-flash.md R14 |
| mochi | flash-wmode | **pass** | 19 ok, 0 failed | CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3) | cavekit-flash.md R4 |
| mojo | flash-input-cover | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-at: the movie reported down 201,150 for stage 200,150 (within 3) | cavekit-flash.md R5 |
| mojo | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 20393: alive (state S, cpu ticks 274 to 302) | cavekit-flash.md R3 |
| mojo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,273: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 62 p90 117 max 330 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mojo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 49.2 ms after it at the median, 142.1 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 34-av-sync-late-max: the latest sound 129.8 ms after its picture, the median 100.6 (at most 125 late) | cavekit-flash.md R14 |
| mojo | flash-sync-video-h264 | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -52.9 ms against its picture without the sink's latency (-52.9 with it), the median 45.9 (at most 45 early) | cavekit-flash.md R14 |
| mojo | flash-sync-video-spark | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -55.9 ms against its picture without the sink's latency (-55.9 with it), the median -8.8 (at most 45 early) | cavekit-flash.md R14 |
| mojo | flash-wmode | **pass** | 19 ok, 0 failed | CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3) | cavekit-flash.md R4 |

## The device at the end

```
DEVICE ok job-enyo: (137665/438367707) jihad (start) running, process 13596
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (137670/930625631) jihad-mochi (start) running, process 15226
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (137676/589288446) jihad-mojo (start) running, process 17141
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

### enyo / flash-input-cover — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low: connected at +2 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off the main thread (the expr
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 13-line: [jihad-bs] js-console (no source):0:0 page: the movie moved 229 px up for the keyboard, the page at 229
    WAIT ok 14-settled: the card's scroll 0 229
    CHECK ok 16-above-keyboard: m on the screen at 40,373-440,673, above the keyboard
    CHECK ok 18-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)

### enyo / flash-lane-beside — pass

    enyo card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +2 s, load done at +9 s, 19 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 17]
    CHECK ok 14-flash-rate: content 40,123-440,421: 3.0 s, flips 58 (19.3/s), changes 36 (12.0/s), reads 59, distinct 37, spacing median 49 p90 85 max 128 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,463-340,611: 3.0 s, flips 60 (20.0/s), changes 60 (20.0/s), reads 61, distinct 57, spacing median 48 p90 83 max 112 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,643-340,791: 3.0 s, flips 59 (19.7/s), changes 12 (4.0/s), reads 60, distinct 4, spacing median 48 p90 87 max 99 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,123-440,421: 3.0 s, flips 59 (19.7/s), changes 40 (13.3/s), reads 60, distinct 41, spacing median 48 p90 79 max 108 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 18377: alive (state S, cpu ticks 262 to 289)

### enyo / flash-lane — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +2 s, load done at +9 s, 15 content frames at +9 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,123-440,421: 3.0 s, flips 44 (14.7/s), changes 41 (13.7/s), reads 45, distinct 42, spacing median 58 p90 125 max 194 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,123-440,421: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 67 p90 117 max 156 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,123-440,421: 3.0 s, flips 48 (16.0/s), changes 44 (14.7/s), reads 48, distinct 45, spacing median 65 p90 105 max 161 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 138
    CHECK ok 16-flash-rate: content 40,1-440,284: 3.0 s, flips 51 (17.0/s), changes 31 (10.3/s), reads 52, distinct 31, spacing median 67 p90 96 max 109 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,284: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 66 p90 146 max 203 ms (wanted 0..4/s)

### enyo / flash-sync-app-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 25993: alive (state S, cpu ticks 442 to 454)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796105993157 1796105996756 1796106000564 1796106003885 1796106007530 1796106010874 1796106014473 1796106018212 1796106021880 1796106025294 | tap at 1796105992813 ms: the first sound 344 ms after it | tap at 1796105996418 ms: the first sound 338 ms after it | tap at 1796106000239 ms: the first sound 325 ms after it | tap at 1796106003533 ms: the first sound 352 ms after it | tap at 1796106007182 ms: the first sound 348 ms after it | tap at 1796106010540 ms: the first sound 334 ms after it | tap at 1796106014142 ms: the first sound 331 ms after it | tap at 1796106017821 ms: the first sound 391 ms after it | tap at 1796106021523 ms: the first sound 357 ms after it | tap at 1796106024942 ms: the first sound 352 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796105990861.8 ms by the reads' lowest (1796105991103.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 374 reads, 354 flips | 10 of 10 events paired: the sound 66.5 ms after its picture at the median, from -0.7 to 106.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796105993614.0, 5.8), (1796105997584.2, 9.0), (1796106046676.2, 13.7), (1796106046893.7, 25.4)] | without the sink's latency: from -0.7 to 106.1 | a tap's first changed picture 43.7 ms after it at the median, 103.7 at most | {"tap": 1796105992813.0, "picture_wait": 103.7, "sound_wait": 103.0, "offset": -0.7, "offset_mixed": -0.7} | {"tap": 1796105996418.0, "picture_wait": 40.4, "sound_wait": 104.8, "offset": 64.4, "offset_mixed": 64.4} | {"tap": 1796106000239.0, "picture_wait": 39.1, "sound_
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -0.7 ms against its picture without the sink's latency (-0.7 with it), the median 66.5 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 106.1 ms after its picture, the median 66.5 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 43.7 ms after it at the median, 103.7 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 13 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 30622: alive (state S, cpu ticks 367 to 379)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796106120851 1796106124524 1796106128006 1796106132048 1796106135784 | tap at 1796106117027 ms: the first sound 3824 ms after it | tap at 1796106120663 ms: the first sound 188 ms after it | tap at 1796106124376 ms: the first sound 148 ms after it | tap at 1796106127838 ms: the first sound 168 ms after it | tap at 1796106131888 ms: the first sound 160 ms after it | tap at 1796106135581 ms: the first sound 203 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796106115123.3 ms by the reads' lowest (1796106115147.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 279 reads, 266 flips | 4 of 6 events paired: the sound 92.5 ms after its picture at the median, from 83.5 to 123.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796106127736.6, 3.3), (1796106149938.9, 8.9), (1796106149997.7, 15.7), (1796106150135.6, 18.8)] | without the sink's latency: from 83.5 to 123.0 | taps whose picture was not timed: 1 moving (the picture changed by itself just before), 0 unread | a tap's first changed picture 59.2 ms after it at the median, 91.9 at most | {"tap": 1796106117027.0, "picture_wait": 91.9, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796106120663.0, "picture_wait": 66.2, "sound_wait": 163.7, "
    CHECK ok 32-av-sync-events-min: 4 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 83.5 ms against its picture without the sink's latency (83.5 with it), the median 92.5 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 123.0 ms after its picture, the median 92.5 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 59.2 ms after it at the median, 91.9 at most (at most 250)

### enyo / flash-sync-video-h264 — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +3 s, load done at +10 s, 5 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 2768: alive (state S, cpu ticks 2492 to 2507)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796106211370 1796106212749 1796106215578 1796106216958 1796106219245 1796106220874 1796106223581 1796106225083 1796106227457 1796106229166 1796106231745 1796106233247 1796106235666
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796106211237.7 ms by the reads' lowest (1796106211263.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 1032 reads, 1027 flips | 12 of 12 events paired: the sound 50.7 ms after its picture at the median, from -63.3 to 183.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796106211505.5, 4.6), (1796106226907.8, 9.2), (1796106229295.9, 5.9), (1796106232737.9, 10.3), (1796106233515.2, 5.6), (1796106238926.3, 10.2), (1796106239254.9, 13.9)] | without the sink's latency: from -63.3 to 183.9 | {"picture": 1796106212684.0, "sound": 1796106212728.3, "offset": 44.3, "offset_mixed": 44.3} | {"picture": 1796106215594.8, "sound": 1796106215557.5, "offset": -37.3, "offset_mixed": -37.3} | {"picture": 1796106216758.8, "sound": 1796106216937.6, "offset": 178.8, "offset_
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -63.3 ms against its picture without the sink's latency (-63.3 with it), the median 50.7 (at most 45 early)
    CHECK FAIL 27-av-sync-late-max: the latest sound 183.9 ms after its picture, the median 50.7 (at most 125 late)

### enyo / flash-sync-video-spark — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +9 s, 15 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 6574: alive (state S, cpu ticks 776 to 790)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796106297955 1796106300784 1796106302163 1796106304451 1796106306080 1796106308787 1796106310288 1796106312663 1796106314372 1796106316950 1796106318453 1796106320872
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796106296846.5 ms by the reads' lowest (1796106296868.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 649 reads, 645 flips | 12 of 12 events paired: the sound -1.4 ms after its picture at the median, from -47.5 to 23.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796106300590.4, 3.1), (1796106324541.2, 6.3), (1796106324860.6, 10.8)] | without the sink's latency: from -47.5 to 23.6 | {"picture": 1796106297909.8, "sound": 1796106297933.4, "offset": 23.6, "offset_mixed": 23.6} | {"picture": 1796106300812.9, "sound": 1796106300765.4, "offset": -47.5, "offset_mixed": -47.5} | {"picture": 1796106302146.6, "sound": 1796106302144.7, "offset": -1.9, "offset_mixed": -1.9} | {"picture": 1796106304441.9, "sound": 1796106304431.8, "offset": -10.1, "offset_mixed":
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -47.5 ms against its picture without the sink's latency (-47.5 with it), the median -1.4 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 23.6 ms after its picture, the median -1.4 (at most 125 late)

### enyo / flash-wmode — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm1&bg=00ff00&wmode=window: connected at +2 s, load done at +9 s, 13 content frames at +9 s; the GPU path, frames off the main thre
    WAIT ok 8-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 9-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 11-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 12-launch: load done
    WAIT ok 13-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 14-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 16-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 17-launch: load done
    WAIT ok 18-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 19-flash-behind: the colour 00ff00 in 188 of 192 cells (wanted yes)
    CHECK ok 21-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 22-launch: load done
    WAIT ok 23-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 24-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 26-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 27-launch: load done
    WAIT ok 28-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 29-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)

### mochi / flash-input-cover — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low: connected at +3 s, load done at +10 s, 8 content frames at +11 s; the GPU path, frames off the main thread (the ex
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 13-line: [jihad-bs] js-console (no source):0:0 page: the movie moved 225 px up for the keyboard, the page at 225
    WAIT ok 14-settled: the card's scroll 0 225
    CHECK ok 16-above-keyboard: m on the screen at 40,373-440,673, above the keyboard
    CHECK ok 18-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)

### mochi / flash-lane-beside — pass

    mochi card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +2 s, load done at +9 s, 4 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 15]
    CHECK ok 14-flash-rate: content 40,119-440,417: 3.0 s, flips 56 (18.7/s), changes 38 (12.7/s), reads 57, distinct 39, spacing median 51 p90 84 max 150 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,459-340,607: 3.0 s, flips 57 (19.0/s), changes 57 (19.0/s), reads 58, distinct 55, spacing median 50 p90 81 max 124 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,639-340,787: 3.0 s, flips 57 (19.0/s), changes 13 (4.3/s), reads 58, distinct 4, spacing median 51 p90 92 max 119 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,119-440,417: 3.0 s, flips 58 (19.3/s), changes 37 (12.3/s), reads 59, distinct 38, spacing median 48 p90 86 max 138 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 18700: alive (state S, cpu ticks 261 to 290)

### mochi / flash-lane — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +9 s, 13 content frames at +9 s; the GPU path, frames off 
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,119-440,417: 3.0 s, flips 43 (14.3/s), changes 40 (13.3/s), reads 44, distinct 41, spacing median 66 p90 119 max 177 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,119-440,417: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 63 p90 118 max 207 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,119-440,417: 3.0 s, flips 48 (16.0/s), changes 43 (14.3/s), reads 49, distinct 44, spacing median 65 p90 95 max 146 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 140
    CHECK ok 16-flash-rate: content 40,1-440,278: 3.0 s, flips 50 (16.7/s), changes 30 (10.0/s), reads 51, distinct 31, spacing median 65 p90 96 max 180 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,278: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 60 p90 118 max 211 ms (wanted 0..4/s)

### mochi / flash-sync-app-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 13 content frames at +9 s; the GPU path, frames of
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 26623: alive (state S, cpu ticks 386 to 398)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796106703293 1796106707426 1796106711652 1796106715785 1796106719570 1796106723889 1796106728092 1796106732109 1796106736103 1796106740654 | tap at 1796106702924 ms: the first sound 369 ms after it | tap at 1796106707098 ms: the first sound 328 ms after it | tap at 1796106711272 ms: the first sound 380 ms after it | tap at 1796106715432 ms: the first sound 353 ms after it | tap at 1796106719266 ms: the first sound 304 ms after it | tap at 1796106723567 ms: the first sound 322 ms after it | tap at 1796106727728 ms: the first sound 364 ms after it | tap at 1796106731725 ms: the first sound 384 ms after it | tap at 1796106735750 ms: the first sound 353 ms after it | tap at 1796106740272 ms: the first sound 382 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796106700913.5 ms by the reads' lowest (1796106701157.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 351 reads, 324 flips | 10 of 10 events paired: the sound 63.6 ms after its picture at the median, from -90.3 to 107.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796106703178.9, 4.4), (1796106703508.5, 8.9), (1796106708948.4, 12.4), (1796106756889.6, 16.1), (1796106756948.4, 28.4)] | without the sink's latency: from -90.3 to 107.0 | a tap's first changed picture 44.6 ms after it at the median, 215.6 at most | {"tap": 1796106702924.0, "picture_wait": 215.6, "sound_wait": 125.3, "offset": -90.3, "offset_mixed": -90.3} | {"tap": 1796106707098.0, "picture_wait": 65.1, "sound_wait": 95.3, "offset": 30.3, "offset_mixed": 30.3} | {"tap": 1796106711272.0, "
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -90.3 ms against its picture without the sink's latency (-90.3 with it), the median 63.6 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 107.0 ms after its picture, the median 63.6 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 44.6 ms after it at the median, 215.6 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 31812: alive (state S, cpu ticks 380 to 391)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796106829307 1796106833399 1796106837786 1796106841921 1796106846308 | tap at 1796106824724 ms: the first sound 4583 ms after it | tap at 1796106829135 ms: the first sound 172 ms after it | tap at 1796106833177 ms: the first sound 222 ms after it | tap at 1796106837645 ms: the first sound 141 ms after it | tap at 1796106841722 ms: the first sound 199 ms after it | tap at 1796106846137 ms: the first sound 171 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796106822781.8 ms by the reads' lowest (1796106822804.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 259 reads, 239 flips | 5 of 6 events paired: the sound 94.8 ms after its picture at the median, from 51.2 to 128.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796106830497.0, 4.0), (1796106857768.7, 17.7)] | without the sink's latency: from 51.2 to 128.6 | taps whose picture was not timed: 1 moving (the picture changed by itself just before), 0 unread | a tap's first changed picture 62.6 ms after it at the median, 73.4 at most | {"tap": 1796106824724.0, "picture_wait": null, "sound_wait": null, "not_timed": "moving", "offset": null, "offset_mixed": null} | {"tap": 1796106829135.0, "picture_wait": 58.1, "sound_wait": 152.9, "offset": 94.8, "offset_mix
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 51.2 ms against its picture without the sink's latency (51.2 with it), the median 94.8 (at most 45 early)
    CHECK FAIL 34-av-sync-late-max: the latest sound 128.6 ms after its picture, the median 94.8 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 62.6 ms after it at the median, 73.4 at most (at most 250)

### mochi / flash-sync-video-h264 — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +9 s, 9 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 4125: alive (state S, cpu ticks 2294 to 2307)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796106919297 1796106920677 1796106923506 1796106924885 1796106927173 1796106928802 1796106931509 1796106933010 1796106935385 1796106937094 1796106939672 1796106941174 1796106943594
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796106918211.2 ms by the reads' lowest (1796106918211.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 1007 reads, 1004 flips | 13 of 13 events paired: the sound 142.2 ms after its picture at the median, from -22.5 to 268.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796106918780.2, 5.1), (1796106923400.9, 9.6), (1796106923542.1, 6.3), (1796106926290.4, 9.4), (1796106942294.8, 13.1), (1796106945615.4, 16.4), (1796106946097.5, 22.4), (1796106946128.3, 30.0)] | without the sink's latency: from -22.5 to 268.0 | {"picture": 1796106919034.4, "sound": 1796106919302.4, "offset": 268.0, "offset_mixed": 268.0} | {"picture": 1796106920539.8, "sound": 1796106920682.0, "offset": 142.2, "offset_mixed": 142.2} | {"picture": 1796106923306.3, "sound": 1796106923512.
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -22.5 ms against its picture without the sink's latency (-22.5 with it), the median 142.2 (at most 45 early)
    CHECK FAIL 27-av-sync-late-max: the latest sound 268.0 ms after its picture, the median 142.2 (at most 125 late)

### mochi / flash-sync-video-spark — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +8 s, 6 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 8124: alive (state S, cpu ticks 761 to 774)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796107008224 1796107009604 1796107012433 1796107013812 1796107016100 1796107017729 1796107020436 1796107021937 1796107024312 1796107026021 1796107028599 1796107030102 1796107032521
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796107007571.0 ms by the reads' lowest (1796107007603.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 652 reads, 647 flips | 12 of 12 events paired: the sound -3.2 ms after its picture at the median, from -16.2 to 9.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796107007946.1, 3.5), (1796107008496.5, 8.4), (1796107013232.6, 11.6), (1796107035442.1, 24.3)] | without the sink's latency: from -16.2 to 9.7 | {"picture": 1796107009594.7, "sound": 1796107009580.2, "offset": -14.5, "offset_mixed": -14.5} | {"picture": 1796107012422.4, "sound": 1796107012411.4, "offset": -11.0, "offset_mixed": -11.0} | {"picture": 1796107013805.6, "sound": 1796107013789.5, "offset": -16.2, "offset_mixed": -16.2} | {"picture": 1796107016091.8, "sound": 1796107016077.0, "offs
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -16.2 ms against its picture without the sink's latency (-16.2 with it), the median -3.2 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 9.7 ms after its picture, the median -3.2 (at most 125 late)

### mochi / flash-wmode — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm1&bg=00ff00&wmode=window: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thre
    WAIT ok 8-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 9-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 11-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 12-launch: load done
    WAIT ok 13-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 14-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 16-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 17-launch: load done
    WAIT ok 18-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 19-flash-behind: the colour 00ff00 in 188 of 192 cells (wanted yes)
    CHECK ok 21-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 22-launch: load done
    WAIT ok 23-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 24-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 26-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 27-launch: load done
    WAIT ok 28-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 29-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)

### mojo / flash-input-cover — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low: connected at +2 s, load done at +10 s, 13 content frames at +10 s; the GPU path, frames off the main thread (the ex
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 13-line: [jihad-bs] js-console (no source):0:0 page: the movie moved 175 px up for the keyboard, the page at 175
    WAIT ok 14-settled: the card's scroll 0 175
    CHECK ok 16-above-keyboard: m on the screen at 40,373-440,673, above the keyboard
    CHECK ok 18-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)

### mojo / flash-lane-beside — pass

    mojo card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +1 s, load done at +12 s, 10 content frames at +12 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 17]
    CHECK ok 14-flash-rate: content 40,114-440,412: 3.0 s, flips 57 (19.0/s), changes 40 (13.3/s), reads 58, distinct 41, spacing median 49 p90 86 max 148 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,454-340,602: 3.0 s, flips 58 (19.3/s), changes 58 (19.3/s), reads 59, distinct 57, spacing median 49 p90 78 max 111 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,634-340,782: 3.0 s, flips 56 (18.7/s), changes 12 (4.0/s), reads 57, distinct 4, spacing median 52 p90 83 max 112 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,114-440,412: 3.0 s, flips 60 (20.0/s), changes 38 (12.7/s), reads 61, distinct 39, spacing median 49 p90 78 max 102 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 20393: alive (state S, cpu ticks 274 to 302)

### mojo / flash-lane — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +8 s, 14 content frames at +8 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,114-440,412: 3.0 s, flips 47 (15.7/s), changes 44 (14.7/s), reads 48, distinct 45, spacing median 57 p90 127 max 180 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,114-440,412: 3.0 s, flips 39 (13.0/s), changes 0 (0.0/s), reads 40, distinct 1, spacing median 68 p90 133 max 192 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,114-440,412: 3.0 s, flips 46 (15.3/s), changes 43 (14.3/s), reads 47, distinct 44, spacing median 63 p90 131 max 153 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 95
    CHECK ok 16-flash-rate: content 40,1-440,273: 3.0 s, flips 46 (15.3/s), changes 34 (11.3/s), reads 48, distinct 35, spacing median 67 p90 104 max 205 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,273: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 62 p90 117 max 330 ms (wanted 0..4/s)

### mojo / flash-sync-app-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 28384: alive (state S, cpu ticks 381 to 395)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796107442302 1796107446458 1796107451032 1796107455583 1796107460065 1796107464268 1796107468656 1796107473068 1796107477387 1796107481706 | tap at 1796107441948 ms: the first sound 354 ms after it | tap at 1796107446090 ms: the first sound 368 ms after it | tap at 1796107450688 ms: the first sound 344 ms after it | tap at 1796107455254 ms: the first sound 329 ms after it | tap at 1796107459716 ms: the first sound 349 ms after it | tap at 1796107463939 ms: the first sound 329 ms after it | tap at 1796107468326 ms: the first sound 330 ms after it | tap at 1796107472737 ms: the first sound 331 ms after it | tap at 1796107477036 ms: the first sound 351 ms after it | tap at 1796107481372 ms: the first sound 334 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796107439441.5 ms by the reads' lowest (1796107439676.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 360 reads, 336 flips | 10 of 10 events paired: the sound 56.1 ms after its picture at the median, from -23.0 to 85.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796107439700.0, 9.4), (1796107444091.7, 3.6), (1796107483881.0, 6.8), (1796107495250.7, 10.2), (1796107495470.5, 22.5)] | without the sink's latency: from -23.0 to 85.8 | a tap's first changed picture 49.2 ms after it at the median, 142.1 at most | {"tap": 1796107441948.0, "picture_wait": 142.1, "sound_wait": 119.2, "offset": -23.0, "offset_mixed": -23.0} | {"tap": 1796107446090.0, "picture_wait": 51.5, "sound_wait": 137.2, "offset": 85.8, "offset_mixed": 85.8} | {"tap": 1796107450688.0, "pi
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -23.0 ms against its picture without the sink's latency (-23.0 with it), the median 56.1 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 85.8 ms after its picture, the median 56.1 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 49.2 ms after it at the median, 142.1 at most (at most 250)

### mojo / flash-sync-app-piano — fail

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 1044: alive (state S, cpu ticks 375 to 387)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796107564587 1796107568910 1796107573275 1796107577549 1796107582029 | tap at 1796107560101 ms: the first sound 4486 ms after it | tap at 1796107564440 ms: the first sound 147 ms after it | tap at 1796107568703 ms: the first sound 207 ms after it | tap at 1796107573072 ms: the first sound 203 ms after it | tap at 1796107577315 ms: the first sound 234 ms after it | tap at 1796107581861 ms: the first sound 168 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796107557900.7 ms by the reads' lowest (1796107557923.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 265 reads, 246 flips | 4 of 6 events paired: the sound 100.6 ms after its picture at the median, from 60.7 to 129.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796107592527.0, 5.3), (1796107592585.9, 9.4), (1796107592887.3, 13.5), (1796107592937.5, 21.1)] | without the sink's latency: from 60.7 to 129.8 | taps whose picture was not timed: 1 moving (the picture changed by itself just before), 0 unread | a tap's first changed picture 65.6 ms after it at the median, 148.9 at most | {"tap": 1796107560101.0, "picture_wait": 148.9, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796107564440.0, "picture_wait": 64.8, "sound_wait": 125.6
    CHECK ok 32-av-sync-events-min: 4 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 60.7 ms against its picture without the sink's latency (60.7 with it), the median 100.6 (at most 45 early)
    CHECK FAIL 34-av-sync-late-max: the latest sound 129.8 ms after its picture, the median 100.6 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 65.6 ms after it at the median, 148.9 at most (at most 250)

### mojo / flash-sync-video-h264 — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 6 content frame
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 5784: alive (state S, cpu ticks 2473 to 2485)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1796107656364 1796107659194 1796107660573 1796107662860 1796107664489 1796107667196 1796107668698 1796107671073 1796107672781 1796107675360 1796107676862 1796107679281
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796107654961.0 ms by the reads' lowest (1796107654987.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 980 reads, 975 flips | 11 of 11 events paired: the sound 45.9 ms after its picture at the median, from -52.9 to 83.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796107655230.9, 3.6), (1796107665742.4, 7.1), (1796107675536.3, 10.1), (1796107678041.9, 6.1), (1796107682818.3, 10.1), (1796107682981.3, 17.0)] | without the sink's latency: from -52.9 to 83.1 | {"picture": 1796107659120.3, "sound": 1796107659171.5, "offset": 51.2, "offset_mixed": 51.2} | {"picture": 1796107660603.6, "sound": 1796107660550.7, "offset": -52.9, "offset_mixed": -52.9} | {"picture": 1796107662813.4, "sound": 1796107662838.5, "offset": 25.1, "offset_mixed": 25.1} | {"picture": 1
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -52.9 ms against its picture without the sink's latency (-52.9 with it), the median 45.9 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 83.1 ms after its picture, the median 45.9 (at most 125 late)

### mojo / flash-sync-video-spark — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +8 s, 8 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 9709: alive (state S, cpu ticks 764 to 777)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1796107743774 1796107745153 1796107747982 1796107749362 1796107751649 1796107753278 1796107755985 1796107757487 1796107759861 1796107761570 1796107764149 1796107765651 1796107768070
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796107743347.3 ms by the reads' lowest (1796107743370.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 636 reads, 629 flips | 12 of 12 events paired: the sound -8.8 ms after its picture at the median, from -55.9 to 24.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796107748509.3, 3.6), (1796107764729.1, 7.0), (1796107767231.9, 3.3), (1796107770060.2, 6.6), (1796107771370.1, 19.6)] | without the sink's latency: from -55.9 to 24.1 | {"picture": 1796107745107.7, "sound": 1796107745131.8, "offset": 24.1, "offset_mixed": 24.1} | {"picture": 1796107747977.2, "sound": 1796107747961.1, "offset": -16.1, "offset_mixed": -16.1} | {"picture": 1796107749339.9, "sound": 1796107749342.5, "offset": 2.6, "offset_mixed": 2.6} | {"picture": 1796107751636.8, "sound": 179
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -55.9 ms against its picture without the sink's latency (-55.9 with it), the median -8.8 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 24.1 ms after its picture, the median -8.8 (at most 125 late)

### mojo / flash-wmode — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm1&bg=00ff00&wmode=window: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main threa
    WAIT ok 8-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 9-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 11-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 12-launch: load done
    WAIT ok 13-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 14-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 16-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 17-launch: load done
    WAIT ok 18-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 19-flash-behind: the colour 00ff00 in 188 of 192 cells (wanted yes)
    CHECK ok 21-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 22-launch: load done
    WAIT ok 23-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 24-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 26-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 27-launch: load done
    WAIT ok 28-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 29-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)

