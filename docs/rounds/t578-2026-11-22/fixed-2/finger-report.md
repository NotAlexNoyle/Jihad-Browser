# Finger suite report — 2026-11-22T15:06:07

Shells: enyo, mochi, mojo. Scripts: 2. 424 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-video-flowplayer | **pass** | 9 ok, 0 failed | CHECK ok 24-plugin: plugin-container 14248: alive (state S, cpu ticks 794 to 808) | cavekit-flash.md R8 |
| enyo | flash-video-h264-mp4 | **pass** | 10 ok, 0 failed | CHECK ok 23-plugin: plugin-container 17799: alive (state S, cpu ticks 753 to 761) | cavekit-flash.md R8 |
| mochi | flash-video-flowplayer | **pass** | 9 ok, 0 failed | CHECK ok 24-plugin: plugin-container 21018: alive (state S, cpu ticks 774 to 786) | cavekit-flash.md R8 |
| mochi | flash-video-h264-mp4 | **pass** | 10 ok, 0 failed | CHECK ok 23-plugin: plugin-container 24333: alive (state S, cpu ticks 806 to 813) | cavekit-flash.md R8 |
| mojo | flash-video-flowplayer | **pass** | 9 ok, 0 failed | CHECK ok 24-plugin: plugin-container 27516: alive (state S, cpu ticks 842 to 855) | cavekit-flash.md R8 |
| mojo | flash-video-h264-mp4 | **pass** | 10 ok, 0 failed | CHECK ok 23-plugin: plugin-container 31279: alive (state S, cpu ticks 804 to 812) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (66719/135131670) jihad (start) running, process 19579
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (66723/695240262) jihad-mochi (start) running, process 26187
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (66729/166945297) jihad-mojo (start) running, process 763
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

    enyo card on http://192.168.1.245:8097/title/i004-vp6a: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 16-rect m
    WAIT ok 17-content m
    CHECK ok 18-flash-rate: content 0,83-478,511: 3.0 s, flips 44 (14.7/s), changes 44 (14.7/s), reads 45, distinct 45, spacing median 68 p90 81 max 189 ms (wanted 5..40/s)
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-flash-rate: content 0,83-478,511: 2.0 s, flips 30 (15.0/s), changes 30 (15.0/s), reads 31, distinct 31, spacing median 68 p90 75 max 81 ms (wanted 5..40/s)
    CHECK ok 21-flash-drawn: drawn: region 0,83-478,511: colours 2987 hash f2572a2c rows 428 uniform 96 light 83-510 blue none
    WAIT ok 22-still m
    CHECK ok 23-flash-drawn: drawn: region 0,83-478,511: colours 4096 hash 6b8e994c rows 428 uniform 103 light 83-483 blue none
    CHECK ok 24-plugin: plugin-container 14248: alive (state S, cpu ticks 794 to 808)

### enyo / flash-video-h264-mp4 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/bbb-h264-360.mp4: connected at +2 s, load done at +7 s, 8 content frames at +7 s; th
    WAIT ok 14-text vmeta = [vmeta codec=avc1 w=640 h=360 d=10]
    WAIT ok 15-text video = [video t=2.8 dropped=30 fps=68.18181818181819]
    CHECK ok 16-flash-rate: content 40,123-440,421: 3.0 s, flips 116 (38.7/s), changes 69 (23.0/s), reads 117, distinct 70, spacing median 20 p90 37 max 130 ms (wanted 7.5..40/s)
    CHECK ok 17-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 9dc701fb rows 298 uniform 0 light none blue none
    CHECK ok 18-decoder: the kernel's video decoder: no arena fault in the last two minutes
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=10 after video t=9.033 dropped=37 fps=66.3716814159292]
    CHECK ok 20-number: vendtime = 9.033 (wanted 7.5..10.5)
    CHECK ok 21-number: venddropped = 37 (wanted 0..180)
    CHECK ok 22-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 0c68fbcd rows 298 uniform 0 light none blue none
    CHECK ok 23-plugin: plugin-container 17799: alive (state S, cpu ticks 753 to 761)

