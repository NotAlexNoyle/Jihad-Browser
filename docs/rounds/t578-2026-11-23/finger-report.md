# Finger suite report — 2026-11-23T20:00:16

Shells: enyo, mochi, mojo. Scripts: 16. 4395 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-video-controls | **pass** | 18 ok, 0 failed | CHECK ok 35-plugin: plugin-container 29885: alive (state S, cpu ticks 2732 to 2742) | cavekit-flash.md R8 |
| enyo | flash-video-flowplayer | **pass** | 9 ok, 0 failed | CHECK ok 24-plugin: plugin-container 2967: alive (state S, cpu ticks 813 to 826) | cavekit-flash.md R8 |
| enyo | flash-video-h264-240 | **pass** | 14 ok, 0 failed | CHECK ok 27-plugin: plugin-container 6659: alive (state S, cpu ticks 1423 to 1434) | cavekit-flash.md R8 |
| enyo | flash-video-h264-360 | **pass** | 14 ok, 0 failed | CHECK ok 27-plugin: plugin-container 10426: alive (state S, cpu ticks 1451 to 1461) | cavekit-flash.md R8 |
| enyo | flash-video-h264-480 | **pass** | 14 ok, 0 failed | CHECK ok 27-plugin: plugin-container 14005: alive (state R, cpu ticks 1529 to 1539) | cavekit-flash.md R8 |
| enyo | flash-video-h264-mp4 | **pass** | 10 ok, 0 failed | CHECK ok 23-plugin: plugin-container 17668: alive (state S, cpu ticks 744 to 753) | cavekit-flash.md R8 |
| enyo | flash-video-mediaelement | **pass** | 8 ok, 0 failed | CHECK ok 17-plugin: plugin-container 20882: alive (state S, cpu ticks 807 to 815) | cavekit-flash.md R8 |
| enyo | flash-video-slow | **pass** | 13 ok, 0 failed | CHECK ok 27-plugin: plugin-container 24494: alive (state S, cpu ticks 721 to 731) | cavekit-flash.md R8 |
| enyo | flash-video-spark-240 | **pass** | 13 ok, 0 failed | CHECK ok 26-plugin: plugin-container 29053: alive (state S, cpu ticks 592 to 603) | cavekit-flash.md R8 |
| enyo | flash-video-spark-360 | **pass** | 13 ok, 0 failed | CHECK ok 26-plugin: plugin-container 32754: alive (state S, cpu ticks 705 to 715) | cavekit-flash.md R8 |
| enyo | flash-video-spark-480 | **pass** | 13 ok, 0 failed | CHECK ok 26-plugin: plugin-container 4270: alive (state S, cpu ticks 844 to 854) | cavekit-flash.md R8 |
| enyo | flash-video-spark-sheep | **pass** | 11 ok, 0 failed | CHECK ok 24-plugin: plugin-container 8167: alive (state S, cpu ticks 339 to 350) | cavekit-flash.md R8 |
| enyo | flash-video-spark-small | **pass** | 11 ok, 0 failed | CHECK ok 24-plugin: plugin-container 11888: alive (state S, cpu ticks 465 to 476) | cavekit-flash.md R8 |
| enyo | flash-video-vp6-176 | **pass** | 14 ok, 0 failed | CHECK ok 26-plugin: plugin-container 16016: alive (state S, cpu ticks 2891 to 2901) | cavekit-flash.md R8 |
| enyo | flash-video-vp6-272 | **pass** | 14 ok, 0 failed | CHECK ok 26-plugin: plugin-container 21819: alive (state S, cpu ticks 2597 to 2608) | cavekit-flash.md R8 |
| enyo | flash-video-vp6a | **pass** | 12 ok, 0 failed | CHECK ok 25-plugin: plugin-container 26898: alive (state S, cpu ticks 596 to 607) | cavekit-flash.md R8 |
| mochi | flash-video-controls | **pass** | 18 ok, 0 failed | CHECK ok 35-plugin: plugin-container 30605: alive (state S, cpu ticks 2597 to 2607) | cavekit-flash.md R8 |
| mochi | flash-video-flowplayer | **pass** | 9 ok, 0 failed | CHECK ok 24-plugin: plugin-container 3191: alive (state S, cpu ticks 797 to 810) | cavekit-flash.md R8 |
| mochi | flash-video-h264-240 | **pass** | 14 ok, 0 failed | CHECK ok 27-plugin: plugin-container 6682: alive (state S, cpu ticks 1595 to 1606) | cavekit-flash.md R8 |
| mochi | flash-video-h264-360 | **pass** | 14 ok, 0 failed | CHECK ok 27-plugin: plugin-container 10318: alive (state S, cpu ticks 1311 to 1321) | cavekit-flash.md R8 |
| mochi | flash-video-h264-480 | **pass** | 14 ok, 0 failed | CHECK ok 27-plugin: plugin-container 13838: alive (state S, cpu ticks 1561 to 1572) | cavekit-flash.md R8 |
| mochi | flash-video-h264-mp4 | **pass** | 10 ok, 0 failed | CHECK ok 23-plugin: plugin-container 17484: alive (state S, cpu ticks 771 to 779) | cavekit-flash.md R8 |
| mochi | flash-video-mediaelement | **fail** | 7 ok, 1 failed | CHECK FAIL 13-flash-rate: content 0,79-640,437: 5.0 s, flips 35 (7.0/s), changes 3 (0.6/s), reads 37, distinct 4, spacing median 179 p90 194 max 230 ms (wanted 5..40/s); frames: kept/mochi-flash-video-mediaelement-13-flash-rate_.jpg | cavekit-flash.md R8 |
| mochi | flash-video-slow | **pass** | 13 ok, 0 failed | CHECK ok 27-plugin: plugin-container 24296: alive (state S, cpu ticks 720 to 731) | cavekit-flash.md R8 |
| mochi | flash-video-spark-240 | **pass** | 13 ok, 0 failed | CHECK ok 26-plugin: plugin-container 29098: alive (state S, cpu ticks 588 to 598) | cavekit-flash.md R8 |
| mochi | flash-video-spark-360 | **pass** | 13 ok, 0 failed | CHECK ok 26-plugin: plugin-container 534: alive (state S, cpu ticks 718 to 729) | cavekit-flash.md R8 |
| mochi | flash-video-spark-480 | **pass** | 13 ok, 0 failed | CHECK ok 26-plugin: plugin-container 4672: alive (state S, cpu ticks 800 to 811) | cavekit-flash.md R8 |
| mochi | flash-video-spark-sheep | **pass** | 11 ok, 0 failed | CHECK ok 24-plugin: plugin-container 8507: alive (state S, cpu ticks 330 to 341) | cavekit-flash.md R8 |
| mochi | flash-video-spark-small | **pass** | 11 ok, 0 failed | CHECK ok 24-plugin: plugin-container 12068: alive (state S, cpu ticks 459 to 470) | cavekit-flash.md R8 |
| mochi | flash-video-vp6-176 | **pass** | 14 ok, 0 failed | CHECK ok 26-plugin: plugin-container 16309: alive (state S, cpu ticks 2739 to 2749) | cavekit-flash.md R8 |
| mochi | flash-video-vp6-272 | **pass** | 14 ok, 0 failed | CHECK ok 26-plugin: plugin-container 22598: alive (state S, cpu ticks 2394 to 2405) | cavekit-flash.md R8 |
| mochi | flash-video-vp6a | **pass** | 12 ok, 0 failed | CHECK ok 25-plugin: plugin-container 27864: alive (state S, cpu ticks 568 to 579) | cavekit-flash.md R8 |
| mojo | flash-video-controls | **pass** | 18 ok, 0 failed | CHECK ok 35-plugin: plugin-container 31488: alive (state S, cpu ticks 2279 to 2290) | cavekit-flash.md R8 |
| mojo | flash-video-flowplayer | **pass** | 9 ok, 0 failed | CHECK ok 24-plugin: plugin-container 4385: alive (state S, cpu ticks 788 to 801) | cavekit-flash.md R8 |
| mojo | flash-video-h264-240 | **pass** | 14 ok, 0 failed | CHECK ok 27-plugin: plugin-container 7952: alive (state S, cpu ticks 1530 to 1541) | cavekit-flash.md R8 |
| mojo | flash-video-h264-360 | **pass** | 14 ok, 0 failed | CHECK ok 27-plugin: plugin-container 11617: alive (state S, cpu ticks 1484 to 1495) | cavekit-flash.md R8 |
| mojo | flash-video-h264-480 | **pass** | 14 ok, 0 failed | CHECK ok 27-plugin: plugin-container 15122: alive (state S, cpu ticks 1508 to 1519) | cavekit-flash.md R8 |
| mojo | flash-video-h264-mp4 | **pass** | 10 ok, 0 failed | CHECK ok 23-plugin: plugin-container 18562: alive (state S, cpu ticks 791 to 798) | cavekit-flash.md R8 |
| mojo | flash-video-mediaelement | **pass** | 8 ok, 0 failed | CHECK ok 17-plugin: plugin-container 21776: alive (state S, cpu ticks 822 to 830) | cavekit-flash.md R8 |
| mojo | flash-video-slow | **pass** | 13 ok, 0 failed | CHECK ok 27-plugin: plugin-container 25060: alive (state S, cpu ticks 719 to 729) | cavekit-flash.md R8 |
| mojo | flash-video-spark-240 | **pass** | 13 ok, 0 failed | CHECK ok 26-plugin: plugin-container 29700: alive (state S, cpu ticks 579 to 590) | cavekit-flash.md R8 |
| mojo | flash-video-spark-360 | **pass** | 13 ok, 0 failed | CHECK ok 26-plugin: plugin-container 1021: alive (state S, cpu ticks 694 to 704) | cavekit-flash.md R8 |
| mojo | flash-video-spark-480 | **pass** | 13 ok, 0 failed | CHECK ok 26-plugin: plugin-container 5025: alive (state S, cpu ticks 839 to 851) | cavekit-flash.md R8 |
| mojo | flash-video-spark-sheep | **pass** | 11 ok, 0 failed | CHECK ok 24-plugin: plugin-container 8603: alive (state S, cpu ticks 336 to 346) | cavekit-flash.md R8 |
| mojo | flash-video-spark-small | **pass** | 11 ok, 0 failed | CHECK ok 24-plugin: plugin-container 12074: alive (state S, cpu ticks 461 to 472) | cavekit-flash.md R8 |
| mojo | flash-video-vp6-176 | **pass** | 14 ok, 0 failed | CHECK ok 26-plugin: plugin-container 16114: alive (state S, cpu ticks 2813 to 2824) | cavekit-flash.md R8 |
| mojo | flash-video-vp6-272 | **pass** | 14 ok, 0 failed | CHECK ok 26-plugin: plugin-container 22385: alive (state S, cpu ticks 2527 to 2538) | cavekit-flash.md R8 |
| mojo | flash-video-vp6a | **pass** | 12 ok, 0 failed | CHECK ok 25-plugin: plugin-container 27313: alive (state S, cpu ticks 578 to 589) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (174723/306331487) jihad (start) running, process 29146
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (174733/79576818) jihad-mochi (start) running, process 30040
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (174743/797406149) jihad-mojo (start) running, process 29471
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

