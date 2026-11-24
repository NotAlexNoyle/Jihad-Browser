# Finger suite report — 2026-11-23T21:18:53

Shells: enyo, mochi, mojo. Scripts: 5. 1395 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-video-controls | **fail** | 18 ok, 2 failed | CHECK FAIL 33-number: vseekms = [(no element)] (wanted 0..2000) / CHECK FAIL 34-number: vseekt = [(no element)] (wanted 38..46); frames: kept/enyo-flash-video-controls-33-number_.jpg, kept/enyo-flash-video-controls-34-number_.jpg | cavekit-flash.md R8 |
| enyo | flash-video-h264-360 | **pass** | 14 ok, 0 failed | CHECK ok 27-plugin: plugin-container 18877: alive (state S, cpu ticks 1379 to 1390) | cavekit-flash.md R8 |
| enyo | flash-video-mediaelement | **pass** | 9 ok, 0 failed | CHECK ok 21-plugin: plugin-container 22473: alive (state S, cpu ticks 1114 to 1122) | cavekit-flash.md R8 |
| enyo | flash-video-spark-small | **pass** | 11 ok, 0 failed | CHECK ok 24-plugin: plugin-container 26080: alive (state S, cpu ticks 455 to 465) | cavekit-flash.md R8 |
| enyo | flash-video-vp6a | **pass** | 12 ok, 0 failed | CHECK ok 25-plugin: plugin-container 30280: alive (state S, cpu ticks 594 to 605) | cavekit-flash.md R8 |
| mochi | flash-video-controls | **fail** | 19 ok, 1 failed | CHECK FAIL 34-number: vseekt = [22.987] (wanted 38..46); frames: kept/mochi-flash-video-controls-34-number_.jpg | cavekit-flash.md R8 |
| mochi | flash-video-h264-360 | **pass** | 14 ok, 0 failed | CHECK ok 27-plugin: plugin-container 6614: alive (state S, cpu ticks 1460 to 1471) | cavekit-flash.md R8 |
| mochi | flash-video-mediaelement | **pass** | 9 ok, 0 failed | CHECK ok 21-plugin: plugin-container 10359: alive (state S, cpu ticks 981 to 988) | cavekit-flash.md R8 |
| mochi | flash-video-spark-small | **pass** | 11 ok, 0 failed | CHECK ok 24-plugin: plugin-container 13725: alive (state S, cpu ticks 471 to 482) | cavekit-flash.md R8 |
| mochi | flash-video-vp6a | **pass** | 12 ok, 0 failed | CHECK ok 25-plugin: plugin-container 17932: alive (state S, cpu ticks 596 to 608) | cavekit-flash.md R8 |
| mojo | flash-video-controls | **fail** | 18 ok, 2 failed | CHECK FAIL 33-number: vseekms = [(no element)] (wanted 0..2000) / CHECK FAIL 34-number: vseekt = [(no element)] (wanted 38..46); frames: kept/mojo-flash-video-controls-33-number_.jpg, kept/mojo-flash-video-controls-34-number_.jpg | cavekit-flash.md R8 |
| mojo | flash-video-h264-360 | **pass** | 14 ok, 0 failed | CHECK ok 27-plugin: plugin-container 26778: alive (state S, cpu ticks 1392 to 1403) | cavekit-flash.md R8 |
| mojo | flash-video-mediaelement | **pass** | 9 ok, 0 failed | CHECK ok 21-plugin: plugin-container 30518: alive (state S, cpu ticks 1000 to 1008) | cavekit-flash.md R8 |
| mojo | flash-video-spark-small | **pass** | 11 ok, 0 failed | CHECK ok 24-plugin: plugin-container 1465: alive (state S, cpu ticks 475 to 485) | cavekit-flash.md R8 |
| mojo | flash-video-vp6a | **fail** | 11 ok, 1 failed | CHECK FAIL 18-flash-rate: content 40,114-440,412: 10.0 s, flips 97 (9.7/s), changes 78 (7.8/s), reads 104, distinct 72, spacing median 75 p90 186 max 297 ms (wanted 9.8..40/s); frames: kept/mojo-flash-video-vp6a-18-flash-rate_.jpg | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (176453/919248633) jihad (start) running, process 32527
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (176459/827900632) jihad-mochi (start) running, process 20206
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (176464/572175446) jihad-mojo (start) running, process 8156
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +4 s, load done at +10 s, 7 content fram
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=3.343 dropped=15 fps=26.229508196721312]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 1292 rms 236 frames 45056 hz 130 env 200,591,870,1292,1176,760, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=9.09]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=9.09]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 2089 rms 562 frames 45056 hz 480 env 1815,2060,2020,1956,2089,1792, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=20.114]
    WAIT ok 32-differs m
    CHECK FAIL 33-number: vseekms = [(no element)] (wanted 0..2000)
    CHECK FAIL 34-number: vseekt = [(no element)] (wanted 38..46)
    WAIT ok 35-text video = [video t=47.124 dropped=45 fps=24]
    CHECK ok 36-number: vtime = 48.143 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.778 dropped=95 fps=24]
    CHECK ok 38-number: vendtime = 86.778 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 13810: alive (state S, cpu ticks 2447 to 2458)

