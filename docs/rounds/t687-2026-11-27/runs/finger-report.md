# Finger suite report — 2026-11-27T23:48:08

Shells: enyo, mochi, mojo. Scripts: 1. 1518 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | image-menu-daemon | **fail** | 6 ok, 16 failed | CHECK FAIL 31-wait-line: no line inject imageinfo 340 575 -> image 200x150 image/svg.xml data=0 srclen=40 within the bound / CHECK FAIL 33-wait-line: no line inject imageinfo 600 900 -> none within the bound / CHECK FAIL 35-wait-line: no line saveImage q=-1: saved (73 bytes) within the bound / CHECK; frames: kept/enyo-image-menu-daemon-page_.jpg, kept/enyo-image-menu-daemon-31-wait-line_.jpg, kept/enyo-image-menu-daemon-33-wait-line_.jpg, kept/enyo-image-menu-daemon-35-wait-line_.jpg, kept/enyo-image-menu-daemon-37-wait-line_.jpg, kept/enyo-image-menu-daemon-39-wait-line_.jpg, kept/enyo-image-menu-daemon-41-wait-line_.jpg, kept/enyo-image-menu-daemon-43-wait-line_.jpg, kept/enyo-image-menu-daemon-45-wait-line_.jpg, kept/enyo-image-menu-daemon-46-probe_.jpg, kept/enyo-image-menu-daemon-47-probe-has_.jpg, kept/enyo-image-menu-daemon-49-wait-line_.jpg, kept/enyo-image-menu-daemon-50-wait-text_.jpg, kept/enyo-image-menu-daemon-51-wait-text_.jpg, kept/enyo-image-menu-daemon-52-probe_.jpg, kept/enyo-image-menu-daemon-53-probe-has_.jpg, kept/enyo-image-menu-daemon-55-wait-text_.jpg | cavekit-image-menu.md R4 |
| mochi | image-menu-daemon | **fail** | 6 ok, 16 failed | CHECK FAIL 31-wait-line: no line inject imageinfo 340 575 -> image 200x150 image/svg.xml data=0 srclen=40 within the bound / CHECK FAIL 33-wait-line: no line inject imageinfo 600 900 -> none within the bound / CHECK FAIL 35-wait-line: no line saveImage q=-1: saved (73 bytes) within the bound / CHECK; frames: kept/mochi-image-menu-daemon-page_.jpg, kept/mochi-image-menu-daemon-31-wait-line_.jpg, kept/mochi-image-menu-daemon-33-wait-line_.jpg, kept/mochi-image-menu-daemon-35-wait-line_.jpg, kept/mochi-image-menu-daemon-37-wait-line_.jpg, kept/mochi-image-menu-daemon-39-wait-line_.jpg, kept/mochi-image-menu-daemon-41-wait-line_.jpg, kept/mochi-image-menu-daemon-43-wait-line_.jpg, kept/mochi-image-menu-daemon-45-wait-line_.jpg, kept/mochi-image-menu-daemon-46-probe_.jpg, kept/mochi-image-menu-daemon-47-probe-has_.jpg, kept/mochi-image-menu-daemon-49-wait-line_.jpg, kept/mochi-image-menu-daemon-50-wait-text_.jpg, kept/mochi-image-menu-daemon-51-wait-text_.jpg, kept/mochi-image-menu-daemon-52-probe_.jpg, kept/mochi-image-menu-daemon-53-probe-has_.jpg, kept/mochi-image-menu-daemon-55-wait-text_.jpg | cavekit-image-menu.md R4 |
| mojo | image-menu-daemon | **fail** | 6 ok, 16 failed | CHECK FAIL 31-wait-line: no line inject imageinfo 340 575 -> image 200x150 image/svg.xml data=0 srclen=40 within the bound / CHECK FAIL 33-wait-line: no line inject imageinfo 600 900 -> none within the bound / CHECK FAIL 35-wait-line: no line saveImage q=-1: saved (73 bytes) within the bound / CHECK; frames: kept/mojo-image-menu-daemon-page_.jpg, kept/mojo-image-menu-daemon-31-wait-line_.jpg, kept/mojo-image-menu-daemon-33-wait-line_.jpg, kept/mojo-image-menu-daemon-35-wait-line_.jpg, kept/mojo-image-menu-daemon-37-wait-line_.jpg, kept/mojo-image-menu-daemon-39-wait-line_.jpg, kept/mojo-image-menu-daemon-41-wait-line_.jpg, kept/mojo-image-menu-daemon-43-wait-line_.jpg, kept/mojo-image-menu-daemon-45-wait-line_.jpg, kept/mojo-image-menu-daemon-46-probe_.jpg, kept/mojo-image-menu-daemon-47-probe-has_.jpg, kept/mojo-image-menu-daemon-49-wait-line_.jpg, kept/mojo-image-menu-daemon-50-wait-text_.jpg, kept/mojo-image-menu-daemon-51-wait-text_.jpg, kept/mojo-image-menu-daemon-52-probe_.jpg, kept/mojo-image-menu-daemon-53-probe-has_.jpg, kept/mojo-image-menu-daemon-55-wait-text_.jpg | cavekit-image-menu.md R4 |

