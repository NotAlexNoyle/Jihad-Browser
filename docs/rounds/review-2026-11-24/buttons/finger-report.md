# Finger suite report — 2026-11-25T01:08:43

Shells: mochi, enyo, mojo. Scripts: 1. 229 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | chrome-buttons | **pass** | 6 ok, 0 failed | WAIT ok 22-differs 0,100,756,700; frames: kept/mochi-chrome-buttons-after-reload_.jpg, kept/mochi-chrome-buttons-new-card_.jpg | cavekit-device-build.md R4 |
| enyo | chrome-buttons | **pass** | 6 ok, 0 failed | WAIT ok 22-differs 0,100,756,700; frames: kept/enyo-chrome-buttons-after-reload_.jpg, kept/enyo-chrome-buttons-new-card_.jpg | cavekit-device-build.md R4 |
| mojo | chrome-buttons | **pass** | 6 ok, 0 failed | WAIT ok 22-differs 0,100,756,700; frames: kept/mojo-chrome-buttons-after-reload_.jpg, kept/mojo-chrome-buttons-new-card_.jpg | cavekit-device-build.md R4 |

## The device at the end

```
DEVICE ok job-enyo: (49726/834390370) jihad (start) running, process 26434
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (49733/615288443) jihad-mochi (start) running, process 22933
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (49739/227807109) jihad-mojo (start) running, process 30464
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

### mochi / chrome-buttons — pass

    mochi card on http://192.168.1.245:8077/jihad-long-static.html: connected at +2 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's J
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 178 landed on document y 100)
    WAIT ok 9-load
    CHECK ok 12-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 15-url: https://lite.duckduckgo.com/lite/
    WAIT ok 17-url: http://192.168.1.245:8077/jihad-long-static.html
    WAIT ok 19-url: https://lite.duckduckgo.com/lite/
    WAIT ok 22-differs 0,100,756,700

### enyo / chrome-buttons — pass

    enyo card on http://192.168.1.245:8077/jihad-long-static.html: connected at +2 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 182 landed on document y 100)
    WAIT ok 9-load
    CHECK ok 12-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 15-url: https://lite.duckduckgo.com/lite/
    WAIT ok 17-url: http://192.168.1.245:8077/jihad-long-static.html
    WAIT ok 19-url: https://lite.duckduckgo.com/lite/
    WAIT ok 22-differs 0,100,756,700

### mojo / chrome-buttons — pass

    mojo card on http://192.168.1.245:8077/jihad-long-static.html: connected at +3 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 173 landed on document y 100)
    WAIT ok 9-load
    CHECK ok 12-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 15-url: https://lite.duckduckgo.com/lite/
    WAIT ok 17-url: http://192.168.1.245:8077/jihad-long-static.html
    WAIT ok 19-url: https://lite.duckduckgo.com/lite/
    WAIT ok 22-differs 0,100,756,700

