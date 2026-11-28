# Finger suite report — 2026-11-28T02:39:40

Shells: enyo, mochi, mojo. Scripts: 1. 195 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | image-menu-kinds | **pass** | 18 ok, 0 failed | WAIT ok 53-line: [jihad-bs] saveImage q=-1: saved (364 bytes) in the folder asked, shown, a name of 19 characters; frames: kept/enyo-image-menu-kinds-page_.jpg | cavekit-image-menu.md R4 |
| mochi | image-menu-kinds | **pass** | 18 ok, 0 failed | WAIT ok 53-line: [jihad-bs] saveImage q=-1: saved (364 bytes) in the folder asked, shown, a name of 19 characters; frames: kept/mochi-image-menu-kinds-page_.jpg | cavekit-image-menu.md R4 |
| mojo | image-menu-kinds | **pass** | 18 ok, 0 failed | WAIT ok 53-line: [jihad-bs] saveImage q=-1: saved (364 bytes) in the folder asked, shown, a name of 19 characters; frames: kept/mojo-image-menu-kinds-page_.jpg | cavekit-image-menu.md R4 |

## The device at the end

```
DEVICE ok job-enyo: (189591/428770535) jihad (start) running, process 20882
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (189598/50743126) jihad-mochi (start) running, process 24282
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (189602/175550978) jihad-mojo (start) running, process 27541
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
DEVICE ok overall: 3% of /tmp used
```

## Every test's lines

