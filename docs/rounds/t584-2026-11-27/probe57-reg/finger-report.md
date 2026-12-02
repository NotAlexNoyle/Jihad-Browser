# Finger suite report — 2026-12-02T02:22:49

Shells: enyo, mochi, mojo. Scripts: 7. 1873 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-focus-field | **pass** | 12 ok, 0 failed | CHECK ok 33-plugin: plugin-container 4913: alive (state S, cpu ticks 866 to 949) | cavekit-flash.md R10 |
| enyo | flash-input-keyhold | **pass** | 7 ok, 0 failed | CHECK ok 20-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused) | cavekit-flash.md R6 |
| enyo | flash-input-keys | **pass** | 13 ok, 0 failed | CHECK ok 31-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused) | cavekit-flash.md R5 |
| enyo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,284: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 45, distinct 1, spacing median 63 p90 111 max 205 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 50.7 ms after it at the median, 134.3 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 70.1 ms after it at the median, 92.8 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-text | **pass** | 8 ok, 0 failed | CHECK ok 22-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused) | cavekit-flash.md R7 |
| mochi | flash-focus-field | **pass** | 12 ok, 0 failed | CHECK ok 33-plugin: plugin-container 1459: alive (state S, cpu ticks 909 to 989) | cavekit-flash.md R10 |
| mochi | flash-input-keyhold | **pass** | 7 ok, 0 failed | CHECK ok 20-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused) | cavekit-flash.md R6 |
| mochi | flash-input-keys | **pass** | 13 ok, 0 failed | CHECK ok 31-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused) | cavekit-flash.md R5 |
| mochi | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,280: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 68 p90 122 max 189 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mochi | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 61.0 ms after it at the median, 91.3 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 67.2 ms after it at the median, 299.1 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-text | **pass** | 8 ok, 0 failed | CHECK ok 22-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused) | cavekit-flash.md R7 |
| mojo | flash-focus-field | **pass** | 12 ok, 0 failed | CHECK ok 33-plugin: plugin-container 30247: alive (state R, cpu ticks 938 to 1022) | cavekit-flash.md R10 |
| mojo | flash-input-keyhold | **pass** | 7 ok, 0 failed | CHECK ok 20-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused) | cavekit-flash.md R6 |
| mojo | flash-input-keys | **pass** | 13 ok, 0 failed | CHECK ok 31-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused) | cavekit-flash.md R5 |
| mojo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,273: 3.0 s, flips 40 (13.3/s), changes 0 (0.0/s), reads 41, distinct 1, spacing median 67 p90 150 max 199 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mojo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 59.1 ms after it at the median, 152.5 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 83.1 ms after it at the median, 199.4 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-text | **pass** | 8 ok, 0 failed | CHECK ok 22-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused) | cavekit-flash.md R7 |

## The device at the end