### enyo / flash-video-h264-360 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +2 s, load done at +8 s, 12 content frames at +8 s; t
    WAIT ok 13-text vmeta = [vmeta codec=7 w=640 h=360 d=20.025]
    WAIT ok 14-text video = [video t=4.258 dropped=12 fps=61.47540983606557]
    CHECK ok 16-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 17-flash-drawn: drawn: region 40,123-440,421: colours 3870 hash d15f7354 rows 298 uniform 0 light none blue 123-420
    CHECK ok 18-audio: the movie's audio: open running audible
    CHECK ok 19-sound: sound at the output sink: peak 3902 rms 2750 frames 45056 hz 440 env 3895,3902,3894,3898,3897,3892, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 20-flash-rate: content 40,123-440,421: 10.0 s, flips 335 (33.5/s), changes 195 (19.5/s), reads 338, distinct 195, spacing median 21 p90 48 max 249 ms (wanted 13.4..40/s)
    CHECK ok 21-flash-drawn: drawn: region 40,123-440,421: colours 3732 hash 93bdf3bc rows 298 uniform 0 light none blue 123-420
    WAIT ok 22-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=47 fps=33.557046979865774]
    CHECK ok 23-audio-watched: the audio watched: 13 readings over 13 s, all running, the stream the plugin's
    CHECK ok 24-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 25-number: venddropped = 47 (wanted 0..288)
    CHECK ok 26-flash-drawn: drawn: region 40,123-440,421: colours 3732 hash 93bdf3bc rows 298 uniform 0 light none blue 123-420
    CHECK ok 27-plugin: plugin-container 18877: alive (state S, cpu ticks 1379 to 1390)

### enyo / flash-video-mediaelement — pass

    enyo card on http://192.168.1.245:8097/title/bbb-h264-360: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 13-launch: load done
    WAIT ok 14-rect m
    WAIT ok 15-content m
    CHECK ok 16-flash-rate: content 0,83-640,441: 3.0 s, flips 104 (34.7/s), changes 71 (23.7/s), reads 105, distinct 72, spacing median 23 p90 47 max 141 ms (wanted 5..40/s)
    CHECK ok 17-flash-drawn: drawn: region 0,83-640,441: colours 4096 hash f0bfd397 rows 358 uniform 0 light none blue none
    CHECK ok 18-decoder: the kernel's video decoder: no arena fault in the last two minutes
    WAIT ok 19-still m
    CHECK ok 20-flash-drawn: drawn: region 0,83-640,441: colours 4096 hash f0bfd397 rows 358 uniform 0 light none blue none
    CHECK ok 21-plugin: plugin-container 22473: alive (state S, cpu ticks 1114 to 1122)

### enyo / flash-video-spark-small — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/zelda-spark.flv: connected at +3 s, load done at +8 s, 7 content frames at +8 s; the
    WAIT ok 13-text video = [video t=1.578 dropped=0 fps=0]
    CHECK ok 15-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash cdfab64c rows 298 uniform 0 light 123-287 blue none
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-flash-rate: content 40,123-440,421: 10.0 s, flips 113 (11.3/s), changes 113 (11.3/s), reads 121, distinct 114, spacing median 79 p90 108 max 1354 ms (wanted 7.7..40/s)
    CHECK ok 18-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 5039769d rows 298 uniform 0 light 203-244 blue none
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=29.75 after video t=29.35 dropped=20 fps=12.066365007541478]
    CHECK ok 20-audio-watched: the audio watched: 25 readings over 25 s, all running, the stream the plugin's
    CHECK ok 21-number: vendtime = 29.35 (wanted 27.2..30.2)
    CHECK ok 22-number: venddropped = 20 (wanted 0..212)
    CHECK ok 23-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash b83d2678 rows 298 uniform 0 light 245-420 blue none
    CHECK ok 24-plugin: plugin-container 26080: alive (state S, cpu ticks 455 to 465)

