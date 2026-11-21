# Finger suite report — 2026-11-20T20:42:20

Shells: mojo. Scripts: 2. 286 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | flash-video-controls | **pass** | 18 ok, 0 failed | CHECK ok 35-plugin: plugin-container 9103: alive (state S, cpu ticks 2091 to 2102) | cavekit-flash.md R8 |
| mojo | screen-lock | **pass** | 5 ok, 0 failed | WAIT ok 34-text status = [paused t=51.5]; frames: kept/mojo-screen-lock-lock-button_.jpg, kept/mojo-screen-lock-locked_.jpg, kept/mojo-screen-lock-ask_.jpg, kept/mojo-screen-lock-unlocked_.jpg | cavekit-gre-widgets.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (129074/285964037) jihad (start) running, process 8591
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (129084/673439739) jihad-mochi (start) running, process 2361
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (129094/745755292) jihad-mojo (start) running, process 16334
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

### mojo / flash-video-controls — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +3 s, load done at +11 s, 8 content fram
    WAIT ok 13-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 14-text video = [video t=3.604 dropped=41 fps=28.520499108734402]
    WAIT ok 15-content m
    CHECK ok 16-sound: sound at the output sink: peak 2795 rms 557 frames 45056 hz 182 env 1176,1132,2065,2342,2795,2029, the speaker amp on, the media volume 23
    WAIT ok 18-text vctl = [vctl pause t=14.125]
    WAIT ok 19-still m
    CHECK ok 21-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 22-region-near: the picture against the sample paused: difference 0.2 (2 or less)
    WAIT ok 24-text vctl = [vctl resume t=14.125]
    WAIT ok 25-differs m
    CHECK ok 26-sound: sound at the output sink: peak 4484 rms 1007 frames 45056 hz 422 env 2953,3226,3519,3840,4484,2552, the speaker amp on, the media volume 23
    WAIT ok 29-text vctl = [vctl seek 40 t=31.268]
    WAIT ok 30-differs m
    WAIT ok 31-text video = [video t=45.061 dropped=282 fps=24.922118380062305]
    CHECK ok 32-number: vtime = 46.288 (wanted 38..58)
    WAIT ok 33-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.778 dropped=514 fps=25.078369905956112]
    CHECK ok 34-number: vendtime = 86.778 (wanted 84.3..87.3)
    CHECK ok 35-plugin: plugin-container 9103: alive (state S, cpu ticks 2091 to 2102)

### mojo / screen-lock — pass

    mojo card on http://192.168.1.245:8077/jihad-media-test.html?src=clip60av.webm&wide=1: connected at +1 s, load done at +9 s, 19 content frames at +9 s; the GPU path, frames off the main thread (the ex
    WAIT ok 9-rect v
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 93 landed on document y 25)
    WAIT ok 11-text status = [playing]
    WAIT ok 20-text status = [playing]
    CHECK ok 22-text: status = [playing]
    WAIT ok 34-text status = [paused t=51.5]

