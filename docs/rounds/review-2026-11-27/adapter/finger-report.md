# Finger suite report — 2026-11-27T12:56:44

Shells: enyo, mochi, mojo. Scripts: 8. 2331 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | drag-and-pinch-page | **pass** | 7 ok, 0 failed | CHECK ok 18-zoom: zoom 1.0000 (want 1.0 within 0.15) | cavekit-input-bridging.md R3 |
| enyo | flash-app-postcards | **pass** | 11 ok, 0 failed | CHECK ok 26-flash-drawn: drawn: region 269,370-499,543: colours 291 hash 00a7c14c rows 173 uniform 67 light 428-519 blue none; frames: kept/enyo-flash-app-postcards-forward_.jpg | cavekit-flash.md R7 |
| enyo | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| enyo | flash-input-lock | **pass** | 15 ok, 0 failed | CHECK ok 31-card-scroll-min: the card's scroll y 97 (at least 30) | cavekit-flash.md R5 |
| enyo | flash-input-tap | **pass** | 12 ok, 0 failed | CHECK ok 23-number: n-up = 1 (wanted 1..1) | cavekit-flash.md R5 |
| enyo | flash-sound-background | **pass** | 7 ok, 0 failed | CHECK ok 20-sound: sound at the output sink: peak 31144 rms 21985 frames 45056 hz 440 env 31134,31128,31144,31139,31133,31132, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-flash.md R9 |
| enyo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 16188: alive (state S, cpu ticks 3289 to 3415); frames: kept/enyo-flash-two-cards-second_.jpg, kept/enyo-flash-two-cards-cardview_-screen.jpg, kept/enyo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| enyo | flash-two-shells | **pass** | 19 ok, 0 failed | the other shell (mochi) up: mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen; frames: kept/enyo-flash-two-shells-cardview_-screen.jpg, kept/enyo-flash-two-shells-other_-screen.jpg | cavekit-flash.md R10 |
| mochi | drag-and-pinch-page | **pass** | 7 ok, 0 failed | CHECK ok 18-zoom: zoom 1.0000 (want 1.0 within 0.15) | cavekit-input-bridging.md R3 |
| mochi | flash-app-postcards | **pass** | 11 ok, 0 failed | CHECK ok 26-flash-drawn: drawn: region 269,366-499,539: colours 258 hash 2d7b30b1 rows 173 uniform 69 light 455-515 blue 469-514; frames: kept/mochi-flash-app-postcards-forward_.jpg | cavekit-flash.md R7 |
| mochi | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| mochi | flash-input-lock | **pass** | 15 ok, 0 failed | CHECK ok 31-card-scroll-min: the card's scroll y 97 (at least 30) | cavekit-flash.md R5 |
| mochi | flash-input-tap | **pass** | 12 ok, 0 failed | CHECK ok 23-number: n-up = 1 (wanted 1..1) | cavekit-flash.md R5 |
| mochi | flash-sound-background | **pass** | 7 ok, 0 failed | CHECK ok 20-sound: sound at the output sink: peak 31138 rms 21985 frames 45056 hz 440 env 31135,31137,31132,31138,31136,31128, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-flash.md R9 |
| mochi | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 19952: alive (state S, cpu ticks 2279 to 2406); frames: kept/mochi-flash-two-cards-second_.jpg, kept/mochi-flash-two-cards-cardview_-screen.jpg, kept/mochi-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mochi | flash-two-shells | **pass** | 19 ok, 0 failed | the other shell (mojo) up: mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-; frames: kept/mochi-flash-two-shells-cardview_-screen.jpg, kept/mochi-flash-two-shells-other_-screen.jpg | cavekit-flash.md R10 |
| mojo | drag-and-pinch-page | **pass** | 7 ok, 0 failed | CHECK ok 18-zoom: zoom 1.0000 (want 1.0 within 0.15) | cavekit-input-bridging.md R3 |
| mojo | flash-app-postcards | **pass** | 11 ok, 0 failed | CHECK ok 26-flash-drawn: drawn: region 269,361-499,534: colours 286 hash 4b24a912 rows 173 uniform 66 light 403-510 blue none; frames: kept/mojo-flash-app-postcards-forward_.jpg | cavekit-flash.md R7 |
| mojo | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| mojo | flash-input-lock | **pass** | 15 ok, 0 failed | CHECK ok 31-card-scroll-min: the card's scroll y 100 (at least 30) | cavekit-flash.md R5 |
| mojo | flash-input-tap | **pass** | 12 ok, 0 failed | CHECK ok 23-number: n-up = 1 (wanted 1..1) | cavekit-flash.md R5 |
| mojo | flash-sound-background | **pass** | 7 ok, 0 failed | CHECK ok 20-sound: sound at the output sink: peak 31138 rms 21985 frames 45056 hz 440 env 31136,31135,31137,31138,31131,31128, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-flash.md R9 |
| mojo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 23635: alive (state S, cpu ticks 2686 to 2810); frames: kept/mojo-flash-two-cards-second_.jpg, kept/mojo-flash-two-cards-cardview_-screen.jpg, kept/mojo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mojo | flash-two-shells | **pass** | 19 ok, 0 failed | the other shell (enyo) up: enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-; frames: kept/mojo-flash-two-shells-cardview_-screen.jpg, kept/mojo-flash-two-shells-other_-screen.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (142327/534501913) jihad (start) running, process 2835
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (142341/275939391) jihad-mochi (start) running, process 29449
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (142355/586548871) jihad-mojo (start) running, process 897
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
DEVICE ok overall: 2% of /tmp used
```

## Every test's lines

### enyo / drag-and-pinch-page — pass

    enyo card on http://192.168.1.245:8077/jihad-long-static.html: connected at +2 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 182 landed on document y 100)
    CHECK ok 9-card-scroll-min: the card's scroll y 628 (at least 400)
    WAIT ok 11-zoom
    CHECK ok 12-zoom-min: zoom 2.6684 (at least 1.5)
    CHECK ok 13-content: region 0,150-756,600: colours 793 hash 8ae6460d rows 450 uniform 200 light 150-599 blue none; sel:body on the screen at -643,-2288-1396,52383
    WAIT ok 15-zoom
    WAIT ok 17-zoom
    CHECK ok 18-zoom: zoom 1.0000 (want 1.0 within 0.15)

### enyo / flash-app-postcards — pass

    enyo card on http://192.168.1.245:8097/title/postcard-viewer: connected at +2 s, load done at +8 s, 19 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 13-flash-drawn: drawn: region 269,370-499,543: colours 268 hash a908ecd4 rows 173 uniform 67 light 428-519 blue none
    CHECK ok 14-flash-drawn: reported not drawn, as it should be: region 96,140-672,293: colours 1 hash 65667185 rows 153 uniform 153 light none blue none
    WAIT ok 17-differs m
    WAIT ok 18-still m
    CHECK ok 20-flash-drawn: drawn: region 96,140-672,293: colours 30 hash 5061d4a9 rows 153 uniform 59 light 217-225 blue none
    WAIT ok 23-differs m
    WAIT ok 24-still m
    CHECK ok 25-flash-drawn: reported not drawn, as it should be: region 96,140-672,293: colours 1 hash 65667185 rows 153 uniform 153 light none blue none
    CHECK ok 26-flash-drawn: drawn: region 269,370-499,543: colours 291 hash 00a7c14c rows 173 uniform 67 light 428-519 blue none

### enyo / flash-background-card — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +7 s, 7 content frames at +7
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,123-440,421: 3.0 s, flips 72 (24.0/s), changes 72 (24.0/s), reads 73, distinct 73, spacing median 39 p90 55 max 172 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,123-440,421: 2.0 s, flips 41 (20.5/s), changes 41 (20.5/s), reads 43, distinct 42, spacing median 38 p90 108 max 256 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### enyo / flash-input-lock — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +2 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express l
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
    CHECK ok 22-number: n-move = 11 (wanted 5..400)
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 30-settled: the card's scroll 0 97
    CHECK ok 31-card-scroll-min: the card's scroll y 97 (at least 30)

### enyo / flash-input-tap — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (t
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

### enyo / flash-sound-background — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +8 s, 25 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect sel:embed
    CHECK ok 13-audio: the movie's audio: open running audible
    CHECK ok 14-sound: sound at the output sink: peak 31137 rms 21985 frames 45056 hz 440 env 31133,31135,31134,31134,31135,31137, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-sound: sound at the output sink: peak 31141 rms 21985 frames 45056 hz 440 env 31132,31141,31136,31136,31138,31132, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-sound: sound at the output sink: peak 31144 rms 21985 frames 45056 hz 440 env 31134,31128,31144,31139,31133,31132, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### enyo / flash-two-cards — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 12 content frames at +
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,123-440,421: 3.0 s, flips 73 (24.3/s), changes 73 (24.3/s), reads 75, distinct 74, spacing median 39 p90 67 max 212 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 16188:S (at most 1)
    CHECK ok 23-flash-rate: content 40,123-440,421: 3.0 s, flips 44 (14.7/s), changes 42 (14.0/s), reads 45, distinct 43, spacing median 52 p90 116 max 138 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,123-440,421: 3.0 s, flips 50 (16.7/s), changes 50 (16.7/s), reads 51, distinct 51, spacing median 54 p90 100 max 131 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 16188:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,123-440,421: 3.0 s, flips 49 (16.3/s), changes 47 (15.7/s), reads 50, distinct 48, spacing median 52 p90 100 max 118 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 16188:S (at most 1)
    CHECK ok 52-plugin: plugin-container 16188: alive (state S, cpu ticks 3289 to 3415)

### enyo / flash-two-shells — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +10 s, 6 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,123-440,421: 3.0 s, flips 61 (20.3/s), changes 61 (20.3/s), reads 63, distinct 62, spacing median 36 p90 102 max 206 ms (wanted 5..100/s)
    WAIT ok 17-text down = [down 101 100]
    CHECK ok 18-plugins: plugin-containers: 22255:R (at most 1)
    CHECK ok 20-plugins: plugin-containers: 20965:S (at most 1)
    WAIT ok 23-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 30-rect sel:embed
    WAIT ok 31-changed m
    CHECK ok 33-flash-rate: content 40,119-440,417: 3.0 s, flips 66 (22.0/s), changes 66 (22.0/s), reads 68, distinct 67, spacing median 40 p90 66 max 209 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 20965:S (at most 1)
    WAIT ok 39-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 45-rect sel:embed
    WAIT ok 46-changed m
    CHECK ok 47-flash-rate: content 40,123-440,421: 3.0 s, flips 68 (22.7/s), changes 68 (22.7/s), reads 69, distinct 69, spacing median 38 p90 72 max 134 ms (wanted 5..100/s)
    WAIT ok 49-text down = [down 201 150]
    CHECK ok 50-plugins: plugin-containers: 22255:S (at most 1)
    CHECK ok 52-plugins: plugin-containers: 20965:S (at most 1)

### mochi / drag-and-pinch-page — pass

    mochi card on http://192.168.1.245:8077/jihad-long-static.html: connected at +1 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's J
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 178 landed on document y 100)
    CHECK ok 9-card-scroll-min: the card's scroll y 650 (at least 400)
    WAIT ok 11-zoom
    CHECK ok 12-zoom-min: zoom 2.6394 (at least 1.5)
    CHECK ok 13-content: region 0,150-756,600: colours 709 hash 737df52d rows 450 uniform 190 light 170-599 blue none; sel:body on the screen at -631,-2326-1386,51750
    WAIT ok 15-zoom
    WAIT ok 17-zoom
    CHECK ok 18-zoom: zoom 1.0000 (want 1.0 within 0.15)

### mochi / flash-app-postcards — pass

    mochi card on http://192.168.1.245:8097/title/postcard-viewer: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 13-flash-drawn: drawn: region 269,366-499,539: colours 240 hash 68a2ad35 rows 173 uniform 69 light 455-515 blue 469-514
    CHECK ok 14-flash-drawn: reported not drawn, as it should be: region 96,136-672,289: colours 1 hash 65667185 rows 153 uniform 153 light none blue none
    WAIT ok 17-differs m
    WAIT ok 18-still m
    CHECK ok 20-flash-drawn: drawn: region 96,136-672,289: colours 29 hash 4980713e rows 153 uniform 57 light 213-221 blue none
    WAIT ok 23-differs m
    WAIT ok 24-still m
    CHECK ok 25-flash-drawn: reported not drawn, as it should be: region 96,136-672,289: colours 1 hash 65667185 rows 153 uniform 153 light none blue none
    CHECK ok 26-flash-drawn: drawn: region 269,366-499,539: colours 258 hash 2d7b30b1 rows 173 uniform 69 light 455-515 blue 469-514

### mochi / flash-background-card — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s, 6 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,119-440,417: 3.0 s, flips 64 (21.3/s), changes 64 (21.3/s), reads 65, distinct 65, spacing median 41 p90 84 max 156 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,119-440,417: 2.0 s, flips 42 (21.0/s), changes 42 (21.0/s), reads 43, distinct 43, spacing median 39 p90 57 max 180 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### mochi / flash-input-lock — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +2 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express 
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
    CHECK ok 22-number: n-move = 7 (wanted 5..400)
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 30-settled: the card's scroll 0 97
    CHECK ok 31-card-scroll-min: the card's scroll y 97 (at least 30)

### mochi / flash-input-tap — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (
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

### mochi / flash-sound-background — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect sel:embed
    CHECK ok 13-audio: the movie's audio: open running audible
    CHECK ok 14-sound: sound at the output sink: peak 31141 rms 21987 frames 45056 hz 440 env 31141,31139,31136,31138,31133,31123, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-sound: sound at the output sink: peak 31138 rms 21983 frames 45056 hz 440 env 31137,31132,31138,31136,31130,31137, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-sound: sound at the output sink: peak 31138 rms 21985 frames 45056 hz 440 env 31135,31137,31132,31138,31136,31128, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mochi / flash-two-cards — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 7 content frames at +
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,119-440,417: 3.0 s, flips 68 (22.7/s), changes 67 (22.3/s), reads 69, distinct 66, spacing median 40 p90 78 max 115 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 19952:S (at most 1)
    CHECK ok 23-flash-rate: content 40,119-440,417: 3.0 s, flips 35 (11.7/s), changes 33 (11.0/s), reads 37, distinct 34, spacing median 67 p90 161 max 269 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,119-440,417: 3.0 s, flips 45 (15.0/s), changes 44 (14.7/s), reads 47, distinct 45, spacing median 49 p90 106 max 288 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 19952:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,119-440,417: 3.0 s, flips 46 (15.3/s), changes 45 (15.0/s), reads 48, distinct 46, spacing median 52 p90 103 max 231 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 19952:S (at most 1)
    CHECK ok 52-plugin: plugin-container 19952: alive (state S, cpu ticks 2279 to 2406)

### mochi / flash-two-shells — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 8 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,119-440,417: 3.0 s, flips 63 (21.0/s), changes 63 (21.0/s), reads 65, distinct 64, spacing median 39 p90 63 max 236 ms (wanted 5..100/s)
    WAIT ok 17-text down = [down 101 100]
    CHECK ok 18-plugins: plugin-containers: 25914:S (at most 1)
    CHECK ok 20-plugins: plugin-containers: 24553:S (at most 1)
    WAIT ok 23-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 30-rect sel:embed
    WAIT ok 31-changed m
    CHECK ok 33-flash-rate: content 40,114-440,412: 3.0 s, flips 53 (17.7/s), changes 53 (17.7/s), reads 55, distinct 54, spacing median 44 p90 107 max 238 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 24553:S (at most 1)
    WAIT ok 39-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 45-rect sel:embed
    WAIT ok 46-changed m
    CHECK ok 47-flash-rate: content 40,119-440,417: 3.0 s, flips 65 (21.7/s), changes 64 (21.3/s), reads 66, distinct 65, spacing median 39 p90 62 max 130 ms (wanted 5..100/s)
    WAIT ok 49-text down = [down 201 150]
    CHECK ok 50-plugins: plugin-containers: 25914:S (at most 1)
    CHECK ok 52-plugins: plugin-containers: 24553:S (at most 1)

### mojo / drag-and-pinch-page — pass

    mojo card on http://192.168.1.245:8077/jihad-long-static.html: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 173 landed on document y 100)
    CHECK ok 9-card-scroll-min: the card's scroll y 594 (at least 400)
    WAIT ok 11-zoom
    CHECK ok 12-zoom-min: zoom 2.6600 (at least 1.5)
    CHECK ok 13-content: region 0,150-756,600: colours 535 hash 3496e361 rows 450 uniform 226 light 177-599 blue none; sel:body on the screen at -638,-2334-1394,52164
    WAIT ok 15-zoom
    WAIT ok 17-zoom
    CHECK ok 18-zoom: zoom 1.0000 (want 1.0 within 0.15)

### mojo / flash-app-postcards — pass

    mojo card on http://192.168.1.245:8097/title/postcard-viewer: connected at +1 s, load done at +7 s, 11 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 13-flash-drawn: drawn: region 269,361-499,534: colours 256 hash 39741c08 rows 173 uniform 66 light 403-510 blue none
    CHECK ok 14-flash-drawn: reported not drawn, as it should be: region 96,131-672,284: colours 1 hash 65667185 rows 153 uniform 153 light none blue none
    WAIT ok 17-differs m
    WAIT ok 18-still m
    CHECK ok 20-flash-drawn: drawn: region 96,131-672,284: colours 54 hash b8228fe1 rows 153 uniform 47 light 208-217 blue none
    WAIT ok 23-differs m
    WAIT ok 24-still m
    CHECK ok 25-flash-drawn: reported not drawn, as it should be: region 96,131-672,284: colours 1 hash 65667185 rows 153 uniform 153 light none blue none
    CHECK ok 26-flash-drawn: drawn: region 269,361-499,534: colours 286 hash 4b24a912 rows 173 uniform 66 light 403-510 blue none

### mojo / flash-background-card — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +7 s, 5 content frames at +7
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,114-440,412: 3.0 s, flips 61 (20.3/s), changes 60 (20.0/s), reads 63, distinct 61, spacing median 39 p90 91 max 249 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,114-440,412: 2.0 s, flips 44 (22.0/s), changes 44 (22.0/s), reads 46, distinct 45, spacing median 40 p90 62 max 231 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### mojo / flash-input-lock — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express l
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
    CHECK ok 22-number: n-move = 9 (wanted 5..400)
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 30-settled: the card's scroll 0 100
    CHECK ok 31-card-scroll-min: the card's scroll y 100 (at least 30)

### mojo / flash-input-tap — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +1 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (t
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

### mojo / flash-sound-background — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +7 s, 15 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect sel:embed
    CHECK ok 13-audio: the movie's audio: open running audible
    CHECK ok 14-sound: sound at the output sink: peak 31139 rms 21984 frames 45056 hz 440 env 31135,31139,31130,31134,31137,31133, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-sound: sound at the output sink: peak 31136 rms 21986 frames 45056 hz 440 env 31136,31133,31133,31136,31134,31136, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-sound: sound at the output sink: peak 31138 rms 21985 frames 45056 hz 440 env 31136,31135,31137,31138,31131,31128, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mojo / flash-two-cards — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s, 8 content frames at +8
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,114-440,412: 3.0 s, flips 37 (12.3/s), changes 36 (12.0/s), reads 44, distinct 37, spacing median 40 p90 80 max 126 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 23635:S (at most 1)
    CHECK ok 23-flash-rate: content 40,114-440,412: 3.0 s, flips 43 (14.3/s), changes 41 (13.7/s), reads 45, distinct 42, spacing median 58 p90 105 max 142 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,114-440,412: 3.0 s, flips 47 (15.7/s), changes 46 (15.3/s), reads 49, distinct 47, spacing median 48 p90 124 max 243 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 23635:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,114-440,412: 3.0 s, flips 47 (15.7/s), changes 46 (15.3/s), reads 49, distinct 47, spacing median 51 p90 110 max 248 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 23635:S (at most 1)
    CHECK ok 52-plugin: plugin-container 23635: alive (state S, cpu ticks 2686 to 2810)

### mojo / flash-two-shells — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 8 content frames at +9
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,114-440,412: 3.0 s, flips 67 (22.3/s), changes 67 (22.3/s), reads 68, distinct 68, spacing median 40 p90 63 max 156 ms (wanted 5..100/s)
    WAIT ok 17-text down = [down 101 100]
    CHECK ok 18-plugins: plugin-containers: 29570:S (at most 1)
    CHECK ok 20-plugins: plugin-containers: 28249:S (at most 1)
    WAIT ok 23-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 30-rect sel:embed
    WAIT ok 31-changed m
    CHECK ok 33-flash-rate: content 40,123-440,421: 3.0 s, flips 65 (21.7/s), changes 65 (21.7/s), reads 66, distinct 66, spacing median 40 p90 74 max 148 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 28249:S (at most 1)
    WAIT ok 39-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 45-rect sel:embed
    WAIT ok 46-changed m
    CHECK ok 47-flash-rate: content 40,114-440,412: 3.0 s, flips 54 (18.0/s), changes 54 (18.0/s), reads 58, distinct 55, spacing median 39 p90 64 max 411 ms (wanted 5..100/s)
    WAIT ok 49-text down = [down 201 150]
    CHECK ok 50-plugins: plugin-containers: 29570:S (at most 1)
    CHECK ok 52-plugins: plugin-containers: 28249:S (at most 1)

