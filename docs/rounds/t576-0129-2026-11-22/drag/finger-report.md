# Finger suite report — 2026-11-22T12:08:59

Shells: enyo, mochi, mojo. Scripts: 3. 702 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-input-drag-page | **pass** | 10 ok, 0 failed | CHECK ok 32-plugin: plugin-container 19567: alive (state S, cpu ticks 157 to 164) | cavekit-flash.md R5 |
| enyo | flash-input-lock | **pass** | 15 ok, 0 failed | CHECK ok 31-card-scroll-min: the card's scroll y 98 (at least 30) | cavekit-flash.md R5 |
| enyo | flash-video-flowplayer | **pass** | 9 ok, 0 failed | CHECK ok 21-plugin: plugin-container 27346: alive (state S, cpu ticks 797 to 810) | cavekit-flash.md R8 |
| mochi | flash-input-drag-page | **pass** | 10 ok, 0 failed | CHECK ok 32-plugin: plugin-container 30839: alive (state S, cpu ticks 162 to 170) | cavekit-flash.md R5 |
| mochi | flash-input-lock | **pass** | 15 ok, 0 failed | CHECK ok 31-card-scroll-min: the card's scroll y 100 (at least 30) | cavekit-flash.md R5 |
| mochi | flash-video-flowplayer | **pass** | 9 ok, 0 failed | CHECK ok 21-plugin: plugin-container 6364: alive (state S, cpu ticks 767 to 779) | cavekit-flash.md R8 |
| mojo | flash-input-drag-page | **pass** | 10 ok, 0 failed | CHECK ok 32-plugin: plugin-container 9947: alive (state S, cpu ticks 170 to 177) | cavekit-flash.md R5 |
| mojo | flash-input-lock | **pass** | 15 ok, 0 failed | CHECK ok 31-card-scroll-min: the card's scroll y 98 (at least 30) | cavekit-flash.md R5 |
| mojo | flash-video-flowplayer | **pass** | 9 ok, 0 failed | CHECK ok 21-plugin: plugin-container 17951: alive (state S, cpu ticks 821 to 834) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (56370/336994416) jihad (start) running, process 29506
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (56374/567452786) jihad-mochi (start) running, process 8630
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (56379/445786266) jihad-mojo (start) running, process 20196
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
DEVICE ok device-scripts: none left in /tmp
DEVICE ok test-pads-enyo: none
DEVICE ok dialog-pipes-enyo: none
DEVICE ok test-pads-mochi: none
DEVICE ok dialog-pipes-mochi: none
DEVICE ok test-pads-mojo: none
DEVICE ok dialog-pipes-mojo: none
DEVICE ok tmp-dumps: none
DEVICE ok volume-subscribers: none without its daemon
DEVICE ok media-scratch: none
DEVICE ok overall: 47% of /tmp used
```

## Every test's lines

### enyo / flash-input-drag-page — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +4 s, load done at +10 s, 8 content frames at +10 s; the GPU path, frames off the main thread (the express
    WAIT ok 16-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 18-number: n-down = 1 (wanted 1..1)
    CHECK ok 20-probe-has: the probe's answer holds [counting]
    WAIT ok 23-settled: the card's scroll 0 0
    WAIT ok 25-settled: the card's scroll 0 0
    WAIT ok 27-settled: the card's scroll 0 0
    CHECK ok 28-number: n-move = 18 (wanted 15..1200)
    CHECK ok 29-card-scroll: the card's scroll y 0 (want 0 within 10); the engine's 0
    CHECK ok 31-probe-has: the probe's answer holds [ds0/sc0/sel[]]
    CHECK ok 32-plugin: plugin-container 19567: alive (state S, cpu ticks 157 to 164)

### enyo / flash-input-lock — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +1 s, load done at +8 s, 10 content frames at +8 s; the GPU path, frames off the main thread (the express 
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
    CHECK ok 22-number: n-move = 6 (wanted 5..400)
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 30-settled: the card's scroll 0 98
    CHECK ok 31-card-scroll-min: the card's scroll y 98 (at least 30)

### enyo / flash-video-flowplayer — pass

    enyo card on http://192.168.1.245:8097/title/i004-vp6a: connected at +2 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 13-rect m
    WAIT ok 14-content m
    CHECK ok 15-flash-rate: content 0,83-478,511: 3.0 s, flips 31 (10.3/s), changes 31 (10.3/s), reads 36, distinct 32, spacing median 67 p90 84 max 114 ms (wanted 5..40/s)
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-flash-drawn: drawn: region 0,83-478,511: colours 4096 hash 542f78d1 rows 428 uniform 97 light 83-483 blue none
    CHECK ok 18-flash-rate: content 0,83-478,511: 3.0 s, flips 45 (15.0/s), changes 45 (15.0/s), reads 46, distinct 46, spacing median 66 p90 73 max 109 ms (wanted 5..40/s)
    WAIT ok 19-still m
    CHECK ok 20-flash-drawn: drawn: region 0,83-478,511: colours 4096 hash 6b8e994c rows 428 uniform 103 light 83-483 blue none
    CHECK ok 21-plugin: plugin-container 27346: alive (state S, cpu ticks 797 to 810)

### mochi / flash-input-drag-page — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off the main thread (the express 
    WAIT ok 16-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 18-number: n-down = 1 (wanted 1..1)
    CHECK ok 20-probe-has: the probe's answer holds [counting]
    WAIT ok 23-settled: the card's scroll 0 0
    WAIT ok 25-settled: the card's scroll 0 0
    WAIT ok 27-settled: the card's scroll 0 0
    CHECK ok 28-number: n-move = 26 (wanted 15..1200)
    CHECK ok 29-card-scroll: the card's scroll y 0 (want 0 within 10); the engine's 0
    CHECK ok 31-probe-has: the probe's answer holds [ds0/sc0/sel[]]
    CHECK ok 32-plugin: plugin-container 30839: alive (state S, cpu ticks 162 to 170)

### mochi / flash-input-lock — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express 
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 9-settled: the card's scroll 0 97
    CHECK ok 10-card-scroll-min: the card's scroll y 97 (at least 30)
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
    WAIT ok 30-settled: the card's scroll 0 100
    CHECK ok 31-card-scroll-min: the card's scroll y 100 (at least 30)

### mochi / flash-video-flowplayer — pass

    mochi card on http://192.168.1.245:8097/title/i004-vp6a: connected at +2 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 13-rect m
    WAIT ok 14-content m
    CHECK ok 15-flash-rate: content 0,79-478,507: 3.0 s, flips 41 (13.7/s), changes 41 (13.7/s), reads 42, distinct 42, spacing median 67 p90 102 max 202 ms (wanted 5..40/s)
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-flash-drawn: drawn: region 0,79-478,507: colours 4096 hash c9267486 rows 428 uniform 97 light 79-479 blue none
    CHECK ok 18-flash-rate: content 0,79-478,507: 3.0 s, flips 43 (14.3/s), changes 43 (14.3/s), reads 44, distinct 44, spacing median 67 p90 90 max 171 ms (wanted 5..40/s)
    WAIT ok 19-still m
    CHECK ok 20-flash-drawn: drawn: region 0,79-478,507: colours 4096 hash 6b8e994c rows 428 uniform 103 light 79-479 blue none
    CHECK ok 21-plugin: plugin-container 6364: alive (state S, cpu ticks 767 to 779)

### mojo / flash-input-drag-page — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +1 s, load done at +7 s, 10 content frames at +7 s; the GPU path, frames off the main thread (the express 
    WAIT ok 16-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 18-number: n-down = 1 (wanted 1..1)
    CHECK ok 20-probe-has: the probe's answer holds [counting]
    WAIT ok 23-settled: the card's scroll 0 0
    WAIT ok 25-settled: the card's scroll 0 0
    WAIT ok 27-settled: the card's scroll 0 0
    CHECK ok 28-number: n-move = 21 (wanted 15..1200)
    CHECK ok 29-card-scroll: the card's scroll y 0 (want 0 within 10); the engine's 0
    CHECK ok 31-probe-has: the probe's answer holds [ds0/sc0/sel[]]
    CHECK ok 32-plugin: plugin-container 9947: alive (state S, cpu ticks 170 to 177)

### mojo / flash-input-lock — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +1 s, load done at +7 s, 11 content frames at +7 s; the GPU path, frames off the main thread (the express 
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
    CHECK ok 22-number: n-move = 8 (wanted 5..400)
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 30-settled: the card's scroll 0 98
    CHECK ok 31-card-scroll-min: the card's scroll y 98 (at least 30)

### mojo / flash-video-flowplayer — pass

    mojo card on http://192.168.1.245:8097/title/i004-vp6a: connected at +1 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 13-rect m
    WAIT ok 14-content m
    CHECK ok 15-flash-rate: content 0,74-478,502: 3.0 s, flips 44 (14.7/s), changes 44 (14.7/s), reads 45, distinct 45, spacing median 67 p90 82 max 139 ms (wanted 5..40/s)
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-flash-drawn: drawn: region 0,74-478,502: colours 4096 hash 3ad37987 rows 428 uniform 96 light 74-466 blue none
    CHECK ok 18-flash-rate: content 0,74-478,502: 3.0 s, flips 45 (15.0/s), changes 45 (15.0/s), reads 46, distinct 46, spacing median 68 p90 75 max 88 ms (wanted 5..40/s)
    WAIT ok 19-still m
    CHECK ok 20-flash-drawn: drawn: region 0,74-478,502: colours 4096 hash 6b8e994c rows 428 uniform 103 light 74-474 blue none
    CHECK ok 21-plugin: plugin-container 17951: alive (state S, cpu ticks 821 to 834)

