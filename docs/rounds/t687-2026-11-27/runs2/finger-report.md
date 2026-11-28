# Finger suite report — 2026-11-28T05:42:21

Shells: enyo, mochi, mojo. Scripts: 1. 286 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | image-menu-daemon | **fail** | 18 ok, 2 failed | CHECK FAIL 50-wait-text: paste never read paste files=1 type=image/png within the bound / CHECK FAIL 51-wait-text: richstate never read rich imgs=1 within the bound; frames: kept/enyo-image-menu-daemon-page_.jpg, kept/enyo-image-menu-daemon-50-wait-text_.jpg, kept/enyo-image-menu-daemon-51-wait-text_.jpg | cavekit-image-menu.md R4 |
| mochi | image-menu-daemon | **fail** | 18 ok, 2 failed | CHECK FAIL 50-wait-text: paste never read paste files=1 type=image/png within the bound / CHECK FAIL 51-wait-text: richstate never read rich imgs=1 within the bound; frames: kept/mochi-image-menu-daemon-page_.jpg, kept/mochi-image-menu-daemon-50-wait-text_.jpg, kept/mochi-image-menu-daemon-51-wait-text_.jpg | cavekit-image-menu.md R4 |
| mojo | image-menu-daemon | **fail** | 18 ok, 2 failed | CHECK FAIL 50-wait-text: paste never read paste files=1 type=image/png within the bound / CHECK FAIL 51-wait-text: richstate never read rich imgs=1 within the bound; frames: kept/mojo-image-menu-daemon-page_.jpg, kept/mojo-image-menu-daemon-50-wait-text_.jpg, kept/mojo-image-menu-daemon-51-wait-text_.jpg | cavekit-image-menu.md R4 |

## The device at the end

```
DEVICE ok job-enyo: (200644/559817580) jihad (start) running, process 27917
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (200649/134905725) jihad-mochi (start) running, process 32303
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (200653/666430911) jihad-mojo (start) running, process 4163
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
DEVICE FAIL tmp-dumps: /tmp/fl-restart.png 
DEVICE ok volume-subscribers: none without its daemon
DEVICE ok media-scratch: none
DEVICE FAIL overall: 47% of /tmp used
novacom: unexpected EOF from server
```

## Every test's lines

