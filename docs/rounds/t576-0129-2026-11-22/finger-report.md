# Finger suite report — 2026-11-22T09:53:16

Shells: enyo, mochi, mojo. Scripts: 11. 2626 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | appmenu-find | **pass** | 4 ok, 0 failed | WAIT ok 17-log: [jihad-bs] find (9 bytes) -> 1 | cavekit-ui-shell.md R7 |
| enyo | find-ctrl-f | **pass** | 9 ok, 0 failed | kernel keyboard: up; frames: kept/enyo-find-ctrl-f-ctrl-f_.jpg, kept/enyo-find-ctrl-f-ctrl-f-page_.jpg | cavekit-find-on-page.md R1 |
| enyo | find-field-then-frame | **pass** | 10 ok, 0 failed | WAIT ok 35-line: [jihad-bs] notify: find-result: {"index":1,"total":7,"more":false,"wrapped":true} (pushed) | cavekit-find-on-page.md R2, R4 |
| enyo | find-field-two | **pass** | 24 ok, 0 failed | CHECK ok 68-probe-has: the probe's answer holds [sel0/zebra]; frames: kept/enyo-find-field-two-second-in-field_.jpg | cavekit-find-on-page.md R2, R3, R4 |
| enyo | find-hold-menu | **pass** | 8 ok, 0 failed | CHECK ok 23-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused) | cavekit-find-on-page.md R1 |
| enyo | find-navigate | **pass** | 9 ok, 0 failed | CHECK ok 24-url: load done uri=http://192.168.1.245:8077/jihad-card-events.html; frames: kept/enyo-find-navigate-new-page_.jpg | cavekit-find-on-page.md R5 |
| enyo | find-none | **pass** | 6 ok, 0 failed | WAIT ok 23-line: [jihad-bs] js-console (no source):0:0 page: find: cleared; frames: kept/enyo-find-none-no-matches_.jpg | cavekit-find-on-page.md R4 |
| enyo | find-own-pages | **pass** | 15 ok, 0 failed | WAIT ok 38-line: [jihad-bs] js-console (no source):0:0 page: find: cleared; frames: kept/enyo-find-own-pages-own-page_.jpg | cavekit-find-on-page.md R1 |
| enyo | find-reopen | **pass** | 22 ok, 0 failed | WAIT ok 61-line: [jihad-bs] js-console (no source):0:0 page: find: cleared; frames: kept/enyo-find-reopen-dark-band_.jpg, kept/enyo-find-reopen-reopened_.jpg | cavekit-find-on-page.md R2, R5 |
| enyo | find-steps | **pass** | 19 ok, 0 failed | CHECK ok 57-probe-lacks: the probe's answer lacks [/y=0/]; frames: kept/enyo-find-steps-went-round-back_.jpg, kept/enyo-find-steps-after-done_.jpg | cavekit-find-on-page.md R1, R2, R3, R4, R5 |
| enyo | find-text | **pass** | 11 ok, 0 failed | WAIT ok 32-line: [jihad-bs] notify: find-result: {"index":7,"total":7,"more":false,"wrapped":false} (pushed) | cavekit-find-on-page.md R2, R4 |
| mochi | appmenu-find | **pass** | 4 ok, 0 failed | WAIT ok 17-log: [jihad-bs] find (9 bytes) -> 1 | cavekit-ui-shell.md R7 |
| mochi | find-ctrl-f | **pass** | 9 ok, 0 failed | kernel keyboard: up; frames: kept/mochi-find-ctrl-f-ctrl-f_.jpg, kept/mochi-find-ctrl-f-ctrl-f-page_.jpg | cavekit-find-on-page.md R1 |
| mochi | find-field-then-frame | **pass** | 10 ok, 0 failed | WAIT ok 35-line: [jihad-bs] notify: find-result: {"index":1,"total":7,"more":false,"wrapped":true} (pushed) | cavekit-find-on-page.md R2, R4 |
| mochi | find-field-two | **pass** | 24 ok, 0 failed | CHECK ok 68-probe-has: the probe's answer holds [sel0/zebra]; frames: kept/mochi-find-field-two-second-in-field_.jpg | cavekit-find-on-page.md R2, R3, R4 |
| mochi | find-hold-menu | **pass** | 8 ok, 0 failed | CHECK ok 23-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused) | cavekit-find-on-page.md R1 |
| mochi | find-navigate | **pass** | 9 ok, 0 failed | CHECK ok 24-url: load done uri=http://192.168.1.245:8077/jihad-card-events.html; frames: kept/mochi-find-navigate-new-page_.jpg | cavekit-find-on-page.md R5 |
| mochi | find-none | **pass** | 6 ok, 0 failed | WAIT ok 23-line: [jihad-bs] js-console (no source):0:0 page: find: cleared; frames: kept/mochi-find-none-no-matches_.jpg | cavekit-find-on-page.md R4 |
| mochi | find-own-pages | **pass** | 15 ok, 0 failed | WAIT ok 38-line: [jihad-bs] js-console (no source):0:0 page: find: cleared; frames: kept/mochi-find-own-pages-own-page_.jpg | cavekit-find-on-page.md R1 |
| mochi | find-reopen | **pass** | 22 ok, 0 failed | WAIT ok 61-line: [jihad-bs] js-console (no source):0:0 page: find: cleared; frames: kept/mochi-find-reopen-dark-band_.jpg, kept/mochi-find-reopen-reopened_.jpg | cavekit-find-on-page.md R2, R5 |
| mochi | find-steps | **pass** | 19 ok, 0 failed | CHECK ok 57-probe-lacks: the probe's answer lacks [/y=0/]; frames: kept/mochi-find-steps-went-round-back_.jpg, kept/mochi-find-steps-after-done_.jpg | cavekit-find-on-page.md R1, R2, R3, R4, R5 |
| mochi | find-text | **pass** | 11 ok, 0 failed | WAIT ok 32-line: [jihad-bs] notify: find-result: {"index":7,"total":7,"more":false,"wrapped":false} (pushed) | cavekit-find-on-page.md R2, R4 |
| mojo | appmenu-find | **pass** | 4 ok, 0 failed | WAIT ok 17-log: [jihad-bs] find (9 bytes) -> 1 | cavekit-ui-shell.md R7 |
| mojo | find-ctrl-f | **pass** | 9 ok, 0 failed | kernel keyboard: up; frames: kept/mojo-find-ctrl-f-ctrl-f_.jpg, kept/mojo-find-ctrl-f-ctrl-f-page_.jpg | cavekit-find-on-page.md R1 |
| mojo | find-field-then-frame | **pass** | 10 ok, 0 failed | WAIT ok 35-line: [jihad-bs] notify: find-result: {"index":1,"total":7,"more":false,"wrapped":true} (pushed) | cavekit-find-on-page.md R2, R4 |
| mojo | find-field-two | **pass** | 24 ok, 0 failed | CHECK ok 68-probe-has: the probe's answer holds [sel0/zebra]; frames: kept/mojo-find-field-two-second-in-field_.jpg | cavekit-find-on-page.md R2, R3, R4 |
| mojo | find-hold-menu | **pass** | 8 ok, 0 failed | CHECK ok 23-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused) | cavekit-find-on-page.md R1 |
| mojo | find-navigate | **pass** | 9 ok, 0 failed | CHECK ok 24-url: load done uri=http://192.168.1.245:8077/jihad-card-events.html; frames: kept/mojo-find-navigate-new-page_.jpg | cavekit-find-on-page.md R5 |
| mojo | find-none | **pass** | 6 ok, 0 failed | WAIT ok 23-line: [jihad-bs] js-console (no source):0:0 page: find: cleared; frames: kept/mojo-find-none-no-matches_.jpg | cavekit-find-on-page.md R4 |
| mojo | find-own-pages | **pass** | 15 ok, 0 failed | WAIT ok 38-line: [jihad-bs] js-console (no source):0:0 page: find: cleared; frames: kept/mojo-find-own-pages-own-page_.jpg | cavekit-find-on-page.md R1 |
| mojo | find-reopen | **pass** | 22 ok, 0 failed | WAIT ok 61-line: [jihad-bs] js-console (no source):0:0 page: find: cleared; frames: kept/mojo-find-reopen-dark-band_.jpg, kept/mojo-find-reopen-reopened_.jpg | cavekit-find-on-page.md R2, R5 |
| mojo | find-steps | **pass** | 19 ok, 0 failed | CHECK ok 57-probe-lacks: the probe's answer lacks [/y=0/]; frames: kept/mojo-find-steps-went-round-back_.jpg, kept/mojo-find-steps-after-done_.jpg | cavekit-find-on-page.md R1, R2, R3, R4, R5 |
| mojo | find-text | **pass** | 11 ok, 0 failed | WAIT ok 32-line: [jihad-bs] notify: find-result: {"index":7,"total":7,"more":false,"wrapped":false} (pushed) | cavekit-find-on-page.md R2, R4 |

