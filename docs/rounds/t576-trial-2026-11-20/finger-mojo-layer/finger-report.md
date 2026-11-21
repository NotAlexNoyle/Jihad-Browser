# Finger suite report — 2026-11-20T20:10:13

First run 2026-11-20T19:53:43; runs marked (rerun) were run again by `--merge`, and the device-check below is the last run's.

Shells: mojo. Scripts: 1. 1184 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | drag-and-pinch-page | **pass** | 7 ok, 0 failed | CHECK ok 18-zoom: zoom 1.0000 (want 1.0 within 0.15) | cavekit-input-bridging.md R3 |
| mojo | flash-video-controls (rerun) | **fail** | 16 ok, 2 failed | CHECK FAIL 31-wait-text: video never read video t=4 within the bound / CHECK FAIL 32-number: vtime = [80.457] (wanted 38..58); frames: kept/mojo-flash-video-controls-31-wait-text_.jpg, kept/mojo-flash-video-controls-32-number_.jpg | cavekit-flash.md R8 |
| mojo | pan-long-drag | **pass** | 9 ok, 0 failed | CHECK ok 20-hit: clickAt 383,848 inside sel:#content p:nth-child(12) at 16,820 732x56 | cavekit-gpu-rendering.md R3 |
| mojo | pan-long-flick | **known** | 1 ok, 4 failed | the open defect T-567, T-567, T-656, T-656: CHECK FAIL 16-stream-stale: stale 1 (want at most 0) / CHECK FAIL 17-stream-uniform: uniform 24 (want at most 0) / CHECK FAIL 19-stream-gap-median: fewer than 40 gaps between shown frames: no reading / CHECK FAIL 20-stream-gap-p90: fewer than 40 gaps betwe | cavekit-gpu-rendering.md R3 |
| mojo | pan-speeds | **known** | 5 ok, 2 failed | the open defect T-567, T-567: CHECK FAIL 19-stream-stale: stale 12 (want at most 0) / CHECK FAIL 20-stream-uniform: uniform 16 (want at most 0) | cavekit-finger-testing.md R4 |
| mojo | rotate | **pass** | 10 ok, 0 failed | CHECK ok 28-card-scroll-min: the card's scroll y 605 (at least 400); frames: kept/mojo-rotate-landscape-left_.jpg, kept/mojo-rotate-landscape-right_.jpg | cavekit-device-build.md R4 |
| mojo | video-controls | **pass** | 6 ok, 0 failed | CHECK ok 18-region-equal: region 16,167-517,447: colours 2439 hash 55cdaeb7 rows 280 uniform 0 light 435-439 blue none = the sample's hash | cavekit-gre-widgets.md R1 |
| mojo | zoom-dtap-column | **pass** | 6 ok, 0 failed | CHECK ok 14-content: region 0,100-756,700: colours 426 hash e4b60fe1 rows 600 uniform 0 light 100-699 blue none; sel:#col on the screen at 18,-211-750,1982 | cavekit-input-bridging.md R5 |
| mojo | zoom-field-kept | **pass** | 6 ok, 0 failed | CHECK ok 15-zoom-max: zoom 0.6400 (at most 0.8) | cavekit-input-bridging.md R5 |
| mojo | zoom-new-page | **not run** | 0 ok, 0 failed | needs internet (run with --with internet) | cavekit-input-bridging.md R3 |

## The device at the end