### enyo / image-menu-kinds — pass

    enyo card on http://192.168.1.245:8079/?v=1: connected at +3 s, load done at +9 s, 15 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITO
    WAIT ok 18-text state = [loaded]
    WAIT ok 21-line: [jihad-bs] inject imageinfo 120 175 -> image 64x48 image/png data=0 srclen=39 base=1 title=0 alt=1
    WAIT ok 23-line: [jihad-bs] inject imageinfo 340 175 -> image 32x24 image/png data=0 srclen=67 base=1 title=0 alt=1
    WAIT ok 25-line: [jihad-bs] inject imageinfo 120 375 -> image 64x48 image/png data=0 srclen=39 base=1 title=0 alt=1
    WAIT ok 27-line: [jihad-bs] inject imageinfo 340 375 -> image 64x48 image/gif data=0 srclen=38 base=1 title=0 alt=1
    WAIT ok 29-line: [jihad-bs] inject imageinfo 120 575 -> image 6000x4000 image/png data=0 srclen=39 base=1 title=0 alt=1
    WAIT ok 31-line: [jihad-bs] inject imageinfo 340 575 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=0
    WAIT ok 33-line: [jihad-bs] inject imageinfo 120 775 -> image 64x48 image/png data=0 srclen=41 base=1 title=0 alt=1
    WAIT ok 35-line: [jihad-bs] inject imageinfo 340 775 -> image 64x48 image/png data=0 srclen=51 base=1 title=0 alt=1
    WAIT ok 37-line: [jihad-bs] saveImage q=-1: saved (174 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 39-line: [jihad-bs] saveImage q=-1: saved (174 bytes) in the folder asked, shown, a name of 11 characters
    WAIT ok 41-line: [jihad-bs] saveImage q=-1: saved (106 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 43-line: [jihad-bs] saveImage q=-1: saved (313 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 45-line: [jihad-bs] saveImage q=-1: saved (561 bytes) in the folder asked, shown, a name of 8 characters
    WAIT ok 47-line: [jihad-bs] saveImage q=-1: saved (79895 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 49-line: [jihad-bs] saveImage q=-1: saved (215 bytes) in the folder asked, shown, a name of 14 characters
    WAIT ok 51-line: [jihad-bs] saveImage q=-1: saved (364 bytes) in the folder asked, shown, a name of 11 characters
    WAIT ok 53-line: [jihad-bs] saveImage q=-1: saved (364 bytes) in the folder asked, shown, a name of 19 characters

### mochi / image-menu-kinds — pass

    mochi card on http://192.168.1.245:8079/?v=1: connected at +1 s, load done at +8 s, 14 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSIT
    WAIT ok 18-text state = [loaded]
    WAIT ok 21-line: [jihad-bs] inject imageinfo 120 175 -> image 64x48 image/png data=0 srclen=39 base=1 title=0 alt=1
    WAIT ok 23-line: [jihad-bs] inject imageinfo 340 175 -> image 32x24 image/png data=0 srclen=67 base=1 title=0 alt=1
    WAIT ok 25-line: [jihad-bs] inject imageinfo 120 375 -> image 64x48 image/png data=0 srclen=39 base=1 title=0 alt=1
    WAIT ok 27-line: [jihad-bs] inject imageinfo 340 375 -> image 64x48 image/gif data=0 srclen=38 base=1 title=0 alt=1
    WAIT ok 29-line: [jihad-bs] inject imageinfo 120 575 -> image 6000x4000 image/png data=0 srclen=39 base=1 title=0 alt=1
    WAIT ok 31-line: [jihad-bs] inject imageinfo 340 575 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=0
    WAIT ok 33-line: [jihad-bs] inject imageinfo 120 775 -> image 64x48 image/png data=0 srclen=41 base=1 title=0 alt=1
    WAIT ok 35-line: [jihad-bs] inject imageinfo 340 775 -> image 64x48 image/png data=0 srclen=51 base=1 title=0 alt=1
    WAIT ok 37-line: [jihad-bs] saveImage q=-1: saved (174 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 39-line: [jihad-bs] saveImage q=-1: saved (174 bytes) in the folder asked, shown, a name of 11 characters
    WAIT ok 41-line: jihad-bs] saveImage q=-1: saved (106 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 43-line: [jihad-bs] saveImage q=-1: saved (313 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 45-line: [jihad-bs] saveImage q=-1: saved (561 bytes) in the folder asked, shown, a name of 8 characters
    WAIT ok 47-line: [jihad-bs] saveImage q=-1: saved (79895 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 49-line: [jihad-bs] saveImage q=-1: saved (215 bytes) in the folder asked, shown, a name of 14 characters
    WAIT ok 51-line: [jihad-bs] saveImage q=-1: saved (364 bytes) in the folder asked, shown, a name of 11 characters
    WAIT ok 53-line: [jihad-bs] saveImage q=-1: saved (364 bytes) in the folder asked, shown, a name of 19 characters

### mojo / image-menu-kinds — pass

    mojo card on http://192.168.1.245:8079/?v=1: connected at +1 s, load done at +7 s, 17 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITO
    WAIT ok 18-text state = [loaded]
    WAIT ok 21-line: [jihad-bs] inject imageinfo 120 175 -> image 64x48 image/png data=0 srclen=39 base=1 title=0 alt=1
    WAIT ok 23-line: [jihad-bs] inject imageinfo 340 175 -> image 32x24 image/png data=0 srclen=67 base=1 title=0 alt=1
    WAIT ok 25-line: [jihad-bs] inject imageinfo 120 375 -> image 64x48 image/png data=0 srclen=39 base=1 title=0 alt=1
    WAIT ok 27-line: [jihad-bs] inject imageinfo 340 375 -> image 64x48 image/gif data=0 srclen=38 base=1 title=0 alt=1
    WAIT ok 29-line: [jihad-bs] inject imageinfo 120 575 -> image 6000x4000 image/png data=0 srclen=39 base=1 title=0 alt=1
    WAIT ok 31-line: [jihad-bs] inject imageinfo 340 575 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=0
    WAIT ok 33-line: [jihad-bs] inject imageinfo 120 775 -> image 64x48 image/png data=0 srclen=41 base=1 title=0 alt=1
    WAIT ok 35-line: [jihad-bs] inject imageinfo 340 775 -> image 64x48 image/png data=0 srclen=51 base=1 title=0 alt=1
    WAIT ok 37-line: [jihad-bs] saveImage q=-1: saved (174 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 39-line: [jihad-bs] saveImage q=-1: saved (174 bytes) in the folder asked, shown, a name of 11 characters
    WAIT ok 41-line: [jihad-bs] saveImage q=-1: saved (106 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 43-line: [jihad-bs] saveImage q=-1: saved (313 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 45-line: [jihad-bs] saveImage q=-1: saved (561 bytes) in the folder asked, shown, a name of 8 characters
    WAIT ok 47-line: [jihad-bs] saveImage q=-1: saved (79895 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 49-line: [jihad-bs] saveImage q=-1: saved (215 bytes) in the folder asked, shown, a name of 14 characters
    WAIT ok 51-line: [jihad-bs] saveImage q=-1: saved (364 bytes) in the folder asked, shown, a name of 11 characters
    WAIT ok 53-line: [jihad-bs] saveImage q=-1: saved (364 bytes) in the folder asked, shown, a name of 19 characters