### enyo / flash-video-controls — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +1 s, load done at +8 s, 7 content frame
    WAIT ok 13-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 14-text video = [video t=4.362 dropped=13 fps=23.121387283236995]
    WAIT ok 15-content m
    CHECK ok 16-sound: sound at the output sink: peak 2342 rms 465 frames 45056 hz 182 env 1292,1176,1182,2065,2342,1958, the speaker amp on, the media volume 23
    WAIT ok 18-text vctl = [vctl pause t=18.285]
    WAIT ok 19-still m
    CHECK ok 21-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 22-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 24-text vctl = [vctl resume t=18.285]
    WAIT ok 25-differs m
    CHECK ok 26-sound: sound at the output sink: peak 6125 rms 1651 frames 45056 hz 93 env 4265,4246,6125,6067,6065,5771, the speaker amp on, the media volume 23
    WAIT ok 29-text vctl = [vctl seek 40 t=30.066]
    WAIT ok 30-differs m
    WAIT ok 31-text video = [video t=44.329 dropped=49 fps=25.641025641025642]
    CHECK ok 32-number: vtime = 45.453 (wanted 38..58)
    WAIT ok 33-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.595 dropped=93 fps=24.232633279483036]
    CHECK ok 34-number: vendtime = 86.595 (wanted 84.3..87.3)
    CHECK ok 35-plugin: plugin-container 29885: alive (state S, cpu ticks 2732 to 2742)

### enyo / flash-video-flowplayer — pass

    enyo card on http://192.168.1.245:8097/title/i004-vp6a: connected at +2 s, load done at +8 s, 3 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 16-rect m
    WAIT ok 17-content m
    CHECK ok 18-flash-rate: content 0,83-478,511: 3.0 s, flips 44 (14.7/s), changes 44 (14.7/s), reads 45, distinct 45, spacing median 67 p90 83 max 168 ms (wanted 5..40/s)
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-flash-rate: content 0,83-478,511: 2.0 s, flips 30 (15.0/s), changes 30 (15.0/s), reads 31, distinct 31, spacing median 66 p90 71 max 106 ms (wanted 5..40/s)
    CHECK ok 21-flash-drawn: drawn: region 0,83-478,511: colours 2967 hash 7e688881 rows 428 uniform 96 light 83-510 blue none
    WAIT ok 22-still m
    CHECK ok 23-flash-drawn: drawn: region 0,83-478,511: colours 4096 hash 6b8e994c rows 428 uniform 103 light 83-483 blue none
    CHECK ok 24-plugin: plugin-container 2967: alive (state S, cpu ticks 813 to 826)

### enyo / flash-video-h264-240 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-240.flv: connected at +2 s, load done at +8 s, 8 content frames at +8 s; th
    WAIT ok 13-text vmeta = [vmeta codec=7 w=426 h=240 d=20.025]
    WAIT ok 14-text video = [video t=3.971 dropped=17 fps=56.390977443609025]
    CHECK ok 15-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 16-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 861ea010 rows 298 uniform 0 light none blue none
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 19-sound: sound at the output sink: peak 3902 rms 2750 frames 45056 hz 440 env 3895,3895,3902,3898,3895,3892, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 20-flash-rate: content 40,123-440,421: 10.0 s, flips 284 (28.4/s), changes 186 (18.6/s), reads 289, distinct 187, spacing median 22 p90 60 max 407 ms (wanted 11.2..40/s)
    CHECK ok 21-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash bd1f2483 rows 298 uniform 0 light none blue none
    WAIT ok 22-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.487 dropped=87 fps=47.3186119873817]
    CHECK ok 23-audio-watched: the audio watched: 12 readings over 12 s, all running, the stream the plugin's
    CHECK ok 24-number: vendtime = 19.487 (wanted 17.5..20.5)
    CHECK ok 25-number: venddropped = 87 (wanted 0..288)
    CHECK ok 26-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash bd1f2483 rows 298 uniform 0 light none blue none
    CHECK ok 27-plugin: plugin-container 6659: alive (state S, cpu ticks 1423 to 1434)

### enyo / flash-video-h264-360 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +1 s, load done at +8 s, 7 content frames at +8 s; th
    WAIT ok 13-text vmeta = [vmeta codec=7 w=640 h=360 d=20.025]
    WAIT ok 14-text video = [video t=3.056 dropped=0 fps=69.12442396313364]
    CHECK ok 15-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 16-flash-drawn: drawn: region 40,123-440,421: colours 3595 hash 70672725 rows 298 uniform 0 light none blue 123-420
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 19-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3896,3896,3897,3895,3896,3893, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 20-flash-rate: content 40,123-440,421: 10.0 s, flips 308 (30.8/s), changes 190 (19.0/s), reads 310, distinct 191, spacing median 22 p90 64 max 294 ms (wanted 13.4..40/s)
    CHECK ok 21-flash-drawn: drawn: region 40,123-440,421: colours 3917 hash cbd9b853 rows 298 uniform 0 light none blue 123-420
    WAIT ok 22-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.775 dropped=41 fps=57.69230769230769]
    CHECK ok 23-audio-watched: the audio watched: 13 readings over 13 s, all running, the stream the plugin's
    CHECK ok 24-number: vendtime = 19.775 (wanted 17.5..20.5)
    CHECK ok 25-number: venddropped = 41 (wanted 0..288)
    CHECK ok 26-flash-drawn: drawn: region 40,123-440,421: colours 3829 hash 11c655b2 rows 298 uniform 0 light none blue 123-420
    CHECK ok 27-plugin: plugin-container 10426: alive (state S, cpu ticks 1451 to 1461)

### enyo / flash-video-h264-480 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-480.flv: connected at +2 s, load done at +8 s, 7 content frames at +8 s; th
    WAIT ok 13-text vmeta = [vmeta codec=7 w=854 h=480 d=20.025]
    WAIT ok 14-text video = [video t=2.691 dropped=11 fps=51.90311418685121]
    CHECK ok 15-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 16-flash-drawn: drawn: region 40,123-440,421: colours 3264 hash efcffd90 rows 298 uniform 0 light none blue 123-420
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 19-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3895,3895,3896,3896,3897,3893, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 20-flash-rate: content 40,123-440,421: 10.0 s, flips 267 (26.7/s), changes 178 (17.8/s), reads 273, distinct 177, spacing median 25 p90 67 max 408 ms (wanted 9.3..40/s)
    CHECK ok 21-flash-drawn: drawn: region 40,123-440,421: colours 3529 hash ab04f160 rows 298 uniform 0 light none blue 123-420
    WAIT ok 22-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.67 dropped=78 fps=51.54639175257732]
    CHECK ok 23-audio-watched: the audio watched: 12 readings over 12 s, all running, the stream the plugin's
    CHECK ok 24-number: vendtime = 19.67 (wanted 17.5..20.5)
    CHECK ok 25-number: venddropped = 78 (wanted 0..288)
    CHECK ok 26-flash-drawn: drawn: region 40,123-440,421: colours 3495 hash e242d890 rows 298 uniform 0 light none blue 123-420
    CHECK ok 27-plugin: plugin-container 14005: alive (state R, cpu ticks 1529 to 1539)

