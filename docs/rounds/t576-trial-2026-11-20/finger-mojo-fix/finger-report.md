# Finger suite report — 2026-11-20T20:49:49

Shells: mojo. Scripts: 13. 1371 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | appmenu-find | **fail** | 3 ok, 1 failed | CHECK FAIL 16-wait-log: no line ebrafind' -> 1 in the daemon log within the bound; frames: kept/mojo-appmenu-find-16-wait-log_.jpg | cavekit-ui-shell.md R7 |
| mojo | chrome-padlock | **not run** | 0 ok, 0 failed | needs internet (run with --with internet) | cavekit-ui-shell.md R8 |
| mojo | drag-and-pinch-page | **pass** | 7 ok, 0 failed | CHECK ok 18-zoom: zoom 1.0000 (want 1.0 within 0.15) | cavekit-input-bridging.md R3 |
| mojo | flash-input-lock | **pass** | 15 ok, 0 failed | CHECK ok 31-card-scroll-min: the card's scroll y 98 (at least 30) | cavekit-flash.md R5 |
| mojo | flash-video-controls | **fail** | 16 ok, 2 failed | CHECK FAIL 31-wait-text: video never read video t=4 within the bound / CHECK FAIL 32-number: vtime = [74.135] (wanted 38..58); frames: kept/mojo-flash-video-controls-31-wait-text_.jpg, kept/mojo-flash-video-controls-32-number_.jpg | cavekit-flash.md R8 |
| mojo | pan-long-drag | **pass** | 9 ok, 0 failed | CHECK ok 20-hit: clickAt 383,848 inside sel:#content p:nth-child(12) at 16,820 732x56 | cavekit-gpu-rendering.md R3 |
| mojo | pan-long-flick | **known** | 2 ok, 3 failed | the open defect T-567, T-567, T-656: CHECK FAIL 16-stream-stale: stale 2 (want at most 0) / CHECK FAIL 17-stream-uniform: uniform 31 (want at most 0) / CHECK FAIL 20-stream-gap-p90: gap-p90 58 (want at most 50) | cavekit-gpu-rendering.md R3 |
| mojo | pan-speeds | **known** | 5 ok, 2 failed | the open defect T-567, T-567: CHECK FAIL 19-stream-stale: stale 8 (want at most 0) / CHECK FAIL 20-stream-uniform: uniform 38 (want at most 0) | cavekit-finger-testing.md R4 |
| mojo | rotate | **pass** | 10 ok, 0 failed | CHECK ok 28-card-scroll-min: the card's scroll y 605 (at least 400); frames: kept/mojo-rotate-landscape-left_.jpg, kept/mojo-rotate-landscape-right_.jpg | cavekit-device-build.md R4 |
| mojo | screen-lock | **fail** | 2 ok, 3 failed | CHECK FAIL 20-wait-text: status never read playing within the bound / CHECK FAIL 22-text: status = [ended t=60.0 dur=60.0 decoded=900 painted=559 dropped=36 total=899], want [playing] / CHECK FAIL 34-wait-text: status never read paused within the bound; frames: kept/mojo-screen-lock-lock-button_.jpg, kept/mojo-screen-lock-locked_.jpg, kept/mojo-screen-lock-20-wait-text_.jpg, kept/mojo-screen-lock-22-text_.jpg, kept/mojo-screen-lock-ask_.jpg, kept/mojo-screen-lock-unlocked_.jpg, kept/mojo-screen-lock-34-wait-text_.jpg | cavekit-gre-widgets.md R1 |
| mojo | video-controls | **pass** | 6 ok, 0 failed | CHECK ok 18-region-equal: region 16,167-517,447: colours 2439 hash 55cdaeb7 rows 280 uniform 0 light 435-439 blue none = the sample's hash | cavekit-gre-widgets.md R1 |
| mojo | zoom-dtap-column | **pass** | 6 ok, 0 failed | CHECK ok 14-content: region 0,100-756,700: colours 426 hash e4b60fe1 rows 600 uniform 0 light 100-699 blue none; sel:#col on the screen at 18,-211-750,1982 | cavekit-input-bridging.md R5 |
| mojo | zoom-field-kept | **pass** | 6 ok, 0 failed | CHECK ok 15-zoom-max: zoom 0.6400 (at most 0.8) | cavekit-input-bridging.md R5 |

