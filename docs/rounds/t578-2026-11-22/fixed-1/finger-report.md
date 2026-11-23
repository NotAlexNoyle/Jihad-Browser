# Finger suite report — 2026-11-22T14:47:34

Shells: enyo, mochi, mojo. Scripts: 2. 1112 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-video-flowplayer | **pass** | 9 ok, 0 failed | CHECK ok 24-plugin: plugin-container 4076: alive (state S, cpu ticks 815 to 828) | cavekit-flash.md R8 |
| enyo | flash-video-h264-mp4 | **fail** | 0 ok, 0 failed | the session did not reach its end (rc 124) | cavekit-flash.md R8 |
| mochi | flash-video-flowplayer | **pass** | 9 ok, 0 failed | CHECK ok 24-plugin: plugin-container 30710: alive (state S, cpu ticks 784 to 796) | cavekit-flash.md R8 |
| mochi | flash-video-h264-mp4 | **pass** | 10 ok, 0 failed | CHECK ok 23-plugin: plugin-container 1844: alive (state S, cpu ticks 783 to 791) | cavekit-flash.md R8 |
| mojo | flash-video-flowplayer | **pass** | 9 ok, 0 failed | CHECK ok 24-plugin: plugin-container 5352: alive (state S, cpu ticks 762 to 775) | cavekit-flash.md R8 |
| mojo | flash-video-h264-mp4 | **pass** | 10 ok, 0 failed | CHECK ok 23-plugin: plugin-container 9087: alive (state S, cpu ticks 816 to 824) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (66293/236230567) jihad (start) running, process 28948
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (66298/927642863) jihad-mochi (start) running, process 3726
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (66304/119865824) jihad-mojo (start) running, process 10851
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

    enyo card on http://192.168.1.245:8097/title/i004-vp6a: connected at +2 s, load done at +8 s, 3 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 16-rect m
    WAIT ok 17-content m
    CHECK ok 18-flash-rate: content 0,83-478,511: 3.0 s, flips 48 (16.0/s), changes 48 (16.0/s), reads 49, distinct 49, spacing median 66 p90 82 max 112 ms (wanted 5..40/s)
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-flash-rate: content 0,83-478,511: 2.0 s, flips 30 (15.0/s), changes 30 (15.0/s), reads 31, distinct 31, spacing median 66 p90 75 max 84 ms (wanted 5..40/s)
    CHECK ok 21-flash-drawn: drawn: region 0,83-478,511: colours 3076 hash 34c9e3c7 rows 428 uniform 39 light 83-510 blue none
    WAIT ok 22-still m
    CHECK ok 23-flash-drawn: drawn: region 0,83-478,511: colours 4096 hash 6b8e994c rows 428 uniform 103 light 83-483 blue none
    CHECK ok 24-plugin: plugin-container 4076: alive (state S, cpu ticks 815 to 828)

### enyo / flash-video-h264-mp4 — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/bbb-h264-360.mp4: connected at +20 s, load done at +80 s, 0 content frames at +110 s
    the session did not reach its end (rc 124)

### mochi / flash-video-flowplayer — pass

    mochi card on http://192.168.1.245:8097/title/i004-vp6a: connected at +3 s, load done at +9 s, 4 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 16-rect m
    WAIT ok 17-content m
    CHECK ok 18-flash-rate: content 0,79-478,507: 3.0 s, flips 45 (15.0/s), changes 45 (15.0/s), reads 46, distinct 46, spacing median 65 p90 104 max 140 ms (wanted 5..40/s)
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-flash-rate: content 0,79-478,507: 2.0 s, flips 30 (15.0/s), changes 30 (15.0/s), reads 31, distinct 31, spacing median 67 p90 97 max 110 ms (wanted 5..40/s)
    CHECK ok 21-flash-drawn: drawn: region 0,79-478,507: colours 2871 hash 40794de2 rows 428 uniform 96 light 79-506 blue none
    WAIT ok 22-still m
    CHECK ok 23-flash-drawn: drawn: region 0,79-478,507: colours 4096 hash 6b8e994c rows 428 uniform 103 light 79-479 blue none
    CHECK ok 24-plugin: plugin-container 30710: alive (state S, cpu ticks 784 to 796)

