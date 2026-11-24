# Finger suite report — 2026-11-23T22:16:53

Shells: enyo, mochi, mojo. Scripts: 2. 650 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-video-controls | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 6210: alive (state S, cpu ticks 2471 to 2481) | cavekit-flash.md R8 |
| enyo | flash-video-vp6a | **pass** | 12 ok, 0 failed | CHECK ok 25-plugin: plugin-container 11230: alive (state S, cpu ticks 576 to 587) | cavekit-flash.md R8 |
| mochi | flash-video-controls | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 14824: alive (state S, cpu ticks 2378 to 2389) | cavekit-flash.md R8 |
| mochi | flash-video-vp6a | **pass** | 12 ok, 0 failed | CHECK ok 25-plugin: plugin-container 20217: alive (state S, cpu ticks 610 to 620) | cavekit-flash.md R8 |
| mojo | flash-video-controls | **fail** | 19 ok, 1 failed | CHECK FAIL 38-number: vendtime = [80.744] (wanted 84.3..87.3); frames: kept/mojo-flash-video-controls-38-number_.jpg | cavekit-flash.md R8 |
| mojo | flash-video-vp6a | **pass** | 12 ok, 0 failed | CHECK ok 25-plugin: plugin-container 29611: alive (state S, cpu ticks 574 to 584) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (179189/769197287) jihad (start) running, process 13410
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (179194/525322175) jihad-mochi (start) running, process 22484
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (179199/329365582) jihad-mojo (start) running, process 31916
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +2 s, load done at +8 s, 8 content f
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=2.403 dropped=12 fps=25.764895330112722]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 2795 rms 685 frames 45056 hz 157 env 1400,2065,2795,2398,2769,1698, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=10.031]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=10.031]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 3734 rms 794 frames 45056 hz 315 env 2089,2283,2166,3263,3734,3552, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=21.133]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=42.762 dropped=41 fps=25.19685039370079]
    CHECK ok 34-number: vseekms = 590 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 40.803 (wanted 37..46)
    CHECK ok 36-number: vtime = 45.818 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.125 dropped=88 fps=23.84737678855326 1290 ms before]
    CHECK ok 38-number: vendtime = 86.125 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 6210: alive (state S, cpu ticks 2471 to 2481)

### enyo / flash-video-vp6a — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/i004-vp6a.flv: connected at +2 s, load done at +8 s, 5 content frames at +8 s; t
    WAIT ok 13-text vmeta = [vmeta codec=5 w=478 h=430 d=14]
    WAIT ok 14-text video = [video t=3.056 dropped=13 fps=16.111707841031148]
    CHECK ok 16-flash-drawn: drawn: region 40,123-440,421: colours 2651 hash 92809c3e rows 298 uniform 0 light none blue none
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-flash-rate: content 40,123-440,421: 10.0 s, flips 135 (13.5/s), changes 126 (12.6/s), reads 139, distinct 123, spacing median 60 p90 141 max 332 ms (wanted 9.8..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,123-440,421: colours 1644 hash dfd24d6c rows 298 uniform 0 light none blue none
    WAIT ok 20-text vend = [vend NetStream.Play.Stop t=13.975 after video t=13.975 dropped=30 fps=14.005602240896359 130 ms before]
    CHECK ok 21-audio-watched: the audio watched: 11 readings over 10 s, all running, the stream the plugin's
    CHECK ok 22-number: vendtime = 13.975 (wanted 11.5..14.5)
    CHECK ok 23-number: venddropped = 30 (wanted 0..125)
    CHECK ok 24-flash-drawn: drawn: region 40,123-440,421: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    CHECK ok 25-plugin: plugin-container 11230: alive (state S, cpu ticks 576 to 587)

### mochi / flash-video-controls — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +2 s, load done at +8 s, 6 content 
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=2.69 dropped=3 fps=26.041666666666668]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 1400 rms 285 frames 45056 hz 163 env 591,870,1292,1176,1132,1400, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=9.377]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=9.377]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 2283 rms 591 frames 45056 hz 456 env 2060,2020,1956,2089,2283,2087, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=20.297]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=43.676 dropped=21 fps=23.474178403755868]
    CHECK ok 34-number: vseekms = 504 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 40.437 (wanted 37..46)
    CHECK ok 36-number: vtime = 46.837 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.491 dropped=82 fps=24.76780185758514 1118 ms before]
    CHECK ok 38-number: vendtime = 86.491 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 14824: alive (state S, cpu ticks 2378 to 2389)

