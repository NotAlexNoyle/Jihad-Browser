# Finger suite report — 2026-12-01T03:44:13

Shells: enyo, mochi, mojo. Scripts: 11. 3403 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| enyo | flash-input-cover | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-at: the movie reported down 201,150 for stage 200,150 (within 3) | cavekit-flash.md R5 |
| enyo | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 19738: alive (state S, cpu ticks 255 to 284) | cavekit-flash.md R3 |
| enyo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,282: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 67 p90 109 max 192 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| enyo | flash-layout | **pass** | 17 ok, 0 failed | CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3) | cavekit-flash.md R4 |
| enyo | flash-page-stack | **pass** | 32 ok, 0 failed | CHECK ok 66-plugin: plugin-container 32190: alive (state S, cpu ticks 1146 to 1157) | cavekit-flash.md R11 |
| enyo | flash-page-verify | **pass** | 9 ok, 0 failed | CHECK ok 29-plugin: plugin-container 5158: alive (state S, cpu ticks 1024 to 1096) | cavekit-flash.md R11 |
| enyo | flash-text | **pass** | 8 ok, 0 failed | CHECK ok 22-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused) | cavekit-flash.md R7 |
| enyo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 13401: alive (state S, cpu ticks 2580 to 2705); frames: kept/enyo-flash-two-cards-second_.jpg, kept/enyo-flash-two-cards-cardview_-screen.jpg, kept/enyo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| enyo | flash-video-controls | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 18106: alive (state S, cpu ticks 2526 to 2539) | cavekit-flash.md R8 |
| enyo | flash-wmode | **pass** | 19 ok, 0 failed | CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3) | cavekit-flash.md R4 |
| mochi | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| mochi | flash-input-cover | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-at: the movie reported down 201,150 for stage 200,150 (within 3) | cavekit-flash.md R5 |
| mochi | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 3282: alive (state S, cpu ticks 275 to 303) | cavekit-flash.md R3 |
| mochi | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,278: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 68 p90 143 max 162 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mochi | flash-layout | **pass** | 17 ok, 0 failed | CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3) | cavekit-flash.md R4 |
| mochi | flash-page-stack | **pass** | 32 ok, 0 failed | CHECK ok 66-plugin: plugin-container 15726: alive (state S, cpu ticks 1566 to 1580) | cavekit-flash.md R11 |
| mochi | flash-page-verify | **pass** | 9 ok, 0 failed | CHECK ok 29-plugin: plugin-container 21336: alive (state S, cpu ticks 1277 to 1351) | cavekit-flash.md R11 |
| mochi | flash-text | **pass** | 8 ok, 0 failed | CHECK ok 22-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused) | cavekit-flash.md R7 |
| mochi | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 29522: alive (state S, cpu ticks 3024 to 3151); frames: kept/mochi-flash-two-cards-second_.jpg, kept/mochi-flash-two-cards-cardview_-screen.jpg, kept/mochi-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mochi | flash-video-controls | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 2129: alive (state S, cpu ticks 2607 to 2623) | cavekit-flash.md R8 |
| mochi | flash-wmode | **pass** | 19 ok, 0 failed | CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3) | cavekit-flash.md R4 |
| mojo | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| mojo | flash-input-cover | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-at: the movie reported down 201,150 for stage 200,150 (within 3) | cavekit-flash.md R5 |
| mojo | flash-lane-beside | **pass** | 7 ok, 0 failed | CHECK ok 18-plugin: plugin-container 19254: alive (state S, cpu ticks 291 to 319) | cavekit-flash.md R3 |
| mojo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,1-440,278: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 45, distinct 1, spacing median 65 p90 88 max 262 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mojo | flash-layout | **pass** | 17 ok, 0 failed | CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3) | cavekit-flash.md R4 |
| mojo | flash-page-stack | **pass** | 32 ok, 0 failed | CHECK ok 66-plugin: plugin-container 31871: alive (state S, cpu ticks 1897 to 1906) | cavekit-flash.md R11 |
| mojo | flash-page-verify | **pass** | 9 ok, 0 failed | CHECK ok 29-plugin: plugin-container 5324: alive (state R, cpu ticks 1780 to 1855) | cavekit-flash.md R11 |
| mojo | flash-text | **pass** | 8 ok, 0 failed | CHECK ok 22-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused) | cavekit-flash.md R7 |
| mojo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 13908: alive (state S, cpu ticks 3442 to 3571); frames: kept/mojo-flash-two-cards-second_.jpg, kept/mojo-flash-two-cards-cardview_-screen.jpg, kept/mojo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mojo | flash-video-controls | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 18762: alive (state S, cpu ticks 2732 to 2746) | cavekit-flash.md R8 |
| mojo | flash-wmode | **pass** | 19 ok, 0 failed | CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3) | cavekit-flash.md R4 |