### enyo / flash-video-h264-mp4 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/bbb-h264-360.mp4: connected at +1 s, load done at +7 s, 6 content frames at +7 s; th
    WAIT ok 14-text vmeta = [vmeta codec=avc1 w=640 h=360 d=10]
    WAIT ok 15-text video = [video t=1.333 dropped=18 fps=0]
    CHECK ok 16-flash-rate: content 40,123-440,421: 3.0 s, flips 108 (36.0/s), changes 68 (22.7/s), reads 109, distinct 68, spacing median 19 p90 40 max 148 ms (wanted 7.5..40/s)
    CHECK ok 17-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 17e6c932 rows 298 uniform 0 light none blue none
    CHECK ok 18-decoder: the kernel's video decoder: no arena fault in the last two minutes
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=10 after video t=9.7 dropped=29 fps=69.76744186046511]
    CHECK ok 20-number: vendtime = 9.7 (wanted 7.5..10.5)
    CHECK ok 21-number: venddropped = 29 (wanted 0..180)
    CHECK ok 22-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash fbab5118 rows 298 uniform 0 light none blue none
    CHECK ok 23-plugin: plugin-container 17668: alive (state S, cpu ticks 744 to 753)

### enyo / flash-video-mediaelement — pass

    enyo card on http://192.168.1.245:8097/title/bbb-h264-360: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 10-rect m
    WAIT ok 11-content m
    CHECK ok 12-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 13-flash-rate: content 0,83-640,441: 5.0 s, flips 70 (14.0/s), changes 28 (5.6/s), reads 71, distinct 28, spacing median 30 p90 185 max 196 ms (wanted 5..40/s)
    CHECK ok 14-flash-drawn: drawn: region 0,83-640,441: colours 4096 hash 561b5711 rows 358 uniform 0 light none blue none
    WAIT ok 15-still m
    CHECK ok 16-flash-drawn: drawn: region 0,83-640,441: colours 4096 hash 561b5711 rows 358 uniform 0 light none blue none
    CHECK ok 17-plugin: plugin-container 20882: alive (state S, cpu ticks 807 to 815)

### enyo / flash-video-slow — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/slow/40000/500000/10/video/gen-spark-240.flv: connected at +3 s, load done at +9 s, 11 con
    WAIT ok 14-text vmeta = [vmeta codec=2 w=426 h=240 d=20.025]
    WAIT ok 15-text video = [video t=0.025 dropped=0 fps=0]
    CHECK ok 16-flash-drawn: drawn: region 40,123-440,421: colours 3689 hash 4d992f11 rows 298 uniform 0 light none blue 205-224
    WAIT ok 17-text vstatus = [vstatus NetStream.Buffer.Empty t=4.023]
    CHECK ok 18-plugin: plugin-container 24494: alive (state S, cpu ticks 210 to 225)
    WAIT ok 19-text vstatus = [vstatus NetStream.Buffer.Full t=4.023]
    WAIT ok 21-differs m
    WAIT ok 22-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=6 fps=22.624434389140273]
    CHECK ok 23-number: vmaxgap = 16558 (wanted 8000..30000)
    CHECK ok 24-number: vgapat = 4.023 (wanted 4..16)
    CHECK ok 25-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 26-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 53017963 rows 298 uniform 0 light none blue none
    CHECK ok 27-plugin: plugin-container 24494: alive (state S, cpu ticks 721 to 731)

### enyo / flash-video-spark-240 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240.flv: connected at +2 s, load done at +9 s, 11 content frames at +9 s; 
    WAIT ok 13-text vmeta = [vmeta codec=2 w=426 h=240 d=20.025]
    WAIT ok 14-text video = [video t=3.892 dropped=3 fps=24.169184290030213]
    CHECK ok 15-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash c579ab6a rows 298 uniform 0 light none blue none
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3896,3896,3897,3895,3896,3892, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-flash-rate: content 40,123-440,421: 10.0 s, flips 210 (21.0/s), changes 208 (20.8/s), reads 213, distinct 204, spacing median 39 p90 89 max 261 ms (wanted 10.3..40/s)
    CHECK ok 20-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 53017963 rows 298 uniform 0 light none blue none
    WAIT ok 21-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.67 dropped=34 fps=24.469820554649267]
    CHECK ok 22-audio-watched: the audio watched: 13 readings over 12 s, all running, the stream the plugin's
    CHECK ok 23-number: vendtime = 19.67 (wanted 17.5..20.5)
    CHECK ok 24-number: venddropped = 34 (wanted 0..288)
    CHECK ok 25-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 53017963 rows 298 uniform 0 light none blue none
    CHECK ok 26-plugin: plugin-container 29053: alive (state S, cpu ticks 592 to 603)

### enyo / flash-video-spark-360 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-360.flv: connected at +2 s, load done at +9 s, 9 content frames at +9 s; t
    WAIT ok 13-text vmeta = [vmeta codec=2 w=640 h=360 d=20.025]
    WAIT ok 14-text video = [video t=2.952 dropped=6 fps=24]
    CHECK ok 15-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash b7d2d67d rows 298 uniform 0 light none blue none
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 3902 rms 2750 frames 45056 hz 440 env 3895,3896,3895,3895,3902,3892, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-flash-rate: content 40,123-440,421: 10.0 s, flips 209 (20.9/s), changes 208 (20.8/s), reads 210, distinct 208, spacing median 39 p90 86 max 205 ms (wanted 12.8..40/s)
    CHECK ok 20-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 70587089 rows 298 uniform 0 light none blue none
    WAIT ok 21-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.67 dropped=40 fps=23.923444976076556]
    CHECK ok 22-audio-watched: the audio watched: 13 readings over 13 s, all running, the stream the plugin's
    CHECK ok 23-number: vendtime = 19.67 (wanted 17.5..20.5)
    CHECK ok 24-number: venddropped = 40 (wanted 0..288)
    CHECK ok 25-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 70587089 rows 298 uniform 0 light none blue none
    CHECK ok 26-plugin: plugin-container 32754: alive (state S, cpu ticks 705 to 715)

### enyo / flash-video-spark-480 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-480.flv: connected at +3 s, load done at +9 s, 10 content frames at +9 s; 
    WAIT ok 13-text vmeta = [vmeta codec=2 w=854 h=480 d=20.025]
    WAIT ok 14-text video = [video t=4.258 dropped=19 fps=23.771790808240887]
    CHECK ok 15-flash-drawn: drawn: region 40,123-440,421: colours 4030 hash 7ea65108 rows 298 uniform 0 light none blue none
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 3902 rms 2750 frames 45056 hz 440 env 3897,3895,3896,3895,3902,3892, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-flash-rate: content 40,123-440,421: 10.0 s, flips 196 (19.6/s), changes 193 (19.3/s), reads 199, distinct 193, spacing median 40 p90 99 max 424 ms (wanted 11.5..40/s)
    CHECK ok 20-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash b3689f88 rows 298 uniform 0 light none blue none
    WAIT ok 21-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.487 dropped=59 fps=24.03846153846154]
    CHECK ok 22-audio-watched: the audio watched: 13 readings over 13 s, all running, the stream the plugin's
    CHECK ok 23-number: vendtime = 19.487 (wanted 17.5..20.5)
    CHECK ok 24-number: venddropped = 59 (wanted 0..288)
    CHECK ok 25-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash b3689f88 rows 298 uniform 0 light none blue none
    CHECK ok 26-plugin: plugin-container 4270: alive (state S, cpu ticks 844 to 854)

### enyo / flash-video-spark-sheep — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/sheep-spark.flv: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the
    WAIT ok 13-text video = [video t=1.75 dropped=7 fps=6.811409110259685]
    CHECK ok 14-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash b1bd815f rows 298 uniform 0 light 123-245 blue none
    CHECK ok 15-audio: the movie's audio: open running audible
    CHECK ok 17-flash-rate: content 40,123-440,421: 5.0 s, flips 69 (13.8/s), changes 64 (12.8/s), reads 71, distinct 62, spacing median 55 p90 151 max 286 ms (wanted 6.9..40/s)
    CHECK ok 18-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 70252f20 rows 298 uniform 0 light 123-148 blue none
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=8.803 after video t=8.803 dropped=89 fps=18.038331454340472]
    CHECK ok 20-audio-watched: the audio watched: 7 readings over 6 s, all running, the stream the plugin's
    CHECK ok 21-number: vendtime = 8.803 (wanted 6.3..9.3)
    CHECK ok 22-number: venddropped = 89 (wanted 0..154)
    CHECK ok 23-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 70252f20 rows 298 uniform 0 light 123-148 blue none
    CHECK ok 24-plugin: plugin-container 8167: alive (state S, cpu ticks 339 to 350)

### enyo / flash-video-spark-small — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/zelda-spark.flv: connected at +2 s, load done at +8 s, 11 content frames at +8 s; th
    WAIT ok 13-text video = [video t=2.972 dropped=3 fps=11.904761904761905]
    CHECK ok 14-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 246354b0 rows 298 uniform 0 light 123-294 blue none
    CHECK ok 15-audio: the movie's audio: open running audible
    CHECK ok 17-flash-rate: content 40,123-440,421: 10.0 s, flips 123 (12.3/s), changes 122 (12.2/s), reads 129, distinct 122, spacing median 78 p90 110 max 473 ms (wanted 7.7..40/s)
    CHECK ok 18-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 6da93616 rows 298 uniform 0 light 140-174 blue none
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=29.75 after video t=29.164 dropped=21 fps=12.038523274478331]
    CHECK ok 20-audio-watched: the audio watched: 22 readings over 22 s, all running, the stream the plugin's
    CHECK ok 21-number: vendtime = 29.164 (wanted 27.2..30.2)
    CHECK ok 22-number: venddropped = 21 (wanted 0..212)
    CHECK ok 23-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash b83d2678 rows 298 uniform 0 light 245-420 blue none
    CHECK ok 24-plugin: plugin-container 11888: alive (state S, cpu ticks 465 to 476)

