# Finger suite report — 2026-11-23T21:42:10

Shells: enyo, mochi, mojo. Scripts: 5. 1338 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-video-controls | **fail** | 16 ok, 4 failed | CHECK FAIL 33-number: vseekms = [(no element)] (wanted 0..2000) / CHECK FAIL 34-number: vseekt = [(no element)] (wanted 38..46) / CHECK FAIL 35-wait-text: video never read video t=4 within the bound / CHECK FAIL 36-number: vtime = [64.026] (wanted 38..58); frames: kept/enyo-flash-video-controls-33-number_.jpg, kept/enyo-flash-video-controls-34-number_.jpg, kept/enyo-flash-video-controls-35-wait-text_.jpg, kept/enyo-flash-video-controls-36-number_.jpg | cavekit-flash.md R8 |
| enyo | flash-video-h264-360 | **pass** | 14 ok, 0 failed | CHECK ok 27-plugin: plugin-container 16549: alive (state S, cpu ticks 1355 to 1366) | cavekit-flash.md R8 |
| enyo | flash-video-mediaelement | **pass** | 9 ok, 0 failed | CHECK ok 21-plugin: plugin-container 20306: alive (state S, cpu ticks 1274 to 1282) | cavekit-flash.md R8 |
| enyo | flash-video-spark-small | **pass** | 11 ok, 0 failed | CHECK ok 24-plugin: plugin-container 23684: alive (state R, cpu ticks 462 to 472) | cavekit-flash.md R8 |
| enyo | flash-video-vp6a | **fail** | 11 ok, 1 failed | CHECK FAIL 18-flash-rate: content 40,123-440,421: 10.0 s, flips 108 (10.8/s), changes 90 (9.0/s), reads 116, distinct 80, spacing median 69 p90 183 max 440 ms (wanted 9.8..40/s); frames: kept/enyo-flash-video-vp6a-18-flash-rate_.jpg | cavekit-flash.md R8 |
| mochi | flash-video-controls | **fail** | 19 ok, 1 failed | CHECK FAIL 34-number: vseekt = [17.057] (wanted 38..46); frames: kept/mochi-flash-video-controls-34-number_.jpg | cavekit-flash.md R8 |
| mochi | flash-video-h264-360 | **pass** | 14 ok, 0 failed | CHECK ok 27-plugin: plugin-container 4876: alive (state S, cpu ticks 1414 to 1424) | cavekit-flash.md R8 |
| mochi | flash-video-mediaelement | **pass** | 9 ok, 0 failed | CHECK ok 21-plugin: plugin-container 8678: alive (state S, cpu ticks 871 to 879) | cavekit-flash.md R8 |
| mochi | flash-video-spark-small | **pass** | 11 ok, 0 failed | CHECK ok 24-plugin: plugin-container 12123: alive (state S, cpu ticks 466 to 478) | cavekit-flash.md R8 |
| mochi | flash-video-vp6a | **pass** | 12 ok, 0 failed | CHECK ok 25-plugin: plugin-container 16216: alive (state S, cpu ticks 575 to 586) | cavekit-flash.md R8 |
| mojo | flash-video-controls | **fail** | 17 ok, 3 failed | CHECK FAIL 33-number: vseekms = [(no element)] (wanted 0..2000) / CHECK FAIL 34-number: vseekt = [(no element)] (wanted 38..46) / CHECK FAIL 38-number: vendtime = [79.986] (wanted 84.3..87.3); frames: kept/mojo-flash-video-controls-33-number_.jpg, kept/mojo-flash-video-controls-34-number_.jpg, kept/mojo-flash-video-controls-38-number_.jpg | cavekit-flash.md R8 |
| mojo | flash-video-h264-360 | **pass** | 14 ok, 0 failed | CHECK ok 27-plugin: plugin-container 24913: alive (state S, cpu ticks 1418 to 1429) | cavekit-flash.md R8 |
| mojo | flash-video-mediaelement | **pass** | 9 ok, 0 failed | CHECK ok 21-plugin: plugin-container 28607: alive (state S, cpu ticks 911 to 919) | cavekit-flash.md R8 |
| mojo | flash-video-spark-small | **pass** | 11 ok, 0 failed | CHECK ok 24-plugin: plugin-container 31914: alive (state S, cpu ticks 458 to 469) | cavekit-flash.md R8 |
| mojo | flash-video-vp6a | **pass** | 12 ok, 0 failed | CHECK ok 25-plugin: plugin-container 3803: alive (state S, cpu ticks 588 to 598) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (177794/679561854) jihad (start) running, process 30226
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (177798/948103335) jihad-mochi (start) running, process 18323
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (177803/530697706) jihad-mojo (start) running, process 5948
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