```
DEVICE ok job-enyo: (227798/377299729) jihad (start) running, process 32578
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (227803/554604913) jihad-mochi (start) running, process 28725
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (227809/147200467) jihad-mojo (start) running, process 25208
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=3&movie=avm2&clip=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +10 s, 8 content 
    WAIT ok 17-rect sel:embed
    CHECK ok 18-flash-rate: content 40,123-440,421: 3.0 s, flips 42 (14.0/s), changes 40 (13.3/s), reads 46, distinct 41, spacing median 50 p90 119 max 408 ms (wanted 12..100/s)
    WAIT ok 20-text down = [down 101 100]
    CHECK ok 21-flash-rate: content 40,123-440,421: 3.0 s, flips 55 (18.3/s), changes 49 (16.3/s), reads 56, distinct 50, spacing median 51 p90 102 max 126 ms (wanted 12..100/s)
    CHECK ok 23-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 25-text pfv = [pf ab]
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 28-flash-rate: content 40,123-440,421: 5.0 s, flips 110 (22.0/s), changes 110 (22.0/s), reads 111, distinct 111, spacing median 38 p90 84 max 185 ms (wanted 12..100/s)
    CHECK ok 29-audio: the movie's audio: open running audible
    CHECK ok 31-number: n-down = 2 (wanted 2..2)
    CHECK ok 32-flash-rate: content 40,123-440,421: 3.0 s, flips 51 (17.0/s), changes 40 (13.3/s), reads 53, distinct 41, spacing median 51 p90 105 max 209 ms (wanted 12..100/s)
    CHECK ok 33-plugin: plugin-container 4913: alive (state S, cpu ticks 866 to 949)

### enyo / flash-input-keyhold — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +2 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 11-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 14-text keyup = [keyup 65 97]
    CHECK ok 15-number: keyheldms = 146 (wanted 60..2000)
    WAIT ok 17-text keyup = [keyup 39 0]
    CHECK ok 18-number: keyheldms = 92 (wanted 60..2000)
    CHECK ok 20-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)

### enyo / flash-input-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (t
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +2 s, load done at +9 s, 19 content frames at +9 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,123-440,421: 3.0 s, flips 46 (15.3/s), changes 43 (14.3/s), reads 47, distinct 44, spacing median 66 p90 114 max 188 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,123-440,421: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 68 p90 125 max 153 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,123-440,421: 3.0 s, flips 46 (15.3/s), changes 44 (14.7/s), reads 47, distinct 45, spacing median 67 p90 96 max 124 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 138
    CHECK ok 16-flash-rate: content 40,1-440,284: 3.0 s, flips 46 (15.3/s), changes 34 (11.3/s), reads 47, distinct 35, spacing median 68 p90 101 max 119 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,284: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 45, distinct 1, spacing median 63 p90 111 max 205 ms (wanted 0..4/s)

### enyo / flash-sync-app-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 21127: alive (state S, cpu ticks 441 to 457)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796196526024 1796196529345 1796196532618 1796196535939 1796196538981 1796196542255 1796196545552 1796196548896 1796196552147 1796196555421 | tap at 1796196525676 ms: the first sound 348 ms after it | tap at 1796196529004 ms: the first sound 341 ms after it | tap at 1796196532265 ms: the first sound 353 ms after it | tap at 1796196535590 ms: the first sound 349 ms after it | tap at 1796196538631 ms: the first sound 350 ms after it | tap at 1796196541933 ms: the first sound 322 ms after it | tap at 1796196545250 ms: the first sound 302 ms after it | tap at 1796196548567 ms: the first sound 329 ms after it | tap at 1796196551823 ms: the first sound 324 ms after it | tap at 1796196555082 ms: the first sound 339 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796196524138.1 ms by the reads' lowest (1796196524378.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 370 reads, 343 flips | 10 of 10 events paired: the sound 51.0 ms after its picture at the median, from -26.2 to 70.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796196526889.3, 3.1), (1796196530859.5, 6.5), (1796196578530.9, 10.0), (1796196580140.0, 18.6), (1796196580169.8, 25.2)] | without the sink's latency: from -26.2 to 70.6 | a tap's first changed picture 50.7 ms after it at the median, 134.3 at most | {"tap": 1796196525676.0, "picture_wait": 134.3, "sound_wait": 108.1, "offset": -26.2, "offset_mixed": -26.2} | {"tap": 1796196529004.0, "picture_wait": 50.3, "sound_wait": 106.1, "offset": 55.8, "offset_mixed": 55.8} | {"tap": 1796196532265.0, "p
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -26.2 ms against its picture without the sink's latency (-26.2 with it), the median 51.0 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 70.6 ms after its picture, the median 51.0 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 50.7 ms after it at the median, 134.3 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 26257: alive (state S, cpu ticks 409 to 430)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796196656218 1796196659542 1796196662793 1796196666138 1796196669480 | tap at 1796196652763 ms: the first sound 3455 ms after it | tap at 1796196656070 ms: the first sound 148 ms after it | tap at 1796196659358 ms: the first sound 184 ms after it | tap at 1796196662656 ms: the first sound 137 ms after it | tap at 1796196665977 ms: the first sound 161 ms after it | tap at 1796196669326 ms: the first sound 154 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796196651530.4 ms by the reads' lowest (1796196651558.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 279 reads, 255 flips | 5 of 6 events paired: the sound 65.8 ms after its picture at the median, from 25.6 to 83.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796196654461.5, 4.4), (1796196686462.4, 9.2), (1796196686491.4, 14.9), (1796196686522.9, 19.1), (1796196686572.5, 26.4)] | without the sink's latency: from 25.6 to 83.3 | a tap's first changed picture 70.1 ms after it at the median, 92.8 at most | {"tap": 1796196652763.0, "picture_wait": 92.8, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796196656070.0, "picture_wait": 63.9, "sound_wait": 122.2, "offset": 58.3, "offset_mixed": 58.3} | {"tap": 1796196659358.0, "picture_wai
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 25.6 ms against its picture without the sink's latency (25.6 with it), the median 65.8 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 83.3 ms after its picture, the median 65.8 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 70.1 ms after it at the median, 92.8 at most (at most 250)

### enyo / flash-text — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=text: connected at +2 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 7-text ready = [ready text ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 9-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 15-text text = [text Hello]
    WAIT ok 17-text text = [text Hello World 123]
    WAIT ok 19-text text = [text Hello World x9]
    CHECK ok 20-card-scroll: the card's scroll y 0 (want 0 within 5); the engine's 0
    CHECK ok 22-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)

### mochi / flash-focus-field — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=3&movie=avm2&clip=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 6 content 
    WAIT ok 17-rect sel:embed
    CHECK ok 18-flash-rate: content 40,119-440,417: 3.0 s, flips 42 (14.0/s), changes 41 (13.7/s), reads 44, distinct 41, spacing median 63 p90 141 max 229 ms (wanted 12..100/s)
    WAIT ok 20-text down = [down 101 100]
    CHECK ok 21-flash-rate: content 40,119-440,417: 3.0 s, flips 62 (20.7/s), changes 62 (20.7/s), reads 63, distinct 63, spacing median 37 p90 90 max 145 ms (wanted 12..100/s)
    CHECK ok 23-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 25-text pfv = [pf ab]
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 28-flash-rate: content 40,119-440,417: 5.0 s, flips 99 (19.8/s), changes 98 (19.6/s), reads 100, distinct 98, spacing median 41 p90 98 max 165 ms (wanted 12..100/s)
    CHECK ok 29-audio: the movie's audio: open running audible
    CHECK ok 31-number: n-down = 2 (wanted 2..2)
    CHECK ok 32-flash-rate: content 40,119-440,417: 3.0 s, flips 51 (17.0/s), changes 51 (17.0/s), reads 52, distinct 50, spacing median 49 p90 117 max 178 ms (wanted 12..100/s)
    CHECK ok 33-plugin: plugin-container 1459: alive (state S, cpu ticks 909 to 989)

### mochi / flash-input-keyhold — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 11-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 14-text keyup = [keyup 65 97]
    CHECK ok 15-number: keyheldms = 112 (wanted 60..2000)
    WAIT ok 17-text keyup = [keyup 39 0]
    CHECK ok 18-number: keyheldms = 206 (wanted 60..2000)
    CHECK ok 20-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)

### mochi / flash-input-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +3 s, load done at +10 s, 7 content frames at +10 s; the GPU path, frames off the main thread (the express lane)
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

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,119-440,417: 3.0 s, flips 45 (15.0/s), changes 40 (13.3/s), reads 46, distinct 41, spacing median 62 p90 127 max 143 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,119-440,417: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 67 p90 91 max 164 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,119-440,417: 3.0 s, flips 47 (15.7/s), changes 44 (14.7/s), reads 48, distinct 45, spacing median 68 p90 96 max 118 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 138
    CHECK ok 16-flash-rate: content 40,1-440,280: 3.0 s, flips 46 (15.3/s), changes 33 (11.0/s), reads 47, distinct 34, spacing median 61 p90 106 max 196 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,280: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 68 p90 122 max 189 ms (wanted 0..4/s)

### mochi / flash-sync-app-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames of
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 17679: alive (state S, cpu ticks 445 to 459)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796197147044 1796197150365 1796197153639 1796197156774 1796197160071 1796197163461 1796197166758 1796197170102 1796197173353 1796197176627 | tap at 1796197146715 ms: the first sound 329 ms after it | tap at 1796197150007 ms: the first sound 358 ms after it | tap at 1796197153297 ms: the first sound 342 ms after it | tap at 1796197156419 ms: the first sound 355 ms after it | tap at 1796197159718 ms: the first sound 353 ms after it | tap at 1796197163122 ms: the first sound 339 ms after it | tap at 1796197166403 ms: the first sound 355 ms after it | tap at 1796197169747 ms: the first sound 355 ms after it | tap at 1796197173014 ms: the first sound 339 ms after it | tap at 1796197176275 ms: the first sound 352 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796197145066.3 ms by the reads' lowest (1796197145308.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 351 reads, 324 flips | 10 of 10 events paired: the sound 53.3 ms after its picture at the median, from -3.6 to 72.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796197147822.5, 7.4), (1796197151791.4, 11.3), (1796197199954.0, 15.0), (1796197200882.8, 18.2), (1796197201072.5, 22.9), (1796197201103.2, 30.4)] | without the sink's latency: from -3.6 to 72.4 | a tap's first changed picture 61.0 ms after it at the median, 91.3 at most | {"tap": 1796197146715.0, "picture_wait": 91.3, "sound_wait": 87.8, "offset": -3.6, "offset_mixed": -3.6} | {"tap": 1796197150007.0, "picture_wait": 52.3, "sound_wait": 124.7, "offset": 72.4, "offset_mixed": 72.4} | {"tap": 
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -3.6 ms against its picture without the sink's latency (-3.6 with it), the median 53.3 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 72.4 ms after its picture, the median 53.3 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 61.0 ms after it at the median, 91.3 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 22348: alive (state S, cpu ticks 403 to 420)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796197276070 1796197279348 1796197282598 1796197285943 1796197288983 | tap at 1796197272808 ms: the first sound 3262 ms after it | tap at 1796197275917 ms: the first sound 153 ms after it | tap at 1796197279183 ms: the first sound 165 ms after it | tap at 1796197282481 ms: the first sound 117 ms after it | tap at 1796197285802 ms: the first sound 141 ms after it | tap at 1796197288825 ms: the first sound 158 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796197271397.7 ms by the reads' lowest (1796197271397.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 255 reads, 240 flips | 5 of 6 events paired: the sound 85.0 ms after its picture at the median, from 55.5 to 107.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796197272619.7, 3.3), (1796197306360.1, 16.3), (1796197306390.2, 23.2), (1796197306440.1, 26.7)] | without the sink's latency: from 55.5 to 107.1 | a tap's first changed picture 67.2 ms after it at the median, 299.1 at most | {"tap": 1796197272808.0, "picture_wait": 299.1, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796197275917.0, "picture_wait": 76.8, "sound_wait": 156.9, "offset": 80.1, "offset_mixed": 80.1} | {"tap": 1796197279183.0, "picture_wait": 62.2, "sound_wai
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 55.5 ms against its picture without the sink's latency (55.5 with it), the median 85.0 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 107.1 ms after its picture, the median 85.0 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 67.2 ms after it at the median, 299.1 at most (at most 250)

### mochi / flash-text — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=text: connected at +1 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off the main thread (the express lane) 
    WAIT ok 7-text ready = [ready text ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 9-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 15-text text = [text Hello]
    WAIT ok 17-text text = [text Hello World 123]
    WAIT ok 19-text text = [text Hello World x9]
    CHECK ok 20-card-scroll: the card's scroll y 0 (want 0 within 5); the engine's 0
    CHECK ok 22-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)

### mojo / flash-focus-field — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=3&movie=avm2&clip=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +10 s, 8 content 
    WAIT ok 17-rect sel:embed
    CHECK ok 18-flash-rate: content 40,114-440,412: 3.0 s, flips 39 (13.0/s), changes 37 (12.3/s), reads 43, distinct 36, spacing median 47 p90 122 max 504 ms (wanted 12..100/s)
    WAIT ok 20-text down = [down 101 100]
    CHECK ok 21-flash-rate: content 40,114-440,412: 3.0 s, flips 61 (20.3/s), changes 61 (20.3/s), reads 62, distinct 62, spacing median 36 p90 102 max 134 ms (wanted 12..100/s)
    CHECK ok 23-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 25-text pfv = [pf ab]
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 28-flash-rate: content 40,114-440,412: 5.0 s, flips 104 (20.8/s), changes 104 (20.8/s), reads 105, distinct 104, spacing median 37 p90 89 max 176 ms (wanted 12..100/s)
    CHECK ok 29-audio: the movie's audio: open running audible
    CHECK ok 31-number: n-down = 2 (wanted 2..2)
    CHECK ok 32-flash-rate: content 40,114-440,412: 3.0 s, flips 52 (17.3/s), changes 50 (16.7/s), reads 53, distinct 51, spacing median 40 p90 128 max 177 ms (wanted 12..100/s)
    CHECK ok 33-plugin: plugin-container 30247: alive (state R, cpu ticks 938 to 1022)

### mojo / flash-input-keyhold — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 11-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 14-text keyup = [keyup 65 97]
    CHECK ok 15-number: keyheldms = 192 (wanted 60..2000)
    WAIT ok 17-text keyup = [keyup 39 0]
    CHECK ok 18-number: keyheldms = 100 (wanted 60..2000)
    CHECK ok 20-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)

### mojo / flash-input-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (t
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

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +8 s, 13 content frames at +8 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,114-440,412: 3.0 s, flips 47 (15.7/s), changes 44 (14.7/s), reads 48, distinct 45, spacing median 57 p90 115 max 155 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,114-440,412: 3.0 s, flips 40 (13.3/s), changes 0 (0.0/s), reads 41, distinct 1, spacing median 67 p90 123 max 157 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,114-440,412: 3.0 s, flips 43 (14.3/s), changes 39 (13.0/s), reads 44, distinct 40, spacing median 59 p90 115 max 165 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 95
    CHECK ok 16-flash-rate: content 40,1-440,273: 3.0 s, flips 47 (15.7/s), changes 40 (13.3/s), reads 48, distinct 41, spacing median 56 p90 113 max 171 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,273: 3.0 s, flips 40 (13.3/s), changes 0 (0.0/s), reads 41, distinct 1, spacing median 67 p90 150 max 199 ms (wanted 0..4/s)

### mojo / flash-sync-app-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 14220: alive (state S, cpu ticks 430 to 449)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796197764927 1796197767923 1796197770918 1796197774169 1796197777397 1796197780787 1796197784037 1796197787381 1796197790725 1796197794045 | tap at 1796197764421 ms: the first sound 506 ms after it | tap at 1796197767595 ms: the first sound 328 ms after it | tap at 1796197770604 ms: the first sound 314 ms after it | tap at 1796197773843 ms: the first sound 326 ms after it | tap at 1796197777080 ms: the first sound 317 ms after it | tap at 1796197780431 ms: the first sound 356 ms after it | tap at 1796197783692 ms: the first sound 345 ms after it | tap at 1796197787054 ms: the first sound 327 ms after it | tap at 1796197790367 ms: the first sound 358 ms after it | tap at 1796197793693 ms: the first sound 352 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796197762703.0 ms by the reads' lowest (1796197762945.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 352 reads, 337 flips | 10 of 10 events paired: the sound 43.2 ms after its picture at the median, from 25.9 to 110.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796197765457.1, 7.0), (1796197768016.9, 10.3), (1796197818247.8, 14.1), (1796197818707.2, 20.9), (1796197818737.4, 27.8)] | without the sink's latency: from 25.9 to 110.9 | a tap's first changed picture 59.1 ms after it at the median, 152.5 at most | {"tap": 1796197764421.0, "picture_wait": 152.5, "sound_wait": 263.4, "offset": 110.9, "offset_mixed": 110.9} | {"tap": 1796197767595.0, "picture_wait": 51.4, "sound_wait": 93.8, "offset": 42.4, "offset_mixed": 42.4} | {"tap": 1796197770604.0, "p
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 25.9 ms against its picture without the sink's latency (25.9 with it), the median 43.2 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 110.9 ms after its picture, the median 43.2 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 59.1 ms after it at the median, 152.5 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 18623: alive (state S, cpu ticks 394 to 410)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796197888747 1796197892095 1796197895392 1796197898575 1796197901777 | tap at 1796197885078 ms: the first sound 3669 ms after it | tap at 1796197888578 ms: the first sound 169 ms after it | tap at 1796197891895 ms: the first sound 200 ms after it | tap at 1796197895230 ms: the first sound 162 ms after it | tap at 1796197898371 ms: the first sound 204 ms after it | tap at 1796197901604 ms: the first sound 173 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796197883509.1 ms by the reads' lowest (1796197883537.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 259 reads, 245 flips | 5 of 6 events paired: the sound 73.3 ms after its picture at the median, from 45.8 to 108.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796197887418.8, 4.2), (1796197918308.6, 8.9), (1796197918468.2, 13.1), (1796197918499.2, 17.1), (1796197918549.5, 24.7)] | without the sink's latency: from 45.8 to 108.9 | a tap's first changed picture 83.1 ms after it at the median, 199.4 at most | {"tap": 1796197885078.0, "picture_wait": 199.4, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796197888578.0, "picture_wait": 70.9, "sound_wait": 144.2, "offset": 73.3, "offset_mixed": 73.3} | {"tap": 1796197891895.0, "picture
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 45.8 ms against its picture without the sink's latency (45.8 with it), the median 73.3 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 108.9 ms after its picture, the median 73.3 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 83.1 ms after it at the median, 199.4 at most (at most 250)

### mojo / flash-text — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=text: connected at +1 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (
    WAIT ok 7-text ready = [ready text ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 9-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 15-text text = [text Hello]
    WAIT ok 17-text text = [text Hello World 123]
    WAIT ok 19-text text = [text Hello World x9]
    CHECK ok 20-card-scroll: the card's scroll y 0 (want 0 within 5); the engine's 0
    CHECK ok 22-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)