### enyo / flash-video-vp6-176 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/mrandmrs-vp6.flv%26seek=60: connected at +3 s, load done at +8 s, 9 content frames a
    WAIT ok 10-text vmeta = [vmeta codec=4 w=320 h=176 d=151.125]
    WAIT ok 11-text video = [video t=4.911 dropped=26 fps=25.078369905956112]
    WAIT ok 12-content m
    CHECK ok 13-audio: the movie's audio: open running audible
    CHECK ok 15-flash-rate: content 40,123-440,421: 10.0 s, flips 227 (22.7/s), changes 227 (22.7/s), reads 229, distinct 228, spacing median 39 p90 59 max 230 ms (wanted 11.0..40/s)
    CHECK ok 16-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 0c20cac7 rows 298 uniform 0 light none blue none
    WAIT ok 19-text vctl = [vctl seek 60 t=27.585]
    WAIT ok 20-differs m
    WAIT ok 21-text video = [video t=68.257 dropped=31 fps=23.84737678855326]
    CHECK ok 22-number: vtime = 69.198 (wanted 58..78)
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=151.125 after video t=150.935 dropped=72 fps=24.883359253499222]
    CHECK ok 24-audio-watched: the audio watched: 99 readings over 107 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 150.935 (wanted 148.6..151.6)
    CHECK ok 26-plugin: plugin-container 16016: alive (state S, cpu ticks 2891 to 2901)

### enyo / flash-video-vp6-272 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +2 s, load done at +8 s, 6 content frame
    WAIT ok 10-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 11-text video = [video t=4.179 dropped=14 fps=22.69503546099291]
    WAIT ok 12-content m
    CHECK ok 13-audio: the movie's audio: open running audible
    CHECK ok 15-flash-rate: content 40,123-440,421: 10.0 s, flips 229 (22.9/s), changes 228 (22.8/s), reads 231, distinct 229, spacing median 39 p90 75 max 382 ms (wanted 7.1..40/s)
    CHECK ok 16-flash-drawn: drawn: region 40,123-440,421: colours 117 hash b24178dd rows 298 uniform 0 light none blue none
    WAIT ok 19-text vctl = [vctl seek 40 t=28.421]
    WAIT ok 20-differs m
    WAIT ok 21-text video = [video t=46.654 dropped=37 fps=23.961661341853034]
    CHECK ok 22-number: vtime = 47.673 (wanted 38..58)
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.595 dropped=113 fps=25.11773940345369]
    CHECK ok 24-audio-watched: the audio watched: 60 readings over 65 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 86.595 (wanted 84.3..87.3)
    CHECK ok 26-plugin: plugin-container 21819: alive (state S, cpu ticks 2597 to 2608)

### enyo / flash-video-vp6a — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/i004-vp6a.flv: connected at +2 s, load done at +8 s, 6 content frames at +8 s; the G
    WAIT ok 13-text vmeta = [vmeta codec=5 w=478 h=430 d=14]
    WAIT ok 14-text video = [video t=3.97 dropped=9 fps=12.864493996569468]
    CHECK ok 15-flash-drawn: drawn: region 40,123-440,421: colours 2658 hash 4f77922c rows 298 uniform 0 light none blue none
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 18-flash-rate: content 40,123-440,421: 10.0 s, flips 114 (11.4/s), changes 104 (10.4/s), reads 120, distinct 97, spacing median 68 p90 183 max 326 ms (wanted 9.8..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,123-440,421: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    WAIT ok 20-text vend = [vend NetStream.Play.Stop t=13.975 after video t=13.975 dropped=24 fps=14.46480231436837]
    CHECK ok 21-audio-watched: the audio watched: 12 readings over 11 s, all running, the stream the plugin's
    CHECK ok 22-number: vendtime = 13.975 (wanted 11.5..14.5)
    CHECK ok 23-number: venddropped = 24 (wanted 0..125)
    CHECK ok 24-flash-drawn: drawn: region 40,123-440,421: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    CHECK ok 25-plugin: plugin-container 26898: alive (state S, cpu ticks 596 to 607)

### mochi / flash-video-controls — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +2 s, load done at +10 s, 13 content fr
    WAIT ok 13-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 14-text video = [video t=5.198 dropped=15 fps=25.276461295418642]
    WAIT ok 15-content m
    CHECK ok 16-sound: sound at the output sink: peak 3872 rms 865 frames 45056 hz 248 env 2769,1990,2858,3350,3872,3299, the speaker amp on, the media volume 23
    WAIT ok 18-text vctl = [vctl pause t=12.251]
    WAIT ok 19-still m
    CHECK ok 21-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 22-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 24-text vctl = [vctl resume t=12.251]
    WAIT ok 25-differs m
    CHECK ok 26-sound: sound at the output sink: peak 3592 rms 902 frames 45056 hz 427 env 3371,3592,3331,2949,2883,2268, the speaker amp on, the media volume 23
    WAIT ok 29-text vctl = [vctl seek 40 t=26.07]
    WAIT ok 30-differs m
    WAIT ok 31-text video = [video t=45.714 dropped=48 fps=24.577572964669738]
    CHECK ok 32-number: vtime = 47.777 (wanted 38..58)
    WAIT ok 33-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.674 dropped=88 fps=25.518341307814993]
    CHECK ok 34-number: vendtime = 86.674 (wanted 84.3..87.3)
    CHECK ok 35-plugin: plugin-container 30605: alive (state S, cpu ticks 2597 to 2607)

### mochi / flash-video-flowplayer — pass

    mochi card on http://192.168.1.245:8097/title/i004-vp6a: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 16-rect m
    WAIT ok 17-content m
    CHECK ok 18-flash-rate: content 0,79-478,507: 3.0 s, flips 48 (16.0/s), changes 48 (16.0/s), reads 49, distinct 49, spacing median 65 p90 77 max 145 ms (wanted 5..40/s)
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-flash-rate: content 0,79-478,507: 2.0 s, flips 30 (15.0/s), changes 30 (15.0/s), reads 31, distinct 31, spacing median 67 p90 77 max 136 ms (wanted 5..40/s)
    CHECK ok 21-flash-drawn: drawn: region 0,79-478,507: colours 4096 hash 6b8e994c rows 428 uniform 103 light 79-479 blue none
    WAIT ok 22-still m
    CHECK ok 23-flash-drawn: drawn: region 0,79-478,507: colours 4096 hash 6b8e994c rows 428 uniform 103 light 79-479 blue none
    CHECK ok 24-plugin: plugin-container 3191: alive (state S, cpu ticks 797 to 810)

### mochi / flash-video-h264-240 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-240.flv: connected at +1 s, load done at +8 s, 11 content frames at +8 s; 
    WAIT ok 13-text vmeta = [vmeta codec=7 w=426 h=240 d=20.025]
    WAIT ok 14-text video = [video t=3.892 dropped=0 fps=52.083333333333336]
    CHECK ok 15-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 16-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 0da77db7 rows 298 uniform 0 light none blue none
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 19-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3897,3895,3894,3896,3894,3894, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 20-flash-rate: content 40,119-440,417: 10.0 s, flips 270 (27.0/s), changes 170 (17.0/s), reads 273, distinct 169, spacing median 22 p90 70 max 391 ms (wanted 11.2..40/s)
    CHECK ok 21-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash dbb3113b rows 298 uniform 0 light none blue none
    WAIT ok 22-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=51 fps=30.612244897959183]
    CHECK ok 23-audio-watched: the audio watched: 13 readings over 13 s, all running, the stream the plugin's
    CHECK ok 24-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 25-number: venddropped = 51 (wanted 0..288)
    CHECK ok 26-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash dbb3113b rows 298 uniform 0 light none blue none
    CHECK ok 27-plugin: plugin-container 6682: alive (state S, cpu ticks 1595 to 1606)

### mochi / flash-video-h264-360 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +2 s, load done at +8 s, 4 content frames at +8 s; t
    WAIT ok 13-text vmeta = [vmeta codec=7 w=640 h=360 d=20.025]
    WAIT ok 14-text video = [video t=3.709 dropped=11 fps=62.76150627615063]
    CHECK ok 15-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 16-flash-drawn: drawn: region 40,119-440,417: colours 3616 hash 7eb396ab rows 298 uniform 0 light none blue 119-416
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 19-sound: sound at the output sink: peak 3898 rms 2750 frames 45056 hz 440 env 3894,3898,3897,3897,3895,3893, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 20-flash-rate: content 40,119-440,417: 10.0 s, flips 295 (29.5/s), changes 183 (18.3/s), reads 298, distinct 183, spacing median 22 p90 59 max 218 ms (wanted 13.4..40/s)
    CHECK ok 21-flash-drawn: drawn: region 40,119-440,417: colours 3791 hash 576e6003 rows 298 uniform 0 light none blue 119-416
    WAIT ok 22-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.487 dropped=72 fps=55.35055350553505]
    CHECK ok 23-audio-watched: the audio watched: 13 readings over 13 s, all running, the stream the plugin's
    CHECK ok 24-number: vendtime = 19.487 (wanted 17.5..20.5)
    CHECK ok 25-number: venddropped = 72 (wanted 0..288)
    CHECK ok 26-flash-drawn: drawn: region 40,119-440,417: colours 3791 hash 576e6003 rows 298 uniform 0 light none blue 119-416
    CHECK ok 27-plugin: plugin-container 10318: alive (state S, cpu ticks 1311 to 1321)