### enyo / flash-video-controls — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +2 s, load done at +8 s, 8 content frame
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=5.093 dropped=14 fps=24.539877300613497]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 4875 rms 1136 frames 45056 hz 419 env 3350,3197,3872,3933,4875,3106, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=12.617]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=12.617]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 3507 rms 873 frames 45056 hz 670 env 2929,2983,3507,3254,3300,2693, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=27.376]
    WAIT ok 32-differs m
    CHECK FAIL 33-number: vseekms = [(no element)] (wanted 0..2000)
    CHECK FAIL 34-number: vseekt = [(no element)] (wanted 38..46)
    CHECK FAIL 35-wait-text: video never read video t=4 within the bound
    CHECK FAIL 36-number: vtime = [64.026] (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.778 dropped=87 fps=20.592020592020592]
    CHECK ok 38-number: vendtime = 86.778 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 11505: alive (state S, cpu ticks 2648 to 2658)

### enyo / flash-video-h264-360 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +2 s, load done at +8 s, 8 content frames at +8 s; th
    WAIT ok 13-text vmeta = [vmeta codec=7 w=640 h=360 d=20.025]
    WAIT ok 14-text video = [video t=4.728 dropped=3 fps=66.96428571428571]
    CHECK ok 16-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 17-flash-drawn: drawn: region 40,123-440,421: colours 3974 hash 289acb94 rows 298 uniform 0 light none blue 123-420
    CHECK ok 18-audio: the movie's audio: open running audible
    CHECK ok 19-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3897,3897,3895,3894,3896,3893, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 20-flash-rate: content 40,123-440,421: 10.0 s, flips 281 (28.1/s), changes 168 (16.8/s), reads 285, distinct 164, spacing median 20 p90 66 max 373 ms (wanted 13.4..40/s)
    CHECK ok 21-flash-drawn: drawn: region 40,123-440,421: colours 3711 hash 3de3daf5 rows 298 uniform 0 light none blue 123-420
    WAIT ok 22-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=55 fps=33.86004514672686]
    CHECK ok 23-audio-watched: the audio watched: 16 readings over 16 s, all running, the stream the plugin's
    CHECK ok 24-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 25-number: venddropped = 55 (wanted 0..288)
    CHECK ok 26-flash-drawn: drawn: region 40,123-440,421: colours 3711 hash 3de3daf5 rows 298 uniform 0 light none blue 123-420
    CHECK ok 27-plugin: plugin-container 16549: alive (state S, cpu ticks 1355 to 1366)

### enyo / flash-video-mediaelement — pass

    enyo card on http://192.168.1.245:8097/title/bbb-h264-360: connected at +1 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-launch: load done
    WAIT ok 14-rect m
    WAIT ok 15-content m
    CHECK ok 16-flash-rate: content 0,83-640,441: 3.0 s, flips 102 (34.0/s), changes 66 (22.0/s), reads 103, distinct 67, spacing median 24 p90 54 max 94 ms (wanted 5..40/s)
    CHECK ok 17-flash-drawn: drawn: region 0,83-640,441: colours 4096 hash a30a8c59 rows 358 uniform 0 light none blue none
    CHECK ok 18-decoder: the kernel's video decoder: no arena fault in the last two minutes
    WAIT ok 19-still m
    CHECK ok 20-flash-drawn: drawn: region 0,83-640,441: colours 4096 hash a30a8c59 rows 358 uniform 0 light none blue none
    CHECK ok 21-plugin: plugin-container 20306: alive (state S, cpu ticks 1274 to 1282)

### enyo / flash-video-spark-small — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/zelda-spark.flv: connected at +2 s, load done at +9 s, 11 content frames at +9 s; th
    WAIT ok 13-text video = [video t=2.972 dropped=6 fps=9.9601593625498]
    CHECK ok 15-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash e76f8406 rows 298 uniform 0 light 123-294 blue none
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-flash-rate: content 40,123-440,421: 10.0 s, flips 121 (12.1/s), changes 121 (12.1/s), reads 124, distinct 121, spacing median 80 p90 142 max 382 ms (wanted 7.7..40/s)
    CHECK ok 18-flash-drawn: drawn: region 40,123-440,421: colours 3750 hash d6b7ee1c rows 298 uniform 0 light none blue none
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=29.75 after video t=29.628 dropped=16 fps=12.00960768614892]
    CHECK ok 20-audio-watched: the audio watched: 23 readings over 23 s, all running, the stream the plugin's
    CHECK ok 21-number: vendtime = 29.628 (wanted 27.2..30.2)
    CHECK ok 22-number: venddropped = 16 (wanted 0..212)
    CHECK ok 23-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash b83d2678 rows 298 uniform 0 light 245-420 blue none
    CHECK ok 24-plugin: plugin-container 23684: alive (state R, cpu ticks 462 to 472)

