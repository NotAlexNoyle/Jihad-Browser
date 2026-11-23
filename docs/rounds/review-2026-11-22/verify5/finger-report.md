# Finger suite report — 2026-11-23T09:57:27

Shells: enyo, mochi, mojo. Scripts: 7. 1594 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | find-field-done | **pass** | 13 ok, 0 failed | CHECK ok 43-probe-has: the probe's answer holds [sel0]; frames: kept/enyo-find-field-done-field-match_.jpg | cavekit-find-on-page.md R4, R5 |
| enyo | find-field-many | **pass** | 12 ok, 0 failed | CHECK ok 43-probe-has: the probe's answer holds [sel0/end] | cavekit-find-on-page.md R2, R3, R4 |
| enyo | find-field-pick | **pass** | 16 ok, 0 failed | WAIT ok 55-line: [jihad-bs] notify: find-result: {"index":4,"total":8,"more":false,"wrapped":false} (pushed) | cavekit-find-on-page.md R2, R3, R4 |
| enyo | find-field-then-frame | **pass** | 10 ok, 0 failed | WAIT ok 35-line: [jihad-bs] notify: find-result: {"index":1,"total":7,"more":false,"wrapped":true} (pushed) | cavekit-find-on-page.md R2, R4 |
| enyo | find-field-two | **pass** | 24 ok, 0 failed | CHECK ok 68-probe-has: the probe's answer holds [sel0/zebra]; frames: kept/enyo-find-field-two-second-in-field_.jpg | cavekit-find-on-page.md R2, R3, R4 |
| enyo | find-field-word | **fail** | 16 ok, 2 failed | CHECK FAIL 57-wait-line: no line find-result: {'index':6,'total':8 within the bound / CHECK FAIL 59-probe-has: the probe's answer [2-7] lacks [19-24]; frames: kept/enyo-find-field-word-57-wait-line_.jpg, kept/enyo-find-field-word-59-probe-has_.jpg | cavekit-find-on-page.md R2, R3, R4 |
| enyo | find-text | **pass** | 11 ok, 0 failed | WAIT ok 32-line: [jihad-bs] notify: find-result: {"index":7,"total":7,"more":false,"wrapped":false} (pushed) | cavekit-find-on-page.md R2, R4 |
| mochi | find-field-done | **fail** | 12 ok, 1 failed | CHECK FAIL 36-probe-has: the probe's answer [clean libflashplayer.so] lacks [2-7]; frames: kept/mochi-find-field-done-36-probe-has_.jpg, kept/mochi-find-field-done-field-match_.jpg | cavekit-find-on-page.md R4, R5 |
| mochi | find-field-many | **pass** | 12 ok, 0 failed | CHECK ok 43-probe-has: the probe's answer holds [sel0/end] | cavekit-find-on-page.md R2, R3, R4 |
| mochi | find-field-pick | **pass** | 16 ok, 0 failed | WAIT ok 55-line: [jihad-bs] notify: find-result: {"index":4,"total":8,"more":false,"wrapped":false} (pushed) | cavekit-find-on-page.md R2, R3, R4 |
| mochi | find-field-then-frame | **pass** | 10 ok, 0 failed | WAIT ok 35-line: [jihad-bs] notify: find-result: {"index":1,"total":7,"more":false,"wrapped":true} (pushed) | cavekit-find-on-page.md R2, R4 |
| mochi | find-field-two | **pass** | 24 ok, 0 failed | CHECK ok 68-probe-has: the probe's answer holds [sel0/zebra]; frames: kept/mochi-find-field-two-second-in-field_.jpg | cavekit-find-on-page.md R2, R3, R4 |
| mochi | find-field-word | **fail** | 16 ok, 2 failed | CHECK FAIL 57-wait-line: no line find-result: {'index':6,'total':8 within the bound / CHECK FAIL 59-probe-has: the probe's answer [2-7] lacks [19-24]; frames: kept/mochi-find-field-word-57-wait-line_.jpg, kept/mochi-find-field-word-59-probe-has_.jpg | cavekit-find-on-page.md R2, R3, R4 |
| mochi | find-text | **pass** | 11 ok, 0 failed | WAIT ok 32-line: [jihad-bs] notify: find-result: {"index":7,"total":7,"more":false,"wrapped":false} (pushed) | cavekit-find-on-page.md R2, R4 |
| mojo | find-field-done | **pass** | 13 ok, 0 failed | CHECK ok 43-probe-has: the probe's answer holds [sel0]; frames: kept/mojo-find-field-done-field-match_.jpg | cavekit-find-on-page.md R4, R5 |
| mojo | find-field-many | **pass** | 12 ok, 0 failed | CHECK ok 43-probe-has: the probe's answer holds [sel0/end] | cavekit-find-on-page.md R2, R3, R4 |
| mojo | find-field-pick | **pass** | 16 ok, 0 failed | WAIT ok 55-line: [jihad-bs] notify: find-result: {"index":4,"total":8,"more":false,"wrapped":false} (pushed) | cavekit-find-on-page.md R2, R3, R4 |
| mojo | find-field-then-frame | **pass** | 10 ok, 0 failed | WAIT ok 35-line: [jihad-bs] notify: find-result: {"index":1,"total":7,"more":false,"wrapped":true} (pushed) | cavekit-find-on-page.md R2, R4 |
| mojo | find-field-two | **pass** | 24 ok, 0 failed | CHECK ok 68-probe-has: the probe's answer holds [sel0/zebra]; frames: kept/mojo-find-field-two-second-in-field_.jpg | cavekit-find-on-page.md R2, R3, R4 |
| mojo | find-field-word | **fail** | 16 ok, 2 failed | CHECK FAIL 57-wait-line: no line find-result: {'index':6,'total':8 within the bound / CHECK FAIL 59-probe-has: the probe's answer [2-7] lacks [19-24]; frames: kept/mojo-find-field-word-57-wait-line_.jpg, kept/mojo-find-field-word-59-probe-has_.jpg | cavekit-find-on-page.md R2, R3, R4 |
| mojo | find-text | **pass** | 11 ok, 0 failed | WAIT ok 32-line: [jihad-bs] notify: find-result: {"index":7,"total":7,"more":false,"wrapped":false} (pushed) | cavekit-find-on-page.md R2, R4 |

## The device at the end

```
DEVICE ok job-enyo: (135755/377573999) jihad (start) running, process 1710
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (135764/834291922) jihad-mochi (start) running, process 27541
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (135774/410875329) jihad-mojo (start) running, process 22017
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
DEVICE FAIL tmp-dumps: /tmp/readme-enyo-themed.png /tmp/readme-enyo.png /tmp/readme-mochi-themed.png /tmp/readme-mochi.png /tmp/readme-mojo-s0.png /tmp/readme-mojo-s1.png /tmp/readme-mojo-s2.png /tmp/readme-mojo-s3.png /tmp/readme-mojo-s4.png /tmp/readme-mojo-s5.png /tmp/readme-mojo-s6.png /tmp/readme-mojo-s7.png /tmp/readme-mojo-s8.png /tmp/readme-mojo-themed-foot.png /tmp/readme-mojo-themed.png /tmp/readme-mojo.png 
DEVICE ok volume-subscribers: none without its daemon
DEVICE ok media-scratch: none
DEVICE FAIL overall: 58% of /tmp used
novacom: unexpected EOF from server
```

## Every test's lines

### enyo / find-field-done — pass

    enyo card on http://192.168.1.245:8077/jihad-find.html?field=zebra&v=1: connected at +2 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 133 landed on document y 51)
    WAIT ok 15-differs 0,30,300,180
    WAIT ok 16-still 0,30,300,180
    CHECK ok 19-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 21-line: [jihad-bs] find (5 bytes) -> 1
    WAIT ok 22-line: [jihad-bs] notify: find-result: {"index":1,"total":7,"more":false,"wrapped":false} (pushed)
    WAIT ok 25-line: [jihad-bs] js-console (no source):0:0 page: find: 2 of 7
    WAIT ok 28-line: [jihad-bs] js-console (no source):0:0 page: find: 3 of 7
    WAIT ok 31-line: [jihad-bs] js-console (no source):0:0 page: find: 4 of 7
    WAIT ok 34-line: [jihad-bs] js-console (no source):0:0 page: find: 5 of 7
    CHECK ok 36-probe-has: the probe's answer holds [2-7]
    WAIT ok 40-line: [jihad-bs] js-console (no source):0:0 page: find: cleared
    CHECK ok 41-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 43-probe-has: the probe's answer holds [sel0]

### enyo / find-field-many — pass

    enyo card on http://192.168.1.245:8077/jihad-find.html?field=zebra&many=1100&v=1: connected at +2 s, load done at +6 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express 
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 133 landed on document y 51)
    WAIT ok 17-line: [jihad-bs] notify: find-result: {"index":0,"total":873,"more":true,"wrapped":false} (pushed)
    WAIT ok 20-line: [jihad-bs] notify: find-result: {"index":0,"total":419,"more":true,"wrapped":false} (pushed)
    CHECK ok 22-probe-has: the probe's answer holds [sel0|end]
    WAIT ok 25-line: [jihad-bs] notify: find-result: {"index":0,"total":151,"more":true,"wrapped":false} (pushed)
    CHECK ok 26-visible: field on the screen at 16,835-232,867 (the reach ends at 1024, keyboard 0)
    CHECK ok 28-probe-has: the probe's answer holds [2-7]
    WAIT ok 31-line: [jihad-bs] notify: find-result: {"index":0,"total":755,"more":true,"wrapped":false} (pushed)
    CHECK ok 33-probe-has: the probe's answer holds [sel0|dark]
    WAIT ok 36-line: [jihad-bs] notify: find-result: {"index":0,"total":168,"more":true,"wrapped":false} (pushed)
    CHECK ok 38-probe-has: the probe's answer holds [2-7]
    WAIT ok 41-line: [jihad-bs] notify: find-result: {"index":0,"total":781,"more":true,"wrapped":false} (pushed)
    CHECK ok 43-probe-has: the probe's answer holds [sel0|end]

### enyo / find-field-pick — pass

    enyo card on http://192.168.1.245:8077/jihad-find.html?field=zebra&second=1&v=1: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express l
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 133 landed on document y 51)
    CHECK ok 16-probe-has: the probe's answer holds [0-5]
    WAIT ok 18-line: [jihad-bs] notify: find-result: {"index":1,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 21-line: [jihad-bs] notify: find-result: {"index":2,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 24-line: [jihad-bs] notify: find-result: {"index":3,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 27-line: [jihad-bs] notify: find-result: {"index":4,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 30-line: [jihad-bs] notify: find-result: {"index":5,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 33-probe-has: the probe's answer holds [2-7|0]
    WAIT ok 35-line: [jihad-bs] notify: find-result: {"index":6,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 38-probe-has: the probe's answer holds [sel0|0-5]
    WAIT ok 40-line: [jihad-bs] notify: find-result: {"index":7,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 43-probe-has: the probe's answer holds [2-7|0]
    WAIT ok 45-line: [jihad-bs] notify: find-result: {"index":6,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 47-probe-has: the probe's answer holds [sel0|0-5]
    WAIT ok 50-line: [jihad-bs] notify: find-result: {"index":5,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 52-probe-has: the probe's answer holds [2-7|0]
    WAIT ok 55-line: [jihad-bs] notify: find-result: {"index":4,"total":8,"more":false,"wrapped":false} (pushed)

### enyo / find-field-then-frame — pass

    enyo card on http://192.168.1.245:8077/jihad-find.html?field=zebra&v=1: connected at +2 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the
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

    enyo card on http://192.168.1.245:8077/jihad-find.html?field=two&email=1&v=1: connected at +2 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane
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

### enyo / find-field-word — fail

    enyo card on http://192.168.1.245:8077/jihad-find.html?field=two&v=1: connected at +2 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the j
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 133 landed on document y 51)
    WAIT ok 14-line: [jihad-bs] notify: find-result: {"index":1,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 17-line: [jihad-bs] notify: find-result: {"index":2,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 20-line: [jihad-bs] notify: find-result: {"index":3,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 23-line: [jihad-bs] notify: find-result: {"index":4,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 26-line: [jihad-bs] notify: find-result: {"index":5,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 29-probe-has: the probe's answer holds [2-7]
    WAIT ok 31-line: [jihad-bs] notify: find-result: {"index":5,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 33-probe-has: the probe's answer holds [2-6]
    WAIT ok 36-line: [jihad-bs] notify: find-result: {"index":5,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 38-probe-has: the probe's answer holds [2-7]
    WAIT ok 41-line: [jihad-bs] notify: find-result: {"index":6,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 43-probe-has: the probe's answer holds [19-24]
    WAIT ok 46-line: [jihad-bs] notify: find-result: {"index":6,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 48-probe-has: the probe's answer holds [19-23]
    WAIT ok 51-line: [jihad-bs] notify: find-result: {"index":6,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 54-line: [jihad-bs] notify: find-result: {"index":0,"total":0,"more":false,"wrapped":false} (pushed)
    CHECK FAIL 57-wait-line: no line find-result: {'index':6,'total':8 within the bound
    CHECK FAIL 59-probe-has: the probe's answer [2-7] lacks [19-24]

### enyo / find-text — pass

    enyo card on http://192.168.1.245:8077/jihad-find.html: connected at +2 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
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

### mochi / find-field-done — fail

    mochi card on http://192.168.1.245:8077/jihad-find.html?field=zebra&v=1: connected at +2 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (th
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 129 landed on document y 51)
    WAIT ok 15-differs 0,30,300,180
    WAIT ok 16-still 0,30,300,180
    CHECK ok 19-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 21-line: [jihad-bs] find (5 bytes) -> 1
    WAIT ok 22-line: [jihad-bs] notify: find-result: {"index":1,"total":7,"more":false,"wrapped":false} (pushed)
    WAIT ok 25-line: [jihad-bs] js-console (no source):0:0 page: find: 2 of 7
    WAIT ok 28-line: [jihad-bs] js-console (no source):0:0 page: find: 3 of 7
    WAIT ok 31-line: [jihad-bs] js-console (no source):0:0 page: find: 4 of 7
    WAIT ok 34-line: [jihad-bs] js-console (no source):0:0 page: find: 5 of 7
    CHECK FAIL 36-probe-has: the probe's answer [clean libflashplayer.so] lacks [2-7]
    WAIT ok 40-line: [jihad-bs] js-console (no source):0:0 page: find: cleared
    CHECK ok 41-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 43-probe-has: the probe's answer holds [sel0]

### mochi / find-field-many — pass

    mochi card on http://192.168.1.245:8077/jihad-find.html?field=zebra&many=1100&v=1: connected at +1 s, load done at +6 s, 6 content frames at +6 s; the GPU path, frames off the main thread (the express
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 129 landed on document y 51)
    WAIT ok 17-line: [jihad-bs] notify: find-result: {"index":0,"total":736,"more":true,"wrapped":false} (pushed)
    WAIT ok 20-line: [jihad-bs] notify: find-result: {"index":0,"total":784,"more":true,"wrapped":false} (pushed)
    CHECK ok 22-probe-has: the probe's answer holds [sel0|end]
    WAIT ok 25-line: [jihad-bs] notify: find-result: {"index":0,"total":171,"more":true,"wrapped":false} (pushed)
    CHECK ok 26-visible: field on the screen at 16,835-232,867 (the reach ends at 1024, keyboard 0)
    CHECK ok 28-probe-has: the probe's answer holds [2-7]
    WAIT ok 31-line: [jihad-bs] notify: find-result: {"index":0,"total":686,"more":true,"wrapped":false} (pushed)
    CHECK ok 33-probe-has: the probe's answer holds [sel0|dark]
    WAIT ok 36-line: [jihad-bs] notify: find-result: {"index":0,"total":236,"more":true,"wrapped":false} (pushed)
    CHECK ok 38-probe-has: the probe's answer holds [2-7]
    WAIT ok 41-line: [jihad-bs] notify: find-result: {"index":0,"total":678,"more":true,"wrapped":false} (pushed)
    CHECK ok 43-probe-has: the probe's answer holds [sel0|end]

### mochi / find-field-pick — pass

    mochi card on http://192.168.1.245:8077/jihad-find.html?field=zebra&second=1&v=1: connected at +1 s, load done at +6 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express 
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 129 landed on document y 51)
    CHECK ok 16-probe-has: the probe's answer holds [0-5]
    WAIT ok 18-line: [jihad-bs] notify: find-result: {"index":1,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 21-line: [jihad-bs] notify: find-result: {"index":2,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 24-line: [jihad-bs] notify: find-result: {"index":3,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 27-line: [jihad-bs] notify: find-result: {"index":4,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 30-line: [jihad-bs] notify: find-result: {"index":5,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 33-probe-has: the probe's answer holds [2-7|0]
    WAIT ok 35-line: [jihad-bs] notify: find-result: {"index":6,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 38-probe-has: the probe's answer holds [sel0|0-5]
    WAIT ok 40-line: [jihad-bs] notify: find-result: {"index":7,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 43-probe-has: the probe's answer holds [2-7|0]
    WAIT ok 45-line: [jihad-bs] notify: find-result: {"index":6,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 47-probe-has: the probe's answer holds [sel0|0-5]
    WAIT ok 50-line: [jihad-bs] notify: find-result: {"index":5,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 52-probe-has: the probe's answer holds [2-7|0]
    WAIT ok 55-line: [jihad-bs] notify: find-result: {"index":4,"total":8,"more":false,"wrapped":false} (pushed)

### mochi / find-field-then-frame — pass

    mochi card on http://192.168.1.245:8077/jihad-find.html?field=zebra&v=1: connected at +1 s, load done at +6 s, 6 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (th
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

    mochi card on http://192.168.1.245:8077/jihad-find.html?field=two&email=1&v=1: connected at +2 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lan
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 129 landed on document y 51)
    WAIT ok 17-line: [jihad-bs] notify: find-result: {"index":1,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":2,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 21-line: [jihad-bs] notify: find-result: {"index":3,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 23-line: [jihad-bs] notify: find-result: {"index":4,"total":9,"more":false,"wrapped":false} (pushed)
    WAIT ok 25-line: [jihad-bs] notify: find-result: {"index":5,"total":9,"more":false,"wrapped":false} (pushed)
    CHECK ok 26-visible: field on the screen at 16,789-232,821 (the reach ends at 1024, keyboard 0)
    CHECK ok 28-probe-has: the probe's answer holds [2-7]
    WAIT ok 30-line: notify: find-result: {"index":6,"total":9,"more":false,"wrapped":false} (pushed)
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

### mochi / find-field-word — fail

    mochi card on http://192.168.1.245:8077/jihad-find.html?field=two&v=1: connected at +2 s, load done at +7 s, 2 content frames at +37 s; the GPU path, frames off the main thread (the express lane) (the
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 129 landed on document y 51)
    WAIT ok 14-line: [jihad-bs] notify: find-result: {"index":1,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 17-line: [jihad-bs] notify: find-result: {"index":2,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 20-line: [jihad-bs] notify: find-result: {"index":3,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 23-line: [jihad-bs] notify: find-result: {"index":4,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 26-line: [jihad-bs] notify: find-result: {"index":5,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 29-probe-has: the probe's answer holds [2-7]
    WAIT ok 31-line: [jihad-bs] notify: find-result: {"index":5,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 33-probe-has: the probe's answer holds [2-6]
    WAIT ok 36-line: [jihad-bs] notify: find-result: {"index":5,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 38-probe-has: the probe's answer holds [2-7]
    WAIT ok 41-line: [jihad-bs] notify: find-result: {"index":6,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 43-probe-has: the probe's answer holds [19-24]
    WAIT ok 46-line: [jihad-bs] notify: find-result: {"index":6,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 48-probe-has: the probe's answer holds [19-23]
    WAIT ok 51-line: [jihad-bs] notify: find-result: {"index":6,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 54-line: [jihad-bs] notify: find-result: {"index":0,"total":0,"more":false,"wrapped":false} (pushed)
    CHECK FAIL 57-wait-line: no line find-result: {'index':6,'total':8 within the bound
    CHECK FAIL 59-probe-has: the probe's answer [2-7] lacks [19-24]

### mochi / find-text — pass

    mochi card on http://192.168.1.245:8077/jihad-find.html: connected at +1 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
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

### mojo / find-field-done — pass

    mojo card on http://192.168.1.245:8077/jihad-find.html?field=zebra&v=1: connected at +1 s, load done at +6 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 124 landed on document y 51)
    WAIT ok 15-differs 0,30,300,180
    WAIT ok 16-still 0,30,300,180
    CHECK ok 19-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 21-line: [jihad-bs] find (5 bytes) -> 1
    WAIT ok 22-line: [jihad-bs] notify: find-result: {"index":1,"total":7,"more":false,"wrapped":false} (pushed)
    WAIT ok 25-line: [jihad-bs] js-console (no source):0:0 page: find: 2 of 7
    WAIT ok 28-line: [jihad-bs] js-console (no source):0:0 page: find: 3 of 7
    WAIT ok 31-line: [jihad-bs] js-console (no source):0:0 page: find: 4 of 7
    WAIT ok 34-line: [jihad-bs] js-console (no source):0:0 page: find: 5 of 7
    CHECK ok 36-probe-has: the probe's answer holds [2-7]
    WAIT ok 40-line: [jihad-bs] js-console (no source):0:0 page: find: cleared
    CHECK ok 41-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 43-probe-has: the probe's answer holds [sel0]

### mojo / find-field-many — pass

    mojo card on http://192.168.1.245:8077/jihad-find.html?field=zebra&many=1100&v=1: connected at +2 s, load done at +6 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express 
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 124 landed on document y 51)
    WAIT ok 17-line: [jihad-bs] notify: find-result: {"index":0,"total":743,"more":true,"wrapped":false} (pushed)
    WAIT ok 20-line: [jihad-bs] notify: find-result: {"index":0,"total":811,"more":true,"wrapped":false} (pushed)
    CHECK ok 22-probe-has: the probe's answer holds [sel0|end]
    WAIT ok 25-line: [jihad-bs] notify: find-result: {"index":0,"total":172,"more":true,"wrapped":false} (pushed)
    CHECK ok 26-visible: field on the screen at 16,880-232,912 (the reach ends at 1024, keyboard 0)
    CHECK ok 28-probe-has: the probe's answer holds [2-7]
    WAIT ok 31-line: [jihad-bs] notify: find-result: {"index":0,"total":757,"more":true,"wrapped":false} (pushed)
    CHECK ok 33-probe-has: the probe's answer holds [sel0|dark]
    WAIT ok 36-line: [jihad-bs] notify: find-result: {"index":0,"total":244,"more":true,"wrapped":false} (pushed)
    CHECK ok 38-probe-has: the probe's answer holds [2-7]
    WAIT ok 41-line: [jihad-bs] notify: find-result: {"index":0,"total":697,"more":true,"wrapped":false} (pushed)
    CHECK ok 43-probe-has: the probe's answer holds [sel0|end]

### mojo / find-field-pick — pass

    mojo card on http://192.168.1.245:8077/jihad-find.html?field=zebra&second=1&v=1: connected at +1 s, load done at +6 s, 2 content frames at +36 s; the GPU path, frames off the main thread (the express 
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 124 landed on document y 51)
    CHECK ok 16-probe-has: the probe's answer holds [0-5]
    WAIT ok 18-line: [jihad-bs] notify: find-result: {"index":1,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 21-line: [jihad-bs] notify: find-result: {"index":2,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 24-line: [jihad-bs] notify: find-result: {"index":3,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 27-line: [jihad-bs] notify: find-result: {"index":4,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 30-line: [jihad-bs] notify: find-result: {"index":5,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 33-probe-has: the probe's answer holds [2-7|0]
    WAIT ok 35-line: [jihad-bs] notify: find-result: {"index":6,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 38-probe-has: the probe's answer holds [sel0|0-5]
    WAIT ok 40-line: [jihad-bs] notify: find-result: {"index":7,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 43-probe-has: the probe's answer holds [2-7|0]
    WAIT ok 45-line: [jihad-bs] notify: find-result: {"index":6,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 47-probe-has: the probe's answer holds [sel0|0-5]
    WAIT ok 50-line: [jihad-bs] notify: find-result: {"index":5,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 52-probe-has: the probe's answer holds [2-7|0]
    WAIT ok 55-line: [jihad-bs] notify: find-result: {"index":4,"total":8,"more":false,"wrapped":false} (pushed)

### mojo / find-field-then-frame — pass

    mojo card on http://192.168.1.245:8077/jihad-find.html?field=zebra&v=1: connected at +1 s, load done at +6 s, 6 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the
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

    mojo card on http://192.168.1.245:8077/jihad-find.html?field=two&email=1&v=1: connected at +1 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane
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

### mojo / find-field-word — fail

    mojo card on http://192.168.1.245:8077/jihad-find.html?field=two&v=1: connected at +1 s, load done at +6 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the j
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 124 landed on document y 51)
    WAIT ok 14-line: [jihad-bs] notify: find-result: {"index":1,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 17-line: [jihad-bs] notify: find-result: {"index":2,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 20-line: [jihad-bs] notify: find-result: {"index":3,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 23-line: [jihad-bs] notify: find-result: {"index":4,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 26-line: [jihad-bs] notify: find-result: {"index":5,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 29-probe-has: the probe's answer holds [2-7]
    WAIT ok 31-line: [jihad-bs] notify: find-result: {"index":5,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 33-probe-has: the probe's answer holds [2-6]
    WAIT ok 36-line: [jihad-bs] notify: find-result: {"index":5,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 38-probe-has: the probe's answer holds [2-7]
    WAIT ok 41-line: [jihad-bs] notify: find-result: {"index":6,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 43-probe-has: the probe's answer holds [19-24]
    WAIT ok 46-line: [jihad-bs] notify: find-result: {"index":6,"total":8,"more":false,"wrapped":false} (pushed)
    CHECK ok 48-probe-has: the probe's answer holds [19-23]
    WAIT ok 51-line: [jihad-bs] notify: find-result: {"index":6,"total":8,"more":false,"wrapped":false} (pushed)
    WAIT ok 54-line: [jihad-bs] notify: find-result: {"index":0,"total":0,"more":false,"wrapped":false} (pushed)
    CHECK FAIL 57-wait-line: no line find-result: {'index':6,'total':8 within the bound
    CHECK FAIL 59-probe-has: the probe's answer [2-7] lacks [19-24]

### mojo / find-text — pass

    mojo card on http://192.168.1.245:8077/jihad-find.html: connected at +1 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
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

