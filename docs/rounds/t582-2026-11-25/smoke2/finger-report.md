# Finger suite report — 2026-11-25T20:21:01

Shells: mochi. Scripts: 9. 867 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | flash-title-crimson-room | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-app-chart | **pass** | 5 ok, 0 failed | WAIT ok 18-text last = [click 4 May series 0]; frames: kept/mochi-flash-app-chart-chart_.jpg | cavekit-flash.md R7 |
| mochi | flash-app-clock | **pass** | 5 ok, 0 failed | CHECK ok 16-region-changed: region 0,79-300,377: colours 1428 hash 16480874 rows 298 uniform 38 light 211-212 blue 97-360 against the sample's hash 54359f03 | cavekit-flash.md R7 |
| mochi | flash-input-tap | **pass** | 12 ok, 0 failed | CHECK ok 23-number: n-up = 1 (wanted 1..1) | cavekit-flash.md R5 |
| mochi | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2057 frames 45056 hz 440 env 2951,2956,2939,2950,2955,2937, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mochi | flash-video-cartoon-badger-2 | **pass** | 9 ok, 0 failed | CHECK ok 21-plugin: plugin-container 2702: alive (state R, cpu ticks 2828 to 3064) | cavekit-flash.md R8 |
| mochi | flash-video-h264-240 | **fail** | 13 ok, 1 failed | CHECK FAIL 26-audio-watched: the audio watched: 25 readings over 27 s, not running: stopped at +0 s; frames: kept/mochi-flash-video-h264-240-26-audio-watched_.jpg | cavekit-flash.md R8 |
| mochi | flash-video-vp6a | **pass** | 12 ok, 0 failed | CHECK ok 28-plugin: plugin-container 10625: alive (state S, cpu ticks 555 to 566) | cavekit-flash.md R8 |
| mochi | flash-wmode | **pass** | 19 ok, 0 failed | CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3) | cavekit-flash.md R4 |

## The device at the end

```
DEVICE ok job-enyo: (119503/179827520) jihad (start) running, process 12657
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (119509/577564112) jihad-mochi (start) running, process 17420
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (119513/573328704) jihad-mojo (start) running, process 11722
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
DEVICE ok overall: 3% of /tmp used
```

## Every test's lines

### mochi / flash-title-crimson-room — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 6.4/s; the bar 5.4 (nine tenths of the lower of 24 authored and the stock's 6.0)
    CHECK ok spacing: shown frames' p90 65 ms (at most 83, twice the authored period, or within a tenth of the stock's 72)
    CHECK ok baseline: content 6.4/s against the stored middle of 3 minutes, 6.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 65 ms against the stored middle 65 (over 150 fails: twice it, or the highest stored)
    CHECK ok drawn: 163 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-app-chart — pass

    mochi card on http://192.168.1.245:8097/title/yui-charts: connected at +1 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_G
    WAIT ok 12-rect m
    WAIT ok 13-text last = [ready]
    CHECK ok 14-flash-drawn: drawn: region 0,79-500,452: colours 107 hash 88958c2d rows 373 uniform 27 light 79-451 blue 136-423
    WAIT ok 16-text last = [click 2 Mar series 0]
    WAIT ok 18-text last = [click 4 May series 0]

### mochi / flash-app-clock — pass

    mochi card on http://192.168.1.245:8097/title/flash-clock: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 10-rect m
    CHECK ok 11-flash-drawn: drawn: region 0,79-300,377: colours 1431 hash 27b97759 rows 298 uniform 38 light 211-212 blue 97-360
    WAIT ok 13-differs m
    WAIT ok 15-differs m
    CHECK ok 16-region-changed: region 0,79-300,377: colours 1428 hash 16480874 rows 298 uniform 38 light 211-212 blue 97-360 against the sample's hash 54359f03

### mochi / flash-input-tap — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (
    WAIT ok 8-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 10-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK ok 11-number: n-down = 1 (wanted 1..1)
    CHECK ok 12-number: n-up = 1 (wanted 1..1)
    CHECK ok 15-flash-at: the movie reported down 101,60 for stage 100,60 (within 3)
    CHECK ok 16-number: n-down = 2 (wanted 2..2)
    CHECK ok 17-number: n-up = 2 (wanted 2..2)
    WAIT ok 18-launch: load done
    WAIT ok 19-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 21-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK ok 22-number: n-down = 1 (wanted 1..1)
    CHECK ok 23-number: n-up = 1 (wanted 1..1)

