# Finger suite report — 2026-11-22T11:48:38

Shells: enyo. Scripts: 1. 148 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-video-spark-360 | **fail** | 12 ok, 1 failed | CHECK FAIL 19-flash-rate: content 40,123-440,421: 10.0 s, flips 55 (5.5/s), changes 18 (1.8/s), reads 75, distinct 2, spacing median 184 p90 238 max 447 ms (wanted 12.8..40/s); frames: kept/enyo-flash-video-spark-360-19-flash-rate_.jpg | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (54593/361232241) jihad (start) running, process 3723
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (54599/509953425) jihad-mochi (start) running, process 10937
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (54604/181273721) jihad-mojo (start) running, process 22714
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

### enyo / flash-video-spark-360 — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-360.flv: connected at +2 s, load done at +10 s, 10 content frames at +10 s
    WAIT ok 13-text vmeta = [vmeta codec=2 w=640 h=360 d=20.025]
    WAIT ok 14-text video = [video t=0.025 dropped=0 fps=0]
    CHECK ok 15-flash-drawn: drawn: region 40,123-440,421: colours 3205 hash f5cb302a rows 298 uniform 0 light none blue 198-210
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3895,3897,3897,3895,3896,3896, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK FAIL 19-flash-rate: content 40,123-440,421: 10.0 s, flips 55 (5.5/s), changes 18 (1.8/s), reads 75, distinct 2, spacing median 184 p90 238 max 447 ms (wanted 12.8..40/s)
    CHECK ok 20-flash-drawn: drawn: region 40,123-440,421: colours 3976 hash bf4db10d rows 298 uniform 0 light none blue 186-198
    WAIT ok 21-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=40 fps=23.703703703703702]
    CHECK ok 22-audio-watched: the audio watched: 52 readings over 55 s, all running, the stream the plugin's
    CHECK ok 23-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 24-number: venddropped = 40 (wanted 0..288)
    CHECK ok 25-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 70587089 rows 298 uniform 0 light none blue none
    CHECK ok 26-plugin: plugin-container 32014: alive (state S, cpu ticks 950 to 962)