## The device at the end

```
DEVICE ok job-enyo: (180623/241794345) jihad (start) running, process 20651
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (180627/707938197) jihad-mochi (start) running, process 5354
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (180632/857863529) jihad-mojo (start) running, process 26910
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
DEVICE FAIL media-scratch: /media/internal/jihad-finger 
DEVICE FAIL overall: 2% of /tmp used
novacom: unexpected EOF from server
```

## Every test's lines

### enyo / image-menu-daemon — fail

    enyo card on http://192.168.1.245:8077/jihad-image-menu.html?v=2: connected at +1 s, load done at +7 s, 11 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 18-text state = [loaded]
    WAIT ok 21-line: [jihad-bs] inject imageinfo 120 175 -> image 2x2 image/png data=0 srclen=44 base=1 title=1 alt=1
    WAIT ok 23-line: [jihad-bs] inject imageinfo 340 175 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=1
    WAIT ok 25-line: [jihad-bs] inject imageinfo 120 375 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=1
    WAIT ok 27-line: [jihad-bs] inject imageinfo 340 375 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=0
    WAIT ok 29-line: [jihad-bs] inject imageinfo 120 575 -> image 8x8 image/png data=1 srclen=418 base=1 title=0 alt=1
    CHECK FAIL 31-wait-line: no line inject imageinfo 340 575 -> image 200x150 image/svg.xml data=0 srclen=40 within the bound
    CHECK FAIL 33-wait-line: no line inject imageinfo 600 900 -> none within the bound
    CHECK FAIL 35-wait-line: no line saveImage q=-1: saved (73 bytes) within the bound
    CHECK FAIL 37-wait-line: no line saveImage q=-1: saved within the bound
    CHECK FAIL 39-wait-line: no line saveImage q=-1: saved (215 bytes) within the bound
    CHECK FAIL 41-wait-line: no line saveImage q=-1: not begun (a folder not the card.s to name) within the bound
    CHECK FAIL 43-wait-line: no line saveImage q=-1: not begun (no image there) within the bound
    CHECK FAIL 45-wait-line: no line copyImage q=-1: on the clipboard within the bound
    CHECK FAIL 46-probe: no answer to the probe richfocus within 30 s
    CHECK FAIL 47-probe-has: the probe's answer [] lacks [focused true]
    CHECK FAIL 49-wait-line: no line paste: the copied picture into a rich editor (pasted) within the bound
    CHECK FAIL 50-wait-text: paste never read paste files=1 type=image/png within the bound
    CHECK FAIL 51-wait-text: richstate never read rich imgs=1 within the bound
    CHECK FAIL 52-probe: no answer to the probe plainfocus within 30 s
    CHECK FAIL 53-probe-has: the probe's answer [] lacks [focused true]
    CHECK FAIL 55-wait-text: richstate never read plain=44 within the bound

