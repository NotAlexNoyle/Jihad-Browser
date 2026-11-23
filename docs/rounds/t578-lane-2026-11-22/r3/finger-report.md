# Finger suite report — 2026-11-22T11:59:14

Shells: enyo. Scripts: 2. 163 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-video-flowplayer | **pass** | 9 ok, 0 failed | CHECK ok 18-plugin: plugin-container 25974: alive (state S, cpu ticks 769 to 782) | cavekit-flash.md R8 |
| enyo | flash-video-spark-360 | **pass** | 13 ok, 0 failed | CHECK ok 26-plugin: plugin-container 29561: alive (state S, cpu ticks 715 to 726) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (55243/854045301) jihad (start) running, process 32008
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (55248/613815523) jihad-mochi (start) running, process 10937
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (55253/907367077) jihad-mojo (start) running, process 22714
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

### enyo / flash-video-flowplayer — pass

    enyo card on http://192.168.1.245:8097/title/i004-vp6a: connected at +2 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 10-rect m
    WAIT ok 11-content m
    CHECK ok 12-flash-rate: content 0,83-478,511: 5.0 s, flips 77 (15.4/s), changes 77 (15.4/s), reads 78, distinct 78, spacing median 66 p90 82 max 174 ms (wanted 5..40/s)
    CHECK ok 13-audio: the movie's audio: open running audible
    CHECK ok 14-flash-drawn: drawn: region 0,83-478,511: colours 3387 hash 8076abf2 rows 428 uniform 95 light 83-510 blue none
    CHECK ok 15-flash-rate: content 0,83-478,511: 3.0 s, flips 43 (14.3/s), changes 43 (14.3/s), reads 44, distinct 44, spacing median 67 p90 92 max 126 ms (wanted 5..40/s)
    WAIT ok 16-still m
    CHECK ok 17-flash-drawn: drawn: region 0,83-478,511: colours 4096 hash 6b8e994c rows 428 uniform 103 light 83-483 blue none
    CHECK ok 18-plugin: plugin-container 25974: alive (state S, cpu ticks 769 to 782)

### enyo / flash-video-spark-360 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-360.flv: connected at +2 s, load done at +8 s, 8 content frames at +8 s; t
    WAIT ok 13-text vmeta = [vmeta codec=2 w=640 h=360 d=20.025]
    WAIT ok 14-text video = [video t=2.22 dropped=9 fps=32.388663967611336]
    CHECK ok 15-flash-drawn: drawn: region 40,123-440,421: colours 4025 hash 26f23a7c rows 298 uniform 0 light none blue 174-187
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 3898 rms 2750 frames 45056 hz 440 env 3898,3897,3896,3897,3897,3893, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-flash-rate: content 40,123-440,421: 10.0 s, flips 191 (19.1/s), changes 188 (18.8/s), reads 194, distinct 189, spacing median 45 p90 79 max 257 ms (wanted 12.8..40/s)
    CHECK ok 20-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 8e8f2f14 rows 298 uniform 0 light none blue none
    WAIT ok 21-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.853 dropped=58 fps=23.80952380952381]
    CHECK ok 22-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 23-number: vendtime = 19.853 (wanted 17.5..20.5)
    CHECK ok 24-number: venddropped = 58 (wanted 0..288)
    CHECK ok 25-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 70587089 rows 298 uniform 0 light none blue none
    CHECK ok 26-plugin: plugin-container 29561: alive (state S, cpu ticks 715 to 726)