### mochi / flash-video-vp6a — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/i004-vp6a.flv: connected at +1 s, load done at +7 s, 9 content frames at +7 s; 
    WAIT ok 13-text vmeta = [vmeta codec=5 w=478 h=430 d=14]
    WAIT ok 14-text video = [video t=3.343 dropped=2 fps=15.717092337917485]
    CHECK ok 16-flash-drawn: drawn: region 40,119-440,417: colours 2574 hash bc21db2d rows 298 uniform 0 light none blue none
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-flash-rate: content 40,119-440,417: 10.0 s, flips 131 (13.1/s), changes 119 (11.9/s), reads 136, distinct 114, spacing median 62 p90 139 max 286 ms (wanted 9.8..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,119-440,417: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    WAIT ok 20-text vend = [vend NetStream.Play.Stop t=13.975 after video t=13.975 dropped=15 fps=15.732546705998033 108 ms before]
    CHECK ok 21-audio-watched: the audio watched: 13 readings over 12 s, all running, the stream the plugin's
    CHECK ok 22-number: vendtime = 13.975 (wanted 11.5..14.5)
    CHECK ok 23-number: venddropped = 15 (wanted 0..125)
    CHECK ok 24-flash-drawn: drawn: region 40,119-440,417: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    CHECK ok 25-plugin: plugin-container 20217: alive (state S, cpu ticks 610 to 620)

### mojo / flash-video-controls — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +1 s, load done at +7 s, 10 content 
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=1.854 dropped=4 fps=27.538726333907057]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 2795 rms 544 frames 45056 hz 178 env 1292,1132,1445,2083,2795,1749, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=9.926]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=9.926]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 4231 rms 938 frames 45056 hz 258 env 1792,2283,3263,3734,4231,3349, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=21.315]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=43.389 dropped=33 fps=25.559105431309906]
    CHECK ok 34-number: vseekms = 390 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 40.515 (wanted 37..46)
    CHECK ok 36-number: vtime = 46.654 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=80.744 dropped=97 fps=13.464991023339318 8458 ms before]
    CHECK FAIL 38-number: vendtime = [80.744] (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 23858: alive (state S, cpu ticks 2282 to 2294)

### mojo / flash-video-vp6a — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/i004-vp6a.flv: connected at +1 s, load done at +7 s, 10 content frames at +7 s; 
    WAIT ok 13-text vmeta = [vmeta codec=5 w=478 h=430 d=14]
    WAIT ok 14-text video = [video t=2.69 dropped=3 fps=18.181818181818183]
    CHECK ok 16-flash-drawn: drawn: region 40,114-440,412: colours 2588 hash 98495157 rows 298 uniform 0 light none blue none
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-flash-rate: content 40,114-440,412: 10.0 s, flips 137 (13.7/s), changes 133 (13.3/s), reads 142, distinct 128, spacing median 60 p90 143 max 223 ms (wanted 9.8..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,114-440,412: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    WAIT ok 20-text vend = [vend NetStream.Play.Stop t=13.975 after video t=13.635 dropped=14 fps=15.36983669548511 1376 ms before]
    CHECK ok 21-audio-watched: the audio watched: 12 readings over 11 s, all running, the stream the plugin's
    CHECK ok 22-number: vendtime = 13.635 (wanted 11.5..14.5)
    CHECK ok 23-number: venddropped = 14 (wanted 0..125)
    CHECK ok 24-flash-drawn: drawn: region 40,114-440,412: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    CHECK ok 25-plugin: plugin-container 29611: alive (state S, cpu ticks 574 to 584)

