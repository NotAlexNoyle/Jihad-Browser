# Finger suite report — 2026-11-30T17:47:36

Shells: enyo, mochi, mojo. Scripts: 8. 2700 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-focus-field | **pass** | 12 ok, 0 failed | CHECK ok 33-plugin: plugin-container 8455: alive (state R, cpu ticks 1508 to 1587) | cavekit-flash.md R10 |
| enyo | flash-input-kbdrag | **pass** | 8 ok, 0 failed | CHECK ok 23-flash-at: the movie reported down 301,100 for stage 300,100 (within 8) | cavekit-flash.md R5 |
| enyo | flash-input-kernel | **pass** | 9 ok, 0 failed | kernel keyboard: up | cavekit-flash.md R5 |
| enyo | flash-input-keyhold | **pass** | 7 ok, 0 failed | CHECK ok 20-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused) | cavekit-flash.md R6 |
| enyo | flash-input-keys | **pass** | 13 ok, 0 failed | CHECK ok 31-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused) | cavekit-flash.md R5 |
| enyo | flash-input-lock | **pass** | 15 ok, 0 failed | CHECK ok 31-card-scroll-min: the card's scroll y 100 (at least 30) | cavekit-flash.md R5 |
| enyo | flash-input-tap | **pass** | 12 ok, 0 failed | CHECK ok 23-number: n-up = 1 (wanted 1..1) | cavekit-flash.md R5 |
| enyo | flash-key-modifiers | **pass** | 10 ok, 0 failed | kernel keyboard: up | cavekit-flash.md R7 |
| mochi | flash-focus-field | **pass** | 12 ok, 0 failed | CHECK ok 33-plugin: plugin-container 12683: alive (state S, cpu ticks 1390 to 1474) | cavekit-flash.md R10 |
| mochi | flash-input-kbdrag | **pass** | 8 ok, 0 failed | CHECK ok 23-flash-at: the movie reported down 301,100 for stage 300,100 (within 8) | cavekit-flash.md R5 |
| mochi | flash-input-kernel | **pass** | 9 ok, 0 failed | kernel keyboard: up | cavekit-flash.md R5 |
| mochi | flash-input-keyhold | **pass** | 7 ok, 0 failed | CHECK ok 20-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused) | cavekit-flash.md R6 |
| mochi | flash-input-keys | **pass** | 13 ok, 0 failed | CHECK ok 31-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused) | cavekit-flash.md R5 |
| mochi | flash-input-lock | **pass** | 15 ok, 0 failed | CHECK ok 31-card-scroll-min: the card's scroll y 97 (at least 30) | cavekit-flash.md R5 |
| mochi | flash-input-tap | **pass** | 12 ok, 0 failed | CHECK ok 23-number: n-up = 1 (wanted 1..1) | cavekit-flash.md R5 |
| mochi | flash-key-modifiers | **pass** | 10 ok, 0 failed | kernel keyboard: up | cavekit-flash.md R7 |
| mojo | flash-focus-field | **pass** | 12 ok, 0 failed | CHECK ok 33-plugin: plugin-container 16634: alive (state S, cpu ticks 1203 to 1288) | cavekit-flash.md R10 |
| mojo | flash-input-kbdrag | **pass** | 8 ok, 0 failed | CHECK ok 23-flash-at: the movie reported down 301,100 for stage 300,100 (within 8) | cavekit-flash.md R5 |
| mojo | flash-input-kernel | **pass** | 9 ok, 0 failed | kernel keyboard: up | cavekit-flash.md R5 |
| mojo | flash-input-keyhold | **pass** | 7 ok, 0 failed | CHECK ok 20-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused) | cavekit-flash.md R6 |
| mojo | flash-input-keys | **pass** | 13 ok, 0 failed | CHECK ok 31-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused) | cavekit-flash.md R5 |
| mojo | flash-input-lock | **pass** | 15 ok, 0 failed | CHECK ok 31-card-scroll-min: the card's scroll y 98 (at least 30) | cavekit-flash.md R5 |
| mojo | flash-input-tap | **pass** | 12 ok, 0 failed | CHECK ok 23-number: n-up = 1 (wanted 1..1) | cavekit-flash.md R5 |
| mojo | flash-key-modifiers | **pass** | 10 ok, 0 failed | kernel keyboard: up | cavekit-flash.md R7 |

