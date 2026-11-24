# Finger suite report — 2026-11-24T03:19:58

Shells: mojo. Scripts: 1. 98 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | flash-video-h264-240 | **pass** | 14 ok, 0 failed | CHECK ok 29-plugin: plugin-container 16958: alive (state S, cpu ticks 1474 to 1485) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (00416/785624514) jihad (start) running, process 7865
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (00421/42454143) jihad-mochi (start) running, process 13539
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (00426/762931475) jihad-mojo (start) running, process 19196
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
DEVICE ok overall: 3% of /tmp used
```

## Every test's lines

### mojo / flash-video-h264-240 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-240.flv: connected at +3 s, load done at +10 s, 8 content frames at +10
    WAIT ok 15-text vmeta = [vmeta codec=7 w=426 h=240 d=20.025]
    WAIT ok 16-text video = [video t=3.605 dropped=9 fps=54.54545454545455]
    CHECK ok 18-flash-rate: content 40,114-440,412: 6.0 s, flips 128 (21.3/s), changes 101 (16.8/s), reads 131, distinct 102, spacing median 29 p90 105 max 264 ms (wanted 11.8..40/s)
    CHECK ok 19-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 20-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 0d00776f rows 298 uniform 0 light none blue 348-367 (TORN)
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 22-sound: sound at the output sink: peak 3899 rms 2750 frames 45056 hz 440 env 3894,3896,3899,3897,3894,3895, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 23-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 51d96535 rows 298 uniform 0 light none blue none
    WAIT ok 24-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.67 dropped=64 fps=53.9568345323741 1216 ms before]
    CHECK ok 25-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 26-number: vendtime = 19.67 (wanted 17.5..20.5)
    CHECK ok 27-number: venddropped = 64 (wanted 0..288)
    CHECK ok 28-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 88ef57a7 rows 298 uniform 0 light none blue none
    CHECK ok 29-plugin: plugin-container 16958: alive (state S, cpu ticks 1474 to 1485)

