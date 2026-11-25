# Finger suite report — 2026-11-25T03:29:52

Shells: enyo. Scripts: 8. 710 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-title-crimson-room | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-app-chart | **pass** | 5 ok, 0 failed | WAIT ok 18-text last = [click 4 May series 0]; frames: kept/enyo-flash-app-chart-chart_.jpg | cavekit-flash.md R7 |
| enyo | flash-app-clock | **pass** | 5 ok, 0 failed | CHECK ok 16-region-changed: region 0,83-300,381: colours 1349 hash d28ed9e5 rows 298 uniform 25 light 215-216 blue 101-364 against the sample's hash 91ed91a4 | cavekit-flash.md R7 |
| enyo | flash-input-tap | **pass** | 12 ok, 0 failed | CHECK ok 23-number: n-up = 1 (wanted 1..1) | cavekit-flash.md R5 |
| enyo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2948,2938,2951,2956,2939,2932, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| enyo | flash-video-h264-240 | **pass** | 14 ok, 0 failed | CHECK ok 30-plugin: plugin-container 13565: alive (state S, cpu ticks 1470 to 1481) | cavekit-flash.md R8 |
| enyo | flash-video-vp6a | **pass** | 12 ok, 0 failed | CHECK ok 28-plugin: plugin-container 17225: alive (state S, cpu ticks 576 to 586) | cavekit-flash.md R8 |
| enyo | flash-wmode | **pass** | 19 ok, 0 failed | CHECK ok 31-flash-at: the movie reported down 201,150 for stage 200,150 (within 3) | cavekit-flash.md R4 |

## The device at the end

```
DEVICE ok job-enyo: (58679/147750266) jihad (start) running, process 23623
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (58683/886359154) jihad-mochi (start) running, process 32231
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (58688/537540041) jihad-mojo (start) running, process 7413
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
DEVICE ok overall: 2% of /tmp used
```

## Every test's lines

### enyo / flash-title-crimson-room — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 6.4/s; the bar 5.4 (nine tenths of the lower of 24 authored and the stock's 6.0)
    CHECK ok spacing: shown frames' p90 58 ms (at most 83, twice the authored period, or within a tenth of the stock's 72)
    CHECK ok baseline: content 6.4/s against this shell's stored 6.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 58 ms against this shell's stored 67 (more than twice it fails)
    CHECK ok drawn: 152 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-app-chart — pass

    enyo card on http://192.168.1.245:8097/title/yui-charts: connected at +2 s, load done at +9 s, 5 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 12-rect m
    WAIT ok 13-text last = [ready]
    CHECK ok 14-flash-drawn: drawn: region 0,83-500,456: colours 107 hash 88958c2d rows 373 uniform 27 light 83-455 blue 140-427
    WAIT ok 16-text last = [click 2 Mar series 0]
    WAIT ok 18-text last = [click 4 May series 0]

### enyo / flash-app-clock — pass

    enyo card on http://192.168.1.245:8097/title/flash-clock: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_G
    WAIT ok 10-rect m
    CHECK ok 11-flash-drawn: drawn: region 0,83-300,381: colours 1352 hash cd98082f rows 298 uniform 25 light 215-216 blue 101-364
    WAIT ok 13-differs m
    WAIT ok 15-differs m
    CHECK ok 16-region-changed: region 0,83-300,381: colours 1349 hash d28ed9e5 rows 298 uniform 25 light 215-216 blue 101-364 against the sample's hash 91ed91a4

### enyo / flash-input-tap — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (t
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

### enyo / flash-sound — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +8 s, 22 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 11-audio: the movie's audio: open running audible
    CHECK ok 12-sound: sound at the output sink: peak 31139 rms 21983 frames 45056 hz 440 env 31133,31134,31135,31139,31131,31134, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 13-launch: load done
    CHECK ok 14-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 15-launch: load done
    WAIT ok 16-text status = [playing]
    CHECK ok 17-sound: sound at the output sink: peak 2956 rms 2058 frames 45056 hz 440 env 2948,2938,2951,2956,2939,2932, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### enyo / flash-video-h264-240 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-240.flv: connected at +2 s, load done at +8 s, 10 content frames at +8 
    WAIT ok 16-text vmeta = [vmeta codec=7 w=426 h=240 d=20.025]
    WAIT ok 17-text video = [video t=3.526 dropped=8 fps=57.034220532319395]
    CHECK ok 19-flash-rate: content 40,123-440,421: 6.0 s, flips 123 (20.5/s), changes 95 (15.8/s), reads 126, distinct 94, spacing median 28 p90 95 max 220 ms (wanted 11.8..40/s)
    CHECK ok 20-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 21-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash d44f1d1e rows 298 uniform 0 light none blue 250-269
    CHECK ok 22-audio: the movie's audio: open running audible
    CHECK ok 23-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3894,3896,3896,3897,3894,3892, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 24-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 0de046eb rows 298 uniform 0 light none blue 127-146
    WAIT ok 25-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=74 fps=47.16981132075472 804 ms before]
    CHECK ok 26-audio-watched: the audio watched: 14 readings over 14 s, all running, the stream the plugin's
    CHECK ok 27-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 28-number: venddropped = 74 (wanted 0..288)
    CHECK ok 29-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash dbb3113b rows 298 uniform 0 light none blue none
    CHECK ok 30-plugin: plugin-container 13565: alive (state S, cpu ticks 1470 to 1481)

### enyo / flash-video-vp6a — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/i004-vp6a.flv: connected at +2 s, load done at +8 s, 7 content frames at +8 s; t
    WAIT ok 16-text vmeta = [vmeta codec=5 w=478 h=430 d=14]
    WAIT ok 17-text video = [video t=3.056 dropped=11 fps=17.877094972067038]
    CHECK ok 19-flash-rate: content 40,123-440,421: 5.0 s, flips 78 (15.6/s), changes 76 (15.2/s), reads 79, distinct 77, spacing median 61 p90 113 max 156 ms (wanted 9.8..40/s)
    CHECK ok 20-flash-drawn: drawn: region 40,123-440,421: colours 1860 hash 1a9a9401 rows 298 uniform 0 light none blue none
    CHECK ok 21-audio: the movie's audio: open running audible
    CHECK ok 22-flash-drawn: drawn: region 40,123-440,421: colours 1575 hash b0a82e7e rows 298 uniform 0 light none blue none
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=13.975 after video t=13.923 dropped=19 fps=14.955134596211366 824 ms before]
    CHECK ok 24-audio-watched: the audio watched: 10 readings over 9 s, all running, the stream the plugin's
    CHECK ok 25-number: vendtime = 13.923 (wanted 11.5..14.5)
    CHECK ok 26-number: venddropped = 19 (wanted 0..125)
    CHECK ok 27-flash-drawn: drawn: region 40,123-440,421: colours 1605 hash df749eb5 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 17225: alive (state S, cpu ticks 576 to 586)

### enyo / flash-wmode — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm1&bg=00ff00&wmode=window: connected at +2 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main threa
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

