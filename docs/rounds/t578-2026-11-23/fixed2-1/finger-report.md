# Finger suite report — 2026-11-23T22:06:16

Shells: enyo, mochi, mojo. Scripts: 2. 636 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-video-controls | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 9932: alive (state S, cpu ticks 2365 to 2376) | cavekit-flash.md R8 |
| enyo | flash-video-vp6a | **pass** | 12 ok, 0 failed | CHECK ok 25-plugin: plugin-container 15453: alive (state S, cpu ticks 586 to 597) | cavekit-flash.md R8 |
| mochi | flash-video-controls | **pass** | 20 ok, 0 failed | CHECK ok 39-plugin: plugin-container 18829: alive (state S, cpu ticks 2326 to 2336) | cavekit-flash.md R8 |
| mochi | flash-video-vp6a | **pass** | 12 ok, 0 failed | CHECK ok 25-plugin: plugin-container 23999: alive (state S, cpu ticks 584 to 595) | cavekit-flash.md R8 |
| mojo | flash-video-controls | **fail** | 19 ok, 1 failed | CHECK FAIL 38-number: vendtime = [80.169] (wanted 84.3..87.3); frames: kept/mojo-flash-video-controls-38-number_.jpg | cavekit-flash.md R8 |
| mojo | flash-video-vp6a | **pass** | 12 ok, 0 failed | CHECK ok 25-plugin: plugin-container 547: alive (state S, cpu ticks 591 to 601) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (178539/110685859) jihad (start) running, process 17534
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (178543/83893562) jihad-mochi (start) running, process 26263
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (178547/342683339) jihad-mojo (start) running, process 2972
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +2 s, load done at +9 s, 7 content f
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=1.018 dropped=3 fps=0]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 2065 rms 370 frames 45056 hz 158 env 870,844,1292,1132,2065,1248, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=9.377]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=9.377]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 3928 rms 972 frames 45056 hz 479 env 3465,3928,3626,3096,2754,1620, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=18.546]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=42.945 dropped=39 fps=24.922118380062305]
    CHECK ok 34-number: vseekms = 542 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 40.698 (wanted 37..46)
    CHECK ok 36-number: vtime = 45.897 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.674 dropped=77 fps=24.883359253499222 736 ms before]
    CHECK ok 38-number: vendtime = 86.674 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 9932: alive (state S, cpu ticks 2365 to 2376)

