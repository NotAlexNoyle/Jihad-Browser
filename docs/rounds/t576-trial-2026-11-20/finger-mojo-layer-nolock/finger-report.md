# Finger suite report — 2026-11-20T20:24:57

Shells: mojo. Scripts: 1. 207 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | flash-video-controls | **pass** | 18 ok, 0 failed | CHECK ok 35-plugin: plugin-container 13905: alive (state S, cpu ticks 2372 to 2382) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (127966/558870030) jihad (start) running, process 8591
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (127971/535118029) jihad-mochi (start) running, process 2361
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (127976/342361287) jihad-mojo (start) running, process 17272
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

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +3 s, load done at +23 s, 10 content fra
    WAIT ok 13-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 14-text video = [video t=4.44 dropped=63 fps=53.872053872053876]
    WAIT ok 15-content m
    CHECK ok 16-sound: sound at the output sink: peak 8401 rms 1600 frames 45056 hz 466 env 4799,4467,6235,5426,8401,5066, the speaker amp on, the media volume 23
    WAIT ok 18-text vctl = [vctl pause t=18.468]
    WAIT ok 19-still m
    CHECK ok 21-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 22-region-near: the picture against the sample paused: difference 0.1 (2 or less)
    WAIT ok 24-text vctl = [vctl resume t=18.468]
    WAIT ok 25-differs m
    CHECK ok 26-sound: sound at the output sink: peak 6841 rms 1708 frames 45056 hz 178 env 4837,6369,5869,6841,5426,5543, the speaker amp on, the media volume 23
    WAIT ok 29-text vctl = [vctl seek 40 t=40.542]
    WAIT ok 30-differs m
    WAIT ok 31-text video = [video t=47.124 dropped=330 fps=25.396825396825395]
    CHECK ok 32-number: vtime = 49.815 (wanted 38..58)
    WAIT ok 33-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.778 dropped=581 fps=23.391812865497077]
    CHECK ok 34-number: vendtime = 86.778 (wanted 84.3..87.3)
    CHECK ok 35-plugin: plugin-container 13905: alive (state S, cpu ticks 2372 to 2382)