### enyo / image-menu-daemon — fail

    enyo card on http://192.168.1.245:8077/jihad-image-menu.html?v=2: connected at +3 s, load done at +7 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 18-text state = [loaded]
    WAIT ok 21-line: [jihad-bs] inject imageinfo 120 175 -> image 2x2 image/png data=0 srclen=44 base=1 title=1 alt=1
    WAIT ok 23-line: [jihad-bs] inject imageinfo 340 175 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=1
    WAIT ok 25-line: [jihad-bs] inject imageinfo 120 375 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=1
    WAIT ok 27-line: [jihad-bs] inject imageinfo 340 375 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=0
    WAIT ok 29-line: [jihad-bs] inject imageinfo 120 575 -> image 8x8 image/png data=1 srclen=418 base=1 title=0 alt=1
    WAIT ok 31-line: [jihad-bs] inject imageinfo 340 575 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=0
    WAIT ok 33-line: [jihad-bs] inject imageinfo 600 900 -> none 0x0  data=0 srclen=0 base=0 title=0 alt=0
    WAIT ok 35-line: [jihad-bs] saveImage q=-1: saved (73 bytes) in the folder asked, shown, a name of 18 characters
    WAIT ok 37-line: [jihad-bs] saveImage q=-1: saved (296 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 39-line: [jihad-bs] saveImage q=-1: saved (215 bytes) in the folder asked, shown, a name of 14 characters
    WAIT ok 41-line: [jihad-bs] saveImage q=-1: not begun (a folder not the card's to name)
    WAIT ok 43-line: [jihad-bs] saveImage q=-1: not begun (no image there)
    WAIT ok 45-line: [jihad-bs] copyImage q=-1: on the clipboard
    CHECK ok 47-probe-has: the probe's answer holds [focused true]
    WAIT ok 49-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    CHECK FAIL 50-wait-text: paste never read paste files=1 type=image/png within the bound
    CHECK FAIL 51-wait-text: richstate never read rich imgs=1 within the bound
    CHECK ok 53-probe-has: the probe's answer holds [focused true]
    WAIT ok 55-text richstate = [rich imgs=0 text=0 plain=44]

### mochi / image-menu-daemon — fail

    mochi card on http://192.168.1.245:8077/jihad-image-menu.html?v=2: connected at +1 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 18-text state = [loaded]
    WAIT ok 21-line: [jihad-bs] inject imageinfo 120 175 -> image 2x2 image/png data=0 srclen=44 base=1 title=1 alt=1
    WAIT ok 23-line: [jihad-bs] inject imageinfo 340 175 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=1
    WAIT ok 25-line: [jihad-bs] inject imageinfo 120 375 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=1
    WAIT ok 27-line: [jihad-bs] inject imageinfo 340 375 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=0
    WAIT ok 29-line: [jihad-bs] inject imageinfo 120 575 -> image 8x8 image/png data=1 srclen=418 base=1 title=0 alt=1
    WAIT ok 31-line: [jihad-bs] inject imageinfo 340 575 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=0
    WAIT ok 33-line: [jihad-bs] inject imageinfo 600 900 -> none 0x0  data=0 srclen=0 base=0 title=0 alt=0
    WAIT ok 35-line: [jihad-bs] saveImage q=-1: saved (73 bytes) in the folder asked, shown, a name of 18 characters
    WAIT ok 37-line: [jihad-bs] saveImage q=-1: saved (296 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 39-line: [jihad-bs] saveImage q=-1: saved (215 bytes) in the folder asked, shown, a name of 14 characters
    WAIT ok 41-line: [jihad-bs] saveImage q=-1: not begun (a folder not the card's to name)
    WAIT ok 43-line: [jihad-bs] saveImage q=-1: not begun (no image there)
    WAIT ok 45-line: [jihad-bs] copyImage q=-1: on the clipboard
    CHECK ok 47-probe-has: the probe's answer holds [focused true]
    WAIT ok 49-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    CHECK FAIL 50-wait-text: paste never read paste files=1 type=image/png within the bound
    CHECK FAIL 51-wait-text: richstate never read rich imgs=1 within the bound
    CHECK ok 53-probe-has: the probe's answer holds [focused true]
    WAIT ok 55-text richstate = [rich imgs=0 text=0 plain=44]

### mojo / image-menu-daemon — fail

    mojo card on http://192.168.1.245:8077/jihad-image-menu.html?v=2: connected at +1 s, load done at +6 s, 10 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 18-text state = [loaded]
    WAIT ok 21-line: [jihad-bs] inject imageinfo 120 175 -> image 2x2 image/png data=0 srclen=44 base=1 title=1 alt=1
    WAIT ok 23-line: [jihad-bs] inject imageinfo 340 175 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=1
    WAIT ok 25-line: [jihad-bs] inject imageinfo 120 375 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=1
    WAIT ok 27-line: [jihad-bs] inject imageinfo 340 375 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=0
    WAIT ok 29-line: [jihad-bs] inject imageinfo 120 575 -> image 8x8 image/png data=1 srclen=418 base=1 title=0 alt=1
    WAIT ok 31-line: [jihad-bs] inject imageinfo 340 575 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=0
    WAIT ok 33-line: [jihad-bs] inject imageinfo 600 900 -> none 0x0  data=0 srclen=0 base=0 title=0 alt=0
    WAIT ok 35-line: [jihad-bs] saveImage q=-1: saved (73 bytes) in the folder asked, shown, a name of 18 characters
    WAIT ok 37-line: [jihad-bs] saveImage q=-1: saved (296 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 39-line: [jihad-bs] saveImage q=-1: saved (215 bytes) in the folder asked, shown, a name of 14 characters
    WAIT ok 41-line: [jihad-bs] saveImage q=-1: not begun (a folder not the card's to name)
    WAIT ok 43-line: [jihad-bs] saveImage q=-1: not begun (no image there)
    WAIT ok 45-line: [jihad-bs] copyImage q=-1: on the clipboard
    CHECK ok 47-probe-has: the probe's answer holds [focused true]
    WAIT ok 49-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    CHECK FAIL 50-wait-text: paste never read paste files=1 type=image/png within the bound
    CHECK FAIL 51-wait-text: richstate never read rich imgs=1 within the bound
    CHECK ok 53-probe-has: the probe's answer holds [focused true]
    WAIT ok 55-text richstate = [rich imgs=0 text=0 plain=44]

