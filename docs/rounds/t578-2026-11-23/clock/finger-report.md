# Finger suite report — 2026-11-23T21:14:50

Shells: enyo, mochi, mojo. Scripts: 1. 230 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-video-mediaelement | **pass** | 8 ok, 0 failed | CHECK ok 17-plugin: plugin-container 1097: alive (state S, cpu ticks 820 to 828) | cavekit-flash.md R8 |
| mochi | flash-video-mediaelement | **pass** | 8 ok, 0 failed | CHECK ok 17-plugin: plugin-container 4703: alive (state S, cpu ticks 826 to 833) | cavekit-flash.md R8 |
| mojo | flash-video-mediaelement | **pass** | 8 ok, 0 failed | CHECK ok 17-plugin: plugin-container 8141: alive (state S, cpu ticks 811 to 819) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (175045/629449795) jihad (start) running, process 3224
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (175050/369021793) jihad-mochi (start) running, process 6732
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (175055/872964607) jihad-mojo (start) running, process 10364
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

### enyo / flash-video-mediaelement — pass

    enyo card on http://192.168.1.245:8097/title/bbb-h264-360: connected at +2 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 10-rect m
    WAIT ok 11-content m
    CHECK ok 12-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 13-flash-rate: content 0,83-640,441: 5.0 s, flips 121 (24.2/s), changes 76 (15.2/s), reads 124, distinct 76, spacing median 28 p90 76 max 249 ms (wanted 5..40/s)
    CHECK ok 14-flash-drawn: drawn: region 0,83-640,441: colours 4096 hash a30a8c59 rows 358 uniform 0 light none blue none
    WAIT ok 15-still m
    CHECK ok 16-flash-drawn: drawn: region 0,83-640,441: colours 4096 hash a30a8c59 rows 358 uniform 0 light none blue none
    CHECK ok 17-plugin: plugin-container 1097: alive (state S, cpu ticks 820 to 828)

### mochi / flash-video-mediaelement — pass

    mochi card on http://192.168.1.245:8097/title/bbb-h264-360: connected at +2 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 10-rect m
    WAIT ok 11-content m
    CHECK ok 12-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 13-flash-rate: content 0,79-640,437: 5.0 s, flips 113 (22.6/s), changes 64 (12.8/s), reads 114, distinct 65, spacing median 27 p90 173 max 196 ms (wanted 5..40/s)
    CHECK ok 14-flash-drawn: drawn: region 0,79-640,437: colours 4096 hash f0bfd397 rows 358 uniform 0 light none blue none
    WAIT ok 15-still m
    CHECK ok 16-flash-drawn: drawn: region 0,79-640,437: colours 4096 hash f0bfd397 rows 358 uniform 0 light none blue none
    CHECK ok 17-plugin: plugin-container 4703: alive (state S, cpu ticks 826 to 833)

### mojo / flash-video-mediaelement — pass

    mojo card on http://192.168.1.245:8097/title/bbb-h264-360: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 10-rect m
    WAIT ok 11-content m
    CHECK ok 12-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 13-flash-rate: content 0,74-640,432: 5.0 s, flips 132 (26.4/s), changes 79 (15.8/s), reads 133, distinct 80, spacing median 26 p90 57 max 185 ms (wanted 5..40/s)
    CHECK ok 14-flash-drawn: drawn: region 0,74-640,432: colours 4096 hash 561b5711 rows 358 uniform 0 light none blue none
    WAIT ok 15-still m
    CHECK ok 16-flash-drawn: drawn: region 0,74-640,432: colours 4096 hash 561b5711 rows 358 uniform 0 light none blue none
    CHECK ok 17-plugin: plugin-container 8141: alive (state S, cpu ticks 811 to 819)

