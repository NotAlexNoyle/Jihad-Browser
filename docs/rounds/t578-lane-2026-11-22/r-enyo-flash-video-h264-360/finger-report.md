# Finger suite report — 2026-11-22T11:46:47

Shells: enyo. Scripts: 1. 103 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-video-h264-360 | **pass** | 14 ok, 0 failed | CHECK ok 27-plugin: plugin-container 26072: alive (state S, cpu ticks 1436 to 1447) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (54436/607672419) jihad (start) running, process 28440
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (54441/584007085) jihad-mochi (start) running, process 10937
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (54446/258346788) jihad-mojo (start) running, process 22714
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

### enyo / flash-video-h264-360 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +2 s, load done at +8 s, 5 content frames at +8 s; th
    WAIT ok 13-text vmeta = [vmeta codec=7 w=640 h=360 d=20.025]
    WAIT ok 14-text video = [video t=1.384 dropped=0 fps=33.05785123966942]
    CHECK ok 15-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 16-flash-drawn: drawn: region 40,123-440,421: colours 3685 hash 91b24487 rows 298 uniform 0 light none blue 123-420
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 19-sound: sound at the output sink: peak 3896 rms 2750 frames 45056 hz 440 env 3896,3895,3895,3896,3896,3894, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 20-flash-rate: content 40,123-440,421: 10.0 s, flips 195 (19.5/s), changes 146 (14.6/s), reads 197, distinct 147, spacing median 39 p90 101 max 291 ms (wanted 13.4..40/s)
    CHECK ok 21-flash-drawn: drawn: region 40,123-440,421: colours 3829 hash 18d9735c rows 298 uniform 0 light none blue 123-420
    WAIT ok 22-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=4 fps=31.315240083507305]
    CHECK ok 23-audio-watched: the audio watched: 14 readings over 15 s, all running, the stream the plugin's
    CHECK ok 24-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 25-number: venddropped = 4 (wanted 0..288)
    CHECK ok 26-flash-drawn: drawn: region 40,123-440,421: colours 3921 hash 218d1da3 rows 298 uniform 0 light none blue 123-420
    CHECK ok 27-plugin: plugin-container 26072: alive (state S, cpu ticks 1436 to 1447)