### mochi / flash-video-h264-480 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-480.flv: connected at +2 s, load done at +9 s, 13 content frames at +9 s; 
    WAIT ok 13-text vmeta = [vmeta codec=7 w=854 h=480 d=20.025]
    WAIT ok 14-text video = [video t=5.564 dropped=10 fps=49.504950495049506]
    CHECK ok 15-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 16-flash-drawn: drawn: region 40,119-440,417: colours 3371 hash bbe55c08 rows 298 uniform 0 light none blue 119-416
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 19-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3895,3894,3895,3895,3897,3896, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 20-flash-rate: content 40,119-440,417: 10.0 s, flips 196 (19.6/s), changes 130 (13.0/s), reads 203, distinct 126, spacing median 27 p90 134 max 268 ms (wanted 9.3..40/s)
    CHECK ok 21-flash-drawn: drawn: region 40,119-440,417: colours 3445 hash 1c83b14b rows 298 uniform 0 light none blue 119-416
    WAIT ok 22-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.67 dropped=70 fps=40.106951871657756]
    CHECK ok 23-audio-watched: the audio watched: 14 readings over 14 s, all running, the stream the plugin's
    CHECK ok 24-number: vendtime = 19.67 (wanted 17.5..20.5)
    CHECK ok 25-number: venddropped = 70 (wanted 0..288)
    CHECK ok 26-flash-drawn: drawn: region 40,119-440,417: colours 3445 hash 1c83b14b rows 298 uniform 0 light none blue 119-416
    CHECK ok 27-plugin: plugin-container 13838: alive (state S, cpu ticks 1561 to 1572)

### mochi / flash-video-h264-mp4 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/bbb-h264-360.mp4: connected at +1 s, load done at +7 s, 8 content frames at +7 s; t
    WAIT ok 14-text vmeta = [vmeta codec=avc1 w=640 h=360 d=10]
    WAIT ok 15-text video = [video t=3.333 dropped=19 fps=66.66666666666667]
    CHECK ok 16-flash-rate: content 40,119-440,417: 3.0 s, flips 120 (40.0/s), changes 68 (22.7/s), reads 121, distinct 68, spacing median 20 p90 42 max 123 ms (wanted 7.5..40/s)
    CHECK ok 17-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 9dc701fb rows 298 uniform 0 light none blue none
    CHECK ok 18-decoder: the kernel's video decoder: no arena fault in the last two minutes
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=10 after video t=9.4 dropped=21 fps=63.02521008403362]
    CHECK ok 20-number: vendtime = 9.4 (wanted 7.5..10.5)
    CHECK ok 21-number: venddropped = 21 (wanted 0..180)
    CHECK ok 22-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 9dc701fb rows 298 uniform 0 light none blue none
    CHECK ok 23-plugin: plugin-container 17484: alive (state S, cpu ticks 771 to 779)

### mochi / flash-video-mediaelement — fail

    mochi card on http://192.168.1.245:8097/title/bbb-h264-360: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 10-rect m
    WAIT ok 11-content m
    CHECK ok 12-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK FAIL 13-flash-rate: content 0,79-640,437: 5.0 s, flips 35 (7.0/s), changes 3 (0.6/s), reads 37, distinct 4, spacing median 179 p90 194 max 230 ms (wanted 5..40/s)
    CHECK ok 14-flash-drawn: drawn: region 0,79-640,437: colours 4096 hash f0bfd397 rows 358 uniform 0 light none blue none
    WAIT ok 15-still m
    CHECK ok 16-flash-drawn: drawn: region 0,79-640,437: colours 4096 hash f0bfd397 rows 358 uniform 0 light none blue none
    CHECK ok 17-plugin: plugin-container 20730: alive (state R, cpu ticks 808 to 816)

### mochi / flash-video-slow — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/slow/40000/500000/10/video/gen-spark-240.flv: connected at +1 s, load done at +8 s, 10 co
    WAIT ok 14-text vmeta = [vmeta codec=2 w=426 h=240 d=20.025]
    WAIT ok 15-text video = [video t=0.025 dropped=0 fps=0]
    CHECK ok 16-flash-drawn: drawn: region 40,119-440,417: colours 3689 hash 4d992f11 rows 298 uniform 0 light none blue 201-220
    WAIT ok 17-text vstatus = [vstatus NetStream.Buffer.Empty t=4.023]
    CHECK ok 18-plugin: plugin-container 24296: alive (state S, cpu ticks 205 to 221)
    WAIT ok 19-text vstatus = [vstatus NetStream.Buffer.Full t=4.023]
    WAIT ok 21-differs m
    WAIT ok 22-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.722 dropped=11 fps=24.8062015503876]
    CHECK ok 23-number: vmaxgap = 16740 (wanted 8000..30000)
    CHECK ok 24-number: vgapat = 4.023 (wanted 4..16)
    CHECK ok 25-number: vendtime = 19.722 (wanted 17.5..20.5)
    CHECK ok 26-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 53017963 rows 298 uniform 0 light none blue none
    CHECK ok 27-plugin: plugin-container 24296: alive (state S, cpu ticks 720 to 731)

### mochi / flash-video-spark-240 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240.flv: connected at +1 s, load done at +7 s, 6 content frames at +7 s; 
    WAIT ok 13-text vmeta = [vmeta codec=2 w=426 h=240 d=20.025]
    WAIT ok 14-text video = [video t=1.672 dropped=0 fps=24.65331278890601]
    CHECK ok 15-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 55f3edc5 rows 298 uniform 0 light none blue 314-358
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 3896 rms 2750 frames 45056 hz 440 env 3895,3896,3896,3896,3895,3894, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-flash-rate: content 40,119-440,417: 10.0 s, flips 220 (22.0/s), changes 219 (21.9/s), reads 221, distinct 219, spacing median 40 p90 80 max 199 ms (wanted 10.3..40/s)
    CHECK ok 20-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 4563d25d rows 298 uniform 0 light none blue 144-158
    WAIT ok 21-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.592 dropped=42 fps=25.356576862123614]
    CHECK ok 22-audio-watched: the audio watched: 16 readings over 16 s, all running, the stream the plugin's
    CHECK ok 23-number: vendtime = 19.592 (wanted 17.5..20.5)
    CHECK ok 24-number: venddropped = 42 (wanted 0..288)
    CHECK ok 25-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 53017963 rows 298 uniform 0 light none blue none
    CHECK ok 26-plugin: plugin-container 29098: alive (state S, cpu ticks 588 to 598)

### mochi / flash-video-spark-360 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-360.flv: connected at +1 s, load done at +8 s, 10 content frames at +8 s;
    WAIT ok 13-text vmeta = [vmeta codec=2 w=640 h=360 d=20.025]
    WAIT ok 14-text video = [video t=1.733 dropped=2 fps=28.985507246376812]
    CHECK ok 15-flash-drawn: drawn: region 40,119-440,417: colours 3976 hash bf4db10d rows 298 uniform 0 light none blue 182-194
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 3898 rms 2750 frames 45056 hz 440 env 3896,3897,3896,3897,3898,3893, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-flash-rate: content 40,119-440,417: 10.0 s, flips 210 (21.0/s), changes 208 (20.8/s), reads 213, distinct 208, spacing median 39 p90 87 max 269 ms (wanted 12.8..40/s)
    CHECK ok 20-flash-drawn: drawn: region 40,119-440,417: colours 3966 hash 58f31d52 rows 298 uniform 0 light none blue none
    WAIT ok 21-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=30 fps=24.65331278890601]
    CHECK ok 22-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 23-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 24-number: venddropped = 30 (wanted 0..288)
    CHECK ok 25-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 70587089 rows 298 uniform 0 light none blue none
    CHECK ok 26-plugin: plugin-container 534: alive (state S, cpu ticks 718 to 729)

### mochi / flash-video-spark-480 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-480.flv: connected at +2 s, load done at +9 s, 13 content frames at +9 s;
    WAIT ok 13-text vmeta = [vmeta codec=2 w=854 h=480 d=20.025]
    WAIT ok 14-text video = [video t=2.769 dropped=29 fps=25.889967637540455]
    CHECK ok 15-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 528e1439 rows 298 uniform 0 light none blue 207-216
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 3898 rms 2750 frames 45056 hz 440 env 3896,3898,3897,3896,3895,3894, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-flash-rate: content 40,119-440,417: 10.0 s, flips 193 (19.3/s), changes 193 (19.3/s), reads 197, distinct 192, spacing median 41 p90 91 max 237 ms (wanted 11.5..40/s)
    CHECK ok 20-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 8294643c rows 298 uniform 0 light none blue none
    WAIT ok 21-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=81 fps=19.788918205804748]
    CHECK ok 22-audio-watched: the audio watched: 13 readings over 12 s, all running, the stream the plugin's
    CHECK ok 23-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 24-number: venddropped = 81 (wanted 0..288)
    CHECK ok 25-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash b3689f88 rows 298 uniform 0 light none blue none
    CHECK ok 26-plugin: plugin-container 4672: alive (state S, cpu ticks 800 to 811)

