# Finger suite report — 2026-11-23T22:37:24

Shells: enyo. Scripts: 1. 170 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | controls-diag | **pass** | 22 ok, 0 failed | CHECK ok 46-plugin: plugin-container 24971: alive (state S, cpu ticks 2522 to 2533) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (179939/212690773) jihad (start) running, process 28785
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (179944/372517735) jihad-mochi (start) running, process 22484
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (179950/13172399) jihad-mojo (start) running, process 21524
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
DEVICE FAIL tmp-dumps: /tmp/fl-restart.png /tmp/readme-enyo-themed.png /tmp/readme-enyo.png /tmp/readme-mochi-themed.png /tmp/readme-mochi.png /tmp/readme-mojo-s0.png /tmp/readme-mojo-s1.png /tmp/readme-mojo-s2.png /tmp/readme-mojo-s3.png /tmp/readme-mojo-s4.png /tmp/readme-mojo-s5.png /tmp/readme-mojo-s6.png /tmp/readme-mojo-s7.png /tmp/readme-mojo-s8.png /tmp/readme-mojo-themed-foot.png /tmp/readme-mojo-themed.png /tmp/readme-mojo.png 
DEVICE ok volume-subscribers: none without its daemon
DEVICE ok media-scratch: none
DEVICE FAIL overall: 60% of /tmp used
novacom: unexpected EOF from server
```

## Every test's lines

### enyo / controls-diag — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +2 s, load done at +9 s, 10 content 
    WAIT ok 18-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 19-text video = [video t=3.787 dropped=5 fps=23.880597014925375]
    WAIT ok 20-content m
    CHECK ok 21-sound: sound at the output sink: peak 2795 rms 639 frames 45056 hz 171 env 1132,2065,2342,2795,2406,2325, the speaker amp on, the media volume 23
    WAIT ok 23-text vctl = [vctl pause t=10.475]
    WAIT ok 24-still m
    CHECK ok 26-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 27-region-near: the picture against the sample paused: difference 0.1 (2 or less)
    WAIT ok 29-text vctl = [vctl resume t=10.475]
    WAIT ok 30-differs m
    CHECK ok 31-sound: sound at the output sink: peak 6027 rms 1522 frames 45056 hz 77 env 3581,3456,2830,5198,6027,4861, the speaker amp on, the media volume 23
    WAIT ok 34-text vctl = [vctl seek 40 t=22.804]
    WAIT ok 35-differs m
    WAIT ok 36-text video = [video t=43.493 dropped=32 fps=25.236593059936908]
    CHECK ok 37-number: vseekms = 1122 (wanted 0..2000)
    CHECK ok 38-number: vseekt = 41.534 (wanted 37..46)
    CHECK ok 39-number: vtime = 47.49 (wanted 38..58)
    WAIT ok 40-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.778 dropped=74 fps=24.65331278890601 1068 ms before]
    CHECK ok 41-number: vendtime = 86.778 (wanted 84.3..87.3)
    CHECK ok 42-number: vreportgap = 1524 (wanted 0..100000)
    CHECK ok 43-number: vreportgapat = 81.946 (wanted 0..100)
    CHECK ok 46-plugin: plugin-container 24971: alive (state S, cpu ticks 2522 to 2533)