### mochi / flash-video-flowplayer — pass

    mochi card on http://192.168.1.245:8097/title/i004-vp6a: connected at +1 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 16-rect m
    WAIT ok 17-content m
    CHECK ok 18-flash-rate: content 0,79-478,507: 3.0 s, flips 44 (14.7/s), changes 44 (14.7/s), reads 45, distinct 45, spacing median 66 p90 78 max 138 ms (wanted 5..40/s)
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-flash-rate: content 0,79-478,507: 2.0 s, flips 30 (15.0/s), changes 30 (15.0/s), reads 31, distinct 31, spacing median 67 p90 71 max 73 ms (wanted 5..40/s)
    CHECK ok 21-flash-drawn: drawn: region 0,79-478,507: colours 2551 hash a07bbae9 rows 428 uniform 103 light 79-506 blue none
    WAIT ok 22-still m
    CHECK ok 23-flash-drawn: drawn: region 0,79-478,507: colours 4096 hash 6b8e994c rows 428 uniform 103 light 79-479 blue none
    CHECK ok 24-plugin: plugin-container 21018: alive (state S, cpu ticks 774 to 786)

### mochi / flash-video-h264-mp4 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/bbb-h264-360.mp4: connected at +1 s, load done at +7 s, 8 content frames at +7 s; t
    WAIT ok 14-text vmeta = [vmeta codec=avc1 w=640 h=360 d=10]
    WAIT ok 15-text video = [video t=1.9 dropped=9 fps=76.14213197969544]
    CHECK ok 16-flash-rate: content 40,119-440,417: 3.0 s, flips 115 (38.3/s), changes 79 (26.3/s), reads 116, distinct 80, spacing median 21 p90 42 max 134 ms (wanted 7.5..40/s)
    CHECK ok 17-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash a2abfc80 rows 298 uniform 0 light none blue none
    CHECK ok 18-decoder: the kernel's video decoder: no arena fault in the last two minutes
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=10 after video t=9.9 dropped=9 fps=67.87330316742081]
    CHECK ok 20-number: vendtime = 9.9 (wanted 7.5..10.5)
    CHECK ok 21-number: venddropped = 9 (wanted 0..180)
    CHECK ok 22-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash a2abfc80 rows 298 uniform 0 light none blue none
    CHECK ok 23-plugin: plugin-container 24333: alive (state S, cpu ticks 806 to 813)

### mojo / flash-video-flowplayer — pass

    mojo card on http://192.168.1.245:8097/title/i004-vp6a: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 16-rect m
    WAIT ok 17-content m
    CHECK ok 18-flash-rate: content 0,74-478,502: 3.0 s, flips 44 (14.7/s), changes 44 (14.7/s), reads 46, distinct 45, spacing median 66 p90 76 max 309 ms (wanted 5..40/s)
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-flash-rate: content 0,74-478,502: 2.0 s, flips 29 (14.5/s), changes 29 (14.5/s), reads 30, distinct 30, spacing median 67 p90 85 max 149 ms (wanted 5..40/s)
    CHECK ok 21-flash-drawn: drawn: region 0,74-478,502: colours 2553 hash 3fe3c954 rows 428 uniform 100 light 74-501 blue none
    WAIT ok 22-still m
    CHECK ok 23-flash-drawn: drawn: region 0,74-478,502: colours 4096 hash 6b8e994c rows 428 uniform 103 light 74-474 blue none
    CHECK ok 24-plugin: plugin-container 27516: alive (state S, cpu ticks 842 to 855)

### mojo / flash-video-h264-mp4 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/bbb-h264-360.mp4: connected at +1 s, load done at +7 s, 8 content frames at +7 s; th
    WAIT ok 14-text vmeta = [vmeta codec=avc1 w=640 h=360 d=10]
    WAIT ok 15-text video = [video t=3.367 dropped=15 fps=70.75471698113208]
    CHECK ok 16-flash-rate: content 40,114-440,412: 3.0 s, flips 108 (36.0/s), changes 66 (22.0/s), reads 109, distinct 66, spacing median 21 p90 45 max 131 ms (wanted 7.5..40/s)
    CHECK ok 17-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash a2abfc80 rows 298 uniform 0 light none blue none
    CHECK ok 18-decoder: the kernel's video decoder: no arena fault in the last two minutes
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=10 after video t=9.367 dropped=15 fps=69.12442396313364]
    CHECK ok 20-number: vendtime = 9.367 (wanted 7.5..10.5)
    CHECK ok 21-number: venddropped = 15 (wanted 0..180)
    CHECK ok 22-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash a2abfc80 rows 298 uniform 0 light none blue none
    CHECK ok 23-plugin: plugin-container 31279: alive (state S, cpu ticks 804 to 812)

