# Finger suite report — 2026-11-23T22:48:57

Shells: mojo. Scripts: 1. 169 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | controls-diag | **pass** | 22 ok, 0 failed | CHECK ok 47-plugin: plugin-container 21311: alive (state S, cpu ticks 2578 to 2589) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (180630/493121602) jihad (start) running, process 28785
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (180635/676637748) jihad-mochi (start) running, process 22484
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (180640/675629451) jihad-mojo (start) running, process 25348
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

### mojo / controls-diag — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +1 s, load done at +7 s, 5 content f
    WAIT ok 18-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 19-text video = [video t=3.134 dropped=4 fps=24.577572964669738]
    WAIT ok 20-content m
    CHECK ok 21-sound: sound at the output sink: peak 2065 rms 370 frames 45056 hz 158 env 870,844,1292,1132,2065,1248, the speaker amp on, the media volume 23
    WAIT ok 23-text vctl = [vctl pause t=9.926]
    WAIT ok 24-still m
    CHECK ok 26-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 27-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 29-text vctl = [vctl resume t=9.926]
    WAIT ok 30-differs m
    CHECK ok 31-sound: sound at the output sink: peak 4231 rms 1149 frames 45056 hz 150 env 3034,3734,4231,3581,3456,1656, the speaker amp on, the media volume 23
    WAIT ok 34-text vctl = [vctl seek 40 t=22.622]
    WAIT ok 35-differs m
    WAIT ok 36-text video = [video t=44.225 dropped=30 fps=24.077046548956663]
    CHECK ok 37-number: vseekms = 136 (wanted 0..2000)
    CHECK ok 38-number: vseekt = 40.333 (wanted 37..46)
    CHECK ok 39-number: vtime = 48.326 (wanted 38..58)
    WAIT ok 40-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.595 dropped=97 fps=24.464831804281346 1198 ms before]
    CHECK ok 41-number: vendtime = 86.595 (wanted 84.3..87.3)
    CHECK ok 42-number: vreportgap = 1706 (wanted 0..100000)
    CHECK ok 43-number: vreportgapat = 81.005 (wanted 0..100)
    CHECK ok 47-plugin: plugin-container 21311: alive (state S, cpu ticks 2578 to 2589)

