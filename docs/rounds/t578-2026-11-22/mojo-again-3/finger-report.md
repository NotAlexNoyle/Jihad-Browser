# Finger suite report — 2026-11-22T14:44:03

Shells: mojo. Scripts: 2. 156 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | flash-video-flowplayer | **pass** | 9 ok, 0 failed | CHECK ok 21-plugin: plugin-container 26964: alive (state S, cpu ticks 787 to 800) | cavekit-flash.md R8 |
| mojo | flash-video-h264-mp4 | **pass** | 11 ok, 0 failed | CHECK ok 23-plugin: plugin-container 30850: alive (state S, cpu ticks 798 to 806) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (65127/74467831) jihad (start) running, process 5300
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (65131/654818052) jihad-mochi (start) running, process 4654
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (65136/526761902) jihad-mojo (start) running, process 32707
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

    mojo card on http://192.168.1.245:8097/title/i004-vp6a: connected at +2 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 13-rect m
    WAIT ok 14-content m
    CHECK ok 15-flash-rate: content 0,74-478,502: 3.0 s, flips 24 (8.0/s), changes 24 (8.0/s), reads 31, distinct 25, spacing median 66 p90 96 max 137 ms (wanted 5..40/s)
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-flash-drawn: drawn: region 0,74-478,502: colours 4096 hash 542f78d1 rows 428 uniform 97 light 74-474 blue none
    CHECK ok 18-flash-rate: content 0,74-478,502: 3.0 s, flips 45 (15.0/s), changes 45 (15.0/s), reads 46, distinct 46, spacing median 67 p90 76 max 83 ms (wanted 5..40/s)
    WAIT ok 19-still m
    CHECK ok 20-flash-drawn: drawn: region 0,74-478,502: colours 4096 hash 6b8e994c rows 428 uniform 103 light 74-474 blue none
    CHECK ok 21-plugin: plugin-container 26964: alive (state S, cpu ticks 787 to 800)

### mojo / flash-video-h264-mp4 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/bbb-h264-360.mp4: connected at +1 s, load done at +7 s, 6 content frames at +7 s; th
    WAIT ok 13-text vmeta = [vmeta codec=avc1 w=640 h=360 d=10]
    WAIT ok 14-text video = [video t=1.233 dropped=12 fps=0]
    CHECK ok 15-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 16-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 5babda53 rows 298 uniform 0 light none blue none (TORN)
    CHECK ok 17-flash-rate: content 40,114-440,412: 5.0 s, flips 155 (31.0/s), changes 97 (19.4/s), reads 157, distinct 96, spacing median 23 p90 56 max 188 ms (wanted 7.5..40/s)
    CHECK ok 18-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash fe58850c rows 298 uniform 0 light none blue none
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=10 after video t=9.433 dropped=18 fps=57.47126436781609]
    CHECK ok 20-number: vendtime = 9.433 (wanted 7.5..10.5)
    CHECK ok 21-number: venddropped = 18 (wanted 0..180)
    CHECK ok 22-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash fe58850c rows 298 uniform 0 light none blue none
    CHECK ok 23-plugin: plugin-container 30850: alive (state S, cpu ticks 798 to 806)

