# Finger suite report — 2026-11-23T03:24:59

Shells: mojo. Scripts: 1. 99 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | find-reopen | **pass** | 22 ok, 0 failed | WAIT ok 61-line: [jihad-bs] js-console (no source):0:0 page: find: cleared; frames: kept/mojo-find-reopen-dark-band_.jpg, kept/mojo-find-reopen-reopened_.jpg | cavekit-find-on-page.md R2, R5 |

## The device at the end

```
DEVICE ok job-enyo: (110727/105893810) jihad (start) running, process 20707
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (110731/145764476) jihad-mochi (start) running, process 13492
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (110735/601483883) jihad-mojo (start) running, process 26507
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
DEVICE ok overall: 48% of /tmp used
```

## Every test's lines

### mojo / find-reopen — pass

    mojo card on http://192.168.1.245:8077/jihad-find.html: connected at +1 s, load done at +5 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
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