### enyo / flash-video-vp6a — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/i004-vp6a.flv: connected at +1 s, load done at +7 s, 8 content frames at +7 s; t
    WAIT ok 13-text vmeta = [vmeta codec=5 w=478 h=430 d=14]
    WAIT ok 14-text video = [video t=2.768 dropped=7 fps=17.91713325867861]
    CHECK ok 16-flash-drawn: drawn: region 40,123-440,421: colours 2553 hash 4bae8f70 rows 298 uniform 0 light none blue none
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-flash-rate: content 40,123-440,421: 10.0 s, flips 146 (14.6/s), changes 138 (13.8/s), reads 147, distinct 138, spacing median 62 p90 129 max 184 ms (wanted 9.8..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,123-440,421: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    WAIT ok 20-text vend = [vend NetStream.Play.Stop t=13.975 after video t=13.975 dropped=18 fps=15.488867376573088 810 ms before]
    CHECK ok 21-audio-watched: the audio watched: 12 readings over 11 s, all running, the stream the plugin's
    CHECK ok 22-number: vendtime = 13.975 (wanted 11.5..14.5)
    CHECK ok 23-number: venddropped = 18 (wanted 0..125)
    CHECK ok 24-flash-drawn: drawn: region 40,123-440,421: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    CHECK ok 25-plugin: plugin-container 15453: alive (state S, cpu ticks 586 to 597)

### mochi / flash-video-controls — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +1 s, load done at +7 s, 5 content 
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=1.384 dropped=6 fps=30.303030303030305]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 1400 rms 315 frames 45056 hz 161 env 714,870,1292,1085,1400,1186, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=8.724]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.0 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=8.724]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 3928 rms 1046 frames 45056 hz 506 env 3539,3465,3928,3459,3626,2686, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=17.972]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=42.37 dropped=28 fps=23.84737678855326]
    CHECK ok 34-number: vseekms = 48 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 40.333 (wanted 37..46)
    CHECK ok 36-number: vtime = 45.453 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.778 dropped=84 fps=24.65331278890601 718 ms before]
    CHECK ok 38-number: vendtime = 86.778 (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 18829: alive (state S, cpu ticks 2326 to 2336)

### mochi / flash-video-vp6a — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/i004-vp6a.flv: connected at +3 s, load done at +9 s, 9 content frames at +9 s; 
    WAIT ok 13-text vmeta = [vmeta codec=5 w=478 h=430 d=14]
    WAIT ok 14-text video = [video t=2.768 dropped=5 fps=17.142857142857142]
    CHECK ok 16-flash-drawn: drawn: region 40,119-440,417: colours 2537 hash ce8a3355 rows 298 uniform 0 light none blue none
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-flash-rate: content 40,119-440,417: 10.0 s, flips 132 (13.2/s), changes 117 (11.7/s), reads 138, distinct 114, spacing median 62 p90 133 max 584 ms (wanted 9.8..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,119-440,417: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    WAIT ok 20-text vend = [vend NetStream.Play.Stop t=13.975 after video t=13.975 dropped=24 fps=14.851485148514852 594 ms before]
    CHECK ok 21-audio-watched: the audio watched: 12 readings over 12 s, all running, the stream the plugin's
    CHECK ok 22-number: vendtime = 13.975 (wanted 11.5..14.5)
    CHECK ok 23-number: venddropped = 24 (wanted 0..125)
    CHECK ok 24-flash-drawn: drawn: region 40,119-440,417: colours 1644 hash dfd24d6c rows 298 uniform 0 light none blue none
    CHECK ok 25-plugin: plugin-container 23999: alive (state S, cpu ticks 584 to 595)

### mojo / flash-video-controls — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +1 s, load done at +7 s, 7 content f
    WAIT ok 15-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 16-text video = [video t=2.951 dropped=6 fps=25.396825396825395]
    WAIT ok 17-content m
    CHECK ok 18-sound: sound at the output sink: peak 2795 rms 736 frames 45056 hz 177 env 2342,2795,2406,2769,2122,2223, the speaker amp on, the media volume 23
    WAIT ok 20-text vctl = [vctl pause t=10.109]
    WAIT ok 21-still m
    CHECK ok 23-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-region-near: the picture against the sample paused: difference 0.1 (2 or less)
    WAIT ok 26-text vctl = [vctl resume t=10.109]
    WAIT ok 27-differs m
    CHECK ok 28-sound: sound at the output sink: peak 2283 rms 597 frames 45056 hz 438 env 2060,2020,2089,1792,2283,1953, the speaker amp on, the media volume 23
    WAIT ok 31-text vctl = [vctl seek 40 t=19.853]
    WAIT ok 32-differs m
    WAIT ok 33-text video = [video t=43.128 dropped=32 fps=25.518341307814993]
    CHECK ok 34-number: vseekms = 946 (wanted 0..2000)
    CHECK ok 35-number: vseekt = 40.986 (wanted 37..46)
    CHECK ok 36-number: vtime = 46.001 (wanted 38..58)
    WAIT ok 37-text vend = [vend NetStream.Play.Stop t=86.833 after video t=80.169 dropped=58 fps=25.236593059936908 9130 ms before]
    CHECK FAIL 38-number: vendtime = [80.169] (wanted 84.3..87.3)
    CHECK ok 39-plugin: plugin-container 27710: alive (state S, cpu ticks 2205 to 2216)

### mojo / flash-video-vp6a — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/i004-vp6a.flv: connected at +1 s, load done at +8 s, 6 content frames at +8 s; t
    WAIT ok 13-text vmeta = [vmeta codec=5 w=478 h=430 d=14]
    WAIT ok 14-text video = [video t=2.586 dropped=3 fps=19.047619047619047]
    CHECK ok 16-flash-drawn: drawn: region 40,114-440,412: colours 2563 hash d32afa64 rows 298 uniform 0 light none blue none
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-flash-rate: content 40,114-440,412: 10.0 s, flips 139 (13.9/s), changes 136 (13.6/s), reads 143, distinct 133, spacing median 61 p90 129 max 382 ms (wanted 9.8..40/s)
    CHECK ok 19-flash-drawn: drawn: region 40,114-440,412: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    WAIT ok 20-text vend = [vend NetStream.Play.Stop t=13.975 after video t=13.923 dropped=16 fps=15.209125475285171 856 ms before]
    CHECK ok 21-audio-watched: the audio watched: 12 readings over 11 s, all running, the stream the plugin's
    CHECK ok 22-number: vendtime = 13.923 (wanted 11.5..14.5)
    CHECK ok 23-number: venddropped = 16 (wanted 0..125)
    CHECK ok 24-flash-drawn: drawn: region 40,114-440,412: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    CHECK ok 25-plugin: plugin-container 547: alive (state S, cpu ticks 591 to 601)