## The device at the end

```
DEVICE ok job-enyo: (147798/623299078) jihad (start) running, process 26488
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (147811/920731519) jihad-mochi (start) running, process 10423
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (147822/174425592) jihad-mojo (start) running, process 26916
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s, 11 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,123-440,421: 3.0 s, flips 64 (21.3/s), changes 64 (21.3/s), reads 65, distinct 65, spacing median 43 p90 74 max 125 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,123-440,421: 2.0 s, flips 48 (24.0/s), changes 48 (24.0/s), reads 49, distinct 49, spacing median 40 p90 59 max 108 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### enyo / flash-input-cover — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off the main thread (the expre
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 13-line: [jihad-bs] js-console (no source):0:0 page: the movie moved 229 px up for the keyboard, the page at 229
    WAIT ok 14-settled: the card's scroll 0 229
    CHECK ok 16-above-keyboard: m on the screen at 40,373-440,673, above the keyboard
    CHECK ok 18-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)

### enyo / flash-lane-beside — pass

    enyo card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +2 s, load done at +9 s, 16 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 17]
    CHECK ok 14-flash-rate: content 40,123-440,421: 3.0 s, flips 57 (19.0/s), changes 35 (11.7/s), reads 58, distinct 36, spacing median 53 p90 85 max 104 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,463-340,611: 3.0 s, flips 59 (19.7/s), changes 59 (19.7/s), reads 60, distinct 54, spacing median 50 p90 82 max 150 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,643-340,791: 3.0 s, flips 57 (19.0/s), changes 12 (4.0/s), reads 58, distinct 4, spacing median 53 p90 83 max 111 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,123-440,421: 3.0 s, flips 59 (19.7/s), changes 39 (13.0/s), reads 60, distinct 40, spacing median 49 p90 80 max 109 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 19738: alive (state S, cpu ticks 255 to 284)

### enyo / flash-lane — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +2 s, load done at +9 s, 15 content frames at +9 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,123-440,421: 3.0 s, flips 43 (14.3/s), changes 38 (12.7/s), reads 44, distinct 39, spacing median 63 p90 127 max 169 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,123-440,421: 3.0 s, flips 39 (13.0/s), changes 0 (0.0/s), reads 40, distinct 1, spacing median 69 p90 138 max 189 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,123-440,421: 3.0 s, flips 45 (15.0/s), changes 40 (13.3/s), reads 46, distinct 41, spacing median 61 p90 107 max 184 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 140
    CHECK ok 16-flash-rate: content 40,1-440,282: 3.0 s, flips 48 (16.0/s), changes 27 (9.0/s), reads 49, distinct 28, spacing median 67 p90 95 max 121 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,282: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 67 p90 109 max 192 ms (wanted 0..4/s)

### enyo / flash-layout — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=percent: connected at +2 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off the main thread (the 
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-flash-at: the movie reported down 201,150.75 for stage 200,150 (within 4)
    WAIT ok 10-launch: load done
    WAIT ok 11-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 13-flash-at: the movie reported down 101,100 for stage 100,100 (within 3)
    CHECK ok 15-flash-at: the movie reported down 301,200 for stage 300,200 (within 3)
    WAIT ok 16-launch: load done
    WAIT ok 17-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 19-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 20-launch: load done
    WAIT ok 21-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 23-settled: the card's scroll 0 1400
    CHECK ok 25-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 26-launch: load done
    WAIT ok 27-rect show
    WAIT ok 29-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)

### enyo / flash-page-stack — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1&fixed=1&tall=40&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s,
    WAIT ok 19-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 20-flash-rate: content 40,173-440,471: 3.0 s, flips 55 (18.3/s), changes 55 (18.3/s), reads 58, distinct 56, spacing median 43 p90 107 max 294 ms (wanted 5..100/s)
    WAIT ok 22-painted
    WAIT ok 23-still m
    CHECK ok 24-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    WAIT ok 26-text n-over = [1]
    CHECK ok 27-number: n-down = 0 (wanted 0..0)
    WAIT ok 29-painted
    CHECK ok 30-flash-behind: the colour ff0000 in 19 of 192 cells (wanted no)
    CHECK ok 32-flash-behind: the colour 003366 in 162 of 192 cells (wanted yes)
    WAIT ok 36-text n-fixed = [1]
    CHECK ok 37-number: n-down = 0 (wanted 0..0)
    CHECK ok 38-card-scroll: the card's scroll y 150 (want 150 within 10); the engine's 150
    CHECK ok 40-flash-at: the movie reported down 201,251 for stage 200,250 (within 3)
    CHECK ok 41-number: n-down = 1 (wanted 1..1)
    WAIT ok 42-launch: load done
    WAIT ok 43-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 44-flash-behind: the colour 00ff00 in 188 of 192 cells (wanted yes)
    WAIT ok 46-painted
    WAIT ok 47-still m
    CHECK ok 48-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    WAIT ok 50-text n-over = [1]
    CHECK ok 51-number: n-down = 0 (wanted 0..0)
    WAIT ok 53-painted
    CHECK ok 54-flash-behind: the colour ff0000 in 0 of 192 cells (wanted no)
    CHECK ok 56-flash-behind: the colour 003366 in 162 of 192 cells (wanted yes)
    WAIT ok 60-text n-fixed = [1]
    CHECK ok 61-number: n-down = 0 (wanted 0..0)
    CHECK ok 62-card-scroll: the card's scroll y 150 (want 150 within 10); the engine's 150
    CHECK ok 64-flash-at: the movie reported down 201,251 for stage 200,250 (within 3)
    CHECK ok 65-number: n-down = 1 (wanted 1..1)
    CHECK ok 66-plugin: plugin-container 32190: alive (state S, cpu ticks 1146 to 1157)

### enyo / flash-page-verify — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low&tall=80&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +
    WAIT ok 14-rect sel:embed
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 101 landed on document y 19)
    CHECK ok 16-flash-rate: content 40,603-440,901: 3.0 s, flips 73 (24.3/s), changes 73 (24.3/s), reads 74, distinct 74, spacing median 41 p90 53 max 74 ms (wanted 5..100/s)
    CHECK ok 19-verify-outside: 6 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 21-verify-outside: 8 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 23-verify-outside: 16 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 25-verify-outside: 27 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 27-flash-rate: content 40,303-440,601: 3.0 s, flips 72 (24.0/s), changes 72 (24.0/s), reads 73, distinct 73, spacing median 40 p90 53 max 70 ms (wanted 5..100/s)
    CHECK ok 28-verify-outside: 33 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 29-plugin: plugin-container 5158: alive (state S, cpu ticks 1024 to 1096)

### enyo / flash-text — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=text: connected at +2 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 7-text ready = [ready text ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 9-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 15-text text = [text Hello]
    WAIT ok 17-text text = [text Hello World 123]
    WAIT ok 19-text text = [text Hello World x9]
    CHECK ok 20-card-scroll: the card's scroll y 0 (want 0 within 5); the engine's 0
    CHECK ok 22-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)

### enyo / flash-two-cards — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s, 9 content frames at +8
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,123-440,421: 3.0 s, flips 67 (22.3/s), changes 67 (22.3/s), reads 68, distinct 68, spacing median 40 p90 86 max 147 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 13401:R (at most 1)
    CHECK ok 23-flash-rate: content 40,123-440,421: 3.0 s, flips 30 (10.0/s), changes 28 (9.3/s), reads 33, distinct 29, spacing median 87 p90 139 max 291 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,123-440,421: 3.0 s, flips 48 (16.0/s), changes 48 (16.0/s), reads 49, distinct 49, spacing median 52 p90 99 max 183 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 13401:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,123-440,421: 3.0 s, flips 46 (15.3/s), changes 46 (15.3/s), reads 48, distinct 47, spacing median 52 p90 99 max 248 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 13401:R (at most 1)
    CHECK ok 52-plugin: plugin-container 13401: alive (state S, cpu ticks 2580 to 2705)

### enyo / flash-video-controls — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +2 s, load done at +9 s, 6 content f
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=3.03 dropped=25 fps=25.559105431309906]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 2795 rms 610 frames 45056 hz 170 env 1132,1489,2083,2795,2029,2406, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=9.208]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=9.208]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 2283 rms 579 frames 45056 hz 464 env 1815,2060,1956,2089,2283,2166, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=20.035]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=43.598 dropped=36 fps=25.039123630672925]
    CHECK ok 34-number: vseekms = 412 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 40.646 (wanted 37..46)
    CHECK ok 36-number: vtime = 46.706 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.291 dropped=90 fps=23.734177215189874 628 ms before]
    CHECK ok 38-number: vendtime = 86.291 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 18106: alive (state S, cpu ticks 2526 to 2539)

### enyo / flash-wmode — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm1&bg=00ff00&wmode=window: connected at +2 s, load done at +10 s, 16 content frames at +10 s; the GPU path, frames off the main th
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

### mochi / flash-background-card — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +10 s, 8 content frames at 
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,119-440,417: 3.0 s, flips 60 (20.0/s), changes 59 (19.7/s), reads 61, distinct 60, spacing median 39 p90 97 max 177 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,119-440,417: 2.0 s, flips 47 (23.5/s), changes 47 (23.5/s), reads 48, distinct 47, spacing median 39 p90 68 max 122 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### mochi / flash-input-cover — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 13-line: [jihad-bs] js-console (no source):0:0 page: the movie moved 225 px up for the keyboard, the page at 225
    WAIT ok 14-settled: the card's scroll 0 225
    CHECK ok 16-above-keyboard: m on the screen at 40,373-440,673, above the keyboard
    CHECK ok 18-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)

### mochi / flash-lane-beside — pass

    mochi card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 18]
    CHECK ok 14-flash-rate: content 40,119-440,417: 3.0 s, flips 56 (18.7/s), changes 35 (11.7/s), reads 57, distinct 36, spacing median 54 p90 82 max 130 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,459-340,607: 3.0 s, flips 58 (19.3/s), changes 58 (19.3/s), reads 59, distinct 53, spacing median 51 p90 85 max 100 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,639-340,787: 3.0 s, flips 58 (19.3/s), changes 12 (4.0/s), reads 59, distinct 4, spacing median 51 p90 83 max 102 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,119-440,417: 3.0 s, flips 59 (19.7/s), changes 36 (12.0/s), reads 60, distinct 37, spacing median 47 p90 84 max 97 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 3282: alive (state S, cpu ticks 275 to 303)

### mochi / flash-lane — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +8 s, 10 content frames at +8 s; the GPU path, frames off 
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,119-440,417: 3.0 s, flips 44 (14.7/s), changes 40 (13.3/s), reads 45, distinct 41, spacing median 62 p90 121 max 179 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,119-440,417: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 67 p90 100 max 138 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,119-440,417: 3.0 s, flips 47 (15.7/s), changes 45 (15.0/s), reads 48, distinct 46, spacing median 55 p90 122 max 142 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 140
    CHECK ok 16-flash-rate: content 40,1-440,278: 3.0 s, flips 45 (15.0/s), changes 37 (12.3/s), reads 46, distinct 38, spacing median 67 p90 103 max 187 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,278: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 68 p90 143 max 162 ms (wanted 0..4/s)

### mochi / flash-layout — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=percent: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the 
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-flash-at: the movie reported down 201,150.75 for stage 200,150 (within 4)
    WAIT ok 10-launch: load done
    WAIT ok 11-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 13-flash-at: the movie reported down 101,100 for stage 100,100 (within 3)
    CHECK ok 15-flash-at: the movie reported down 301,200 for stage 300,200 (within 3)
    WAIT ok 16-launch: load done
    WAIT ok 17-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 19-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 20-launch: load done
    WAIT ok 21-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 23-settled: the card's scroll 0 1400
    CHECK ok 25-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 26-launch: load done
    WAIT ok 27-rect show
    WAIT ok 29-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)

### mochi / flash-page-stack — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1&fixed=1&tall=40&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +9 s
    WAIT ok 19-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 20-flash-rate: content 40,169-440,467: 3.0 s, flips 69 (23.0/s), changes 69 (23.0/s), reads 70, distinct 70, spacing median 38 p90 83 max 184 ms (wanted 5..100/s)
    WAIT ok 22-painted
    WAIT ok 23-still m
    CHECK ok 24-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    WAIT ok 26-text n-over = [1]
    CHECK ok 27-number: n-down = 0 (wanted 0..0)
    WAIT ok 29-painted
    CHECK ok 30-flash-behind: the colour ff0000 in 17 of 192 cells (wanted no)
    CHECK ok 32-flash-behind: the colour 003366 in 162 of 192 cells (wanted yes)
    WAIT ok 36-text n-fixed = [1]
    CHECK ok 37-number: n-down = 0 (wanted 0..0)
    CHECK ok 38-card-scroll: the card's scroll y 150 (want 150 within 10); the engine's 150
    CHECK ok 40-flash-at: the movie reported down 201,251 for stage 200,250 (within 3)
    CHECK ok 41-number: n-down = 1 (wanted 1..1)
    WAIT ok 42-launch: load done
    WAIT ok 43-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 44-flash-behind: the colour 00ff00 in 188 of 192 cells (wanted yes)
    WAIT ok 46-painted
    WAIT ok 47-still m
    CHECK ok 48-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    WAIT ok 50-text n-over = [1]
    CHECK ok 51-number: n-down = 0 (wanted 0..0)
    WAIT ok 53-painted
    CHECK ok 54-flash-behind: the colour ff0000 in 0 of 192 cells (wanted no)
    CHECK ok 56-flash-behind: the colour 003366 in 162 of 192 cells (wanted yes)
    WAIT ok 60-text n-fixed = [1]
    CHECK ok 61-number: n-down = 0 (wanted 0..0)
    CHECK ok 62-card-scroll: the card's scroll y 150 (want 150 within 10); the engine's 150
    CHECK ok 64-flash-at: the movie reported down 201,251 for stage 200,250 (within 3)
    CHECK ok 65-number: n-down = 1 (wanted 1..1)
    CHECK ok 66-plugin: plugin-container 15726: alive (state S, cpu ticks 1566 to 1580)

### mochi / flash-page-verify — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low&tall=80&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at 
    WAIT ok 14-rect sel:embed
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 97 landed on document y 19)
    CHECK ok 16-flash-rate: content 40,599-440,897: 3.0 s, flips 72 (24.0/s), changes 72 (24.0/s), reads 73, distinct 73, spacing median 40 p90 51 max 60 ms (wanted 5..100/s)
    CHECK ok 19-verify-outside: 6 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 21-verify-outside: 13 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 23-verify-outside: 20 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 25-verify-outside: 37 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 27-flash-rate: content 40,299-440,597: 3.0 s, flips 73 (24.3/s), changes 73 (24.3/s), reads 74, distinct 74, spacing median 41 p90 53 max 76 ms (wanted 5..100/s)
    CHECK ok 28-verify-outside: 45 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 29-plugin: plugin-container 21336: alive (state S, cpu ticks 1277 to 1351)

### mochi / flash-text — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=text: connected at +2 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (
    WAIT ok 7-text ready = [ready text ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 9-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 15-text text = [text Hello]
    WAIT ok 17-text text = [text Hello World 123]
    WAIT ok 19-text text = [text Hello World x9]
    CHECK ok 20-card-scroll: the card's scroll y 0 (want 0 within 5); the engine's 0
    CHECK ok 22-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)

### mochi / flash-two-cards — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 4 content frames at +
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,119-440,417: 3.0 s, flips 64 (21.3/s), changes 63 (21.0/s), reads 65, distinct 64, spacing median 42 p90 80 max 181 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 29522:S (at most 1)
    CHECK ok 23-flash-rate: content 40,119-440,417: 3.0 s, flips 47 (15.7/s), changes 45 (15.0/s), reads 48, distinct 46, spacing median 61 p90 81 max 134 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,119-440,417: 3.0 s, flips 41 (13.7/s), changes 40 (13.3/s), reads 43, distinct 41, spacing median 53 p90 125 max 394 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 29522:R (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,119-440,417: 3.0 s, flips 48 (16.0/s), changes 45 (15.0/s), reads 49, distinct 46, spacing median 51 p90 128 max 134 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 29522:S (at most 1)
    CHECK ok 52-plugin: plugin-container 29522: alive (state S, cpu ticks 3024 to 3151)

### mochi / flash-video-controls — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +1 s, load done at +8 s, 6 content 
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=3.97 dropped=30 fps=24.271844660194176]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 2858 rms 764 frames 45056 hz 171 env 2795,2398,2769,1990,2858,2688, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=10.344]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=10.344]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 6027 rms 1574 frames 45056 hz 71 env 3581,3456,3832,6027,5521,4812, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=23.379]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=44.512 dropped=39 fps=25.157232704402517]
    CHECK ok 34-number: vseekms = 76 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 40.411 (wanted 37..46)
    CHECK ok 36-number: vtime = 48.431 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.282 dropped=91 fps=25 702 ms before]
    CHECK ok 38-number: vendtime = 86.282 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 2129: alive (state S, cpu ticks 2607 to 2623)

### mochi / flash-wmode — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm1&bg=00ff00&wmode=window: connected at +1 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off the main thre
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

### mojo / flash-background-card — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +9 s, 8 content frames at +9
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,114-440,412: 3.0 s, flips 62 (20.7/s), changes 62 (20.7/s), reads 63, distinct 63, spacing median 40 p90 88 max 162 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,114-440,412: 2.0 s, flips 48 (24.0/s), changes 48 (24.0/s), reads 49, distinct 49, spacing median 38 p90 85 max 131 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### mojo / flash-input-cover — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low: connected at +1 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the expre
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 13-line: [jihad-bs] js-console (no source):0:0 page: the movie moved 175 px up for the keyboard, the page at 175
    WAIT ok 14-settled: the card's scroll 0 175
    CHECK ok 16-above-keyboard: m on the screen at 40,373-440,673, above the keyboard
    CHECK ok 18-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)

### mojo / flash-lane-beside — pass

    mojo card on http://192.168.1.245:8077/jihad-lane-beside.html: connected at +1 s, load done at +7 s, 14 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect m
    WAIT ok 13-text state = [ticks 25]
    CHECK ok 14-flash-rate: content 40,114-440,412: 3.0 s, flips 57 (19.0/s), changes 36 (12.0/s), reads 58, distinct 37, spacing median 51 p90 79 max 108 ms (wanted 8..100/s)
    CHECK ok 15-flash-rate: content 40,454-340,602: 3.0 s, flips 59 (19.7/s), changes 59 (19.7/s), reads 60, distinct 59, spacing median 51 p90 83 max 114 ms (wanted 2..100/s)
    CHECK ok 16-flash-rate: content 40,634-340,782: 3.0 s, flips 55 (18.3/s), changes 12 (4.0/s), reads 56, distinct 4, spacing median 54 p90 90 max 137 ms (wanted 2..100/s)
    CHECK ok 17-flash-rate: content 40,114-440,412: 3.0 s, flips 57 (19.0/s), changes 37 (12.3/s), reads 58, distinct 38, spacing median 51 p90 87 max 98 ms (wanted 8..100/s)
    CHECK ok 18-plugin: plugin-container 19254: alive (state S, cpu ticks 291 to 319)

### mojo / flash-lane — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +2 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off th
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,114-440,412: 3.0 s, flips 44 (14.7/s), changes 42 (14.0/s), reads 45, distinct 43, spacing median 64 p90 118 max 146 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,114-440,412: 3.0 s, flips 44 (14.7/s), changes 0 (0.0/s), reads 45, distinct 1, spacing median 67 p90 118 max 150 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,114-440,412: 3.0 s, flips 47 (15.7/s), changes 43 (14.3/s), reads 48, distinct 44, spacing median 65 p90 105 max 156 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 90
    CHECK ok 16-flash-rate: content 40,1-440,278: 3.0 s, flips 46 (15.3/s), changes 35 (11.7/s), reads 47, distinct 36, spacing median 67 p90 96 max 173 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,1-440,278: 3.0 s, flips 43 (14.3/s), changes 0 (0.0/s), reads 45, distinct 1, spacing median 65 p90 88 max 262 ms (wanted 0..4/s)

### mojo / flash-layout — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=percent: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the e
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-flash-at: the movie reported down 201,150.75 for stage 200,150 (within 4)
    WAIT ok 10-launch: load done
    WAIT ok 11-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 13-flash-at: the movie reported down 101,100 for stage 100,100 (within 3)
    CHECK ok 15-flash-at: the movie reported down 301,200 for stage 300,200 (within 3)
    WAIT ok 16-launch: load done
    WAIT ok 17-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 19-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 20-launch: load done
    WAIT ok 21-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 23-settled: the card's scroll 0 1400
    CHECK ok 25-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 26-launch: load done
    WAIT ok 27-rect show
    WAIT ok 29-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)

### mojo / flash-page-stack — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1&fixed=1&tall=40&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s,
    WAIT ok 19-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 20-flash-rate: content 40,164-440,462: 3.0 s, flips 65 (21.7/s), changes 65 (21.7/s), reads 66, distinct 66, spacing median 43 p90 63 max 179 ms (wanted 5..100/s)
    WAIT ok 22-painted
    WAIT ok 23-still m
    CHECK ok 24-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    WAIT ok 26-text n-over = [1]
    CHECK ok 27-number: n-down = 0 (wanted 0..0)
    WAIT ok 29-painted
    CHECK ok 30-flash-behind: the colour ff0000 in 18 of 192 cells (wanted no)
    CHECK ok 32-flash-behind: the colour 003366 in 162 of 192 cells (wanted yes)
    WAIT ok 36-text n-fixed = [1]
    CHECK ok 37-number: n-down = 0 (wanted 0..0)
    CHECK ok 38-card-scroll: the card's scroll y 150 (want 150 within 10); the engine's 150
    CHECK ok 40-flash-at: the movie reported down 201,251 for stage 200,250 (within 3)
    CHECK ok 41-number: n-down = 1 (wanted 1..1)
    WAIT ok 42-launch: load done
    WAIT ok 43-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 44-flash-behind: the colour 00ff00 in 188 of 192 cells (wanted yes)
    WAIT ok 46-painted
    WAIT ok 47-still m
    CHECK ok 48-flash-behind: the colour ff0000 in 192 of 192 cells (wanted yes)
    WAIT ok 50-text n-over = [1]
    CHECK ok 51-number: n-down = 0 (wanted 0..0)
    WAIT ok 53-painted
    CHECK ok 54-flash-behind: the colour ff0000 in 0 of 192 cells (wanted no)
    CHECK ok 56-flash-behind: the colour 003366 in 162 of 192 cells (wanted yes)
    WAIT ok 60-text n-fixed = [1]
    CHECK ok 61-number: n-down = 0 (wanted 0..0)
    CHECK ok 62-card-scroll: the card's scroll y 150 (want 150 within 10); the engine's 150
    CHECK ok 64-flash-at: the movie reported down 201,251 for stage 200,250 (within 3)
    CHECK ok 65-number: n-down = 1 (wanted 1..1)
    CHECK ok 66-plugin: plugin-container 31871: alive (state S, cpu ticks 1897 to 1906)

### mojo / flash-page-verify — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&layout=low&tall=80&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +
    WAIT ok 14-rect sel:embed
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 92 landed on document y 19)
    CHECK ok 16-flash-rate: content 40,594-440,892: 3.0 s, flips 72 (24.0/s), changes 72 (24.0/s), reads 73, distinct 73, spacing median 40 p90 51 max 117 ms (wanted 5..100/s)
    CHECK ok 19-verify-outside: 5 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 21-verify-outside: 11 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 23-verify-outside: 19 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 25-verify-outside: 41 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 27-flash-rate: content 40,249-440,547: 3.0 s, flips 72 (24.0/s), changes 72 (24.0/s), reads 73, distinct 73, spacing median 40 p90 52 max 70 ms (wanted 5..100/s)
    CHECK ok 28-verify-outside: 48 frames verified, 0 with structurally wrong rows, all of them in m's rows
    CHECK ok 29-plugin: plugin-container 5324: alive (state R, cpu ticks 1780 to 1855)

### mojo / flash-text — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=text: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 7-text ready = [ready text ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 9-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 15-text text = [text Hello]
    WAIT ok 17-text text = [text Hello World 123]
    WAIT ok 19-text text = [text Hello World x9]
    CHECK ok 20-card-scroll: the card's scroll y 0 (want 0 within 5); the engine's 0
    CHECK ok 22-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)

### mojo / flash-two-cards — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 11 content frames at +
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,114-440,412: 3.0 s, flips 70 (23.3/s), changes 70 (23.3/s), reads 72, distinct 71, spacing median 39 p90 61 max 292 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 13908:R (at most 1)
    CHECK ok 23-flash-rate: content 40,114-440,412: 3.0 s, flips 45 (15.0/s), changes 44 (14.7/s), reads 47, distinct 45, spacing median 55 p90 100 max 225 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,114-440,412: 3.0 s, flips 43 (14.3/s), changes 40 (13.3/s), reads 44, distinct 41, spacing median 52 p90 116 max 142 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 13908:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,114-440,412: 3.0 s, flips 39 (13.0/s), changes 38 (12.7/s), reads 41, distinct 39, spacing median 62 p90 145 max 221 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 13908:S (at most 1)
    CHECK ok 52-plugin: plugin-container 13908: alive (state S, cpu ticks 3442 to 3571)

### mojo / flash-video-controls — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +1 s, load done at +9 s, 13 content 
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=4.571 dropped=20 fps=24.169184290030213]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 4875 rms 1151 frames 45056 hz 506 env 3872,3933,4875,3171,3675,3710, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=11.911]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=11.911]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 3592 rms 864 frames 45056 hz 515 env 3592,3006,2949,2929,2983,2532, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=26.096]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=46.654 dropped=32 fps=24.077046548956663]
    CHECK ok 34-number: vseekms = 428 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 40.672 (wanted 37..46)
    CHECK ok 36-number: vtime = 50.651 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.648 dropped=82 fps=24.883359253499222 402 ms before]
    CHECK ok 38-number: vendtime = 86.648 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 18762: alive (state S, cpu ticks 2732 to 2746)

### mojo / flash-wmode — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm1&bg=00ff00&wmode=window: connected at +1 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off the main thre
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