### enyo / flash-video-vp6a — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/i004-vp6a.flv: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the G
    WAIT ok 13-text vmeta = [vmeta codec=5 w=478 h=430 d=14]
    WAIT ok 14-text video = [video t=4.545 dropped=5 fps=15.311004784688995]
    CHECK ok 16-flash-drawn: drawn: region 40,123-440,421: colours 1985 hash 86457ff0 rows 298 uniform 0 light none blue none
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK FAIL 18-flash-rate: content 40,123-440,421: 10.0 s, flips 108 (10.8/s), changes 90 (9.0/s), reads 116, distinct 80, spacing median 69 p90 183 max 440 ms (wanted 9.8..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,123-440,421: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    WAIT ok 20-text vend = [vend NetStream.Play.Stop t=13.975 after video t=13.975 dropped=23 fps=14.910536779324056]
    CHECK ok 21-audio-watched: the audio watched: 13 readings over 12 s, all running, the stream the plugin's
    CHECK ok 22-number: vendtime = 13.975 (wanted 11.5..14.5)
    CHECK ok 23-number: venddropped = 23 (wanted 0..125)
    CHECK ok 24-flash-drawn: drawn: region 40,123-440,421: colours 1644 hash dfd24d6c rows 298 uniform 0 light none blue none
    CHECK ok 25-plugin: plugin-container 27783: alive (state S, cpu ticks 598 to 609)

### mochi / flash-video-controls — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +3 s, load done at +9 s, 9 content fram
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=1.462 dropped=2 fps=31.372549019607842]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 2795 rms 508 frames 45056 hz 180 env 1292,1085,1400,2065,2795,1989, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=8.62]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.1 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=8.62]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 3928 rms 877 frames 45056 hz 467 env 3928,3626,3096,2754,1815,1502, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=17.057]
    WAIT ok 32-differs m
    CHECK ok 33-number: vseekms = 0 (wanted 0..2000)
    CHECK FAIL 34-number: vseekt = [17.057] (wanted 38..46)
    WAIT ok 35-text video = [video t=42.945 dropped=29 fps=25.356576862123614]
    CHECK ok 36-number: vtime = 42.945 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.413 dropped=79 fps=24.922118380062305]
    CHECK ok 38-number: vendtime = 86.413 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 31667: alive (state S, cpu ticks 2291 to 2304)

### mochi / flash-video-h264-360 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +1 s, load done at +8 s, 10 content frames at +8 s; 
    WAIT ok 13-text vmeta = [vmeta codec=7 w=640 h=360 d=20.025]
    WAIT ok 14-text video = [video t=1.202 dropped=0 fps=70.75471698113208]
    CHECK ok 16-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 17-flash-drawn: drawn: region 40,119-440,417: colours 3895 hash 8290a5cd rows 298 uniform 0 light none blue 119-416
    CHECK ok 18-audio: the movie's audio: open running audible
    CHECK ok 19-sound: sound at the output sink: peak 3898 rms 2750 frames 45056 hz 440 env 3896,3897,3896,3897,3897,3898, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 20-flash-rate: content 40,119-440,417: 10.0 s, flips 286 (28.6/s), changes 190 (19.0/s), reads 288, distinct 191, spacing median 23 p90 70 max 226 ms (wanted 13.4..40/s)
    CHECK ok 21-flash-drawn: drawn: region 40,119-440,417: colours 3564 hash a3494eb8 rows 298 uniform 0 light none blue 119-416
    WAIT ok 22-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=50 fps=32.327586206896555]
    CHECK ok 23-audio-watched: the audio watched: 15 readings over 16 s, all running, the stream the plugin's
    CHECK ok 24-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 25-number: venddropped = 50 (wanted 0..288)
    CHECK ok 26-flash-drawn: drawn: region 40,119-440,417: colours 3829 hash 11c655b2 rows 298 uniform 0 light none blue 119-416
    CHECK ok 27-plugin: plugin-container 4876: alive (state S, cpu ticks 1414 to 1424)

