# Finger suite report — 2026-11-22T22:44:16

Shells: enyo, mochi, mojo. Scripts: 15. 3757 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | find-ctrl-f | **pass** | 9 ok, 0 failed | kernel keyboard: up; frames: kept/enyo-find-ctrl-f-ctrl-f_.jpg, kept/enyo-find-ctrl-f-ctrl-f-page_.jpg | cavekit-find-on-page.md R1 |
| enyo | find-field-many | **fail** | 9 ok, 3 failed | CHECK FAIL 33-probe-has: the probe's answer [sel5/] lacks [sel0/dark] / CHECK FAIL 41-wait-line: no line find-result: {'index':0, within the bound / CHECK FAIL 43-probe-has: the probe's answer [sel5/p1] lacks [sel0/end]; frames: kept/enyo-find-field-many-33-probe-has_.jpg, kept/enyo-find-field-many-41-wait-line_.jpg, kept/enyo-find-field-many-43-probe-has_.jpg | cavekit-find-on-page.md R2, R3, R4 |
| enyo | find-field-then-frame | **pass** | 10 ok, 0 failed | WAIT ok 35-line: [jihad-bs] notify: find-result: {"index":1,"total":7,"more":false,"wrapped":true} (pushed) | cavekit-find-on-page.md R2, R4 |
| enyo | find-field-two | **pass** | 24 ok, 0 failed | CHECK ok 68-probe-has: the probe's answer holds [sel0/zebra]; frames: kept/enyo-find-field-two-second-in-field_.jpg | cavekit-find-on-page.md R2, R3, R4 |
| enyo | find-hold-menu | **pass** | 8 ok, 0 failed | CHECK ok 23-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused) | cavekit-find-on-page.md R1 |
| enyo | find-navigate | **pass** | 9 ok, 0 failed | CHECK ok 24-url: load done uri=http://192.168.1.245:8077/jihad-card-events.html; frames: kept/enyo-find-navigate-new-page_.jpg | cavekit-find-on-page.md R5 |
| enyo | find-none | **pass** | 6 ok, 0 failed | WAIT ok 23-line: [jihad-bs] js-console (no source):0:0 page: find: cleared; frames: kept/enyo-find-none-no-matches_.jpg | cavekit-find-on-page.md R4 |
| enyo | find-own-pages | **pass** | 15 ok, 0 failed | WAIT ok 38-line: [jihad-bs] js-console (no source):0:0 page: find: cleared; frames: kept/enyo-find-own-pages-own-page_.jpg | cavekit-find-on-page.md R1 |
| enyo | find-reopen | **pass** | 22 ok, 0 failed | WAIT ok 61-line: [jihad-bs] js-console (no source):0:0 page: find: cleared; frames: kept/enyo-find-reopen-dark-band_.jpg, kept/enyo-find-reopen-reopened_.jpg | cavekit-find-on-page.md R2, R5 |
| enyo | find-steps | **pass** | 19 ok, 0 failed | CHECK ok 57-probe-lacks: the probe's answer lacks [/y=0/]; frames: kept/enyo-find-steps-went-round-back_.jpg, kept/enyo-find-steps-after-done_.jpg | cavekit-find-on-page.md R1, R2, R3, R4, R5 |
| enyo | find-text | **pass** | 11 ok, 0 failed | WAIT ok 32-line: [jihad-bs] notify: find-result: {"index":7,"total":7,"more":false,"wrapped":false} (pushed) | cavekit-find-on-page.md R2, R4 |
| enyo | flash-input-drag-page | **pass** | 10 ok, 0 failed | CHECK ok 32-plugin: plugin-container 24396: alive (state S, cpu ticks 193 to 200) | cavekit-flash.md R5 |
| enyo | flash-input-lock | **fail** | 14 ok, 1 failed | CHECK FAIL 31-card-scroll-min: the card's scroll y 25 (want at least 30); frames: kept/enyo-flash-input-lock-31-card-scroll-min_.jpg | cavekit-flash.md R5 |
| enyo | flash-video-h264-360 | **pass** | 14 ok, 0 failed | CHECK ok 27-plugin: plugin-container 32691: alive (state S, cpu ticks 1438 to 1449) | cavekit-flash.md R8 |
| enyo | flash-video-spark-360 | **pass** | 13 ok, 0 failed | CHECK ok 26-plugin: plugin-container 4155: alive (state S, cpu ticks 717 to 727) | cavekit-flash.md R8 |
| mochi | find-ctrl-f | **pass** | 9 ok, 0 failed | kernel keyboard: up; frames: kept/mochi-find-ctrl-f-ctrl-f_.jpg, kept/mochi-find-ctrl-f-ctrl-f-page_.jpg | cavekit-find-on-page.md R1 |
| mochi | find-field-many | **fail** | 9 ok, 3 failed | CHECK FAIL 33-probe-has: the probe's answer [sel5/] lacks [sel0/dark] / CHECK FAIL 41-wait-line: no line find-result: {'index':0, within the bound / CHECK FAIL 43-probe-has: the probe's answer [sel5/p1] lacks [sel0/end]; frames: kept/mochi-find-field-many-33-probe-has_.jpg, kept/mochi-find-field-many-41-wait-line_.jpg, kept/mochi-find-field-many-43-probe-has_.jpg | cavekit-find-on-page.md R2, R3, R4 |
| mochi | find-field-then-frame | **pass** | 10 ok, 0 failed | WAIT ok 35-line: [jihad-bs] notify: find-result: {"index":1,"total":7,"more":false,"wrapped":true} (pushed) | cavekit-find-on-page.md R2, R4 |
| mochi | find-field-two | **pass** | 24 ok, 0 failed | CHECK ok 68-probe-has: the probe's answer holds [sel0/zebra]; frames: kept/mochi-find-field-two-second-in-field_.jpg | cavekit-find-on-page.md R2, R3, R4 |
| mochi | find-hold-menu | **pass** | 8 ok, 0 failed | CHECK ok 23-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused) | cavekit-find-on-page.md R1 |
| mochi | find-navigate | **pass** | 9 ok, 0 failed | CHECK ok 24-url: load done uri=http://192.168.1.245:8077/jihad-card-events.html; frames: kept/mochi-find-navigate-new-page_.jpg | cavekit-find-on-page.md R5 |
| mochi | find-none | **pass** | 6 ok, 0 failed | WAIT ok 23-line: [jihad-bs] js-console (no source):0:0 page: find: cleared; frames: kept/mochi-find-none-no-matches_.jpg | cavekit-find-on-page.md R4 |
| mochi | find-own-pages | **pass** | 15 ok, 0 failed | WAIT ok 38-line: [jihad-bs] js-console (no source):0:0 page: find: cleared; frames: kept/mochi-find-own-pages-own-page_.jpg | cavekit-find-on-page.md R1 |
| mochi | find-reopen | **pass** | 22 ok, 0 failed | WAIT ok 61-line: [jihad-bs] js-console (no source):0:0 page: find: cleared; frames: kept/mochi-find-reopen-dark-band_.jpg, kept/mochi-find-reopen-reopened_.jpg | cavekit-find-on-page.md R2, R5 |
| mochi | find-steps | **pass** | 19 ok, 0 failed | CHECK ok 57-probe-lacks: the probe's answer lacks [/y=0/]; frames: kept/mochi-find-steps-went-round-back_.jpg, kept/mochi-find-steps-after-done_.jpg | cavekit-find-on-page.md R1, R2, R3, R4, R5 |
| mochi | find-text | **pass** | 11 ok, 0 failed | WAIT ok 32-line: [jihad-bs] notify: find-result: {"index":7,"total":7,"more":false,"wrapped":false} (pushed) | cavekit-find-on-page.md R2, R4 |
| mochi | flash-input-drag-page | **pass** | 10 ok, 0 failed | CHECK ok 32-plugin: plugin-container 17297: alive (state S, cpu ticks 174 to 181) | cavekit-flash.md R5 |
| mochi | flash-input-lock | **pass** | 15 ok, 0 failed | CHECK ok 31-card-scroll-min: the card's scroll y 97 (at least 30) | cavekit-flash.md R5 |
| mochi | flash-video-h264-360 | **pass** | 14 ok, 0 failed | CHECK ok 27-plugin: plugin-container 25075: alive (state S, cpu ticks 1485 to 1496) | cavekit-flash.md R8 |
| mochi | flash-video-spark-360 | **pass** | 13 ok, 0 failed | CHECK ok 26-plugin: plugin-container 28843: alive (state S, cpu ticks 735 to 747) | cavekit-flash.md R8 |
| mojo | find-ctrl-f | **pass** | 9 ok, 0 failed | kernel keyboard: up; frames: kept/mojo-find-ctrl-f-ctrl-f_.jpg, kept/mojo-find-ctrl-f-ctrl-f-page_.jpg | cavekit-find-on-page.md R1 |
| mojo | find-field-many | **fail** | 9 ok, 3 failed | CHECK FAIL 33-probe-has: the probe's answer [sel5/] lacks [sel0/dark] / CHECK FAIL 41-wait-line: no line find-result: {'index':0, within the bound / CHECK FAIL 43-probe-has: the probe's answer [sel5/p1] lacks [sel0/end]; frames: kept/mojo-find-field-many-33-probe-has_.jpg, kept/mojo-find-field-many-41-wait-line_.jpg, kept/mojo-find-field-many-43-probe-has_.jpg | cavekit-find-on-page.md R2, R3, R4 |
| mojo | find-field-then-frame | **pass** | 10 ok, 0 failed | WAIT ok 35-line: [jihad-bs] notify: find-result: {"index":1,"total":7,"more":false,"wrapped":true} (pushed) | cavekit-find-on-page.md R2, R4 |
| mojo | find-field-two | **pass** | 24 ok, 0 failed | CHECK ok 68-probe-has: the probe's answer holds [sel0/zebra]; frames: kept/mojo-find-field-two-second-in-field_.jpg | cavekit-find-on-page.md R2, R3, R4 |
| mojo | find-hold-menu | **pass** | 8 ok, 0 failed | CHECK ok 23-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused) | cavekit-find-on-page.md R1 |
| mojo | find-navigate | **pass** | 9 ok, 0 failed | CHECK ok 24-url: load done uri=http://192.168.1.245:8077/jihad-card-events.html; frames: kept/mojo-find-navigate-new-page_.jpg | cavekit-find-on-page.md R5 |
| mojo | find-none | **pass** | 6 ok, 0 failed | WAIT ok 23-line: [jihad-bs] js-console (no source):0:0 page: find: cleared; frames: kept/mojo-find-none-no-matches_.jpg | cavekit-find-on-page.md R4 |
| mojo | find-own-pages | **pass** | 15 ok, 0 failed | WAIT ok 38-line: [jihad-bs] js-console (no source):0:0 page: find: cleared; frames: kept/mojo-find-own-pages-own-page_.jpg | cavekit-find-on-page.md R1 |
| mojo | find-reopen | **fail** | 20 ok, 2 failed | CHECK FAIL 57-wait-line: no line find .4 bytes. -> 1 within the bound / CHECK FAIL 58-wait-line: no line find-result: {'index':1,'total':1 within the bound; frames: kept/mojo-find-reopen-dark-band_.jpg, kept/mojo-find-reopen-reopened_.jpg, kept/mojo-find-reopen-57-wait-line_.jpg, kept/mojo-find-reopen-58-wait-line_.jpg | cavekit-find-on-page.md R2, R5 |
| mojo | find-steps | **pass** | 19 ok, 0 failed | CHECK ok 57-probe-lacks: the probe's answer lacks [/y=0/]; frames: kept/mojo-find-steps-went-round-back_.jpg, kept/mojo-find-steps-after-done_.jpg | cavekit-find-on-page.md R1, R2, R3, R4, R5 |
| mojo | find-text | **pass** | 11 ok, 0 failed | WAIT ok 32-line: [jihad-bs] notify: find-result: {"index":7,"total":7,"more":false,"wrapped":false} (pushed) | cavekit-find-on-page.md R2, R4 |
| mojo | flash-input-drag-page | **pass** | 10 ok, 0 failed | CHECK ok 32-plugin: plugin-container 13632: alive (state S, cpu ticks 152 to 159) | cavekit-flash.md R5 |
| mojo | flash-input-lock | **pass** | 15 ok, 0 failed | CHECK ok 31-card-scroll-min: the card's scroll y 98 (at least 30) | cavekit-flash.md R5 |
| mojo | flash-video-h264-360 | **pass** | 14 ok, 0 failed | CHECK ok 27-plugin: plugin-container 21149: alive (state S, cpu ticks 1411 to 1423) | cavekit-flash.md R8 |
| mojo | flash-video-spark-360 | **pass** | 13 ok, 0 failed | CHECK ok 26-plugin: plugin-container 24764: alive (state S, cpu ticks 707 to 718) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (97525/893725849) jihad (start) running, process 6415
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (97535/338343181) jihad-mochi (start) running, process 31145
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (97545/136256365) jihad-mojo (start) running, process 27015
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

### enyo / find-ctrl-f — pass

    enyo card on http://192.168.1.245:8077/jihad-find.html: connected at +2 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 23-line: [jihad-bs] find (5 bytes) -> 1
    WAIT ok 24-line: [jihad-bs] notify: find-result: {"index":1,"total":6,"more":false,"wrapped":false} (pushed)
    WAIT ok 28-line: [jihad-bs] js-console (no source):0:0 page: find: cleared
    WAIT ok 30-launch: load done
    WAIT ok 31-rect plain
    calibrated (enyo): the page's top on the screen 83 (the table said 82, the tap at y 143 landed on document y 77)
    WAIT ok 37-line: [jihad-bs] notify: find-open: 1 (pushed)
    WAIT ok 45-line: [jihad-bs] find (6 bytes) -> 1
    WAIT ok 46-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 50-line: [jihad-bs] js-console (no source):0:0 page: find: cleared

### enyo / find-field-many — fail

    enyo card on http://192.168.1.245:8077/jihad-find.html?field=zebra&many=1100&v=1: connected at +2 s, load done at +6 s, 3 content frames at +6 s; the GPU path, frames off the main thread (the express 
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 133 landed on document y 51)
    WAIT ok 17-line: [jihad-bs] notify: find-result: {"index":0,"total":807,"more":true,"wrapped":false} (pushed)
    WAIT ok 20-line: [jihad-bs] notify: find-result: {"index":0,"total":817,"more":true,"wrapped":false} (pushed)
    CHECK ok 22-probe-has: the probe's answer holds [sel0|end]
    WAIT ok 25-line: [jihad-bs] notify: find-result: {"index":0,"total":183,"more":true,"wrapped":false} (pushed)
    CHECK ok 26-visible: field on the screen at 16,835-232,867 (the reach ends at 1024, keyboard 0)
    CHECK ok 28-probe-has: the probe's answer holds [2-7]
    WAIT ok 31-line: [jihad-bs] notify: find-result: {"index":0,"total":651,"more":true,"wrapped":false} (pushed)
    CHECK FAIL 33-probe-has: the probe's answer [sel5|] lacks [sel0|dark]
    WAIT ok 36-line: [jihad-bs] notify: find-result: {"index":0,"total":594,"more":true,"wrapped":false} (pushed)
    CHECK ok 38-probe-has: the probe's answer holds [2-7]
    CHECK FAIL 41-wait-line: no line find-result: {'index':0, within the bound
    CHECK FAIL 43-probe-has: the probe's answer [sel5|p1] lacks [sel0|end]

### enyo / find-field-then-frame — pass

    enyo card on http://192.168.1.245:8077/jihad-find.html?field=zebra&v=1: connected at +2 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 133 landed on document y 51)
    WAIT ok 16-line: [jihad-bs] notify: find-result: {"index":1,"total":7,"more":false,"wrapped":false} (pushed)
    WAIT ok 18-line: [jihad-bs] notify: find-result: {"index":2,"total":7,"more":false,"wrapped":false} (pushed)
    WAIT ok 20-line: [jihad-bs] notify: find-result: {"index":3,"total":7,"more":false,"wrapped":false} (pushed)
    WAIT ok 22-line: [jihad-bs] notify: find-result: {"index":4,"total":7,"more":false,"wrapped":false} (pushed)
    WAIT ok 24-line: [jihad-bs] notify: find-result: {"index":5,"total":7,"more":false,"wrapped":false} (pushed)
    CHECK ok 26-probe-has: the probe's answer holds [zebra]
    WAIT ok 28-line: [jihad-bs] notify: find-result: {"index":6,"total":7,"more":false,"wrapped":false} (pushed)
    WAIT ok 30-line: [jihad-bs] notify: find-result: {"index":7,"total":7,"more":false,"wrapped":false} (pushed)
    CHECK ok 32-probe-has: the probe's answer holds [zebra]
    WAIT ok 35-line: [jihad-bs] notify: find-result: {"index":1,"total":7,"more":false,"wrapped":true} (pushed)

### enyo / find-field-two — pass

    enyo card on http://192.168.1.245:8077/jihad-find.html?field=two&email=1&v=1: connected at +2 s, load done at +7 s, 9 content frames at +7 s; the GPU path, frames off the main thread (the express lane
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 133 landed on document y 51)
    WAIT ok 17-line: [jihad-bs] notify: find-result: {"index":1,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":2,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 21-line: [jihad-bs] notify: find-result: {"index":3,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 23-line: [jihad-bs] notify: find-result: {"index":4,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 25-line: [jihad-bs] notify: find-result: {"index":5,"total":9,"more":false,"wrapped":false} (pushed)
    CHECK ok 26-visible: field on the screen at 16,789-232,821 (the reach ends at 1024, keyboard 0)
    CHECK ok 28-probe-has: the probe's answer holds [2-7]
    WAIT ok 30-line: [jihad-bs] notify: find-result: {"index":6,"total":9,"more":false,"wrapped":false} (pushed)
    CHECK ok 31-visible: field on the screen at 16,789-232,821 (the reach ends at 1024, keyboard 0)
    CHECK ok 33-probe-has: the probe's answer holds [19-24]
    WAIT ok 36-line: [jihad-bs] notify: find-result: {"index":7,"total":9,"more":false,"wrapped":false} (pushed)
    CHECK ok 37-visible: email on the screen at 16,845-215,868 (the reach ends at 1024, keyboard 0)
    CHECK ok 39-probe-has: the probe's answer holds [sel0]
    WAIT ok 41-line: [jihad-bs] notify: find-result: {"index":8,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 43-line: [jihad-bs] notify: find-result: {"index":9,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 46-line: [jihad-bs] notify: find-result: {"index":1,"total":9,"more":false,"wrapped":true} (pushed)
    WAIT ok 49-line: [jihad-bs] notify: find-result: {"index":9,"total":9,"more":false,"wrapped":true} (pushed)
    WAIT ok 52-line: [jihad-bs] notify: find-result: {"index":8,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 55-line: [jihad-bs] notify: find-result: {"index":7,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 58-line: [jihad-bs] notify: find-result: {"index":6,"total":9,"more":false,"wrapped":false} (pushed)
    CHECK ok 60-probe-has: the probe's answer holds [19-24]
    WAIT ok 63-line: [jihad-bs] notify: find-result: {"index":5,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 66-line: [jihad-bs] notify: find-result: {"index":4,"total":9,"more":false,"wrapped":false} (pushed)
    CHECK ok 68-probe-has: the probe's answer holds [sel0|zebra]

### enyo / find-hold-menu — pass

    enyo card on http://192.168.1.245:8077/jihad-find.html: connected at +2 s, load done at +7 s, 4 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 133 landed on document y 51)
    WAIT ok 12-line: [jihad-bs] notify: page-hold: {"editable":false,"readOnly":false,"selected":false} (pushed)
    WAIT ok 13-differs 0,100,500,500
    WAIT ok 14-still 0,100,500,500
    CHECK ok 16-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 18-line: [jihad-bs] find (5 bytes) -> 1
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":1,"total":6,"more":false,"wrapped":false} (pushed)
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 page: find: cleared
    CHECK ok 23-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)

### enyo / find-navigate — pass

    enyo card on http://192.168.1.245:8077/jihad-find.html: connected at +2 s, load done at +6 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 133 landed on document y 51)
    WAIT ok 12-differs 0,30,300,180
    WAIT ok 13-still 0,30,300,180
    CHECK ok 16-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 18-line: [jihad-bs] find (5 bytes) -> 1
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":1,"total":6,"more":false,"wrapped":false} (pushed)
    WAIT ok 21-load
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 page: find: cleared
    CHECK ok 23-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 24-url: load done uri=http://192.168.1.245:8077/jihad-card-events.html

### enyo / find-none — pass

    enyo card on http://192.168.1.245:8077/jihad-find.html: connected at +2 s, load done at +6 s, 3 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 133 landed on document y 51)
    WAIT ok 12-differs 0,30,300,180
    WAIT ok 13-still 0,30,300,180
    CHECK ok 16-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 18-line: [jihad-bs] find (4 bytes) -> 0
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":0,"total":0,"more":false,"wrapped":false} (pushed)
    WAIT ok 23-line: [jihad-bs] js-console (no source):0:0 page: find: cleared

### enyo / find-own-pages — pass

    enyo card on about:settings: connected at +3 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITOR)
    WAIT ok 9-rect page-title
    WAIT ok 12-differs 0,30,300,180
    WAIT ok 13-still 0,30,300,180
    CHECK ok 16-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 18-line: [jihad-bs] find (8 bytes) -> 1
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":1,"total":3,"more":false,"wrapped":false} (pushed)
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 page: find: cleared
    WAIT ok 23-launch: load done
    WAIT ok 24-rect page-title
    WAIT ok 27-differs 0,30,300,180
    WAIT ok 28-still 0,30,300,180
    CHECK ok 31-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 33-line: [jihad-bs] find (9 bytes) -> 1
    WAIT ok 34-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 38-line: [jihad-bs] js-console (no source):0:0 page: find: cleared

### enyo / find-reopen — pass

    enyo card on http://192.168.1.245:8077/jihad-find.html: connected at +2 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 133 landed on document y 51)
    WAIT ok 12-differs 0,30,300,180
    WAIT ok 13-still 0,30,300,180
    CHECK ok 16-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 18-line: [jihad-bs] find (5 bytes) -> 1
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":1,"total":6,"more":false,"wrapped":false} (pushed)
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 page: find: 2 of 6
    WAIT ok 25-line: [jihad-bs] js-console (no source):0:0 page: find: 3 of 6
    WAIT ok 28-line: [jihad-bs] js-console (no source):0:0 page: find: 4 of 6
    WAIT ok 32-line: [jihad-bs] js-console (no source):0:0 page: find: cleared
    CHECK ok 33-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 36-differs 0,30,300,180
    WAIT ok 37-still 0,30,300,180
    CHECK ok 39-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 42-line: [jihad-bs] find (4 bytes) -> 1
    WAIT ok 43-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 46-line: [jihad-bs] js-console (no source):0:0 page: find: cleared
    WAIT ok 51-differs 0,30,300,180
    WAIT ok 52-still 0,30,300,180
    CHECK ok 54-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 57-line: [jihad-bs] find (4 bytes) -> 1
    WAIT ok 58-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 61-line: [jihad-bs] js-console (no source):0:0 page: find: cleared

### enyo / find-steps — pass

    enyo card on http://192.168.1.245:8077/jihad-find.html: connected at +2 s, load done at +7 s, 9 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 133 landed on document y 51)
    WAIT ok 17-differs 0,30,300,180
    WAIT ok 18-still 0,30,300,180
    CHECK ok 21-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 23-line: [jihad-bs] find (5 bytes) -> 1
    WAIT ok 24-line: [jihad-bs] notify: find-result: {"index":1,"total":6,"more":false,"wrapped":false} (pushed)
    WAIT ok 27-line: [jihad-bs] js-console (no source):0:0 page: find: 2 of 6
    CHECK ok 28-above-keyboard: p2 on the screen at 16,363-748,387, above the keyboard
    CHECK ok 29-visible: p2 on the screen at 16,363-748,387 (the reach ends at 600, keyboard 1)
    WAIT ok 32-line: [jihad-bs] js-console (no source):0:0 page: find: 3 of 6
    CHECK ok 34-probe-has: the probe's answer holds [ZEBRA]
    WAIT ok 37-line: [jihad-bs] js-console (no source):0:0 page: find: 2 of 6
    WAIT ok 40-line: [jihad-bs] js-console (no source):0:0 page: find: 1 of 6
    WAIT ok 43-line: [jihad-bs] js-console (no source):0:0 page: find: 6 of 6, went round
    WAIT ok 47-line: [jihad-bs] js-console (no source):0:0 page: find: 1 of 6, went round
    WAIT ok 50-line: [jihad-bs] js-console (no source):0:0 page: find: 2 of 6
    WAIT ok 53-line: [jihad-bs] js-console (no source):0:0 page: find: cleared
    CHECK ok 54-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 56-probe-lacks: the probe's answer lacks [Zebra]
    CHECK ok 57-probe-lacks: the probe's answer lacks [|y=0|]

### enyo / find-text — pass

    enyo card on http://192.168.1.245:8077/jihad-find.html: connected at +2 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 133 landed on document y 51)
    WAIT ok 13-line: [jihad-bs] notify: find-result: {"index":1,"total":6,"more":false,"wrapped":false} (pushed)
    WAIT ok 15-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 17-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 21-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 23-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 25-line: [jihad-bs] inject find "okapi" -> 1
    WAIT ok 26-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 28-line: [jihad-bs] notify: find-result: {"index":5,"total":6,"more":false,"wrapped":false} (pushed)
    CHECK ok 30-probe-has: the probe's answer holds [added]
    WAIT ok 32-line: [jihad-bs] notify: find-result: {"index":7,"total":7,"more":false,"wrapped":false} (pushed)

### enyo / flash-input-drag-page — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +2 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the express 
    WAIT ok 16-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 18-number: n-down = 1 (wanted 1..1)
    CHECK ok 20-probe-has: the probe's answer holds [counting]
    WAIT ok 23-settled: the card's scroll 0 0
    WAIT ok 25-settled: the card's scroll 0 0
    WAIT ok 27-settled: the card's scroll 0 0
    CHECK ok 28-number: n-move = 27 (wanted 15..1200)
    CHECK ok 29-card-scroll: the card's scroll y 0 (want 0 within 10); the engine's 0
    CHECK ok 31-probe-has: the probe's answer holds [ds0/sc0/sel[]]
    CHECK ok 32-plugin: plugin-container 24396: alive (state S, cpu ticks 193 to 200)

### enyo / flash-input-lock — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +2 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off the main thread (the express 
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
    CHECK ok 22-number: n-move = 9 (wanted 5..400)
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 30-settled: the card's scroll 0 25
    CHECK FAIL 31-card-scroll-min: the card's scroll y 25 (want at least 30)

### enyo / flash-video-h264-360 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +2 s, load done at +8 s, 6 content frames at +8 s; th
    WAIT ok 13-text vmeta = [vmeta codec=7 w=640 h=360 d=20.025]
    WAIT ok 14-text video = [video t=3.135 dropped=1 fps=69.44444444444444]
    CHECK ok 15-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 16-flash-drawn: drawn: region 40,123-440,421: colours 3498 hash df06e4ae rows 298 uniform 0 light none blue 123-420
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 19-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3896,3897,3895,3896,3895,3893, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 20-flash-rate: content 40,123-440,421: 10.0 s, flips 285 (28.5/s), changes 188 (18.8/s), reads 287, distinct 189, spacing median 23 p90 77 max 216 ms (wanted 13.4..40/s)
    CHECK ok 21-flash-drawn: drawn: region 40,123-440,421: colours 3820 hash 09d16b5c rows 298 uniform 0 light none blue 123-420
    WAIT ok 22-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=39 fps=57.915057915057915]
    CHECK ok 23-audio-watched: the audio watched: 13 readings over 13 s, all running, the stream the plugin's
    CHECK ok 24-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 25-number: venddropped = 39 (wanted 0..288)
    CHECK ok 26-flash-drawn: drawn: region 40,123-440,421: colours 3901 hash f6aa14b7 rows 298 uniform 0 light none blue 123-420
    CHECK ok 27-plugin: plugin-container 32691: alive (state S, cpu ticks 1438 to 1449)

### enyo / flash-video-spark-360 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-360.flv: connected at +2 s, load done at +8 s, 9 content frames at +8 s; t
    WAIT ok 13-text vmeta = [vmeta codec=2 w=640 h=360 d=20.025]
    WAIT ok 14-text video = [video t=3.971 dropped=8 fps=23.80952380952381]
    CHECK ok 15-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash b573db4a rows 298 uniform 0 light none blue none
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3897,3895,3896,3895,3895,3893, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-flash-rate: content 40,123-440,421: 10.0 s, flips 210 (21.0/s), changes 210 (21.0/s), reads 213, distinct 210, spacing median 39 p90 92 max 242 ms (wanted 12.8..40/s)
    CHECK ok 20-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 70587089 rows 298 uniform 0 light none blue none
    WAIT ok 21-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=40 fps=19.41747572815534]
    CHECK ok 22-audio-watched: the audio watched: 13 readings over 12 s, all running, the stream the plugin's
    CHECK ok 23-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 24-number: venddropped = 40 (wanted 0..288)
    CHECK ok 25-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 70587089 rows 298 uniform 0 light none blue none
    CHECK ok 26-plugin: plugin-container 4155: alive (state S, cpu ticks 717 to 727)

### mochi / find-ctrl-f — pass

    mochi card on http://192.168.1.245:8077/jihad-find.html: connected at +3 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 23-line: [jihad-bs] find (5 bytes) -> 1
    WAIT ok 24-line: [jihad-bs] notify: find-result: {"index":1,"total":6,"more":false,"wrapped":false} (pushed)
    WAIT ok 28-line: [jihad-bs] js-console (no source):0:0 page: find: cleared
    WAIT ok 30-launch: load done
    WAIT ok 31-rect plain
    calibrated (mochi): the page's top on the screen 79 (the table said 78, the tap at y 139 landed on document y 77)
    WAIT ok 37-line: [jihad-bs] notify: find-open: 1 (pushed)
    WAIT ok 45-line: [jihad-bs] find (6 bytes) -> 1
    WAIT ok 46-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 50-line: [jihad-bs] js-console (no source):0:0 page: find: cleared

### mochi / find-field-many — fail

    mochi card on http://192.168.1.245:8077/jihad-find.html?field=zebra&many=1100&v=1: connected at +2 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 129 landed on document y 51)
    WAIT ok 17-line: [jihad-bs] notify: find-result: {"index":0,"total":508,"more":true,"wrapped":false} (pushed)
    WAIT ok 20-line: [jihad-bs] notify: find-result: {"index":0,"total":816,"more":true,"wrapped":false} (pushed)
    CHECK ok 22-probe-has: the probe's answer holds [sel0|end]
    WAIT ok 25-line: [jihad-bs] notify: find-result: {"index":0,"total":194,"more":true,"wrapped":false} (pushed)
    CHECK ok 26-visible: field on the screen at 16,835-232,867 (the reach ends at 1024, keyboard 0)
    CHECK ok 28-probe-has: the probe's answer holds [2-7]
    WAIT ok 31-line: [jihad-bs] notify: find-result: {"index":0,"total":645,"more":true,"wrapped":false} (pushed)
    CHECK FAIL 33-probe-has: the probe's answer [sel5|] lacks [sel0|dark]
    WAIT ok 36-line: [jihad-bs] notify: find-result: {"index":0,"total":650,"more":true,"wrapped":false} (pushed)
    CHECK ok 38-probe-has: the probe's answer holds [2-7]
    CHECK FAIL 41-wait-line: no line find-result: {'index':0, within the bound
    CHECK FAIL 43-probe-has: the probe's answer [sel5|p1] lacks [sel0|end]

### mochi / find-field-then-frame — pass

    mochi card on http://192.168.1.245:8077/jihad-find.html?field=zebra&v=1: connected at +2 s, load done at +7 s, 9 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (th
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 129 landed on document y 51)
    WAIT ok 16-line: [jihad-bs] notify: find-result: {"index":1,"total":7,"more":false,"wrapped":false} (pushed)
    WAIT ok 18-line: [jihad-bs] notify: find-result: {"index":2,"total":7,"more":false,"wrapped":false} (pushed)
    WAIT ok 20-line: [jihad-bs] notify: find-result: {"index":3,"total":7,"more":false,"wrapped":false} (pushed)
    WAIT ok 22-line: [jihad-bs] notify: find-result: {"index":4,"total":7,"more":false,"wrapped":false} (pushed)
    WAIT ok 24-line: [jihad-bs] notify: find-result: {"index":5,"total":7,"more":false,"wrapped":false} (pushed)
    CHECK ok 26-probe-has: the probe's answer holds [zebra]
    WAIT ok 28-line: [jihad-bs] notify: find-result: {"index":6,"total":7,"more":false,"wrapped":false} (pushed)
    WAIT ok 30-line: [jihad-bs] notify: find-result: {"index":7,"total":7,"more":false,"wrapped":false} (pushed)
    CHECK ok 32-probe-has: the probe's answer holds [zebra]
    WAIT ok 35-line: [jihad-bs] notify: find-result: {"index":1,"total":7,"more":false,"wrapped":true} (pushed)

### mochi / find-field-two — pass

    mochi card on http://192.168.1.245:8077/jihad-find.html?field=two&email=1&v=1: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lan
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 129 landed on document y 51)
    WAIT ok 17-line: [jihad-bs] notify: find-result: {"index":1,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":2,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 21-line: [jihad-bs] notify: find-result: {"index":3,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 23-line: [jihad-bs] notify: find-result: {"index":4,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 25-line: [jihad-bs] notify: find-result: {"index":5,"total":9,"more":false,"wrapped":false} (pushed)
    CHECK ok 26-visible: field on the screen at 16,789-232,821 (the reach ends at 1024, keyboard 0)
    CHECK ok 28-probe-has: the probe's answer holds [2-7]
    WAIT ok 30-line: [jihad-bs] notify: find-result: {"index":6,"total":9,"more":false,"wrapped":false} (pushed)
    CHECK ok 31-visible: field on the screen at 16,789-232,821 (the reach ends at 1024, keyboard 0)
    CHECK ok 33-probe-has: the probe's answer holds [19-24]
    WAIT ok 36-line: [jihad-bs] notify: find-result: {"index":7,"total":9,"more":false,"wrapped":false} (pushed)
    CHECK ok 37-visible: email on the screen at 16,845-215,868 (the reach ends at 1024, keyboard 0)
    CHECK ok 39-probe-has: the probe's answer holds [sel0]
    WAIT ok 41-line: [jihad-bs] notify: find-result: {"index":8,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 43-line: [jihad-bs] notify: find-result: {"index":9,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 46-line: [jihad-bs] notify: find-result: {"index":1,"total":9,"more":false,"wrapped":true} (pushed)
    WAIT ok 49-line: [jihad-bs] notify: find-result: {"index":9,"total":9,"more":false,"wrapped":true} (pushed)
    WAIT ok 52-line: [jihad-bs] notify: find-result: {"index":8,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 55-line: [jihad-bs] notify: find-result: {"index":7,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 58-line: [jihad-bs] notify: find-result: {"index":6,"total":9,"more":false,"wrapped":false} (pushed)
    CHECK ok 60-probe-has: the probe's answer holds [19-24]
    WAIT ok 63-line: [jihad-bs] notify: find-result: {"index":5,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 66-line: [jihad-bs] notify: find-result: {"index":4,"total":9,"more":false,"wrapped":false} (pushed)
    CHECK ok 68-probe-has: the probe's answer holds [sel0|zebra]

### mochi / find-hold-menu — pass

    mochi card on http://192.168.1.245:8077/jihad-find.html: connected at +1 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 129 landed on document y 51)
    WAIT ok 12-line: [jihad-bs] notify: page-hold: {"editable":false,"readOnly":false,"selected":false} (pushed)
    WAIT ok 13-differs 0,100,500,500
    WAIT ok 14-still 0,100,500,500
    CHECK ok 16-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 18-line: [jihad-bs] find (5 bytes) -> 1
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":1,"total":6,"more":false,"wrapped":false} (pushed)
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 page: find: cleared
    CHECK ok 23-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)

### mochi / find-navigate — pass

    mochi card on http://192.168.1.245:8077/jihad-find.html: connected at +1 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 129 landed on document y 51)
    WAIT ok 12-differs 0,30,300,180
    WAIT ok 13-still 0,30,300,180
    CHECK ok 16-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 18-line: [jihad-bs] find (5 bytes) -> 1
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":1,"total":6,"more":false,"wrapped":false} (pushed)
    WAIT ok 21-load
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 page: find: cleared
    CHECK ok 23-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 24-url: load done uri=http://192.168.1.245:8077/jihad-card-events.html

### mochi / find-none — pass

    mochi card on http://192.168.1.245:8077/jihad-find.html: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 129 landed on document y 51)
    WAIT ok 12-differs 0,30,300,180
    WAIT ok 13-still 0,30,300,180
    CHECK ok 16-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 18-line: [jihad-bs] find (4 bytes) -> 0
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":0,"total":0,"more":false,"wrapped":false} (pushed)
    WAIT ok 23-line: [jihad-bs] js-console (no source):0:0 page: find: cleared

### mochi / find-own-pages — pass

    mochi card on about:settings: connected at +1 s, load done at +6 s, 6 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITOR)
    WAIT ok 9-rect page-title
    WAIT ok 12-differs 0,30,300,180
    WAIT ok 13-still 0,30,300,180
    CHECK ok 16-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 18-line: [jihad-bs] find (8 bytes) -> 1
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":1,"total":3,"more":false,"wrapped":false} (pushed)
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 page: find: cleared
    WAIT ok 23-launch: load done
    WAIT ok 24-rect page-title
    WAIT ok 27-differs 0,30,300,180
    WAIT ok 28-still 0,30,300,180
    CHECK ok 31-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 33-line: [jihad-bs] find (9 bytes) -> 1
    WAIT ok 34-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 38-line: [jihad-bs] js-console (no source):0:0 page: find: cleared

### mochi / find-reopen — pass

    mochi card on http://192.168.1.245:8077/jihad-find.html: connected at +1 s, load done at +6 s, 6 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 129 landed on document y 51)
    WAIT ok 12-differs 0,30,300,180
    WAIT ok 13-still 0,30,300,180
    CHECK ok 16-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 18-line: [jihad-bs] find (5 bytes) -> 1
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":1,"total":6,"more":false,"wrapped":false} (pushed)
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 page: find: 2 of 6
    WAIT ok 25-line: [jihad-bs] js-console (no source):0:0 page: find: 3 of 6
    WAIT ok 28-line: [jihad-bs] js-console (no source):0:0 page: find: 4 of 6
    WAIT ok 32-line: [jihad-bs] js-console (no source):0:0 page: find: cleared
    CHECK ok 33-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 36-differs 0,30,300,180
    WAIT ok 37-still 0,30,300,180
    CHECK ok 39-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 42-line: [jihad-bs] find (4 bytes) -> 1
    WAIT ok 43-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 46-line: [jihad-bs] js-console (no source):0:0 page: find: cleared
    WAIT ok 51-differs 0,30,300,180
    WAIT ok 52-still 0,30,300,180
    CHECK ok 54-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 57-line: [jihad-bs] find (4 bytes) -> 1
    WAIT ok 58-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 61-line: [jihad-bs] js-console (no source):0:0 page: find: cleared

### mochi / find-steps — pass

    mochi card on http://192.168.1.245:8077/jihad-find.html: connected at +2 s, load done at +6 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 129 landed on document y 51)
    WAIT ok 17-differs 0,30,300,180
    WAIT ok 18-still 0,30,300,180
    CHECK ok 21-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 23-line: [jihad-bs] find (5 bytes) -> 1
    WAIT ok 24-line: [jihad-bs] notify: find-result: {"index":1,"total":6,"more":false,"wrapped":false} (pushed)
    WAIT ok 27-line: [jihad-bs] js-console (no source):0:0 page: find: 2 of 6
    CHECK ok 28-above-keyboard: p2 on the screen at 16,364-748,388, above the keyboard
    CHECK ok 29-visible: p2 on the screen at 16,364-748,388 (the reach ends at 600, keyboard 1)
    WAIT ok 32-line: [jihad-bs] js-console (no source):0:0 page: find: 3 of 6
    CHECK ok 34-probe-has: the probe's answer holds [ZEBRA]
    WAIT ok 37-line: [jihad-bs] js-console (no source):0:0 page: find: 2 of 6
    WAIT ok 40-line: [jihad-bs] js-console (no source):0:0 page: find: 1 of 6
    WAIT ok 43-line: [jihad-bs] js-console (no source):0:0 page: find: 6 of 6, went round
    WAIT ok 47-line: [jihad-bs] js-console (no source):0:0 page: find: 1 of 6, went round
    WAIT ok 50-line: [jihad-bs] js-console (no source):0:0 page: find: 2 of 6
    WAIT ok 53-line: [jihad-bs] js-console (no source):0:0 page: find: cleared
    CHECK ok 54-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 56-probe-lacks: the probe's answer lacks [Zebra]
    CHECK ok 57-probe-lacks: the probe's answer lacks [|y=0|]

### mochi / find-text — pass

    mochi card on http://192.168.1.245:8077/jihad-find.html: connected at +2 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 129 landed on document y 51)
    WAIT ok 13-line: [jihad-bs] notify: find-result: {"index":1,"total":6,"more":false,"wrapped":false} (pushed)
    WAIT ok 15-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 17-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 21-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 23-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 25-line: [jihad-bs] inject find "okapi" -> 1
    WAIT ok 26-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 28-line: [jihad-bs] notify: find-result: {"index":5,"total":6,"more":false,"wrapped":false} (pushed)
    CHECK ok 30-probe-has: the probe's answer holds [added]
    WAIT ok 32-line: [jihad-bs] notify: find-result: {"index":7,"total":7,"more":false,"wrapped":false} (pushed)

### mochi / flash-input-drag-page — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express 
    WAIT ok 16-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 18-number: n-down = 1 (wanted 1..1)
    CHECK ok 20-probe-has: the probe's answer holds [counting]
    WAIT ok 23-settled: the card's scroll 0 0
    WAIT ok 25-settled: the card's scroll 0 0
    WAIT ok 27-settled: the card's scroll 0 0
    CHECK ok 28-number: n-move = 23 (wanted 15..1200)
    CHECK ok 29-card-scroll: the card's scroll y 0 (want 0 within 10); the engine's 0
    CHECK ok 31-probe-has: the probe's answer holds [ds0/sc0/sel[]]
    CHECK ok 32-plugin: plugin-container 17297: alive (state S, cpu ticks 174 to 181)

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
    CHECK ok 22-number: n-move = 9 (wanted 5..400)
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 30-settled: the card's scroll 0 97
    CHECK ok 31-card-scroll-min: the card's scroll y 97 (at least 30)

### mochi / flash-video-h264-360 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +1 s, load done at +7 s, 7 content frames at +7 s; t
    WAIT ok 13-text vmeta = [vmeta codec=7 w=640 h=360 d=20.025]
    WAIT ok 14-text video = [video t=0.627 dropped=0 fps=75.75757575757575]
    CHECK ok 15-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 16-flash-drawn: drawn: region 40,119-440,417: colours 3789 hash 606c84d4 rows 298 uniform 0 light none blue 119-416
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 19-sound: sound at the output sink: peak 3898 rms 2750 frames 45056 hz 440 env 3896,3897,3896,3897,3897,3898, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 20-flash-rate: content 40,119-440,417: 10.0 s, flips 233 (23.3/s), changes 177 (17.7/s), reads 236, distinct 173, spacing median 27 p90 99 max 222 ms (wanted 13.4..40/s)
    CHECK ok 21-flash-drawn: drawn: region 40,119-440,417: colours 3802 hash 098c4193 rows 298 uniform 0 light none blue 119-416
    WAIT ok 22-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.304 dropped=32 fps=67.87330316742081]
    CHECK ok 23-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 24-number: vendtime = 19.304 (wanted 17.5..20.5)
    CHECK ok 25-number: venddropped = 32 (wanted 0..288)
    CHECK ok 26-flash-drawn: drawn: region 40,119-440,417: colours 3820 hash 09d16b5c rows 298 uniform 0 light none blue 119-416
    CHECK ok 27-plugin: plugin-container 25075: alive (state S, cpu ticks 1485 to 1496)

### mochi / flash-video-spark-360 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-360.flv: connected at +1 s, load done at +8 s, 9 content frames at +8 s; 
    WAIT ok 13-text vmeta = [vmeta codec=2 w=640 h=360 d=20.025]
    WAIT ok 14-text video = [video t=3.344 dropped=4 fps=25.477707006369428]
    CHECK ok 15-flash-drawn: drawn: region 40,119-440,417: colours 3647 hash 471f650b rows 298 uniform 0 light none blue none
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 3898 rms 2750 frames 45056 hz 440 env 3898,3897,3896,3896,3895,3891, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-flash-rate: content 40,119-440,417: 10.0 s, flips 202 (20.2/s), changes 202 (20.2/s), reads 205, distinct 202, spacing median 37 p90 93 max 301 ms (wanted 12.8..40/s)
    CHECK ok 20-flash-drawn: drawn: region 40,119-440,417: colours 4076 hash cfa97df6 rows 298 uniform 0 light none blue none
    WAIT ok 21-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.775 dropped=31 fps=23.923444976076556]
    CHECK ok 22-audio-watched: the audio watched: 14 readings over 14 s, all running, the stream the plugin's
    CHECK ok 23-number: vendtime = 19.775 (wanted 17.5..20.5)
    CHECK ok 24-number: venddropped = 31 (wanted 0..288)
    CHECK ok 25-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 70587089 rows 298 uniform 0 light none blue none
    CHECK ok 26-plugin: plugin-container 28843: alive (state S, cpu ticks 735 to 747)

### mojo / find-ctrl-f — pass

    mojo card on http://192.168.1.245:8077/jihad-find.html: connected at +3 s, load done at +9 s, 4 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 23-line: [jihad-bs] find (5 bytes) -> 1
    WAIT ok 24-line: [jihad-bs] notify: find-result: {"index":1,"total":6,"more":false,"wrapped":false} (pushed)
    WAIT ok 28-line: [jihad-bs] js-console (no source):0:0 page: find: cleared
    WAIT ok 30-launch: load done
    WAIT ok 31-rect plain
    calibrated (mojo): the page's top on the screen 74 (the table said 73, the tap at y 134 landed on document y 77)
    WAIT ok 37-line: [jihad-bs] notify: find-open: 1 (pushed)
    WAIT ok 45-line: [jihad-bs] find (6 bytes) -> 1
    WAIT ok 46-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 50-line: [jihad-bs] js-console (no source):0:0 page: find: cleared

### mojo / find-field-many — fail

    mojo card on http://192.168.1.245:8077/jihad-find.html?field=zebra&many=1100&v=1: connected at +2 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express 
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 124 landed on document y 51)
    WAIT ok 17-line: [jihad-bs] notify: find-result: {"index":0,"total":521,"more":true,"wrapped":false} (pushed)
    WAIT ok 20-line: [jihad-bs] notify: find-result: {"index":0,"total":578,"more":true,"wrapped":false} (pushed)
    CHECK ok 22-probe-has: the probe's answer holds [sel0|end]
    WAIT ok 25-line: [jihad-bs] notify: find-result: {"index":0,"total":227,"more":true,"wrapped":false} (pushed)
    CHECK ok 26-visible: field on the screen at 16,880-232,912 (the reach ends at 1024, keyboard 0)
    CHECK ok 28-probe-has: the probe's answer holds [2-7]
    WAIT ok 31-line: [jihad-bs] notify: find-result: {"index":0,"total":557,"more":true,"wrapped":false} (pushed)
    CHECK FAIL 33-probe-has: the probe's answer [sel5|] lacks [sel0|dark]
    WAIT ok 36-line: [jihad-bs] notify: find-result: {"index":0,"total":535,"more":true,"wrapped":false} (pushed)
    CHECK ok 38-probe-has: the probe's answer holds [2-7]
    CHECK FAIL 41-wait-line: no line find-result: {'index':0, within the bound
    CHECK FAIL 43-probe-has: the probe's answer [sel5|p1] lacks [sel0|end]

### mojo / find-field-then-frame — pass

    mojo card on http://192.168.1.245:8077/jihad-find.html?field=zebra&v=1: connected at +1 s, load done at +5 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 124 landed on document y 51)
    WAIT ok 16-line: [jihad-bs] notify: find-result: {"index":1,"total":7,"more":false,"wrapped":false} (pushed)
    WAIT ok 18-line: [jihad-bs] notify: find-result: {"index":2,"total":7,"more":false,"wrapped":false} (pushed)
    WAIT ok 20-line: [jihad-bs] notify: find-result: {"index":3,"total":7,"more":false,"wrapped":false} (pushed)
    WAIT ok 22-line: [jihad-bs] notify: find-result: {"index":4,"total":7,"more":false,"wrapped":false} (pushed)
    WAIT ok 24-line: bs] notify: find-result: {"index":5,"total":7,"more":false,"wrapped":false} (pushed)
    CHECK ok 26-probe-has: the probe's answer holds [zebra]
    WAIT ok 28-line: [jihad-bs] notify: find-result: {"index":6,"total":7,"more":false,"wrapped":false} (pushed)
    WAIT ok 30-line: [jihad-bs] notify: find-result: {"index":7,"total":7,"more":false,"wrapped":false} (pushed)
    CHECK ok 32-probe-has: the probe's answer holds [zebra]
    WAIT ok 35-line: [jihad-bs] notify: find-result: {"index":1,"total":7,"more":false,"wrapped":true} (pushed)

### mojo / find-field-two — pass

    mojo card on http://192.168.1.245:8077/jihad-find.html?field=two&email=1&v=1: connected at +1 s, load done at +5 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 124 landed on document y 51)
    WAIT ok 17-line: [jihad-bs] notify: find-result: {"index":1,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":2,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 21-line: [jihad-bs] notify: find-result: {"index":3,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 23-line: [jihad-bs] notify: find-result: {"index":4,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 25-line: [jihad-bs] notify: find-result: {"index":5,"total":9,"more":false,"wrapped":false} (pushed)
    CHECK ok 26-visible: field on the screen at 16,834-232,866 (the reach ends at 1024, keyboard 0)
    CHECK ok 28-probe-has: the probe's answer holds [2-7]
    WAIT ok 30-line: [jihad-bs] notify: find-result: {"index":6,"total":9,"more":false,"wrapped":false} (pushed)
    CHECK ok 31-visible: field on the screen at 16,834-232,866 (the reach ends at 1024, keyboard 0)
    CHECK ok 33-probe-has: the probe's answer holds [19-24]
    WAIT ok 36-line: [jihad-bs] notify: find-result: {"index":7,"total":9,"more":false,"wrapped":false} (pushed)
    CHECK ok 37-visible: email on the screen at 16,890-215,913 (the reach ends at 1024, keyboard 0)
    CHECK ok 39-probe-has: the probe's answer holds [sel0]
    WAIT ok 41-line: [jihad-bs] notify: find-result: {"index":8,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 43-line: [jihad-bs] notify: find-result: {"index":9,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 46-line: [jihad-bs] notify: find-result: {"index":1,"total":9,"more":false,"wrapped":true} (pushed)
    WAIT ok 49-line: [jihad-bs] notify: find-result: {"index":9,"total":9,"more":false,"wrapped":true} (pushed)
    WAIT ok 52-line: [jihad-bs] notify: find-result: {"index":8,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 55-line: [jihad-bs] notify: find-result: {"index":7,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 58-line: [jihad-bs] notify: find-result: {"index":6,"total":9,"more":false,"wrapped":false} (pushed)
    CHECK ok 60-probe-has: the probe's answer holds [19-24]
    WAIT ok 63-line: [jihad-bs] notify: find-result: {"index":5,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 66-line: [jihad-bs] notify: find-result: {"index":4,"total":9,"more":false,"wrapped":false} (pushed)
    CHECK ok 68-probe-has: the probe's answer holds [sel0|zebra]

### mojo / find-hold-menu — pass

    mojo card on http://192.168.1.245:8077/jihad-find.html: connected at +2 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 124 landed on document y 51)
    WAIT ok 12-line: [jihad-bs] notify: page-hold: {"editable":false,"readOnly":false,"selected":false} (pushed)
    WAIT ok 13-differs 0,100,500,500
    WAIT ok 14-still 0,100,500,500
    CHECK ok 16-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 18-line: [jihad-bs] find (5 bytes) -> 1
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":1,"total":6,"more":false,"wrapped":false} (pushed)
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 page: find: cleared
    CHECK ok 23-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)

### mojo / find-navigate — pass

    mojo card on http://192.168.1.245:8077/jihad-find.html: connected at +1 s, load done at +6 s, 7 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 124 landed on document y 51)
    WAIT ok 12-differs 0,30,300,180
    WAIT ok 13-still 0,30,300,180
    CHECK ok 16-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 18-line: [jihad-bs] find (5 bytes) -> 1
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":1,"total":6,"more":false,"wrapped":false} (pushed)
    WAIT ok 21-load
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 page: find: cleared
    CHECK ok 23-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 24-url: load done uri=http://192.168.1.245:8077/jihad-card-events.html

### mojo / find-none — pass

    mojo card on http://192.168.1.245:8077/jihad-find.html: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 124 landed on document y 51)
    WAIT ok 12-differs 0,30,300,180
    WAIT ok 13-still 0,30,300,180
    CHECK ok 16-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 18-line: [jihad-bs] find (4 bytes) -> 0
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":0,"total":0,"more":false,"wrapped":false} (pushed)
    WAIT ok 23-line: [jihad-bs] js-console (no source):0:0 page: find: cleared

### mojo / find-own-pages — pass

    mojo card on about:settings: connected at +1 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITOR)
    WAIT ok 9-rect page-title
    WAIT ok 12-differs 0,30,300,180
    WAIT ok 13-still 0,30,300,180
    CHECK ok 16-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 18-line: [jihad-bs] find (8 bytes) -> 1
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":1,"total":3,"more":false,"wrapped":false} (pushed)
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 page: find: cleared
    WAIT ok 23-launch: load done
    WAIT ok 24-rect page-title
    WAIT ok 27-differs 0,30,300,180
    WAIT ok 28-still 0,30,300,180
    CHECK ok 31-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 33-line: [jihad-bs] find (9 bytes) -> 1
    WAIT ok 34-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 38-line: [jihad-bs] js-console (no source):0:0 page: find: cleared

### mojo / find-reopen — fail

    mojo card on http://192.168.1.245:8077/jihad-find.html: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 124 landed on document y 51)
    WAIT ok 12-differs 0,30,300,180
    WAIT ok 13-still 0,30,300,180
    CHECK ok 16-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 18-line: [jihad-bs] find (5 bytes) -> 1
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":1,"total":6,"more":false,"wrapped":false} (pushed)
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 page: find: 2 of 6
    WAIT ok 25-line: [jihad-bs] js-console (no source):0:0 page: find: 3 of 6
    WAIT ok 28-line: [jihad-bs] js-console (no source):0:0 page: find: 4 of 6
    WAIT ok 32-line: [jihad-bs] js-console (no source):0:0 page: find: cleared
    CHECK ok 33-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 36-differs 0,30,300,180
    WAIT ok 37-still 0,30,300,180
    CHECK ok 39-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 42-line: [jihad-bs] find (4 bytes) -> 1
    WAIT ok 43-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 46-line: [jihad-bs] js-console (no source):0:0 page: find: cleared
    WAIT ok 51-differs 0,30,300,180
    WAIT ok 52-still 0,30,300,180
    CHECK ok 54-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK FAIL 57-wait-line: no line find .4 bytes. -> 1 within the bound
    CHECK FAIL 58-wait-line: no line find-result: {'index':1,'total':1 within the bound
    WAIT ok 61-line: [jihad-bs] js-console (no source):0:0 page: find: cleared

### mojo / find-steps — pass

    mojo card on http://192.168.1.245:8077/jihad-find.html: connected at +1 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 124 landed on document y 51)
    WAIT ok 17-differs 0,30,300,180
    WAIT ok 18-still 0,30,300,180
    CHECK ok 21-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 23-line: [jihad-bs] find (5 bytes) -> 1
    WAIT ok 24-line: [jihad-bs] notify: find-result: {"index":1,"total":6,"more":false,"wrapped":false} (pushed)
    WAIT ok 27-line: [jihad-bs] js-console (no source):0:0 page: find: 2 of 6
    CHECK ok 28-above-keyboard: p2 on the screen at 16,414-748,438, above the keyboard
    CHECK ok 29-visible: p2 on the screen at 16,414-748,438 (the reach ends at 600, keyboard 1)
    WAIT ok 32-line: [jihad-bs] js-console (no source):0:0 page: find: 3 of 6
    CHECK ok 34-probe-has: the probe's answer holds [ZEBRA]
    WAIT ok 37-line: [jihad-bs] js-console (no source):0:0 page: find: 2 of 6
    WAIT ok 40-line: [jihad-bs] js-console (no source):0:0 page: find: 1 of 6
    WAIT ok 43-line: [jihad-bs] js-console (no source):0:0 page: find: 6 of 6, went round
    WAIT ok 47-line: [jihad-bs] js-console (no source):0:0 page: find: 1 of 6, went round
    WAIT ok 50-line: [jihad-bs] js-console (no source):0:0 page: find: 2 of 6
    WAIT ok 53-line: [jihad-bs] js-console (no source):0:0 page: find: cleared
    CHECK ok 54-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 56-probe-lacks: the probe's answer lacks [Zebra]
    CHECK ok 57-probe-lacks: the probe's answer lacks [|y=0|]

### mojo / find-text — pass

    mojo card on http://192.168.1.245:8077/jihad-find.html: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 124 landed on document y 51)
    WAIT ok 13-line: [jihad-bs] notify: find-result: {"index":1,"total":6,"more":false,"wrapped":false} (pushed)
    WAIT ok 15-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 17-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 21-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 23-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 25-line: [jihad-bs] inject find "okapi" -> 1
    WAIT ok 26-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
    WAIT ok 28-line: [jihad-bs] notify: find-result: {"index":5,"total":6,"more":false,"wrapped":false} (pushed)
    CHECK ok 30-probe-has: the probe's answer holds [added]
    WAIT ok 32-line: [jihad-bs] notify: find-result: {"index":7,"total":7,"more":false,"wrapped":false} (pushed)

### mojo / flash-input-drag-page — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +1 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the express 
    WAIT ok 16-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 18-number: n-down = 1 (wanted 1..1)
    CHECK ok 20-probe-has: the probe's answer holds [counting]
    WAIT ok 23-settled: the card's scroll 0 0
    WAIT ok 25-settled: the card's scroll 0 0
    WAIT ok 27-settled: the card's scroll 0 0
    CHECK ok 28-number: n-move = 21 (wanted 15..1200)
    CHECK ok 29-card-scroll: the card's scroll y 0 (want 0 within 10); the engine's 0
    CHECK ok 31-probe-has: the probe's answer holds [ds0/sc0/sel[]]
    CHECK ok 32-plugin: plugin-container 13632: alive (state S, cpu ticks 152 to 159)

### mojo / flash-input-lock — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +1 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express l
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    WAIT ok 9-settled: the card's scroll 0 52
    CHECK ok 10-card-scroll-min: the card's scroll y 52 (at least 30)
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
    WAIT ok 30-settled: the card's scroll 0 98
    CHECK ok 31-card-scroll-min: the card's scroll y 98 (at least 30)

### mojo / flash-video-h264-360 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +1 s, load done at +7 s, 7 content frames at +7 s; th
    WAIT ok 13-text vmeta = [vmeta codec=7 w=640 h=360 d=20.025]
    WAIT ok 14-text video = [video t=1.28 dropped=0 fps=74.25742574257426]
    CHECK ok 15-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 16-flash-drawn: drawn: region 40,114-440,412: colours 3786 hash cbeb470d rows 298 uniform 0 light none blue 114-411
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 19-sound: sound at the output sink: peak 3898 rms 2750 frames 45056 hz 440 env 3897,3897,3898,3897,3896,3893, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 20-flash-rate: content 40,114-440,412: 10.0 s, flips 252 (25.2/s), changes 178 (17.8/s), reads 254, distinct 177, spacing median 26 p90 78 max 313 ms (wanted 13.4..40/s)
    CHECK ok 21-flash-drawn: drawn: region 40,114-440,412: colours 3696 hash c9537538 rows 298 uniform 0 light none blue 114-411 (TORN)
    WAIT ok 22-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=50 fps=47.02194357366771]
    CHECK ok 23-audio-watched: the audio watched: 13 readings over 13 s, all running, the stream the plugin's
    CHECK ok 24-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 25-number: venddropped = 50 (wanted 0..288)
    CHECK ok 26-flash-drawn: drawn: region 40,114-440,412: colours 3711 hash 3de3daf5 rows 298 uniform 0 light none blue 114-411
    CHECK ok 27-plugin: plugin-container 21149: alive (state S, cpu ticks 1411 to 1423)

### mojo / flash-video-spark-360 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-360.flv: connected at +1 s, load done at +7 s, 6 content frames at +7 s; t
    WAIT ok 13-text vmeta = [vmeta codec=2 w=640 h=360 d=20.025]
    WAIT ok 14-text video = [video t=1.672 dropped=1 fps=23.703703703703702]
    CHECK ok 15-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash b4a2f0eb rows 298 uniform 0 light none blue 189-201
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 3898 rms 2750 frames 45056 hz 440 env 3895,3898,3897,3896,3897,3892, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-flash-rate: content 40,114-440,412: 10.0 s, flips 210 (21.0/s), changes 207 (20.7/s), reads 211, distinct 208, spacing median 39 p90 92 max 179 ms (wanted 12.8..40/s)
    CHECK ok 20-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash f5e49bc3 rows 298 uniform 0 light none blue none
    WAIT ok 21-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.853 dropped=41 fps=25.19685039370079]
    CHECK ok 22-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 23-number: vendtime = 19.853 (wanted 17.5..20.5)
    CHECK ok 24-number: venddropped = 41 (wanted 0..288)
    CHECK ok 25-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 70587089 rows 298 uniform 0 light none blue none
    CHECK ok 26-plugin: plugin-container 24764: alive (state S, cpu ticks 707 to 718)