### mochi / flash-video-spark-sheep — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/sheep-spark.flv: connected at +2 s, load done at +8 s, 5 content frames at +8 s; th
    WAIT ok 13-text video = [video t=0.731 dropped=0 fps=0]
    CHECK ok 14-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 2fbf8900 rows 298 uniform 0 light 119-244 blue none
    CHECK ok 15-audio: the movie's audio: open running audible
    CHECK ok 17-flash-rate: content 40,119-440,417: 5.0 s, flips 71 (14.2/s), changes 70 (14.0/s), reads 72, distinct 70, spacing median 55 p90 162 max 192 ms (wanted 6.9..40/s)
    CHECK ok 18-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 29061f54 rows 298 uniform 0 light 119-149 blue none
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=8.803 after video t=8.803 dropped=91 fps=14.018691588785046]
    CHECK ok 20-audio-watched: the audio watched: 6 readings over 5 s, all running, the stream the plugin's
    CHECK ok 21-number: vendtime = 8.803 (wanted 6.3..9.3)
    CHECK ok 22-number: venddropped = 91 (wanted 0..154)
    CHECK ok 23-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 70252f20 rows 298 uniform 0 light 119-144 blue none
    CHECK ok 24-plugin: plugin-container 8507: alive (state S, cpu ticks 330 to 341)

### mochi / flash-video-spark-small — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/zelda-spark.flv: connected at +1 s, load done at +7 s, 8 content frames at +7 s; th
    WAIT ok 13-text video = [video t=1.486 dropped=0 fps=0]
    CHECK ok 14-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 959fc832 rows 298 uniform 0 light none blue none
    CHECK ok 15-audio: the movie's audio: open running audible
    CHECK ok 17-flash-rate: content 40,119-440,417: 10.0 s, flips 116 (11.6/s), changes 115 (11.5/s), reads 122, distinct 116, spacing median 81 p90 150 max 320 ms (wanted 7.7..40/s)
    CHECK ok 18-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 13b490b6 rows 298 uniform 0 light 181-390 blue none
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=29.75 after video t=29.675 dropped=9 fps=12.10287443267776]
    CHECK ok 20-audio-watched: the audio watched: 25 readings over 25 s, all running, the stream the plugin's
    CHECK ok 21-number: vendtime = 29.675 (wanted 27.2..30.2)
    CHECK ok 22-number: venddropped = 9 (wanted 0..212)
    CHECK ok 23-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash b83d2678 rows 298 uniform 0 light 241-416 blue none
    CHECK ok 24-plugin: plugin-container 12068: alive (state S, cpu ticks 459 to 470)

### mochi / flash-video-vp6-176 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/mrandmrs-vp6.flv%26seek=60: connected at +1 s, load done at +8 s, 15 content frames
    WAIT ok 10-text vmeta = [vmeta codec=4 w=320 h=176 d=151.125]
    WAIT ok 11-text video = [video t=0.731 dropped=4 fps=0]
    WAIT ok 12-content m
    CHECK ok 13-audio: the movie's audio: open running audible
    CHECK ok 15-flash-rate: content 40,119-440,417: 10.0 s, flips 228 (22.8/s), changes 210 (21.0/s), reads 231, distinct 210, spacing median 40 p90 68 max 212 ms (wanted 11.0..40/s)
    CHECK ok 16-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash b52bf73c rows 298 uniform 0 light none blue none
    WAIT ok 19-text vctl = [vctl seek 60 t=20.062]
    WAIT ok 20-differs m
    WAIT ok 21-text video = [video t=63.529 dropped=29 fps=7.877892663712457]
    CHECK ok 22-number: vtime = 64.47 (wanted 58..78)
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=151.125 after video t=150.935 dropped=82 fps=24]
    CHECK ok 24-audio-watched: the audio watched: 96 readings over 104 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 150.935 (wanted 148.6..151.6)
    CHECK ok 26-plugin: plugin-container 16309: alive (state S, cpu ticks 2739 to 2749)

### mochi / flash-video-vp6-272 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +3 s, load done at +9 s, 7 content fram
    WAIT ok 10-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 11-text video = [video t=1.018 dropped=3 fps=0]
    WAIT ok 12-content m
    CHECK ok 13-audio: the movie's audio: open running audible
    CHECK ok 15-flash-rate: content 40,119-440,417: 10.0 s, flips 203 (20.3/s), changes 200 (20.0/s), reads 205, distinct 201, spacing median 40 p90 80 max 261 ms (wanted 7.1..40/s)
    CHECK ok 16-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 129bc066 rows 298 uniform 0 light none blue none
    WAIT ok 19-text vctl = [vctl seek 40 t=20.244]
    WAIT ok 20-differs m
    WAIT ok 21-text video = [video t=43.389 dropped=9 fps=24.691358024691358]
    CHECK ok 22-number: vtime = 44.434 (wanted 38..58)
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.778 dropped=62 fps=24.154589371980677]
    CHECK ok 24-audio-watched: the audio watched: 59 readings over 63 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 86.778 (wanted 84.3..87.3)
    CHECK ok 26-plugin: plugin-container 22598: alive (state S, cpu ticks 2394 to 2405)

### mochi / flash-video-vp6a — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/i004-vp6a.flv: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the 
    WAIT ok 13-text vmeta = [vmeta codec=5 w=478 h=430 d=14]
    WAIT ok 14-text video = [video t=1.384 dropped=1 fps=0]
    CHECK ok 15-flash-drawn: drawn: region 40,119-440,417: colours 2405 hash 3443440e rows 298 uniform 0 light none blue none
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 18-flash-rate: content 40,119-440,417: 10.0 s, flips 150 (15.0/s), changes 147 (14.7/s), reads 155, distinct 146, spacing median 60 p90 123 max 229 ms (wanted 9.8..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,119-440,417: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    WAIT ok 20-text vend = [vend NetStream.Play.Stop t=13.975 after video t=13.635 dropped=17 fps=15.36983669548511]
    CHECK ok 21-audio-watched: the audio watched: 10 readings over 9 s, all running, the stream the plugin's
    CHECK ok 22-number: vendtime = 13.635 (wanted 11.5..14.5)
    CHECK ok 23-number: venddropped = 17 (wanted 0..125)
    CHECK ok 24-flash-drawn: drawn: region 40,119-440,417: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    CHECK ok 25-plugin: plugin-container 27864: alive (state S, cpu ticks 568 to 579)

### mojo / flash-video-controls — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +3 s, load done at +10 s, 12 content fra
    WAIT ok 13-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 14-text video = [video t=1.384 dropped=0 fps=23.04147465437788]
    WAIT ok 15-content m
    CHECK ok 16-sound: sound at the output sink: peak 1292 rms 178 frames 45056 hz 103 env 55,200,591,870,735,1292, the speaker amp on, the media volume 23
    WAIT ok 18-text vctl = [vctl pause t=7.784]
    WAIT ok 19-still m
    CHECK ok 21-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 22-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 24-text vctl = [vctl resume t=7.784]
    WAIT ok 25-differs m
    CHECK ok 26-sound: sound at the output sink: peak 5474 rms 1353 frames 45056 hz 458 env 5474,4558,4647,4617,5093,3982, the speaker amp on, the media volume 23
    WAIT ok 29-text vctl = [vctl seek 40 t=15.751]
    WAIT ok 30-differs m
    WAIT ok 31-text video = [video t=42.762 dropped=31 fps=24.539877300613497]
    CHECK ok 32-number: vtime = 42.762 (wanted 38..58)
    WAIT ok 33-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.778 dropped=79 fps=20.61855670103093]
    CHECK ok 34-number: vendtime = 86.778 (wanted 84.3..87.3)
    CHECK ok 35-plugin: plugin-container 31488: alive (state S, cpu ticks 2279 to 2290)

### mojo / flash-video-flowplayer — pass

    mojo card on http://192.168.1.245:8097/title/i004-vp6a: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 16-rect m
    WAIT ok 17-content m
    CHECK ok 18-flash-rate: content 0,74-478,502: 3.0 s, flips 43 (14.3/s), changes 43 (14.3/s), reads 44, distinct 44, spacing median 67 p90 103 max 160 ms (wanted 5..40/s)
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-flash-rate: content 0,74-478,502: 2.0 s, flips 30 (15.0/s), changes 30 (15.0/s), reads 31, distinct 31, spacing median 68 p90 74 max 75 ms (wanted 5..40/s)
    CHECK ok 21-flash-drawn: drawn: region 0,74-478,502: colours 3076 hash 34c9e3c7 rows 428 uniform 39 light 74-501 blue none
    WAIT ok 22-still m
    CHECK ok 23-flash-drawn: drawn: region 0,74-478,502: colours 4096 hash 6b8e994c rows 428 uniform 103 light 74-474 blue none
    CHECK ok 24-plugin: plugin-container 4385: alive (state S, cpu ticks 788 to 801)

