# Finger suite report — 2026-11-22T12:20:42

Shells: enyo. Scripts: 1. 94 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-video-spark-360 | **pass** | 13 ok, 0 failed | CHECK ok 26-plugin: plugin-container 23454: alive (state S, cpu ticks 717 to 728) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (56464/257858397) jihad (start) running, process 25790
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (56468/904864618) jihad-mochi (start) running, process 8630
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (56474/343138840) jihad-mojo (start) running, process 20196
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-360.flv: connected at +2 s, load done at +9 s, 5 content frames at +9 s; t
    WAIT ok 13-text vmeta = [vmeta codec=2 w=640 h=360 d=20.025]
    WAIT ok 14-text video = [video t=2.691 dropped=5 fps=25.951557093425606]
    CHECK ok 15-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 2f5cd09a rows 298 uniform 0 light none blue 133-143
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 3898 rms 2750 frames 45056 hz 440 env 3896,3897,3897,3898,3897,3892, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-flash-rate: content 40,123-440,421: 10.0 s, flips 190 (19.0/s), changes 190 (19.0/s), reads 191, distinct 191, spacing median 44 p90 94 max 200 ms (wanted 12.8..40/s)
    CHECK ok 20-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash d960626d rows 298 uniform 0 light none blue none
    WAIT ok 21-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.67 dropped=49 fps=25.11773940345369]
    CHECK ok 22-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 23-number: vendtime = 19.67 (wanted 17.5..20.5)
    CHECK ok 24-number: venddropped = 49 (wanted 0..288)
    CHECK ok 25-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 70587089 rows 298 uniform 0 light none blue none
    CHECK ok 26-plugin: plugin-container 23454: alive (state S, cpu ticks 717 to 728)