### mochi / flash-video-mediaelement — pass

    mochi card on http://192.168.1.245:8097/title/bbb-h264-360: connected at +1 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-launch: load done
    WAIT ok 14-rect m
    WAIT ok 15-content m
    CHECK ok 16-flash-rate: content 0,79-640,437: 3.0 s, flips 118 (39.3/s), changes 85 (28.3/s), reads 119, distinct 86, spacing median 24 p90 37 max 76 ms (wanted 5..40/s)
    CHECK ok 17-flash-drawn: drawn: region 0,79-640,437: colours 4096 hash 6c47c0e5 rows 358 uniform 0 light none blue none
    CHECK ok 18-decoder: the kernel's video decoder: no arena fault in the last two minutes
    WAIT ok 19-still m
    CHECK ok 20-flash-drawn: drawn: region 0,79-640,437: colours 4096 hash 561b5711 rows 358 uniform 0 light none blue none
    CHECK ok 21-plugin: plugin-container 8678: alive (state S, cpu ticks 871 to 879)

### mochi / flash-video-spark-small — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/zelda-spark.flv: connected at +1 s, load done at +8 s, 7 content frames at +8 s; th
    WAIT ok 13-text video = [video t=1.393 dropped=0 fps=0]
    CHECK ok 15-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash a1e7c417 rows 298 uniform 0 light 119-135 blue none
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-flash-rate: content 40,119-440,417: 10.0 s, flips 131 (13.1/s), changes 130 (13.0/s), reads 133, distinct 129, spacing median 77 p90 121 max 217 ms (wanted 7.7..40/s)
    CHECK ok 18-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash f241e16a rows 298 uniform 0 light 119-193 blue none
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=29.75 after video t=29.675 dropped=17 fps=12.718600953895072]
    CHECK ok 20-audio-watched: the audio watched: 25 readings over 25 s, all running, the stream the plugin's
    CHECK ok 21-number: vendtime = 29.675 (wanted 27.2..30.2)
    CHECK ok 22-number: venddropped = 17 (wanted 0..212)
    CHECK ok 23-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash b83d2678 rows 298 uniform 0 light 241-416 blue none
    CHECK ok 24-plugin: plugin-container 12123: alive (state S, cpu ticks 466 to 478)

### mochi / flash-video-vp6a — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/i004-vp6a.flv: connected at +1 s, load done at +8 s, 10 content frames at +8 s; the
    WAIT ok 13-text vmeta = [vmeta codec=5 w=478 h=430 d=14]
    WAIT ok 14-text video = [video t=1.384 dropped=1 fps=0]
    CHECK ok 16-flash-drawn: drawn: region 40,119-440,417: colours 2566 hash b23fb12c rows 298 uniform 0 light none blue none
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-flash-rate: content 40,119-440,417: 10.0 s, flips 149 (14.9/s), changes 145 (14.5/s), reads 150, distinct 146, spacing median 60 p90 129 max 180 ms (wanted 9.8..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,119-440,417: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    WAIT ok 20-text vend = [vend NetStream.Play.Stop t=13.975 after video t=13.975 dropped=16 fps=13.953488372093023]
    CHECK ok 21-audio-watched: the audio watched: 11 readings over 10 s, all running, the stream the plugin's
    CHECK ok 22-number: vendtime = 13.975 (wanted 11.5..14.5)
    CHECK ok 23-number: venddropped = 16 (wanted 0..125)
    CHECK ok 24-flash-drawn: drawn: region 40,119-440,417: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    CHECK ok 25-plugin: plugin-container 16216: alive (state S, cpu ticks 575 to 586)

### mojo / flash-video-controls — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +1 s, load done at +7 s, 7 content frame
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=1.671 dropped=3 fps=14.453477868112014]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 870 rms 99 frames 45056 hz 149 env 23,41,163,278,870,496, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=7.523]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=7.523]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 8401 rms 1513 frames 45056 hz 441 env 8401,5474,4543,4647,4617,4562, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=15.751]
    WAIT ok 32-differs m
    CHECK FAIL 33-number: vseekms = [(no element)] (wanted 0..2000)
    CHECK FAIL 34-number: vseekt = [(no element)] (wanted 38..46)
    WAIT ok 35-text video = [video t=43.389 dropped=35 fps=25.039123630672925]
    CHECK ok 36-number: vtime = 44.329 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=79.986 dropped=111 fps=24.72952086553323]
    CHECK FAIL 38-number: vendtime = [79.986] (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 19710: alive (state S, cpu ticks 2055 to 2065)

### mojo / flash-video-h264-360 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +1 s, load done at +7 s, 6 content frames at +7 s; th
    WAIT ok 13-text vmeta = [vmeta codec=7 w=640 h=360 d=20.025]
    WAIT ok 14-text video = [video t=1.28 dropped=0 fps=53.763440860215056]
    CHECK ok 16-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 17-flash-drawn: drawn: region 40,114-440,412: colours 3735 hash d653008f rows 298 uniform 0 light none blue 114-411
    CHECK ok 18-audio: the movie's audio: open running audible
    CHECK ok 19-sound: sound at the output sink: peak 3898 rms 2750 frames 45056 hz 440 env 3895,3898,3896,3897,3896,3897, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 20-flash-rate: content 40,114-440,412: 10.0 s, flips 282 (28.2/s), changes 188 (18.8/s), reads 283, distinct 188, spacing median 23 p90 75 max 185 ms (wanted 13.4..40/s)
    CHECK ok 21-flash-drawn: drawn: region 40,114-440,412: colours 3541 hash a91e02e2 rows 298 uniform 0 light none blue 114-411
    WAIT ok 22-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=44 fps=46.2962962962963]
    CHECK ok 23-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 24-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 25-number: venddropped = 44 (wanted 0..288)
    CHECK ok 26-flash-drawn: drawn: region 40,114-440,412: colours 3799 hash fd39121a rows 298 uniform 0 light none blue 114-411
    CHECK ok 27-plugin: plugin-container 24913: alive (state S, cpu ticks 1418 to 1429)