## The device at the end

```
DEVICE ok job-enyo: (50139/230160808) jihad (start) running, process 9578
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (50148/445405842) jihad-mochi (start) running, process 19795
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (50155/698097545) jihad-mojo (start) running, process 30957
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
DEVICE ok overall: 46% of /tmp used
```

## Every test's lines

### enyo / appmenu-find — pass

    enyo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +3 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 113 landed on document y 31)
    WAIT ok 10-differs 0,30,300,180
    WAIT ok 11-still 0,30,300,180
    CHECK ok 13-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 17-log: [jihad-bs] find (9 bytes) -> 1

### enyo / find-ctrl-f — pass

    enyo card on http://192.168.1.245:8077/jihad-find.html: connected at +2 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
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

### enyo / find-field-then-frame — pass

    enyo card on http://192.168.1.245:8077/jihad-find.html?field=zebra&v=1: connected at +2 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the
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

    enyo card on http://192.168.1.245:8077/jihad-find.html?field=two&email=1&v=1: connected at +2 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane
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

    enyo card on http://192.168.1.245:8077/jihad-find.html: connected at +2 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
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

    enyo card on http://192.168.1.245:8077/jihad-find.html: connected at +2 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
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

    enyo card on http://192.168.1.245:8077/jihad-find.html: connected at +2 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 133 landed on document y 51)
    WAIT ok 12-differs 0,30,300,180
    WAIT ok 13-still 0,30,300,180
    CHECK ok 16-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 18-line: [jihad-bs] find (4 bytes) -> 0
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":0,"total":0,"more":false,"wrapped":false} (pushed)
    WAIT ok 23-line: [jihad-bs] js-console (no source):0:0 page: find: cleared