### enyo / flash-video-vp6a — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/i004-vp6a.flv: connected at +2 s, load done at +8 s, 4 content frames at +8 s; the G
    WAIT ok 13-text vmeta = [vmeta codec=5 w=478 h=430 d=14]
    WAIT ok 14-text video = [video t=3.97 dropped=4 fps=14.381591562799617]
    CHECK ok 16-flash-drawn: drawn: region 40,123-440,421: colours 2582 hash 151d5df7 rows 298 uniform 0 light none blue none
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-flash-rate: content 40,123-440,421: 10.0 s, flips 126 (12.6/s), changes 112 (11.2/s), reads 131, distinct 108, spacing median 65 p90 180 max 275 ms (wanted 9.8..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,123-440,421: colours 1644 hash dfd24d6c rows 298 uniform 0 light none blue none
    WAIT ok 20-text vend = [vend NetStream.Play.Stop t=13.975 after video t=13.975 dropped=20 fps=15.670910871694417]
    CHECK ok 21-audio-watched: the audio watched: 13 readings over 12 s, all running, the stream the plugin's
    CHECK ok 22-number: vendtime = 13.975 (wanted 11.5..14.5)
    CHECK ok 23-number: venddropped = 20 (wanted 0..125)
    CHECK ok 24-flash-drawn: drawn: region 40,123-440,421: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    CHECK ok 25-plugin: plugin-container 30280: alive (state S, cpu ticks 594 to 605)

### mochi / flash-video-controls — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +3 s, load done at +9 s, 10 content fra
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=1.933 dropped=2 fps=28.622540250447226]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 2795 rms 703 frames 45056 hz 165 env 1489,2083,2795,2029,2769,1990, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=10.475]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=10.475]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 4231 rms 1176 frames 45056 hz 135 env 4231,3648,3581,3456,3832,3340, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=22.987]
    WAIT ok 32-differs m
    CHECK ok 33-number: vseekms = 134 (wanted 0..2000)
    CHECK FAIL 34-number: vseekt = [22.987] (wanted 38..46)
    WAIT ok 35-text video = [video t=48.326 dropped=39 fps=25.806451612903224]
    CHECK ok 36-number: vtime = 49.528 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.674 dropped=83 fps=24.922118380062305]
    CHECK ok 38-number: vendtime = 86.674 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 1542: alive (state S, cpu ticks 2469 to 2479)

### mochi / flash-video-h264-360 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +1 s, load done at +8 s, 10 content frames at +8 s; 
    WAIT ok 13-text vmeta = [vmeta codec=7 w=640 h=360 d=20.025]
    WAIT ok 14-text video = [video t=3.892 dropped=0 fps=66.3716814159292]
    CHECK ok 16-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 17-flash-drawn: drawn: region 40,119-440,417: colours 3724 hash 1823107b rows 298 uniform 0 light none blue 119-416
    CHECK ok 18-audio: the movie's audio: open running audible
    CHECK ok 19-sound: sound at the output sink: peak 3902 rms 2750 frames 45056 hz 440 env 3902,3898,3897,3897,3895,3892, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 20-flash-rate: content 40,119-440,417: 10.0 s, flips 310 (31.0/s), changes 186 (18.6/s), reads 312, distinct 185, spacing median 22 p90 57 max 251 ms (wanted 13.4..40/s)
    CHECK ok 21-flash-drawn: drawn: region 40,119-440,417: colours 3711 hash 3de3daf5 rows 298 uniform 0 light none blue 119-416
    WAIT ok 22-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.67 dropped=62 fps=60.24096385542169]
    CHECK ok 23-audio-watched: the audio watched: 15 readings over 16 s, all running, the stream the plugin's
    CHECK ok 24-number: vendtime = 19.67 (wanted 17.5..20.5)
    CHECK ok 25-number: venddropped = 62 (wanted 0..288)
    CHECK ok 26-flash-drawn: drawn: region 40,119-440,417: colours 3711 hash 3de3daf5 rows 298 uniform 0 light none blue 119-416
    CHECK ok 27-plugin: plugin-container 6614: alive (state S, cpu ticks 1460 to 1471)

### mochi / flash-video-mediaelement — pass

    mochi card on http://192.168.1.245:8097/title/bbb-h264-360: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-launch: load done
    WAIT ok 14-rect m
    WAIT ok 15-content m
    CHECK ok 16-flash-rate: content 0,79-640,437: 3.0 s, flips 111 (37.0/s), changes 71 (23.7/s), reads 112, distinct 72, spacing median 23 p90 42 max 106 ms (wanted 5..40/s)
    CHECK ok 17-flash-drawn: drawn: region 0,79-640,437: colours 4096 hash 0e1273d7 rows 358 uniform 0 light none blue none
    CHECK ok 18-decoder: the kernel's video decoder: no arena fault in the last two minutes
    WAIT ok 19-still m
    CHECK ok 20-flash-drawn: drawn: region 0,79-640,437: colours 4096 hash 0e1273d7 rows 358 uniform 0 light none blue none
    CHECK ok 21-plugin: plugin-container 10359: alive (state S, cpu ticks 981 to 988)