### mojo / flash-video-mediaelement — pass

    mojo card on http://192.168.1.245:8097/title/bbb-h264-360: connected at +1 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 13-launch: load done
    WAIT ok 14-rect m
    WAIT ok 15-content m
    CHECK ok 16-flash-rate: content 0,74-640,432: 3.0 s, flips 106 (35.3/s), changes 87 (29.0/s), reads 106, distinct 88, spacing median 27 p90 45 max 94 ms (wanted 5..40/s)
    CHECK ok 17-flash-drawn: drawn: region 0,74-640,432: colours 4096 hash 8002d113 rows 358 uniform 0 light none blue none
    CHECK ok 18-decoder: the kernel's video decoder: no arena fault in the last two minutes
    WAIT ok 19-still m
    CHECK ok 20-flash-drawn: drawn: region 0,74-640,432: colours 4096 hash a30a8c59 rows 358 uniform 0 light none blue none
    CHECK ok 21-plugin: plugin-container 28607: alive (state S, cpu ticks 911 to 919)

### mojo / flash-video-spark-small — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/zelda-spark.flv: connected at +1 s, load done at +7 s, 12 content frames at +7 s; th
    WAIT ok 13-text video = [video t=0.835 dropped=0 fps=0]
    CHECK ok 15-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash c9e5d446 rows 298 uniform 0 light 114-130 blue none
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-flash-rate: content 40,114-440,412: 10.0 s, flips 122 (12.2/s), changes 122 (12.2/s), reads 124, distinct 123, spacing median 83 p90 130 max 339 ms (wanted 7.7..40/s)
    CHECK ok 18-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash bc6357c2 rows 298 uniform 0 light 114-185 blue none
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=29.75 after video t=29.628 dropped=16 fps=12.598425196850394]
    CHECK ok 20-audio-watched: the audio watched: 26 readings over 26 s, all running, the stream the plugin's
    CHECK ok 21-number: vendtime = 29.628 (wanted 27.2..30.2)
    CHECK ok 22-number: venddropped = 16 (wanted 0..212)
    CHECK ok 23-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash b83d2678 rows 298 uniform 0 light 236-411 blue none
    CHECK ok 24-plugin: plugin-container 31914: alive (state S, cpu ticks 458 to 469)

### mojo / flash-video-vp6a — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/i004-vp6a.flv: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the G
    WAIT ok 13-text vmeta = [vmeta codec=5 w=478 h=430 d=14]
    WAIT ok 14-text video = [video t=1.462 dropped=0 fps=0]
    CHECK ok 16-flash-drawn: drawn: region 40,114-440,412: colours 2440 hash 82bf482c rows 298 uniform 0 light none blue none
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-flash-rate: content 40,114-440,412: 10.0 s, flips 142 (14.2/s), changes 141 (14.1/s), reads 145, distinct 141, spacing median 62 p90 142 max 289 ms (wanted 9.8..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,114-440,412: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    WAIT ok 20-text vend = [vend NetStream.Play.Stop t=13.975 after video t=13.74 dropped=15 fps=15.670910871694417]
    CHECK ok 21-audio-watched: the audio watched: 11 readings over 10 s, all running, the stream the plugin's
    CHECK ok 22-number: vendtime = 13.74 (wanted 11.5..14.5)
    CHECK ok 23-number: venddropped = 15 (wanted 0..125)
    CHECK ok 24-flash-drawn: drawn: region 40,114-440,412: colours 1644 hash dfd24d6c rows 298 uniform 0 light none blue none
    CHECK ok 25-plugin: plugin-container 3803: alive (state S, cpu ticks 588 to 598)

