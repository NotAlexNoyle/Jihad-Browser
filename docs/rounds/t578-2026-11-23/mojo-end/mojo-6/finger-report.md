# Finger suite report — 2026-11-23T22:46:14

Shells: mojo. Scripts: 1. 161 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | controls-diag | **fail** | 21 ok, 1 failed | CHECK FAIL 41-number: vendtime = [79.908] (wanted 84.3..87.3); frames: kept/mojo-controls-diag-41-number_.jpg | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (180462/125629338) jihad (start) running, process 28785
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (180466/571768152) jihad-mochi (start) running, process 22484
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (180471/745264151) jihad-mojo (start) running, process 18046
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

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +1 s, load done at +7 s, 10 content 
    WAIT ok 18-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 19-text video = [video t=3.604 dropped=6 fps=24.427480916030536]
    WAIT ok 20-content m
    CHECK ok 21-sound: sound at the output sink: peak 2795 rms 689 frames 45056 hz 158 env 1400,2065,2795,2398,2769,1875, the speaker amp on, the media volume 23
    WAIT ok 23-text vctl = [vctl pause t=10.866]
    WAIT ok 24-still m
    CHECK ok 26-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 27-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 29-text vctl = [vctl resume t=10.866]
    WAIT ok 30-differs m
    CHECK ok 31-sound: sound at the output sink: peak 6476 rms 1344 frames 45056 hz 142 env 6341,3072,6476,4404,4945,3651, the speaker amp on, the media volume 23
    WAIT ok 34-text vctl = [vctl seek 40 t=24.215]
    WAIT ok 35-differs m
    WAIT ok 36-text video = [video t=44.512 dropped=37 fps=24.615384615384617]
    CHECK ok 37-number: vseekms = 332 (wanted 0..2000)
    CHECK ok 38-number: vseekt = 40.515 (wanted 37..46)
    CHECK ok 39-number: vtime = 47.568 (wanted 38..58)
    WAIT ok 40-text vend = [vend NetStream.Play.Stop t=86.833 after video t=79.908 dropped=50 fps=25.764895330112722 10066 ms before]
    CHECK FAIL 41-number: vendtime = [79.908] (wanted 84.3..87.3)
    CHECK ok 42-number: vreportgap = 10724 (wanted 0..100000)
    CHECK ok 43-number: vreportgapat = 79.908 (wanted 0..100)
    CHECK ok 47-plugin: plugin-container 14095: alive (state S, cpu ticks 2401 to 2411)