### mochi / flash-video-spark-small — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/zelda-spark.flv: connected at +1 s, load done at +8 s, 12 content frames at +8 s; t
    WAIT ok 13-text video = [video t=2.414 dropped=0 fps=15.075376884422111]
    CHECK ok 15-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash a57e9a6a rows 298 uniform 0 light 119-133 blue none
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-flash-rate: content 40,119-440,417: 10.0 s, flips 126 (12.6/s), changes 126 (12.6/s), reads 129, distinct 127, spacing median 80 p90 121 max 384 ms (wanted 7.7..40/s)
    CHECK ok 18-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 45ea7639 rows 298 uniform 0 light 279-290 blue none
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=29.75 after video t=29.628 dropped=11 fps=12.470771628994544]
    CHECK ok 20-audio-watched: the audio watched: 25 readings over 25 s, all running, the stream the plugin's
    CHECK ok 21-number: vendtime = 29.628 (wanted 27.2..30.2)
    CHECK ok 22-number: venddropped = 11 (wanted 0..212)
    CHECK ok 23-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash b83d2678 rows 298 uniform 0 light 241-416 blue none
    CHECK ok 24-plugin: plugin-container 13725: alive (state S, cpu ticks 471 to 482)

### mochi / flash-video-vp6a — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/i004-vp6a.flv: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the 
    WAIT ok 13-text vmeta = [vmeta codec=5 w=478 h=430 d=14]
    WAIT ok 14-text video = [video t=2.69 dropped=2 fps=14.652014652014651]
    CHECK ok 16-flash-drawn: drawn: region 40,119-440,417: colours 2626 hash e60b00d2 rows 298 uniform 0 light none blue none
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-flash-rate: content 40,119-440,417: 10.0 s, flips 124 (12.4/s), changes 113 (11.3/s), reads 130, distinct 111, spacing median 64 p90 176 max 266 ms (wanted 9.8..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,119-440,417: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    WAIT ok 20-text vend = [vend NetStream.Play.Stop t=13.975 after video t=13.975 dropped=14 fps=14.910536779324056]
    CHECK ok 21-audio-watched: the audio watched: 14 readings over 13 s, all running, the stream the plugin's
    CHECK ok 22-number: vendtime = 13.975 (wanted 11.5..14.5)
    CHECK ok 23-number: venddropped = 14 (wanted 0..125)
    CHECK ok 24-flash-drawn: drawn: region 40,119-440,417: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    CHECK ok 25-plugin: plugin-container 17932: alive (state S, cpu ticks 596 to 608)

### mojo / flash-video-controls — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +1 s, load done at +7 s, 11 content fram
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=2.951 dropped=3 fps=24.279210925644918]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 1292 rms 267 frames 45056 hz 154 env 395,870,858,1292,1132,1109, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=10.475]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.1 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=10.475]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 6341 rms 1625 frames 45056 hz 84 env 3832,5198,6027,6341,3072,1710, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=24.032]
    WAIT ok 32-differs m
    CHECK FAIL 33-number: vseekms = [(no element)] (wanted 0..2000)
    CHECK FAIL 34-number: vseekt = [(no element)] (wanted 38..46)
    WAIT ok 35-text video = [video t=49.815 dropped=30 fps=25.477707006369428]
    CHECK ok 36-number: vtime = 51.853 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.778 dropped=323 fps=24.271844660194176]
    CHECK ok 38-number: vendtime = 86.778 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 21525: alive (state S, cpu ticks 2278 to 2289)