### mojo / flash-video-h264-240 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-240.flv: connected at +1 s, load done at +7 s, 9 content frames at +7 s; th
    WAIT ok 13-text vmeta = [vmeta codec=7 w=426 h=240 d=20.025]
    WAIT ok 14-text video = [video t=2.403 dropped=4 fps=49.66887417218543]
    CHECK ok 15-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 16-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash ccb60110 rows 298 uniform 0 light none blue 176-177
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 19-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3896,3897,3896,3895,3895,3891, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 20-flash-rate: content 40,114-440,412: 10.0 s, flips 251 (25.1/s), changes 175 (17.5/s), reads 256, distinct 176, spacing median 23 p90 85 max 637 ms (wanted 11.2..40/s)
    CHECK ok 21-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 1a83020c rows 298 uniform 0 light none blue none
    WAIT ok 22-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.67 dropped=47 fps=56.60377358490566]
    CHECK ok 23-audio-watched: the audio watched: 13 readings over 13 s, all running, the stream the plugin's
    CHECK ok 24-number: vendtime = 19.67 (wanted 17.5..20.5)
    CHECK ok 25-number: venddropped = 47 (wanted 0..288)
    CHECK ok 26-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 4fc72efd rows 298 uniform 0 light none blue none
    CHECK ok 27-plugin: plugin-container 7952: alive (state S, cpu ticks 1530 to 1541)

### mojo / flash-video-h264-360 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +1 s, load done at +7 s, 6 content frames at +7 s; th
    WAIT ok 13-text vmeta = [vmeta codec=7 w=640 h=360 d=20.025]
    WAIT ok 14-text video = [video t=2.299 dropped=0 fps=67.56756756756756]
    CHECK ok 15-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 16-flash-drawn: drawn: region 40,114-440,412: colours 3710 hash f9538337 rows 298 uniform 0 light none blue 114-411
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 19-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3897,3896,3895,3895,3896,3893, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 20-flash-rate: content 40,114-440,412: 10.0 s, flips 294 (29.4/s), changes 185 (18.5/s), reads 296, distinct 182, spacing median 22 p90 68 max 232 ms (wanted 13.4..40/s)
    CHECK ok 21-flash-drawn: drawn: region 40,114-440,412: colours 3768 hash 39da2465 rows 298 uniform 0 light none blue 114-411
    WAIT ok 22-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.853 dropped=32 fps=64.37768240343348]
    CHECK ok 23-audio-watched: the audio watched: 12 readings over 13 s, all running, the stream the plugin's
    CHECK ok 24-number: vendtime = 19.853 (wanted 17.5..20.5)
    CHECK ok 25-number: venddropped = 32 (wanted 0..288)
    CHECK ok 26-flash-drawn: drawn: region 40,114-440,412: colours 3829 hash 18d9735c rows 298 uniform 0 light none blue 114-411
    CHECK ok 27-plugin: plugin-container 11617: alive (state S, cpu ticks 1484 to 1495)

### mojo / flash-video-h264-480 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-480.flv: connected at +1 s, load done at +7 s, 7 content frames at +7 s; th
    WAIT ok 13-text vmeta = [vmeta codec=7 w=854 h=480 d=20.025]
    WAIT ok 14-text video = [video t=1.384 dropped=0 fps=28.957528957528957]
    CHECK ok 15-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 16-flash-drawn: drawn: region 40,114-440,412: colours 3398 hash 09f4bc37 rows 298 uniform 0 light none blue 114-411
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 19-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3896,3897,3896,3897,3897,3894, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 20-flash-rate: content 40,114-440,412: 10.0 s, flips 238 (23.8/s), changes 174 (17.4/s), reads 241, distinct 175, spacing median 27 p90 96 max 279 ms (wanted 9.3..40/s)
    CHECK ok 21-flash-drawn: drawn: region 40,114-440,412: colours 3361 hash ba514c08 rows 298 uniform 0 light none blue 114-411
    WAIT ok 22-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=55 fps=41.0958904109589]
    CHECK ok 23-audio-watched: the audio watched: 14 readings over 14 s, all running, the stream the plugin's
    CHECK ok 24-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 25-number: venddropped = 55 (wanted 0..288)
    CHECK ok 26-flash-drawn: drawn: region 40,114-440,412: colours 3578 hash a543b059 rows 298 uniform 0 light none blue 114-411
    CHECK ok 27-plugin: plugin-container 15122: alive (state S, cpu ticks 1508 to 1519)

### mojo / flash-video-h264-mp4 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/bbb-h264-360.mp4: connected at +1 s, load done at +7 s, 9 content frames at +7 s; th
    WAIT ok 14-text vmeta = [vmeta codec=avc1 w=640 h=360 d=10]
    WAIT ok 15-text video = [video t=1.067 dropped=9 fps=0]
    CHECK ok 16-flash-rate: content 40,114-440,412: 3.0 s, flips 109 (36.3/s), changes 71 (23.7/s), reads 111, distinct 72, spacing median 21 p90 45 max 217 ms (wanted 7.5..40/s)
    CHECK ok 17-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 81c17a56 rows 298 uniform 0 light none blue none
    CHECK ok 18-decoder: the kernel's video decoder: no arena fault in the last two minutes
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=10 after video t=9.5 dropped=22 fps=63.02521008403362]
    CHECK ok 20-number: vendtime = 9.5 (wanted 7.5..10.5)
    CHECK ok 21-number: venddropped = 22 (wanted 0..180)
    CHECK ok 22-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 50507565 rows 298 uniform 0 light none blue none
    CHECK ok 23-plugin: plugin-container 18562: alive (state S, cpu ticks 791 to 798)

### mojo / flash-video-mediaelement — pass

    mojo card on http://192.168.1.245:8097/title/bbb-h264-360: connected at +1 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 10-rect m
    WAIT ok 11-content m
    CHECK ok 12-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 13-flash-rate: content 0,74-640,432: 5.0 s, flips 169 (33.8/s), changes 111 (22.2/s), reads 170, distinct 112, spacing median 25 p90 46 max 178 ms (wanted 5..40/s)
    CHECK ok 14-flash-drawn: drawn: region 0,74-640,432: colours 4096 hash 90553e78 rows 358 uniform 0 light none blue none
    WAIT ok 15-still m
    CHECK ok 16-flash-drawn: drawn: region 0,74-640,432: colours 4096 hash 90553e78 rows 358 uniform 0 light none blue none
    CHECK ok 17-plugin: plugin-container 21776: alive (state S, cpu ticks 822 to 830)

### mojo / flash-video-slow — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/slow/40000/500000/10/video/gen-spark-240.flv: connected at +1 s, load done at +7 s, 6 cont
    WAIT ok 14-text vmeta = [vmeta codec=2 w=426 h=240 d=20.025]
    WAIT ok 15-text video = [video t=0.025 dropped=0 fps=0]
    CHECK ok 16-flash-drawn: drawn: region 40,114-440,412: colours 3906 hash 28d6e5f7 rows 298 uniform 0 light none blue 189-208
    WAIT ok 17-text vstatus = [vstatus NetStream.Buffer.Empty t=4.023]
    CHECK ok 18-plugin: plugin-container 25060: alive (state S, cpu ticks 200 to 216)
    WAIT ok 19-text vstatus = [vstatus NetStream.Buffer.Full t=4.023]
    WAIT ok 21-differs m
    WAIT ok 22-text vend = [vend NetStream.Play.Stop t=19.984 after video t=19.984 dropped=5 fps=25.276461295418642]
    CHECK ok 23-number: vmaxgap = 16572 (wanted 8000..30000)
    CHECK ok 24-number: vgapat = 4.023 (wanted 4..16)
    CHECK ok 25-number: vendtime = 19.984 (wanted 17.5..20.5)
    CHECK ok 26-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 53017963 rows 298 uniform 0 light none blue none
    CHECK ok 27-plugin: plugin-container 25060: alive (state S, cpu ticks 719 to 729)

### mojo / flash-video-spark-240 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240.flv: connected at +1 s, load done at +7 s, 6 content frames at +7 s; t
    WAIT ok 13-text vmeta = [vmeta codec=2 w=426 h=240 d=20.025]
    WAIT ok 14-text video = [video t=1.672 dropped=0 fps=20.969855832241155]
    CHECK ok 15-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 6f112681 rows 298 uniform 0 light none blue 169-188
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 3898 rms 2750 frames 45056 hz 440 env 3898,3895,3897,3896,3897,3893, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-flash-rate: content 40,114-440,412: 10.0 s, flips 224 (22.4/s), changes 222 (22.2/s), reads 226, distinct 222, spacing median 40 p90 69 max 210 ms (wanted 10.3..40/s)
    CHECK ok 20-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 828412b0 rows 298 uniform 0 light none blue none
    WAIT ok 21-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.592 dropped=46 fps=24.193548387096776]
    CHECK ok 22-audio-watched: the audio watched: 15 readings over 14 s, all running, the stream the plugin's
    CHECK ok 23-number: vendtime = 19.592 (wanted 17.5..20.5)
    CHECK ok 24-number: venddropped = 46 (wanted 0..288)
    CHECK ok 25-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 53017963 rows 298 uniform 0 light none blue none
    CHECK ok 26-plugin: plugin-container 29700: alive (state S, cpu ticks 579 to 590)