### mochi / flash-video-h264-mp4 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/bbb-h264-360.mp4: connected at +1 s, load done at +8 s, 7 content frames at +8 s; t
    WAIT ok 14-text vmeta = [vmeta codec=avc1 w=640 h=360 d=10]
    WAIT ok 15-text video = [video t=0.967 dropped=6 fps=0]
    CHECK ok 16-flash-rate: content 40,119-440,417: 3.0 s, flips 101 (33.7/s), changes 67 (22.3/s), reads 102, distinct 68, spacing median 21 p90 44 max 146 ms (wanted 7.5..40/s)
    CHECK ok 17-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 17e6c932 rows 298 uniform 0 light none blue none
    CHECK ok 18-decoder: the kernel's video decoder: no arena fault in the last two minutes
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=10 after video t=9.167 dropped=12 fps=64.37768240343348]
    CHECK ok 20-number: vendtime = 9.167 (wanted 7.5..10.5)
    CHECK ok 21-number: venddropped = 12 (wanted 0..180)
    CHECK ok 22-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 9dc701fb rows 298 uniform 0 light none blue none
    CHECK ok 23-plugin: plugin-container 1844: alive (state S, cpu ticks 783 to 791)

### mojo / flash-video-flowplayer — pass

    mojo card on http://192.168.1.245:8097/title/i004-vp6a: connected at +3 s, load done at +10 s, 7 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_G
    WAIT ok 16-rect m
    WAIT ok 17-content m
    CHECK ok 18-flash-rate: content 0,74-478,502: 3.0 s, flips 44 (14.7/s), changes 44 (14.7/s), reads 45, distinct 45, spacing median 67 p90 81 max 135 ms (wanted 5..40/s)
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-flash-rate: content 0,74-478,502: 2.0 s, flips 30 (15.0/s), changes 30 (15.0/s), reads 31, distinct 31, spacing median 67 p90 73 max 79 ms (wanted 5..40/s)
    CHECK ok 21-flash-drawn: drawn: region 0,74-478,502: colours 2551 hash a07bbae9 rows 428 uniform 103 light 74-501 blue none
    WAIT ok 22-still m
    CHECK ok 23-flash-drawn: drawn: region 0,74-478,502: colours 4096 hash 6b8e994c rows 428 uniform 103 light 74-474 blue none
    CHECK ok 24-plugin: plugin-container 5352: alive (state S, cpu ticks 762 to 775)

### mojo / flash-video-h264-mp4 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/bbb-h264-360.mp4: connected at +1 s, load done at +7 s, 9 content frames at +7 s; th
    WAIT ok 14-text vmeta = [vmeta codec=avc1 w=640 h=360 d=10]
    WAIT ok 15-text video = [video t=2.1 dropped=7 fps=64.65517241379311]
    CHECK ok 16-flash-rate: content 40,114-440,412: 3.0 s, flips 111 (37.0/s), changes 75 (25.0/s), reads 112, distinct 76, spacing median 21 p90 54 max 104 ms (wanted 7.5..40/s)
    CHECK ok 17-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 0b280f83 rows 298 uniform 0 light none blue none
    CHECK ok 18-decoder: the kernel's video decoder: no arena fault in the last two minutes
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=10 after video t=9.1 dropped=7 fps=65.78947368421052]
    CHECK ok 20-number: vendtime = 9.1 (wanted 7.5..10.5)
    CHECK ok 21-number: venddropped = 7 (wanted 0..180)
    CHECK ok 22-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash a2abfc80 rows 298 uniform 0 light none blue none
    CHECK ok 23-plugin: plugin-container 9087: alive (state S, cpu ticks 816 to 824)

