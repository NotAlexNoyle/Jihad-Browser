# Finger suite report — 2026-11-23T22:40:58

Shells: mojo. Scripts: 1. 162 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | controls-diag | **fail** | 21 ok, 1 failed | CHECK FAIL 41-number: vendtime = [83.8] (wanted 84.3..87.3); frames: kept/mojo-controls-diag-41-number_.jpg | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (180147/332045399) jihad (start) running, process 28785
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (180151/477398436) jihad-mochi (start) running, process 22484
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (180156/236505990) jihad-mojo (start) running, process 4019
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

### mojo / controls-diag — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +1 s, load done at +7 s, 8 content f
    WAIT ok 18-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 19-text video = [video t=3.134 dropped=11 fps=24.71169686985173]
    WAIT ok 20-content m
    CHECK ok 21-sound: sound at the output sink: peak 3872 rms 865 frames 45056 hz 248 env 2769,1990,2858,3350,3872,3299, the speaker amp on, the media volume 23
    WAIT ok 23-text vctl = [vctl pause t=11.415]
    WAIT ok 24-still m
    CHECK ok 26-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 27-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 29-text vctl = [vctl resume t=11.415]
    WAIT ok 30-differs m
    CHECK ok 31-sound: sound at the output sink: peak 6476 rms 1674 frames 45056 hz 71 env 4670,6027,5521,6341,4821,6476, the speaker amp on, the media volume 23
    WAIT ok 34-text vctl = [vctl seek 40 t=23.64]
    WAIT ok 35-differs m
    WAIT ok 36-text video = [video t=45.27 dropped=35 fps=24.316109422492403]
    CHECK ok 37-number: vseekms = 0 (wanted 0..2000)
    CHECK ok 38-number: vseekt = 40.25 (wanted 37..46)
    CHECK ok 39-number: vtime = 48.222 (wanted 38..58)
    WAIT ok 40-text vend = [vend NetStream.Play.Stop t=86.833 after video t=83.8 dropped=91 fps=9.759271307742356 5410 ms before]
    CHECK FAIL 41-number: vendtime = [83.8] (wanted 84.3..87.3)
    CHECK ok 42-number: vreportgap = 8238 (wanted 0..100000)
    CHECK ok 43-number: vreportgapat = 86.833 (wanted 0..100)
    CHECK ok 47-plugin: plugin-container 32358: alive (state S, cpu ticks 2483 to 2494)