### mojo / flash-video-h264-360 — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +1 s, load done at +7 s, 8 content frames at +7 s; th
    WAIT ok 13-text vmeta = [vmeta codec=7 w=640 h=360 d=20.025]
    WAIT ok 14-text video = [video t=4.441 dropped=1 fps=63.02521008403362]
    CHECK ok 16-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 17-flash-drawn: drawn: region 40,114-440,412: colours 3915 hash fd71188f rows 298 uniform 0 light none blue 114-411
    CHECK ok 18-audio: the movie's audio: open running audible
    CHECK ok 19-sound: sound at the output sink: peak 3898 rms 2750 frames 45056 hz 440 env 3894,3898,3897,3893,3895,3894, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 20-flash-rate: content 40,114-440,412: 10.0 s, flips 309 (30.9/s), changes 186 (18.6/s), reads 310, distinct 186, spacing median 22 p90 57 max 199 ms (wanted 13.4..40/s)
    CHECK ok 21-flash-drawn: drawn: region 40,114-440,412: colours 3711 hash 3de3daf5 rows 298 uniform 0 light none blue 114-411
    WAIT ok 22-text vend = [vend NetStream.Play.Stop t=19.983 after video t=19.67 dropped=55 fps=58.36575875486381]
    CHECK ok 23-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 24-number: vendtime = 19.67 (wanted 17.5..20.5)
    CHECK ok 25-number: venddropped = 55 (wanted 0..288)
    CHECK ok 26-flash-drawn: drawn: region 40,114-440,412: colours 3711 hash 3de3daf5 rows 298 uniform 0 light none blue 114-411
    CHECK ok 27-plugin: plugin-container 26778: alive (state S, cpu ticks 1392 to 1403)

### mojo / flash-video-mediaelement — pass

    mojo card on http://192.168.1.245:8097/title/bbb-h264-360: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 13-launch: load done
    WAIT ok 14-rect m
    WAIT ok 15-content m
    CHECK ok 16-flash-rate: content 0,74-640,432: 3.0 s, flips 76 (25.3/s), changes 42 (14.0/s), reads 78, distinct 43, spacing median 25 p90 59 max 215 ms (wanted 5..40/s)
    CHECK ok 17-flash-drawn: drawn: region 0,74-640,432: colours 4096 hash 90553e78 rows 358 uniform 0 light none blue none
    CHECK ok 18-decoder: the kernel's video decoder: no arena fault in the last two minutes
    WAIT ok 19-still m
    CHECK ok 20-flash-drawn: drawn: region 0,74-640,432: colours 4096 hash 90553e78 rows 358 uniform 0 light none blue none
    CHECK ok 21-plugin: plugin-container 30518: alive (state S, cpu ticks 1000 to 1008)

### mojo / flash-video-spark-small — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/zelda-spark.flv: connected at +1 s, load done at +7 s, 7 content frames at +7 s; the
    WAIT ok 13-text video = [video t=1.486 dropped=0 fps=0]
    CHECK ok 15-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 57c2fabc rows 298 uniform 0 light 114-278 blue none
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-flash-rate: content 40,114-440,412: 10.0 s, flips 125 (12.5/s), changes 124 (12.4/s), reads 128, distinct 125, spacing median 80 p90 126 max 247 ms (wanted 7.7..40/s)
    CHECK ok 18-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 3259d339 rows 298 uniform 0 light none blue none
    WAIT ok 19-text vend = [vend NetStream.Play.Stop t=29.75 after video t=29.675 dropped=14 fps=12]
    CHECK ok 20-audio-watched: the audio watched: 25 readings over 25 s, all running, the stream the plugin's
    CHECK ok 21-number: vendtime = 29.675 (wanted 27.2..30.2)
    CHECK ok 22-number: venddropped = 14 (wanted 0..212)
    CHECK ok 23-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash b83d2678 rows 298 uniform 0 light 236-411 blue none
    CHECK ok 24-plugin: plugin-container 1465: alive (state S, cpu ticks 475 to 485)

### mojo / flash-video-vp6a — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/i004-vp6a.flv: connected at +1 s, load done at +7 s, 7 content frames at +7 s; the G
    WAIT ok 13-text vmeta = [vmeta codec=5 w=478 h=430 d=14]
    WAIT ok 14-text video = [video t=4.623 dropped=5 fps=15.458937198067632]
    CHECK ok 16-flash-drawn: drawn: region 40,114-440,412: colours 2699 hash 41da379d rows 298 uniform 0 light none blue none
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK FAIL 18-flash-rate: content 40,114-440,412: 10.0 s, flips 97 (9.7/s), changes 78 (7.8/s), reads 104, distinct 72, spacing median 75 p90 186 max 297 ms (wanted 9.8..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,114-440,412: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    WAIT ok 20-text vend = [vend NetStream.Play.Stop t=13.975 after video t=13.975 dropped=26 fps=14.071294559099437]
    CHECK ok 21-audio-watched: the audio watched: 15 readings over 15 s, all running, the stream the plugin's
    CHECK ok 22-number: vendtime = 13.975 (wanted 11.5..14.5)
    CHECK ok 23-number: venddropped = 26 (wanted 0..125)
    CHECK ok 24-flash-drawn: drawn: region 40,114-440,412: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    CHECK ok 25-plugin: plugin-container 5639: alive (state S, cpu ticks 598 to 608)