### mochi / flash-sound — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 18 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31144 rms 21985 frames 45056 hz 440 env 31134,31144,31139,31134,31135,31126, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2057 frames 45056 hz 440 env 2951,2956,2939,2950,2955,2937, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mochi / flash-video-cartoon-badger-2 — pass

    mochi card on http://192.168.1.245:8097/title/badger-2: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 13-rect m
    WAIT ok 14-content m
    CHECK ok 15-flash-rate: content 0,79-550,477: 6.0 s, flips 116 (19.3/s), changes 116 (19.3/s), reads 117, distinct 117, spacing median 45 p90 80 max 198 ms (wanted 13..40/s)
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-sound: sound at the output sink: peak 32768 rms 13686 frames 45056 hz 73 env 32768,32768,32768,32768,32768,21478, the speaker amp on, the media volume 23
    CHECK ok 18-quiet: no line zzzz-nothing for 10 s
    CHECK ok 19-flash-rate: content 0,79-550,477: 6.0 s, flips 115 (19.2/s), changes 115 (19.2/s), reads 116, distinct 116, spacing median 47 p90 84 max 122 ms (wanted 13..40/s)
    CHECK ok 20-flash-drawn: drawn: region 0,79-550,477: colours 4096 hash a5d78e4e rows 398 uniform 0 light none blue none
    CHECK ok 21-plugin: plugin-container 2702: alive (state R, cpu ticks 2828 to 3064)

### mochi / flash-video-h264-240 — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-240.flv: connected at +1 s, load done at +8 s, 9 content frames at +8 
    WAIT ok 16-text vmeta = [vmeta codec=7 w=426 h=240 d=20.025]
    WAIT ok 17-text video = [video t=0 dropped=0 fps=0]
    CHECK ok 19-flash-rate: content 40,119-440,417: 6.0 s, flips 154 (25.7/s), changes 106 (17.7/s), reads 157, distinct 106, spacing median 25 p90 75 max 263 ms (wanted 11.8..40/s)
    CHECK ok 20-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 21-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 67af66e2 rows 298 uniform 0 light none blue none
    CHECK ok 22-audio: the movie's audio: open running audible
    CHECK ok 23-sound: sound at the output sink: peak 3902 rms 2750 frames 45056 hz 440 env 3895,3902,3894,3898,3897,3892, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 24-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash ac9b9fb6 rows 298 uniform 0 light none blue none
    WAIT ok 25-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=6 fps=21.306818181818183 362 ms before]
    CHECK FAIL 26-audio-watched: the audio watched: 25 readings over 27 s, not running: stopped at +0 s
    CHECK ok 27-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 28-number: venddropped = 6 (wanted 0..288)
    CHECK ok 29-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 3bd6cd8a rows 298 uniform 0 light none blue none
    CHECK ok 30-plugin: plugin-container 6345: alive (state S, cpu ticks 1625 to 1636)

### mochi / flash-video-vp6a — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/i004-vp6a.flv: connected at +1 s, load done at +8 s, 3 content frames at +8 s; 
    WAIT ok 16-text vmeta = [vmeta codec=5 w=478 h=430 d=14]
    WAIT ok 17-text video = [video t=4.545 dropped=12 fps=14.78743068391867]
    CHECK ok 19-flash-rate: content 40,119-440,417: 5.0 s, flips 76 (15.2/s), changes 73 (14.6/s), reads 78, distinct 73, spacing median 55 p90 126 max 212 ms (wanted 9.8..40/s)
    CHECK ok 20-flash-drawn: drawn: region 40,119-440,417: colours 1556 hash d87a5fe6 rows 298 uniform 0 light none blue none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 22-flash-drawn: drawn: region 40,119-440,417: colours 1644 hash dfd24d6c rows 298 uniform 0 light none blue none
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=13.975 after video t=13.975 dropped=38 fps=13.863216266173753 154 ms before]
    CHECK ok 24-audio-watched: the audio watched: 9 readings over 8 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 13.975 (wanted 11.5..14.5)
    CHECK ok 26-number: venddropped = 38 (wanted 0..125)
    CHECK ok 27-flash-drawn: drawn: region 40,119-440,417: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 10625: alive (state S, cpu ticks 555 to 566)

### mochi / flash-wmode — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm1&bg=00ff00&wmode=window: connected at +1 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thre
    WAIT ok 8-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 9-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 11-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 12-launch: load done
    WAIT ok 13-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 14-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 16-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 17-launch: load done
    WAIT ok 18-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 19-flash-behind: the colour 00ff00 in 188 of 192 cells (wanted yes)
    CHECK ok 21-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 22-launch: load done
    WAIT ok 23-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 24-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 26-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    WAIT ok 27-launch: load done
    WAIT ok 28-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 29-flash-behind: the colour 00ff00 in 0 of 192 cells (wanted no)
    CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)