### enyo / find-own-pages — pass

    enyo card on about:settings: connected at +2 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITOR)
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

    enyo card on http://192.168.1.245:8077/jihad-find.html: connected at +2 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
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

    enyo card on http://192.168.1.245:8077/jihad-find.html: connected at +2 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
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

    enyo card on http://192.168.1.245:8077/jihad-find.html: connected at +3 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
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

### mochi / appmenu-find — pass

    mochi card on http://192.168.1.245:8077/jihad-card-events.html: connected at +3 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 109 landed on document y 31)
    WAIT ok 10-differs 0,30,300,180
    WAIT ok 11-still 0,30,300,180
    CHECK ok 13-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 17-log: [jihad-bs] find (9 bytes) -> 1

### mochi / find-ctrl-f — pass

    mochi card on http://192.168.1.245:8077/jihad-find.html: connected at +3 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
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

### mochi / find-field-then-frame — pass

    mochi card on http://192.168.1.245:8077/jihad-find.html?field=zebra&v=1: connected at +3 s, load done at +7 s, 4 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (th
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

    mochi card on http://192.168.1.245:8077/jihad-find.html?field=two&email=1&v=1: connected at +2 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lan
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

    mochi card on http://192.168.1.245:8077/jihad-find.html: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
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

    mochi card on http://192.168.1.245:8077/jihad-find.html: connected at +2 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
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

    mochi card on http://192.168.1.245:8077/jihad-find.html: connected at +1 s, load done at +6 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 129 landed on document y 51)
    WAIT ok 12-differs 0,30,300,180
    WAIT ok 13-still 0,30,300,180
    CHECK ok 16-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 18-line: [jihad-bs] find (4 bytes) -> 0
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":0,"total":0,"more":false,"wrapped":false} (pushed)
    WAIT ok 23-line: [jihad-bs] js-console (no source):0:0 page: find: cleared

### mochi / find-own-pages — pass

    mochi card on about:settings: connected at +1 s, load done at +6 s, 7 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITOR)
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

    mochi card on http://192.168.1.245:8077/jihad-find.html: connected at +1 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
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

    mochi card on http://192.168.1.245:8077/jihad-find.html: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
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

### mojo / appmenu-find — pass

    mojo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +3 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 104 landed on document y 31)
    WAIT ok 10-differs 0,30,300,180
    WAIT ok 11-still 0,30,300,180
    CHECK ok 13-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 17-log: [jihad-bs] find (9 bytes) -> 1

### mojo / find-ctrl-f — pass

    mojo card on http://192.168.1.245:8077/jihad-find.html: connected at +2 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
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

### mojo / find-field-then-frame — pass

    mojo card on http://192.168.1.245:8077/jihad-find.html?field=zebra&v=1: connected at +2 s, load done at +7 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 124 landed on document y 51)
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

### mojo / find-field-two — pass

    mojo card on http://192.168.1.245:8077/jihad-find.html?field=two&email=1&v=1: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane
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

    mojo card on http://192.168.1.245:8077/jihad-find.html: connected at +1 s, load done at +5 s, 6 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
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

    mojo card on http://192.168.1.245:8077/jihad-find.html: connected at +2 s, load done at +6 s, 3 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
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

    mojo card on http://192.168.1.245:8077/jihad-find.html: connected at +1 s, load done at +6 s, 7 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 124 landed on document y 51)
    WAIT ok 12-differs 0,30,300,180
    WAIT ok 13-still 0,30,300,180
    CHECK ok 16-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 18-line: [jihad-bs] find (4 bytes) -> 0
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":0,"total":0,"more":false,"wrapped":false} (pushed)
    WAIT ok 23-line: [jihad-bs] js-console (no source):0:0 page: find: cleared

### mojo / find-own-pages — pass

    mojo card on about:settings: connected at +1 s, load done at +6 s, 7 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITOR)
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

### mojo / find-reopen — pass

    mojo card on http://192.168.1.245:8077/jihad-find.html: connected at +1 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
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
    WAIT ok 57-line: [jihad-bs] find (4 bytes) -> 1
    WAIT ok 58-line: [jihad-bs] notify: find-result: {"index":1,"total":1,"more":false,"wrapped":false} (pushed)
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