## The device at the end

```
DEVICE ok job-enyo: (111313/916563034) jihad (start) running, process 10135
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (111319/293390292) jihad-mochi (start) running, process 14010
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (111324/367396513) jihad-mojo (start) running, process 18434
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
DEVICE ok overall: 1% of /tmp used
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=3&movie=avm2&clip=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +10 s, 10 content
    WAIT ok 17-rect sel:embed
    CHECK ok 18-flash-rate: content 40,123-440,421: 3.0 s, flips 69 (23.0/s), changes 68 (22.7/s), reads 69, distinct 69, spacing median 36 p90 94 max 130 ms (wanted 12..100/s)
    WAIT ok 20-text down = [down 101 100]
    CHECK ok 21-flash-rate: content 40,123-440,421: 3.0 s, flips 57 (19.0/s), changes 57 (19.0/s), reads 59, distinct 58, spacing median 40 p90 110 max 279 ms (wanted 12..100/s)
    CHECK ok 23-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 25-text pfv = [pf ab]
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 28-flash-rate: content 40,123-440,421: 5.0 s, flips 103 (20.6/s), changes 102 (20.4/s), reads 104, distinct 103, spacing median 41 p90 101 max 175 ms (wanted 12..100/s)
    CHECK ok 29-audio: the movie's audio: open running audible
    CHECK ok 31-number: n-down = 2 (wanted 2..2)
    CHECK ok 32-flash-rate: content 40,123-440,421: 3.0 s, flips 60 (20.0/s), changes 59 (19.7/s), reads 62, distinct 59, spacing median 40 p90 85 max 121 ms (wanted 12..100/s)
    CHECK ok 33-plugin: plugin-container 8455: alive (state R, cpu ticks 1508 to 1587)

### enyo / flash-input-kbdrag — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-number: n-down = 1 (wanted 1..1)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 16-settled: the card's scroll 0 0
    CHECK ok 17-number: n-move = 14 (wanted 5..400)
    WAIT ok 20-settled: the card's scroll 0 0
    CHECK ok 21-number: n-move = 22 (wanted 14..800)
    CHECK ok 23-flash-at: the movie reported down 301,100 for stage 300,100 (within 8)

### enyo / flash-input-kernel — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +2 s, load done at +10 s, 9 content frames at +10 s; the GPU path, frames off the main thread (the express
    WAIT ok 8-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 10-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 13-text keydown = [keydown 38 0]
    WAIT ok 15-text keydown = [keydown 65 97]
    WAIT ok 17-text keydown = [keydown 40 0]
    CHECK ok 18-card-scroll: the card's scroll y 0 (want 0 within 5); the engine's 0
    CHECK ok 20-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 23-settled: the card's scroll 0 51
    CHECK ok 24-card-scroll-min: the card's scroll y 51 (at least 20)

### enyo / flash-input-keyhold — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +2 s, load done at +9 s, 5 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 11-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 14-text keyup = [keyup 65 97]
    CHECK ok 15-number: keyheldms = 88 (wanted 60..2000)
    WAIT ok 17-text keyup = [keyup 39 0]
    CHECK ok 18-number: keyheldms = 114 (wanted 60..2000)
    CHECK ok 20-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)

### enyo / flash-input-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +2 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (t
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

### enyo / flash-input-lock — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off the main thread (the express l
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 9-settled: the card's scroll 0 98
    CHECK ok 10-card-scroll-min: the card's scroll y 98 (at least 30)
    CHECK ok 11-number: n-move = 0 (wanted 0..0)
    WAIT ok 13-settled: the card's scroll 0 0
    CHECK ok 15-number: n-down = 1 (wanted 1..1)
    CHECK ok 16-number: n-up = 1 (wanted 1..1)
    CHECK ok 17-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 20-settled: the card's scroll 0 0
    CHECK ok 21-card-scroll: the card's scroll y 0 (want 0 within 10); the engine's 0
    CHECK ok 22-number: n-move = 12 (wanted 5..400)
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 30-settled: the card's scroll 0 100
    CHECK ok 31-card-scroll-min: the card's scroll y 100 (at least 30)

### enyo / flash-input-tap — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +2 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 8-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 10-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK ok 11-number: n-down = 1 (wanted 1..1)
    CHECK ok 12-number: n-up = 1 (wanted 1..1)
    CHECK ok 15-flash-at: the movie reported down 101,60 for stage 100,60 (within 3)
    CHECK ok 16-number: n-down = 2 (wanted 2..2)
    CHECK ok 17-number: n-up = 2 (wanted 2..2)
    WAIT ok 18-launch: load done
    WAIT ok 19-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 21-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK ok 22-number: n-down = 1 (wanted 1..1)
    CHECK ok 23-number: n-up = 1 (wanted 1..1)

### enyo / flash-key-modifiers — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=text: connected at +2 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 15-text ready = [ready text ver=WEB 10,3,185,65 stage=400x300]
    WAIT ok 20-text text = [text a]
    WAIT ok 23-text text = [text aB]
    WAIT ok 24-line: [jihad-bs] key: the modifier mask 0x80 read as 0x4
    WAIT ok 26-text keydown = [keydown 17 17]
    WAIT ok 28-text keydown = [keydown 86 118]
    WAIT ok 29-line: [jihad-bs] key: the modifier mask 0x20 read as 0x1
    CHECK ok 30-text-has: text = [text aBv] holds [v]
    CHECK ok 31-text-lacks: text = [text aBv] lacks [prime]
    CHECK ok 32-clipboard: the system clipboard holds [jihad-prime-42]

### mochi / flash-focus-field — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=3&movie=avm2&clip=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +10 s, 5 content
    WAIT ok 17-rect sel:embed
    CHECK ok 18-flash-rate: content 40,119-440,417: 3.0 s, flips 62 (20.7/s), changes 62 (20.7/s), reads 64, distinct 63, spacing median 41 p90 91 max 131 ms (wanted 12..100/s)
    WAIT ok 20-text down = [down 101 100]
    CHECK ok 21-flash-rate: content 40,119-440,417: 3.0 s, flips 68 (22.7/s), changes 68 (22.7/s), reads 69, distinct 69, spacing median 32 p90 105 max 164 ms (wanted 12..100/s)
    CHECK ok 23-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 25-text pfv = [pf ab]
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 28-flash-rate: content 40,119-440,417: 5.0 s, flips 121 (24.2/s), changes 121 (24.2/s), reads 122, distinct 121, spacing median 35 p90 83 max 151 ms (wanted 12..100/s)
    CHECK ok 29-audio: the movie's audio: open running audible
    CHECK ok 31-number: n-down = 2 (wanted 2..2)
    CHECK ok 32-flash-rate: content 40,119-440,417: 3.0 s, flips 57 (19.0/s), changes 56 (18.7/s), reads 58, distinct 57, spacing median 43 p90 103 max 158 ms (wanted 12..100/s)
    CHECK ok 33-plugin: plugin-container 12683: alive (state S, cpu ticks 1390 to 1474)

### mochi / flash-input-kbdrag — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +2 s, load done at +10 s, 12 content frames at +10 s; the GPU path, frames off the main thread (the express lane
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-number: n-down = 1 (wanted 1..1)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 16-settled: the card's scroll 0 0
    CHECK ok 17-number: n-move = 14 (wanted 5..400)
    WAIT ok 20-settled: the card's scroll 0 0
    CHECK ok 21-number: n-move = 26 (wanted 14..800)
    CHECK ok 23-flash-at: the movie reported down 301,100 for stage 300,100 (within 8)

### mochi / flash-input-kernel — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +3 s, load done at +9 s, 5 content frames at +9 s; the GPU path, frames off the main thread (the express 
    WAIT ok 8-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 10-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 13-text keydown = [keydown 38 0]
    WAIT ok 15-text keydown = [keydown 65 97]
    WAIT ok 17-text keydown = [keydown 40 0]
    CHECK ok 18-card-scroll: the card's scroll y 0 (want 0 within 5); the engine's 0
    CHECK ok 20-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 23-settled: the card's scroll 0 51
    CHECK ok 24-card-scroll-min: the card's scroll y 51 (at least 20)

### mochi / flash-input-keyhold — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 11-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 14-text keyup = [keyup 65 97]
    CHECK ok 15-number: keyheldms = 302 (wanted 60..2000)
    WAIT ok 17-text keyup = [keyup 39 0]
    CHECK ok 18-number: keyheldms = 118 (wanted 60..2000)
    CHECK ok 20-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)

### mochi / flash-input-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +2 s, load done at +9 s, 6 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (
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

### mochi / flash-input-lock — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +1 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off the main thread (the express
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 9-settled: the card's scroll 0 100
    CHECK ok 10-card-scroll-min: the card's scroll y 100 (at least 30)
    CHECK ok 11-number: n-move = 0 (wanted 0..0)
    WAIT ok 13-settled: the card's scroll 0 0
    CHECK ok 15-number: n-down = 1 (wanted 1..1)
    CHECK ok 16-number: n-up = 1 (wanted 1..1)
    CHECK ok 17-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 20-settled: the card's scroll 0 0
    CHECK ok 21-card-scroll: the card's scroll y 0 (want 0 within 10); the engine's 0
    CHECK ok 22-number: n-move = 8 (wanted 5..400)
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 30-settled: the card's scroll 0 97
    CHECK ok 31-card-scroll-min: the card's scroll y 97 (at least 30)

### mochi / flash-input-tap — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +1 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (
    WAIT ok 8-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 10-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK ok 11-number: n-down = 1 (wanted 1..1)
    CHECK ok 12-number: n-up = 1 (wanted 1..1)
    CHECK ok 15-flash-at: the movie reported down 101,60 for stage 100,60 (within 3)
    CHECK ok 16-number: n-down = 2 (wanted 2..2)
    CHECK ok 17-number: n-up = 2 (wanted 2..2)
    WAIT ok 18-launch: load done
    WAIT ok 19-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 21-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK ok 22-number: n-down = 1 (wanted 1..1)
    CHECK ok 23-number: n-up = 1 (wanted 1..1)

### mochi / flash-key-modifiers — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=text: connected at +2 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (
    WAIT ok 15-text ready = [ready text ver=WEB 10,3,185,65 stage=400x300]
    WAIT ok 20-text text = [text a]
    WAIT ok 23-text text = [text aB]
    WAIT ok 24-line: [jihad-bs] key: the modifier mask 0x80 read as 0x4
    WAIT ok 26-text keydown = [keydown 17 17]
    WAIT ok 28-text keydown = [keydown 86 118]
    WAIT ok 29-line: [jihad-bs] key: the modifier mask 0x20 read as 0x1
    CHECK ok 30-text-has: text = [text aBv] holds [v]
    CHECK ok 31-text-lacks: text = [text aBv] lacks [prime]
    CHECK ok 32-clipboard: the system clipboard holds [jihad-prime-42]

### mojo / flash-focus-field — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=3&movie=avm2&clip=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 6 content f
    WAIT ok 17-rect sel:embed
    CHECK ok 18-flash-rate: content 40,114-440,412: 3.0 s, flips 59 (19.7/s), changes 59 (19.7/s), reads 60, distinct 60, spacing median 36 p90 105 max 169 ms (wanted 12..100/s)
    WAIT ok 20-text down = [down 101 100]
    CHECK ok 21-flash-rate: content 40,114-440,412: 3.0 s, flips 69 (23.0/s), changes 69 (23.0/s), reads 70, distinct 70, spacing median 35 p90 94 max 137 ms (wanted 12..100/s)
    CHECK ok 23-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 25-text pfv = [pf ab]
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 28-flash-rate: content 40,114-440,412: 5.0 s, flips 115 (23.0/s), changes 115 (23.0/s), reads 116, distinct 116, spacing median 37 p90 81 max 199 ms (wanted 12..100/s)
    CHECK ok 29-audio: the movie's audio: open running audible
    CHECK ok 31-number: n-down = 2 (wanted 2..2)
    CHECK ok 32-flash-rate: content 40,114-440,412: 3.0 s, flips 70 (23.3/s), changes 70 (23.3/s), reads 71, distinct 71, spacing median 35 p90 80 max 122 ms (wanted 12..100/s)
    CHECK ok 33-plugin: plugin-container 16634: alive (state S, cpu ticks 1203 to 1288)

### mojo / flash-input-kbdrag — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-number: n-down = 1 (wanted 1..1)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 16-settled: the card's scroll 0 0
    CHECK ok 17-number: n-move = 12 (wanted 5..400)
    WAIT ok 20-settled: the card's scroll 0 0
    CHECK ok 21-number: n-move = 23 (wanted 14..800)
    CHECK ok 23-flash-at: the movie reported down 301,100 for stage 300,100 (within 8)

### mojo / flash-input-kernel — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +2 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off the main thread (the express 
    WAIT ok 8-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 10-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 13-text keydown = [keydown 38 0]
    WAIT ok 15-text keydown = [keydown 65 97]
    WAIT ok 17-text keydown = [keydown 40 0]
    CHECK ok 18-card-scroll: the card's scroll y 0 (want 0 within 5); the engine's 0
    CHECK ok 20-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 23-settled: the card's scroll 0 51
    CHECK ok 24-card-scroll-min: the card's scroll y 51 (at least 20)

### mojo / flash-input-keyhold — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 11-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 14-text keyup = [keyup 65 97]
    CHECK ok 15-number: keyheldms = 74 (wanted 60..2000)
    WAIT ok 17-text keyup = [keyup 39 0]
    CHECK ok 18-number: keyheldms = 168 (wanted 60..2000)
    CHECK ok 20-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)

### mojo / flash-input-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +1 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (t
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

### mojo / flash-input-lock — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express l
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 9-settled: the card's scroll 0 55
    CHECK ok 10-card-scroll-min: the card's scroll y 55 (at least 30)
    CHECK ok 11-number: n-move = 0 (wanted 0..0)
    WAIT ok 13-settled: the card's scroll 0 0
    CHECK ok 15-number: n-down = 1 (wanted 1..1)
    CHECK ok 16-number: n-up = 1 (wanted 1..1)
    CHECK ok 17-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 20-settled: the card's scroll 0 0
    CHECK ok 21-card-scroll: the card's scroll y 0 (want 0 within 10); the engine's 0
    CHECK ok 22-number: n-move = 12 (wanted 5..400)
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 30-settled: the card's scroll 0 98
    CHECK ok 31-card-scroll-min: the card's scroll y 98 (at least 30)

### mojo / flash-input-tap — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 8-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 10-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK ok 11-number: n-down = 1 (wanted 1..1)
    CHECK ok 12-number: n-up = 1 (wanted 1..1)
    CHECK ok 15-flash-at: the movie reported down 101,60 for stage 100,60 (within 3)
    CHECK ok 16-number: n-down = 2 (wanted 2..2)
    CHECK ok 17-number: n-up = 2 (wanted 2..2)
    WAIT ok 18-launch: load done
    WAIT ok 19-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 21-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK ok 22-number: n-down = 1 (wanted 1..1)
    CHECK ok 23-number: n-up = 1 (wanted 1..1)

### mojo / flash-key-modifiers — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=text: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 15-text ready = [ready text ver=WEB 10,3,185,65 stage=400x300]
    WAIT ok 20-text text = [text a]
    WAIT ok 23-text text = [text aB]
    WAIT ok 24-line: [jihad-bs] key: the modifier mask 0x80 read as 0x4
    WAIT ok 26-text keydown = [keydown 17 17]
    WAIT ok 28-text keydown = [keydown 86 118]
    WAIT ok 29-line: [jihad-bs] key: the modifier mask 0x20 read as 0x1
    CHECK ok 30-text-has: text = [text aBv] holds [v]
    CHECK ok 31-text-lacks: text = [text aBv] lacks [prime]
    CHECK ok 32-clipboard: the system clipboard holds [jihad-prime-42]