### mochi / image-menu-daemon — fail

    mochi card on http://192.168.1.245:8077/jihad-image-menu.html?v=2: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 18-text state = [loaded]
    WAIT ok 21-line: [jihad-bs] inject imageinfo 120 175 -> image 2x2 image/png data=0 srclen=44 base=1 title=1 alt=1
    WAIT ok 23-line: [jihad-bs] inject imageinfo 340 175 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=1
    WAIT ok 25-line: [jihad-bs] inject imageinfo 120 375 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=1
    WAIT ok 27-line: [jihad-bs] inject imageinfo 340 375 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=0
    WAIT ok 29-line: [jihad-bs] inject imageinfo 120 575 -> image 8x8 image/png data=1 srclen=418 base=1 title=0 alt=1
    CHECK FAIL 31-wait-line: no line inject imageinfo 340 575 -> image 200x150 image/svg.xml data=0 srclen=40 within the bound
    CHECK FAIL 33-wait-line: no line inject imageinfo 600 900 -> none within the bound
    CHECK FAIL 35-wait-line: no line saveImage q=-1: saved (73 bytes) within the bound
    CHECK FAIL 37-wait-line: no line saveImage q=-1: saved within the bound
    CHECK FAIL 39-wait-line: no line saveImage q=-1: saved (215 bytes) within the bound
    CHECK FAIL 41-wait-line: no line saveImage q=-1: not begun (a folder not the card.s to name) within the bound
    CHECK FAIL 43-wait-line: no line saveImage q=-1: not begun (no image there) within the bound
    CHECK FAIL 45-wait-line: no line copyImage q=-1: on the clipboard within the bound
    CHECK FAIL 46-probe: no answer to the probe richfocus within 30 s
    CHECK FAIL 47-probe-has: the probe's answer [] lacks [focused true]
    CHECK FAIL 49-wait-line: no line paste: the copied picture into a rich editor (pasted) within the bound
    CHECK FAIL 50-wait-text: paste never read paste files=1 type=image/png within the bound
    CHECK FAIL 51-wait-text: richstate never read rich imgs=1 within the bound
    CHECK FAIL 52-probe: no answer to the probe plainfocus within 30 s
    CHECK FAIL 53-probe-has: the probe's answer [] lacks [focused true]
    CHECK FAIL 55-wait-text: richstate never read plain=44 within the bound

### mojo / image-menu-daemon — fail

    mojo card on http://192.168.1.245:8077/jihad-image-menu.html?v=2: connected at +1 s, load done at +6 s, 6 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 18-text state = [loaded]
    WAIT ok 21-line: [jihad-bs] inject imageinfo 120 175 -> image 2x2 image/png data=0 srclen=44 base=1 title=1 alt=1
    WAIT ok 23-line: [jihad-bs] inject imageinfo 340 175 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=1
    WAIT ok 25-line: [jihad-bs] inject imageinfo 120 375 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=1
    WAIT ok 27-line: [jihad-bs] inject imageinfo 340 375 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=0
    WAIT ok 29-line: [jihad-bs] inject imageinfo 120 575 -> image 8x8 image/png data=1 srclen=418 base=1 title=0 alt=1
    CHECK FAIL 31-wait-line: no line inject imageinfo 340 575 -> image 200x150 image/svg.xml data=0 srclen=40 within the bound
    CHECK FAIL 33-wait-line: no line inject imageinfo 600 900 -> none within the bound
    CHECK FAIL 35-wait-line: no line saveImage q=-1: saved (73 bytes) within the bound
    CHECK FAIL 37-wait-line: no line saveImage q=-1: saved within the bound
    CHECK FAIL 39-wait-line: no line saveImage q=-1: saved (215 bytes) within the bound
    CHECK FAIL 41-wait-line: no line saveImage q=-1: not begun (a folder not the card.s to name) within the bound
    CHECK FAIL 43-wait-line: no line saveImage q=-1: not begun (no image there) within the bound
    CHECK FAIL 45-wait-line: no line copyImage q=-1: on the clipboard within the bound
    CHECK FAIL 46-probe: no answer to the probe richfocus within 30 s
    CHECK FAIL 47-probe-has: the probe's answer [] lacks [focused true]
    CHECK FAIL 49-wait-line: no line paste: the copied picture into a rich editor (pasted) within the bound
    CHECK FAIL 50-wait-text: paste never read paste files=1 type=image/png within the bound
    CHECK FAIL 51-wait-text: richstate never read rich imgs=1 within the bound
    CHECK FAIL 52-probe: no answer to the probe plainfocus within 30 s
    CHECK FAIL 53-probe-has: the probe's answer [] lacks [focused true]
    CHECK FAIL 55-wait-text: richstate never read plain=44 within the bound