```
DEVICE ok job-enyo: (127111/885011677) jihad (start) running, process 31081
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (127128/729286784) jihad-mochi (start) running, process 2361
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (127137/760537153) jihad-mojo (start) running, process 24673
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

### mojo / drag-and-pinch-page — pass

    mojo card on http://192.168.1.245:8077/jihad-long-static.html: connected at +1 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 173 landed on document y 100)
    CHECK ok 9-card-scroll-min: the card's scroll y 594 (at least 400)
    WAIT ok 11-zoom
    CHECK ok 12-zoom-min: zoom 2.6394 (at least 1.5)
    CHECK ok 13-content: region 0,150-756,600: colours 453 hash a1cb7768 rows 450 uniform 225 light 176-599 blue none; sel:body on the screen at -630,-2310-1386,51766
    WAIT ok 15-zoom
    WAIT ok 17-zoom
    CHECK ok 18-zoom: zoom 1.0000 (want 1.0 within 0.15)

### mojo / flash-video-controls — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +1 s, load done at +10 s, 7 content fram
    WAIT ok 13-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 14-text video = [video t=8.986 dropped=95 fps=23.80952380952381]
    WAIT ok 15-content m
    CHECK ok 16-sound: sound at the output sink: peak 2089 rms 564 frames 45056 hz 472 env 1815,2060,1956,2089,1792,1508, the speaker amp on, the media volume 23
    WAIT ok 18-text vctl = [vctl pause t=22.935]
    WAIT ok 19-still m
    CHECK ok 21-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 22-region-near: the picture against the sample paused: difference 0.2 (2 or less)
    WAIT ok 24-text vctl = [vctl resume t=22.935]
    WAIT ok 25-differs m
    CHECK ok 26-sound: sound at the output sink: peak 9002 rms 1984 frames 45056 hz 760 env 9002,7646,8340,7142,7610,4060, the speaker amp on, the media volume 23
    WAIT ok 29-text vctl = [vctl seek 40 t=56.711]
    WAIT ok 30-differs m
    CHECK FAIL 31-wait-text: video never read video t=4 within the bound
    CHECK FAIL 32-number: vtime = [80.457] (wanted 38..58)
    WAIT ok 33-text vend = [vend NetStream.Play.Stop t=86.833 after video t=85.655 dropped=636 fps=4.767959313413859]
    CHECK ok 34-number: vendtime = 85.655 (wanted 84.3..87.3)
    CHECK ok 35-plugin: plugin-container 20502: alive (state S, cpu ticks 2912 to 2922)

### mojo / pan-long-drag — pass

    mojo card on http://192.168.1.245:8077/jihad-long-static.html: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 173 landed on document y 100)
    CHECK ok 8-zoom: zoom 1.0000 (want 1.0 within 0.01)
    CHECK ok 9-url: load done uri=http://192.168.1.245:8077/jihad-long-static.html
    CHECK ok 10-content: region 0,150-768,400: colours 530 hash 3cc8b3ae rows 250 uniform 0 light 150-399 blue none; sel:#content p on the screen at 16,145-748,201, text holds [quick brown]
    CHECK ok 14-card-scroll: the card's scroll y 583 (want 650 within 100); the engine's 583
    WAIT ok 15-still header
    CHECK ok 16-region-equal: region 0,29-756,83: colours 208 hash 34266017 rows 54 uniform 33 light none blue none = the sample's hash
    CHECK ok 17-region-changed: region 0,300-756,900: colours 965 hash f9a214a1 rows 600 uniform 212 light 300-899 blue none against the sample's hash 329b9065
    CHECK ok 18-top: the page's top measured 73 (the tap at y 225 landed on document y 780), the model says 73 (header hidden: 1)
    CHECK ok 20-hit: clickAt 383,848 inside sel:#content p:nth-child(12) at 16,820 732x56

### mojo / pan-long-flick — known

    mojo card on http://192.168.1.245:8077/jihad-long-static.html: connected at +1 s, load done at +9 s, 5 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 173 landed on document y 100)
    CHECK ok 21-card-scroll-min: the card's scroll y 3350 (at least 300)
    STREAM fs-mojo-pan-long-flick.fbs: 212 samples (13.2/s asked 15, read median 2.16 ms max 69.01 ms, mmap stride 8, re-read 2, torn 0), 43 flips, cpu 5.6% of a core, polls 650/s | shown frames while moving: 35 gaps, median 40 ms, p90 73 ms, max 220 ms | shown scroll: 1179 rows over the stream (3 samples with the shift unknown); stale bands 1, uniform bands 24, still rows moved 0; the columns outside 0-756 changed in 15 samples | tracking (finger down, 8 samples): error median -112.5 px, max 450 px; lag median 70.0 ms, max 170 ms |   gesture at 1795222811005: the finger travelled 600 rows, the page show
    CHECK FAIL 16-stream-stale: stale 1 (want at most 0)
    CHECK FAIL 17-stream-uniform: uniform 24 (want at most 0)
    CHECK FAIL 19-stream-gap-median: fewer than 40 gaps between shown frames: no reading
    CHECK FAIL 20-stream-gap-p90: fewer than 40 gaps between shown frames: no reading

### mojo / pan-speeds — known

    mojo card on http://192.168.1.245:8077/jihad-long-static.html: connected at +1 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 173 landed on document y 100)
    CHECK ok 13-card-scroll-min: the card's scroll y 601 (at least 500)
    CHECK ok 25-card-scroll-min: the card's scroll y 4560 (at least 2500)
    STREAM fs-mojo-pan-speeds.fbs: 586 samples (14.6/s asked 15, read median 2.22 ms max 262.18 ms, mmap stride 8, re-read 28, torn 7), 353 flips, cpu 5.8% of a core, polls 644/s | shown frames while moving: 345 gaps, median 27 ms, p90 49 ms, max 263 ms | shown scroll: 2686 rows over the stream (6 samples with the shift unknown); stale bands 12, uniform bands 16, still rows moved 0; the columns outside 0-756 changed in 109 samples | tracking (finger down, 124 samples): error median -12.0 px, max 313 px; lag median 80.5 ms, max 801 ms |   gesture at 1795222894185: the finger travelled 650 rows, the page s
    CHECK FAIL 19-stream-stale: stale 12 (want at most 0)
    CHECK FAIL 20-stream-uniform: uniform 16 (want at most 0)
    CHECK ok 21-stream-error-max: error-max 313 (at most 500)
    CHECK ok 23-stream-gap-median: gap-median 27 (at most 34)
    CHECK ok 24-stream-gap-p90: gap-p90 49 (at most 50)

### mojo / rotate — pass

    mojo card on http://192.168.1.245:8077/jihad-long-static.html: connected at +1 s, load done at +8 s, 3 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 173 landed on document y 100)
    WAIT ok 13-line: [jihad-bs] emitGeometry contentSize=1024x20488 win=1024x740 mZoom=1.0000
    WAIT ok 14-content 0,150,756,900
    WAIT ok 17-line: [jihad-bs] emitGeometry contentSize=768x20488 win=768x996 mZoom=0.7500
    WAIT ok 18-content 0,150,756,900
    WAIT ok 20-line: [jihad-bs] emitGeometry contentSize=1024x20488 win=1024x740 mZoom=1.3333
    WAIT ok 21-content 0,150,756,900
    WAIT ok 24-line: [jihad-bs] emitGeometry contentSize=768x20488 win=768x996 mZoom=0.7500
    WAIT ok 25-settled: the card's scroll 0 0
    CHECK ok 26-content: region 0,150-756,600: colours 530 hash 1b90f631 rows 450 uniform 164 light 150-593 blue none; sel:body on the screen at 0,73-764,20561
    CHECK ok 28-card-scroll-min: the card's scroll y 605 (at least 400)

### mojo / video-controls — pass

    mojo card on http://192.168.1.245:8077/jihad-media-test.html: connected at +1 s, load done at +9 s, 17 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 9-rect status
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 93 landed on document y 25)
    WAIT ok 12-changed sel:video
    WAIT ok 13-changed sel:video
    WAIT ok 15-still sel:video
    WAIT ok 17-still sel:video
    CHECK ok 18-region-equal: region 16,167-517,447: colours 2439 hash 55cdaeb7 rows 280 uniform 0 light 435-439 blue none = the sample's hash

### mojo / zoom-dtap-column — pass

    mojo card on http://192.168.1.245:8077/jihad-dtap.html: connected at +1 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 7-rect sel:#col
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 105 landed on document y 50)
    WAIT ok 10-zoom
    WAIT ok 11-settled: the card's scroll 590 277
    CHECK ok 12-zoom-min: zoom 1.8286 (at least 1.5)
    CHECK ok 13-element-at: sel:#col on the screen at 18,-211-750,1982 holds 384,420
    CHECK ok 14-content: region 0,100-756,700: colours 426 hash e4b60fe1 rows 600 uniform 0 light 100-699 blue none; sel:#col on the screen at 18,-211-750,1982

### mojo / zoom-field-kept — pass

    mojo card on http://192.168.1.245:8077/jihad-dtap.html: connected at +1 s, load done at +7 s, 3 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 7-rect sel:#f
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 105 landed on document y 50)
    CHECK ok 9-zoom-max: zoom 0.6400 (at most 0.8)
    CHECK ok 11-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 12-settled: the card's scroll 0 420
    CHECK ok 14-above-keyboard: sel:#f on the screen at 64,591-324,621, above the keyboard
    CHECK ok 15-zoom-max: zoom 0.6400 (at most 0.8)

### mojo / zoom-new-page — not run

    needs internet (run with --with internet)

