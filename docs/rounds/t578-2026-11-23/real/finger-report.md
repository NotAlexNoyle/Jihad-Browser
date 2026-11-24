# Finger suite report — 2026-11-24T01:05:36

Shells: enyo, mochi, mojo. Scripts: 3. 1011 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-video-real-camtasia | **fail** | 8 ok, 2 failed | CHECK FAIL 21-audio: the movie's audio: closed, wanted running / CHECK FAIL 22-sound: sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0, the speaker amp on, the media volume 23; wanted heard; frames: kept/enyo-flash-video-real-camtasia-21-audio_.jpg, kept/enyo-flash-video-real-camtasia-22-sound_.jpg | cavekit-flash.md R8 |
| enyo | flash-video-real-getty | **fail** | 7 ok, 1 failed | CHECK FAIL 15-flash-rate: content 34,203-302,470: 5.0 s, flips 12 (2.4/s), changes 11 (2.2/s), reads 33, distinct 12, spacing median 104 p90 238 max 3251 ms (wanted 5..40/s); frames: kept/enyo-flash-video-real-getty-15-flash-rate_.jpg | cavekit-flash.md R8 |
| enyo | flash-video-real-jwplayer | **pass** | 9 ok, 0 failed | CHECK ok 22-plugin: plugin-container 30428: alive (state S, cpu ticks 411 to 426) | cavekit-flash.md R8 |
| mochi | flash-video-real-camtasia | **fail** | 7 ok, 3 failed | CHECK FAIL 19-wait-differs: sel:object object still shows the sample poster after the bound / CHECK FAIL 21-audio: the movie's audio: closed, wanted running / CHECK FAIL 22-sound: sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0, the speaker amp on, the media volume 23; wante; frames: kept/mochi-flash-video-real-camtasia-19-wait-differs_.jpg, kept/mochi-flash-video-real-camtasia-21-audio_.jpg, kept/mochi-flash-video-real-camtasia-22-sound_.jpg | cavekit-flash.md R8 |
| mochi | flash-video-real-getty | **pass** | 8 ok, 0 failed | CHECK ok 19-plugin: plugin-container 11734: alive (state S, cpu ticks 798 to 927) | cavekit-flash.md R8 |
| mochi | flash-video-real-jwplayer | **pass** | 9 ok, 0 failed | CHECK ok 22-plugin: plugin-container 15252: alive (state S, cpu ticks 426 to 441) | cavekit-flash.md R8 |
| mojo | flash-video-real-camtasia | **fail** | 8 ok, 2 failed | CHECK FAIL 21-audio: the movie's audio: closed, wanted running / CHECK FAIL 22-sound: sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0, the speaker amp on, the media volume 23; wanted heard; frames: kept/mojo-flash-video-real-camtasia-21-audio_.jpg, kept/mojo-flash-video-real-camtasia-22-sound_.jpg | cavekit-flash.md R8 |
| mojo | flash-video-real-getty | **fail** | 7 ok, 1 failed | CHECK FAIL 15-flash-rate: content 34,194-302,461: 5.0 s, flips 5 (1.0/s), changes 4 (0.8/s), reads 27, distinct 5, spacing median 189 p90 3783 max 3783 ms (wanted 5..40/s); frames: kept/mojo-flash-video-real-getty-15-flash-rate_.jpg | cavekit-flash.md R8 |
| mojo | flash-video-real-jwplayer | **pass** | 9 ok, 0 failed | CHECK ok 22-plugin: plugin-container 28740: alive (state S, cpu ticks 437 to 457) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (189670/705218072) jihad (start) running, process 363
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (189676/999476738) jihad-mochi (start) running, process 17594
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (189682/149676292) jihad-mojo (start) running, process 31109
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
DEVICE FAIL overall: 59% of /tmp used
novacom: unexpected EOF from server
```

## Every test's lines

### enyo / flash-video-real-camtasia — fail

    enyo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +3 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 13-launch: load done
    WAIT ok 14-rect sel:object object
    WAIT ok 15-content sel:object object
    WAIT ok 16-still sel:object object
    WAIT ok 19-differs sel:object object
    CHECK ok 20-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK FAIL 21-audio: the movie's audio: closed, wanted running
    CHECK FAIL 22-sound: sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0, the speaker amp on, the media volume 23; wanted heard
    CHECK ok 23-flash-drawn: drawn: region 201,248-756,597: colours 344 hash 55e1cdaa rows 349 uniform 86 light 280-468 blue none
    CHECK ok 24-plugin: plugin-container 21906: alive (state S, cpu ticks 279 to 287)

### enyo / flash-video-real-getty — fail

    enyo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +2 s, load done at +7 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-launch: load done
    WAIT ok 13-rect sel:embed
    WAIT ok 14-content sel:embed
    CHECK FAIL 15-flash-rate: content 34,203-302,470: 5.0 s, flips 12 (2.4/s), changes 11 (2.2/s), reads 33, distinct 12, spacing median 104 p90 238 max 3251 ms (wanted 5..40/s)
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-flash-drawn: drawn: region 32,203-302,471: colours 4096 hash 35ed9f34 rows 268 uniform 33 light 203-470 blue none
    CHECK ok 18-flash-rate: content 32,203-302,471: 5.0 s, flips 87 (17.4/s), changes 81 (16.2/s), reads 88, distinct 82, spacing median 53 p90 82 max 131 ms (wanted 5..40/s)
    CHECK ok 19-plugin: plugin-container 26578: alive (state R, cpu ticks 772 to 902)

### enyo / flash-video-real-jwplayer — pass

    enyo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +2 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-launch: load done
    WAIT ok 13-rect sel:embed
    WAIT ok 14-content sel:embed
    WAIT ok 15-still sel:embed
    WAIT ok 18-differs sel:embed
    CHECK ok 19-flash-rate: content 22,537-338,783: 2.0 s, flips 47 (23.5/s), changes 36 (18.0/s), reads 48, distinct 37, spacing median 44 p90 67 max 90 ms (wanted 5..40/s)
    WAIT ok 20-still sel:embed
    CHECK ok 21-flash-drawn: drawn: region 22,537-338,783: colours 2981 hash f6ded112 rows 246 uniform 0 light 537-782 blue none
    CHECK ok 22-plugin: plugin-container 30428: alive (state S, cpu ticks 411 to 426)

### mochi / flash-video-real-camtasia — fail

    mochi card on http://192.168.1.245:8077/jihad-card-events.html: connected at +3 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 13-launch: load done
    WAIT ok 14-rect sel:object object
    WAIT ok 15-content sel:object object
    WAIT ok 16-still sel:object object
    CHECK FAIL 19-wait-differs: sel:object object still shows the sample poster after the bound
    CHECK ok 20-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK FAIL 21-audio: the movie's audio: closed, wanted running
    CHECK FAIL 22-sound: sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0, the speaker amp on, the media volume 23; wanted heard
    CHECK ok 23-flash-drawn: drawn: region 201,244-756,593: colours 348 hash 681d138a rows 349 uniform 86 light 276-464 blue none
    CHECK ok 24-plugin: plugin-container 2114: alive (state S, cpu ticks 779 to 788)

### mochi / flash-video-real-getty — pass

    mochi card on http://192.168.1.245:8077/jihad-card-events.html: connected at +1 s, load done at +6 s, 7 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-launch: load done
    WAIT ok 13-rect sel:embed
    WAIT ok 14-content sel:embed
    CHECK ok 15-flash-rate: content 34,198-302,465: 5.0 s, flips 28 (5.6/s), changes 26 (5.2/s), reads 44, distinct 27, spacing median 63 p90 81 max 163 ms (wanted 5..40/s)
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-flash-drawn: drawn: region 34,198-302,465: colours 4096 hash 5c3517cb rows 267 uniform 33 light 198-464 blue 431-431
    CHECK ok 18-flash-rate: content 34,198-302,465: 5.0 s, flips 87 (17.4/s), changes 85 (17.0/s), reads 89, distinct 86, spacing median 52 p90 76 max 296 ms (wanted 5..40/s)
    CHECK ok 19-plugin: plugin-container 11734: alive (state S, cpu ticks 798 to 927)

### mochi / flash-video-real-jwplayer — pass

    mochi card on http://192.168.1.245:8077/jihad-card-events.html: connected at +1 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-launch: load done
    WAIT ok 13-rect sel:embed
    WAIT ok 14-content sel:embed
    WAIT ok 15-still sel:embed
    WAIT ok 18-differs sel:embed
    CHECK ok 19-flash-rate: content 22,533-338,779: 2.0 s, flips 42 (21.0/s), changes 42 (21.0/s), reads 43, distinct 43, spacing median 45 p90 58 max 72 ms (wanted 5..40/s)
    WAIT ok 20-still sel:embed
    CHECK ok 21-flash-drawn: drawn: region 22,533-338,779: colours 2984 hash 86fcde65 rows 246 uniform 0 light 533-778 blue none
    CHECK ok 22-plugin: plugin-container 15252: alive (state S, cpu ticks 426 to 441)

### mojo / flash-video-real-camtasia — fail

    mojo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +1 s, load done at +7 s, 2 content frames at +37 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 13-launch: load done
    WAIT ok 14-rect sel:object object
    WAIT ok 15-content sel:object object
    WAIT ok 16-still sel:object object
    WAIT ok 19-differs sel:object object
    CHECK ok 20-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK FAIL 21-audio: the movie's audio: closed, wanted running
    CHECK FAIL 22-sound: sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0, the speaker amp on, the media volume 23; wanted heard
    CHECK ok 23-flash-drawn: drawn: region 201,239-756,588: colours 344 hash 6b67ab9d rows 349 uniform 86 light 271-459 blue none
    CHECK ok 24-plugin: plugin-container 19700: alive (state S, cpu ticks 316 to 325)

### mojo / flash-video-real-getty — fail

    mojo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +1 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-launch: load done
    WAIT ok 13-rect sel:embed
    WAIT ok 14-content sel:embed
    CHECK FAIL 15-flash-rate: content 34,194-302,461: 5.0 s, flips 5 (1.0/s), changes 4 (0.8/s), reads 27, distinct 5, spacing median 189 p90 3783 max 3783 ms (wanted 5..40/s)
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-flash-drawn: drawn: region 34,193-302,460: colours 4096 hash 879e4359 rows 267 uniform 33 light 193-459 blue 426-426
    CHECK ok 18-flash-rate: content 34,193-302,460: 5.0 s, flips 74 (14.8/s), changes 72 (14.4/s), reads 77, distinct 73, spacing median 57 p90 80 max 451 ms (wanted 5..40/s)
    CHECK ok 19-plugin: plugin-container 24468: alive (state R, cpu ticks 916 to 1034)

### mojo / flash-video-real-jwplayer — pass

    mojo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +1 s, load done at +6 s, 6 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-launch: load done
    WAIT ok 13-rect sel:embed
    WAIT ok 14-content sel:embed
    WAIT ok 15-still sel:embed
    WAIT ok 18-differs sel:embed
    CHECK ok 19-flash-rate: content 22,524-335,769: 2.0 s, flips 30 (15.0/s), changes 29 (14.5/s), reads 31, distinct 30, spacing median 55 p90 98 max 187 ms (wanted 5..40/s)
    WAIT ok 20-still sel:embed
    CHECK ok 21-flash-drawn: drawn: region 22,524-335,769: colours 2941 hash de76e154 rows 245 uniform 0 light 524-768 blue none
    CHECK ok 22-plugin: plugin-container 28740: alive (state S, cpu ticks 437 to 457)

