# Finger suite report — 2026-11-22T12:22:26

Shells: enyo. Scripts: 1. 98 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-video-spark-360 | **pass** | 13 ok, 0 failed | CHECK ok 26-plugin: plugin-container 29157: alive (state S, cpu ticks 728 to 739) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (56570/837154822) jihad (start) running, process 31416
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (56576/237594376) jihad-mochi (start) running, process 8630
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (56581/747278522) jihad-mojo (start) running, process 20196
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

### enyo / flash-video-spark-360 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-360.flv: connected at +2 s, load done at +8 s, 9 content frames at +8 s; t
    WAIT ok 13-text vmeta = [vmeta codec=2 w=640 h=360 d=20.025]
    WAIT ok 14-text video = [video t=2.037 dropped=6 fps=26.058631921824105]
    CHECK ok 15-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 39765e42 rows 298 uniform 0 light none blue 216-228
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 3898 rms 2750 frames 45056 hz 440 env 3895,3898,3897,3896,3897,3892, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-flash-rate: content 40,123-440,421: 10.0 s, flips 189 (18.9/s), changes 185 (18.5/s), reads 193, distinct 186, spacing median 45 p90 86 max 242 ms (wanted 12.8..40/s)
    CHECK ok 20-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash c66e8b7c rows 298 uniform 0 light none blue none
    WAIT ok 21-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=56 fps=17.89709172259508]
    CHECK ok 22-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 23-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 24-number: venddropped = 56 (wanted 0..288)
    CHECK ok 25-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 59fc9a0b rows 298 uniform 0 light none blue none
    CHECK ok 26-plugin: plugin-container 29157: alive (state S, cpu ticks 728 to 739)

