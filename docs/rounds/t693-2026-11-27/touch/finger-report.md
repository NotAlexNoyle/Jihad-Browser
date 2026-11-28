# Finger suite report — 2026-11-28T04:47:28

Shells: enyo, mochi, mojo. Scripts: 2. 392 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | image-menu-touch-probe-link | **pass** | 1 ok, 0 failed | WAIT ok 10-text state = [loaded]; frames: kept/enyo-image-menu-touch-probe-link-linked-menu_-screen.jpg | cavekit-image-menu.md R1 |
| enyo | image-menu-touch-probe | **pass** | 1 ok, 0 failed | WAIT ok 12-text state = [loaded]; frames: kept/enyo-image-menu-touch-probe-plain-menu_-screen.jpg, kept/enyo-image-menu-touch-probe-plain-gone_-screen.jpg, kept/enyo-image-menu-touch-probe-frame-menu_-screen.jpg | cavekit-image-menu.md R1 |
| mochi | image-menu-touch-probe-link | **pass** | 1 ok, 0 failed | WAIT ok 10-text state = [loaded]; frames: kept/mochi-image-menu-touch-probe-link-linked-menu_-screen.jpg | cavekit-image-menu.md R1 |
| mochi | image-menu-touch-probe | **pass** | 1 ok, 0 failed | WAIT ok 12-text state = [loaded]; frames: kept/mochi-image-menu-touch-probe-plain-menu_-screen.jpg, kept/mochi-image-menu-touch-probe-plain-gone_-screen.jpg, kept/mochi-image-menu-touch-probe-frame-menu_-screen.jpg | cavekit-image-menu.md R1 |
| mojo | image-menu-touch-probe-link | **pass** | 1 ok, 0 failed | WAIT ok 10-text state = [loaded]; frames: kept/mojo-image-menu-touch-probe-link-linked-menu_-screen.jpg | cavekit-image-menu.md R1 |
| mojo | image-menu-touch-probe | **pass** | 1 ok, 0 failed | WAIT ok 12-text state = [loaded]; frames: kept/mojo-image-menu-touch-probe-plain-menu_-screen.jpg, kept/mojo-image-menu-touch-probe-plain-gone_-screen.jpg, kept/mojo-image-menu-touch-probe-frame-menu_-screen.jpg | cavekit-image-menu.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (197458/21503975) jihad (start) running, process 15331
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (197463/259134344) jihad-mochi (start) running, process 21726
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (197467/915755528) jihad-mojo (start) running, process 28136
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

### enyo / image-menu-touch-probe-link — pass

    enyo card on http://192.168.1.245:8079/?v=2: connected at +2 s, load done at +8 s, 19 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITO
    WAIT ok 10-text state = [loaded]

### enyo / image-menu-touch-probe — pass

    enyo card on http://192.168.1.245:8077/jihad-image-menu.html?v=3: connected at +2 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 12-text state = [loaded]

### mochi / image-menu-touch-probe-link — pass

    mochi card on http://192.168.1.245:8079/?v=2: connected at +1 s, load done at +7 s, 20 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSIT
    WAIT ok 10-text state = [loaded]

### mochi / image-menu-touch-probe — pass

    mochi card on http://192.168.1.245:8077/jihad-image-menu.html?v=3: connected at +1 s, load done at +6 s, 6 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 12-text state = [loaded]

### mojo / image-menu-touch-probe-link — pass

    mojo card on http://192.168.1.245:8079/?v=2: connected at +1 s, load done at +6 s, 11 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITO
    WAIT ok 10-text state = [loaded]

### mojo / image-menu-touch-probe — pass

    mojo card on http://192.168.1.245:8077/jihad-image-menu.html?v=3: connected at +1 s, load done at +6 s, 6 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 12-text state = [loaded]