### mojo / flash-video-spark-360 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-360.flv: connected at +1 s, load done at +7 s, 6 content frames at +7 s; t
    WAIT ok 13-text vmeta = [vmeta codec=2 w=640 h=360 d=20.025]
    WAIT ok 14-text video = [video t=1.28 dropped=0 fps=27.11864406779661]
    CHECK ok 15-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash b4a2f0eb rows 298 uniform 0 light none blue 189-201
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 3898 rms 2750 frames 45056 hz 440 env 3895,3898,3897,3896,3897,3892, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-flash-rate: content 40,114-440,412: 10.0 s, flips 210 (21.0/s), changes 210 (21.0/s), reads 212, distinct 210, spacing median 41 p90 75 max 261 ms (wanted 12.8..40/s)
    CHECK ok 20-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 90b1a3bd rows 298 uniform 0 light none blue none
    WAIT ok 21-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=41 fps=25.039123630672925]
    CHECK ok 22-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 23-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 24-number: venddropped = 41 (wanted 0..288)
    CHECK ok 25-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 70587089 rows 298 uniform 0 light none blue none
    CHECK ok 26-plugin: plugin-container 1021: alive (state S, cpu ticks 694 to 704)

### mojo / flash-video-spark-480 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-480.flv: connected at +1 s, load done at +7 s, 4 content frames at +7 s; t
    WAIT ok 13-text vmeta = [vmeta codec=2 w=854 h=480 d=20.025]
    WAIT ok 14-text video = [video t=1.463 dropped=3 fps=28.195488721804512]
    CHECK ok 15-flash-drawn: drawn: region 40,114-440,412: colours 3887 hash 27adc574 rows 298 uniform 0 light none blue 136-145
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 3898 rms 2750 frames 45056 hz 440 env 3897,3896,3897,3897,3898,3893, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-flash-rate: content 40,114-440,412: 10.0 s, flips 208 (20.8/s), changes 206 (20.6/s), reads 210, distinct 207, spacing median 41 p90 86 max 237 ms (wanted 11.5..40/s)
    CHECK ok 20-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash d2bf7167 rows 298 uniform 0 light none blue none
    WAIT ok 21-text vend = [vend NetStream.Play.Stop t=19.983 after video t=19.853 dropped=41 fps=25.157232704402517]
    CHECK ok 22-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 23-number: vendtime = 19.853 (wanted 17.5..20.5)
    CHECK ok 24-number: venddropped = 41 (wanted 0..288)
    CHECK ok 25-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash b3689f88 rows 298 uniform 0 light none blue none
    CHECK ok 26-plugin: plugin-container 5025: alive (state S, cpu ticks 839 to 851)

### mojo / flash-video-spark-sheep — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/sheep-spark.flv: connected at +1 s, load done at +7 s, 6 content frames at +7 s; the
    WAIT ok 13-text video = [video t=1.96 dropped=16 fps=18.53997682502897]
    CHECK ok 14-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 9237ada9 rows 298 uniform 0 light 114-236 blue none
    CHECK ok 15-audio: the movie's audio: open running audible
    CHECK ok 17-flash-rate: content 40,114-440,412: 5.0 s, flips 73 (14.6/s), changes 69 (13.8/s), reads 74, distinct 68, spacing median 56 p90 140 max 195 ms (wanted 6.9..40/s)
    CHECK ok 18-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 70252f20 rows 298 uniform 0 light 114-139 blue none
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=8.725 after video t=8.725 dropped=91 fps=16.949152542372882]
    CHECK ok 20-audio-watched: the audio watched: 6 readings over 5 s, all running, the stream the plugin's
    CHECK ok 21-number: vendtime = 8.725 (wanted 6.3..9.3)
    CHECK ok 22-number: venddropped = 91 (wanted 0..154)
    CHECK ok 23-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 70252f20 rows 298 uniform 0 light 114-139 blue none
    CHECK ok 24-plugin: plugin-container 8603: alive (state S, cpu ticks 336 to 346)

### mojo / flash-video-spark-small — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/zelda-spark.flv: connected at +2 s, load done at +8 s, 10 content frames at +8 s; th
    WAIT ok 13-text video = [video t=0.928 dropped=0 fps=0]
    CHECK ok 14-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash f5141148 rows 298 uniform 0 light none blue none
    CHECK ok 15-audio: the movie's audio: open running audible
    CHECK ok 17-flash-rate: content 40,114-440,412: 10.0 s, flips 108 (10.8/s), changes 108 (10.8/s), reads 118, distinct 109, spacing median 77 p90 133 max 1419 ms (wanted 7.7..40/s)
    CHECK ok 18-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash bc6357c2 rows 298 uniform 0 light 114-185 blue none
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=29.75 after video t=29.164 dropped=21 fps=12.048192771084338]
    CHECK ok 20-audio-watched: the audio watched: 24 readings over 24 s, all running, the stream the plugin's
    CHECK ok 21-number: vendtime = 29.164 (wanted 27.2..30.2)
    CHECK ok 22-number: venddropped = 21 (wanted 0..212)
    CHECK ok 23-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 5f4a777a rows 298 uniform 0 light 236-411 blue none
    CHECK ok 24-plugin: plugin-container 12074: alive (state S, cpu ticks 461 to 472)

### mojo / flash-video-vp6-176 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/mrandmrs-vp6.flv%26seek=60: connected at +1 s, load done at +7 s, 8 content frames a
    WAIT ok 10-text vmeta = [vmeta codec=4 w=320 h=176 d=151.125]
    WAIT ok 11-text video = [video t=1.5 dropped=9 fps=30.48780487804878]
    WAIT ok 12-content m
    CHECK ok 13-audio: the movie's audio: open running audible
    CHECK ok 15-flash-rate: content 40,114-440,412: 10.0 s, flips 226 (22.6/s), changes 226 (22.6/s), reads 227, distinct 227, spacing median 39 p90 62 max 198 ms (wanted 11.0..40/s)
    CHECK ok 16-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 2373b9f7 rows 298 uniform 0 light none blue none
    WAIT ok 19-text vctl = [vctl seek 60 t=23.118]
    WAIT ok 20-differs m
    WAIT ok 21-text video = [video t=64.835 dropped=17 fps=24.154589371980677]
    CHECK ok 22-number: vtime = 65.959 (wanted 58..78)
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=151.125 after video t=150.752 dropped=57 fps=23.84737678855326]
    CHECK ok 24-audio-watched: the audio watched: 98 readings over 105 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 150.752 (wanted 148.6..151.6)
    CHECK ok 26-plugin: plugin-container 16114: alive (state S, cpu ticks 2813 to 2824)

### mojo / flash-video-vp6-272 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +1 s, load done at +7 s, 4 content frame
    WAIT ok 10-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 11-text video = [video t=2.873 dropped=4 fps=25.93192868719611]
    WAIT ok 12-content m
    CHECK ok 13-audio: the movie's audio: open running audible
    CHECK ok 15-flash-rate: content 40,114-440,412: 10.0 s, flips 230 (23.0/s), changes 230 (23.0/s), reads 232, distinct 231, spacing median 40 p90 61 max 282 ms (wanted 7.1..40/s)
    CHECK ok 16-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 5612901e rows 298 uniform 0 light none blue 202-288
    WAIT ok 19-text vctl = [vctl seek 40 t=23.849]
    WAIT ok 20-differs m
    WAIT ok 21-text video = [video t=43.311 dropped=4 fps=24.429967426710096]
    CHECK ok 22-number: vtime = 43.311 (wanted 38..58)
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.674 dropped=68 fps=24.20574886535552]
    CHECK ok 24-audio-watched: the audio watched: 58 readings over 62 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 86.674 (wanted 84.3..87.3)
    CHECK ok 26-plugin: plugin-container 22385: alive (state S, cpu ticks 2527 to 2538)

### mojo / flash-video-vp6a — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/i004-vp6a.flv: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the G
    WAIT ok 13-text vmeta = [vmeta codec=5 w=478 h=430 d=14]
    WAIT ok 14-text video = [video t=2.586 dropped=0 fps=19.09307875894988]
    CHECK ok 15-flash-drawn: drawn: region 40,114-440,412: colours 2595 hash 05f51a9f rows 298 uniform 0 light none blue none
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 18-flash-rate: content 40,114-440,412: 10.0 s, flips 140 (14.0/s), changes 134 (13.4/s), reads 144, distinct 129, spacing median 59 p90 145 max 323 ms (wanted 9.8..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,114-440,412: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    WAIT ok 20-text vend = [vend NetStream.Play.Stop t=13.975 after video t=13.975 dropped=17 fps=15.151515151515152]
    CHECK ok 21-audio-watched: the audio watched: 11 readings over 10 s, all running, the stream the plugin's
    CHECK ok 22-number: vendtime = 13.975 (wanted 11.5..14.5)
    CHECK ok 23-number: venddropped = 17 (wanted 0..125)
    CHECK ok 24-flash-drawn: drawn: region 40,114-440,412: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    CHECK ok 25-plugin: plugin-container 27313: alive (state S, cpu ticks 578 to 589)