## The device at the end

```
DEVICE ok job-enyo: (130600/291924631) jihad (start) running, process 8591
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (130618/158735441) jihad-mochi (start) running, process 2361
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (130628/338301070) jihad-mojo (start) running, process 5533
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

### mojo / appmenu-find — fail

    mojo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +3 s, load done at +20 s, 4 content frames at +20 s; the GPU path, frames off the main thread (the express lane) (the job's 
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 104 landed on document y 31)
    WAIT ok 10-differs 0,30,300,180
    WAIT ok 11-still 0,30,300,180
    CHECK ok 13-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK FAIL 16-wait-log: no line ebrafind' -> 1 in the daemon log within the bound

### mojo / chrome-padlock — not run

    needs internet (run with --with internet)

### mojo / drag-and-pinch-page — pass

    mojo card on http://192.168.1.245:8077/jihad-long-static.html: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 173 landed on document y 100)
    CHECK ok 9-card-scroll-min: the card's scroll y 594 (at least 400)
    WAIT ok 11-zoom
    CHECK ok 12-zoom-min: zoom 2.6981 (at least 1.5)
    CHECK ok 13-content: region 0,150-756,600: colours 507 hash f7ae51f6 rows 450 uniform 229 light 179-599 blue none; sel:body on the screen at -652,-2372-1408,52905
    WAIT ok 15-zoom
    WAIT ok 17-zoom
    CHECK ok 18-zoom: zoom 1.0000 (want 1.0 within 0.15)

### mojo / flash-input-lock — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +1 s, load done at +10 s, 6 content frames at +10 s; the GPU path, frames off the main thread (the express
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 9-settled: the card's scroll 0 53
    CHECK ok 10-card-scroll-min: the card's scroll y 53 (at least 30)
    CHECK ok 11-number: n-move = 0 (wanted 0..0)
    WAIT ok 13-settled: the card's scroll 0 0
    CHECK ok 15-number: n-down = 1 (wanted 1..1)
    CHECK ok 16-number: n-up = 1 (wanted 1..1)
    CHECK ok 17-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 20-settled: the card's scroll 0 0
    CHECK ok 21-card-scroll: the card's scroll y 0 (want 0 within 10); the engine's 0
    CHECK ok 22-number: n-move = 5 (wanted 5..400)
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 30-settled: the card's scroll 0 98
    CHECK ok 31-card-scroll-min: the card's scroll y 98 (at least 30)

### mojo / flash-video-controls — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +1 s, load done at +9 s, 10 content fram
    WAIT ok 13-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 14-text video = [video t=7.314 dropped=59 fps=23.400936037441497]
    WAIT ok 15-content m
    CHECK ok 16-sound: sound at the output sink: peak 3928 rms 1044 frames 45056 hz 498 env 3539,3465,3928,3626,3096,2720, the speaker amp on, the media volume 23
    WAIT ok 18-text vctl = [vctl pause t=18.755]
    WAIT ok 19-still m
    CHECK ok 21-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 22-region-near: the picture against the sample paused: difference 0.1 (2 or less)
    WAIT ok 24-text vctl = [vctl resume t=18.755]
    WAIT ok 25-differs m
    CHECK ok 26-sound: sound at the output sink: peak 8514 rms 1878 frames 45056 hz 378 env 8469,2638,7925,8514,7147,4995, the speaker amp on, the media volume 23
    WAIT ok 29-text vctl = [vctl seek 40 t=46.583]
    WAIT ok 30-differs m
    CHECK FAIL 31-wait-text: video never read video t=4 within the bound
    CHECK FAIL 32-number: vtime = [74.135] (wanted 38..58)
    WAIT ok 33-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.778 dropped=554 fps=22.889842632331902]
    CHECK ok 34-number: vendtime = 86.778 (wanted 84.3..87.3)
    CHECK ok 35-plugin: plugin-container 1572: alive (state S, cpu ticks 2617 to 2627)

### mojo / pan-long-drag — pass

    mojo card on http://192.168.1.245:8077/jihad-long-static.html: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 173 landed on document y 100)
    CHECK ok 8-zoom: zoom 1.0000 (want 1.0 within 0.01)
    CHECK ok 9-url: load done uri=http://192.168.1.245:8077/jihad-long-static.html
    CHECK ok 10-content: region 0,150-768,400: colours 530 hash 3cc8b3ae rows 250 uniform 0 light 150-399 blue none; sel:#content p on the screen at 16,145-748,201, text holds [quick brown]
    CHECK ok 14-card-scroll: the card's scroll y 605 (want 650 within 100); the engine's 605
    WAIT ok 15-still header
    CHECK ok 16-region-equal: region 0,29-756,83: colours 208 hash 34266017 rows 54 uniform 33 light none blue none = the sample's hash
    CHECK ok 17-region-changed: region 0,300-756,900: colours 964 hash 27a5e9ca rows 600 uniform 217 light 300-895 blue none against the sample's hash 329b9065
    CHECK ok 18-top: the page's top measured 73 (the tap at y 203 landed on document y 780), the model says 73 (header hidden: 1)
    CHECK ok 20-hit: clickAt 383,848 inside sel:#content p:nth-child(12) at 16,820 732x56

### mojo / pan-long-flick — known

    mojo card on http://192.168.1.245:8077/jihad-long-static.html: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 173 landed on document y 100)
    CHECK ok 21-card-scroll-min: the card's scroll y 3442 (at least 300)
    STREAM fs-mojo-pan-long-flick.fbs: 208 samples (13.0/s asked 15, read median 2.21 ms max 95.69 ms, mmap stride 8, re-read 5, torn 1), 60 flips, cpu 6.0% of a core, polls 619/s | shown frames while moving: 52 gaps, median 27.0 ms, p90 58 ms, max 195 ms | shown scroll: 1401 rows over the stream (5 samples with the shift unknown); stale bands 2, uniform bands 31, still rows moved 0; the columns outside 0-756 changed in 16 samples | tracking (finger down, 19 samples): error median 10 px, max 225 px; lag median 99 ms, max 695 ms |   gesture at 1795226413921: the finger travelled 600 rows, the page showed 
    CHECK FAIL 16-stream-stale: stale 2 (want at most 0)
    CHECK FAIL 17-stream-uniform: uniform 31 (want at most 0)
    CHECK ok 19-stream-gap-median: gap-median 27.0 (at most 34)
    CHECK FAIL 20-stream-gap-p90: gap-p90 58 (want at most 50)

### mojo / pan-speeds — known

    mojo card on http://192.168.1.245:8077/jihad-long-static.html: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 173 landed on document y 100)
    CHECK ok 13-card-scroll-min: the card's scroll y 605 (at least 500)
    CHECK ok 25-card-scroll-min: the card's scroll y 4453 (at least 2500)
    STREAM fs-mojo-pan-speeds.fbs: 579 samples (14.5/s asked 15, read median 2.27 ms max 147.22 ms, mmap stride 8, re-read 26, torn 4), 340 flips, cpu 5.9% of a core, polls 652/s | shown frames while moving: 331 gaps, median 26 ms, p90 41 ms, max 295 ms | shown scroll: 2658 rows over the stream (2 samples with the shift unknown); stale bands 8, uniform bands 38, still rows moved 0; the columns outside 0-756 changed in 116 samples | tracking (finger down, 125 samples): error median -12 px, max 225 px; lag median 79 ms, max 765 ms |   gesture at 1795226494856: the finger travelled 650 rows, the page showed
    CHECK FAIL 19-stream-stale: stale 8 (want at most 0)
    CHECK FAIL 20-stream-uniform: uniform 38 (want at most 0)
    CHECK ok 21-stream-error-max: error-max 225 (at most 500)
    CHECK ok 23-stream-gap-median: gap-median 26 (at most 34)
    CHECK ok 24-stream-gap-p90: gap-p90 41 (at most 50)

### mojo / rotate — pass

    mojo card on http://192.168.1.245:8077/jihad-long-static.html: connected at +1 s, load done at +9 s, 5 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 173 landed on document y 100)
    WAIT ok 13-line: [jihad-bs] emitGeometry contentSize=1024x20488 win=1024x740 mZoom=1.3333
    WAIT ok 14-content 0,150,756,900
    WAIT ok 17-line: [jihad-bs] emitGeometry contentSize=768x20488 win=768x996 mZoom=0.7500
    WAIT ok 18-content 0,150,756,900
    WAIT ok 20-line: [jihad-bs] emitGeometry contentSize=1024x20488 win=1024x740 mZoom=1.3333
    WAIT ok 21-content 0,150,756,900
    WAIT ok 24-line: [jihad-bs] emitGeometry contentSize=768x20488 win=768x996 mZoom=0.7500
    WAIT ok 25-settled: the card's scroll 0 0
    CHECK ok 26-content: region 0,150-756,600: colours 530 hash 1b90f631 rows 450 uniform 164 light 150-593 blue none; sel:body on the screen at 0,73-764,20561
    CHECK ok 28-card-scroll-min: the card's scroll y 605 (at least 400)

### mojo / screen-lock — fail

    mojo card on http://192.168.1.245:8077/jihad-media-test.html?src=clip60av.webm&wide=1: connected at +1 s, load done at +9 s, 16 content frames at +9 s; the GPU path, frames off the main thread (the ex
    WAIT ok 9-rect v
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 93 landed on document y 25)
    WAIT ok 11-text status = [playing]
    CHECK FAIL 20-wait-text: status never read playing within the bound
    CHECK FAIL 22-text: status = [ended t=60.0 dur=60.0 decoded=900 painted=559 dropped=36 total=899], want [playing]
    CHECK FAIL 34-wait-text: status never read paused within the bound

### mojo / video-controls — pass

    mojo card on http://192.168.1.245:8077/jihad-media-test.html: connected at +1 s, load done at +8 s, 19 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 9-rect status
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 93 landed on document y 25)
    WAIT ok 12-changed sel:video
    WAIT ok 13-changed sel:video
    WAIT ok 15-still sel:video
    WAIT ok 17-still sel:video
    CHECK ok 18-region-equal: region 16,167-517,447: colours 2439 hash 55cdaeb7 rows 280 uniform 0 light 435-439 blue none = the sample's hash

### mojo / zoom-dtap-column — pass

    mojo card on http://192.168.1.245:8077/jihad-dtap.html: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 7-rect sel:#col
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 105 landed on document y 50)
    WAIT ok 10-zoom
    WAIT ok 11-settled: the card's scroll 590 277
    CHECK ok 12-zoom-min: zoom 1.8286 (at least 1.5)
    CHECK ok 13-element-at: sel:#col on the screen at 18,-211-750,1982 holds 384,420
    CHECK ok 14-content: region 0,100-756,700: colours 426 hash e4b60fe1 rows 600 uniform 0 light 100-699 blue none; sel:#col on the screen at 18,-211-750,1982

### mojo / zoom-field-kept — pass

    mojo card on http://192.168.1.245:8077/jihad-dtap.html: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 7-rect sel:#f
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 105 landed on document y 50)
    CHECK ok 9-zoom-max: zoom 0.6400 (at most 0.8)
    CHECK ok 11-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 12-settled: the card's scroll 0 420
    CHECK ok 14-above-keyboard: sel:#f on the screen at 64,591-324,621, above the keyboard
    CHECK ok 15-zoom-max: zoom 0.6400 (at most 0.8)

