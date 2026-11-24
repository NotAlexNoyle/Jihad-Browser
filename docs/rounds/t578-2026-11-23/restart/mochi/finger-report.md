# Finger suite report — 2026-11-24T03:18:15

Shells: mochi. Scripts: 1. 101 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | flash-video-h264-240 | **pass** | 14 ok, 0 failed | CHECK ok 29-plugin: plugin-container 11263: alive (state S, cpu ticks 1546 to 1557) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (00315/889873423) jihad (start) running, process 7865
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (00321/882129422) jihad-mochi (start) running, process 13539
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (00327/17239643) jihad-mojo (start) running, process 3749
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
DEVICE ok overall: 2% of /tmp used
```

## Every test's lines

### mochi / flash-video-h264-240 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-240.flv: connected at +2 s, load done at +9 s, 3 content frames at +9 
    WAIT ok 15-text vmeta = [vmeta codec=7 w=426 h=240 d=20.025]
    WAIT ok 16-text video = [video t=2.691 dropped=1 fps=52.26480836236934]
    CHECK ok 18-flash-rate: content 40,119-440,417: 6.0 s, flips 133 (22.2/s), changes 107 (17.8/s), reads 134, distinct 106, spacing median 32 p90 95 max 136 ms (wanted 11.8..40/s)
    CHECK ok 19-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 20-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 334899a5 rows 298 uniform 0 light none blue 258-277
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 22-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3897,3896,3894,3895,3894,3893, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 23-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash adafdba2 rows 298 uniform 0 light none blue none
    WAIT ok 24-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=47 fps=17.301038062283737 22 ms before]
    CHECK ok 25-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 26-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 27-number: venddropped = 47 (wanted 0..288)
    CHECK ok 28-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 009f0cb6 rows 298 uniform 0 light none blue none
    CHECK ok 29-plugin: plugin-container 11263: alive (state S, cpu ticks 1546 to 1557)

