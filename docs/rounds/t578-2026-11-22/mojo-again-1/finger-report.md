# Finger suite report — 2026-11-22T14:38:54

Shells: mojo. Scripts: 2. 150 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | flash-video-flowplayer | **pass** | 9 ok, 0 failed | CHECK ok 21-plugin: plugin-container 9242: alive (state S, cpu ticks 780 to 793) | cavekit-flash.md R8 |
| mojo | flash-video-h264-mp4 | **pass** | 11 ok, 0 failed | CHECK ok 23-plugin: plugin-container 12970: alive (state S, cpu ticks 789 to 797) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (64811/527687002) jihad (start) running, process 5300
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (64816/629231890) jihad-mochi (start) running, process 4654
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (64822/809917667) jihad-mojo (start) running, process 14801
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

### mojo / flash-video-flowplayer — pass

    mojo card on http://192.168.1.245:8097/title/i004-vp6a: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 13-rect m
    WAIT ok 14-content m
    CHECK ok 15-flash-rate: content 0,74-478,502: 3.0 s, flips 45 (15.0/s), changes 45 (15.0/s), reads 46, distinct 46, spacing median 68 p90 81 max 134 ms (wanted 5..40/s)
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-flash-drawn: drawn: region 0,74-478,502: colours 4096 hash 542f78d1 rows 428 uniform 97 light 74-474 blue none
    CHECK ok 18-flash-rate: content 0,74-478,502: 3.0 s, flips 45 (15.0/s), changes 45 (15.0/s), reads 46, distinct 46, spacing median 67 p90 74 max 104 ms (wanted 5..40/s)
    WAIT ok 19-still m
    CHECK ok 20-flash-drawn: drawn: region 0,74-478,502: colours 4096 hash 6b8e994c rows 428 uniform 103 light 74-474 blue none
    CHECK ok 21-plugin: plugin-container 9242: alive (state S, cpu ticks 780 to 793)

### mojo / flash-video-h264-mp4 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/bbb-h264-360.mp4: connected at +1 s, load done at +7 s, 7 content frames at +7 s; th
    WAIT ok 13-text vmeta = [vmeta codec=avc1 w=640 h=360 d=10]
    WAIT ok 14-text video = [video t=1 dropped=5 fps=0]
    CHECK ok 15-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 16-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash d760e990 rows 298 uniform 0 light none blue none
    CHECK ok 17-flash-rate: content 40,114-440,412: 5.0 s, flips 170 (34.0/s), changes 109 (21.8/s), reads 171, distinct 108, spacing median 22 p90 52 max 175 ms (wanted 7.5..40/s)
    CHECK ok 18-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 0c68fbcd rows 298 uniform 0 light none blue none
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=10 after video t=9.567 dropped=22 fps=62.24066390041494]
    CHECK ok 20-number: vendtime = 9.567 (wanted 7.5..10.5)
    CHECK ok 21-number: venddropped = 22 (wanted 0..180)
    CHECK ok 22-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 0c68fbcd rows 298 uniform 0 light none blue none
    CHECK ok 23-plugin: plugin-container 12970: alive (state S, cpu ticks 789 to 797)

