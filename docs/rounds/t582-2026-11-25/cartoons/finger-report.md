# Finger suite report — 2026-11-25T20:00:36

Shells: enyo, mochi, mojo. Scripts: 4. 1168 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-video-bbb-512kb | **pass** | 9 ok, 0 failed | CHECK ok 21-plugin: plugin-container 30249: alive (state R, cpu ticks 3528 to 3781) | cavekit-flash.md R8 |
| enyo | flash-video-cartoon-badger-2 | **pass** | 9 ok, 0 failed | CHECK ok 20-plugin: plugin-container 1595: alive (state R, cpu ticks 2679 to 2899) | cavekit-flash.md R8 |
| enyo | flash-video-cartoon-end-of-the-world | **pass** | 12 ok, 0 failed | CHECK ok 25-plugin: plugin-container 5167: alive (state S, cpu ticks 1066 to 1138) | cavekit-flash.md R8 |
| enyo | flash-video-cartoon-salad-fingers | **pass** | 12 ok, 0 failed | CHECK ok 25-plugin: plugin-container 9593: alive (state S, cpu ticks 689 to 742) | cavekit-flash.md R8 |
| mochi | flash-video-bbb-512kb | **pass** | 9 ok, 0 failed | CHECK ok 21-plugin: plugin-container 14258: alive (state S, cpu ticks 3516 to 3681) | cavekit-flash.md R8 |
| mochi | flash-video-cartoon-badger-2 | **pass** | 9 ok, 0 failed | CHECK ok 20-plugin: plugin-container 17926: alive (state R, cpu ticks 2696 to 2924) | cavekit-flash.md R8 |
| mochi | flash-video-cartoon-end-of-the-world | **pass** | 12 ok, 0 failed | CHECK ok 25-plugin: plugin-container 21492: alive (state S, cpu ticks 984 to 1088) | cavekit-flash.md R8 |
| mochi | flash-video-cartoon-salad-fingers | **pass** | 12 ok, 0 failed | CHECK ok 25-plugin: plugin-container 25541: alive (state S, cpu ticks 698 to 763) | cavekit-flash.md R8 |
| mojo | flash-video-bbb-512kb | **pass** | 9 ok, 0 failed | CHECK ok 21-plugin: plugin-container 29863: alive (state S, cpu ticks 3005 to 3185) | cavekit-flash.md R8 |
| mojo | flash-video-cartoon-badger-2 | **pass** | 9 ok, 0 failed | CHECK ok 20-plugin: plugin-container 1233: alive (state R, cpu ticks 2755 to 2984) | cavekit-flash.md R8 |
| mojo | flash-video-cartoon-end-of-the-world | **pass** | 12 ok, 0 failed | CHECK ok 25-plugin: plugin-container 4781: alive (state S, cpu ticks 1083 to 1170) | cavekit-flash.md R8 |
| mojo | flash-video-cartoon-salad-fingers | **pass** | 12 ok, 0 failed | CHECK ok 25-plugin: plugin-container 8778: alive (state R, cpu ticks 676 to 730) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (118579/492549180) jihad (start) running, process 12657
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (118585/751485327) jihad-mochi (start) running, process 28416
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (118590/633272883) jihad-mojo (start) running, process 11722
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

### enyo / flash-video-bbb-512kb — pass

    enyo card on http://192.168.1.245:8097/title/bbb-h264-512kb: connected at +5 s, load done at +11 s, 6 content frames at +11 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 13-rect m
    WAIT ok 14-content m
    CHECK ok 15-flash-rate: content 0,83-426,321: 6.0 s, flips 166 (27.7/s), changes 121 (20.2/s), reads 167, distinct 122, spacing median 31 p90 58 max 201 ms (wanted 6..40/s)
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-sound: sound at the output sink: peak 4120 rms 1048 frames 45056 hz 307 env 3901,2884,4035,4120,3811,2194, the speaker amp on, the media volume 23
    CHECK ok 18-quiet: no line zzzz-nothing for 14 s
    CHECK ok 19-flash-rate: content 0,83-426,321: 6.0 s, flips 225 (37.5/s), changes 141 (23.5/s), reads 226, distinct 142, spacing median 25 p90 37 max 108 ms (wanted 6..40/s)
    CHECK ok 20-flash-drawn: drawn: region 0,83-426,321: colours 4096 hash e9aa834b rows 238 uniform 0 light none blue none
    CHECK ok 21-plugin: plugin-container 30249: alive (state R, cpu ticks 3528 to 3781)

### enyo / flash-video-cartoon-badger-2 — pass

    enyo card on http://192.168.1.245:8097/title/badger-2: connected at +2 s, load done at +8 s, 18 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 12-rect m
    WAIT ok 13-content m
    CHECK ok 14-flash-rate: content 0,83-550,481: 6.0 s, flips 114 (19.0/s), changes 114 (19.0/s), reads 115, distinct 115, spacing median 50 p90 77 max 122 ms (wanted 6..40/s)
    CHECK ok 15-audio: the movie's audio: open running audible
    CHECK ok 16-sound: sound at the output sink: peak 32768 rms 12153 frames 45056 hz 84 env 32768,32756,31823,32768,32767,30423, the speaker amp on, the media volume 23
    CHECK ok 17-quiet: no line zzzz-nothing for 10 s
    CHECK ok 18-flash-rate: content 0,83-550,481: 6.0 s, flips 118 (19.7/s), changes 118 (19.7/s), reads 119, distinct 119, spacing median 49 p90 67 max 156 ms (wanted 6..40/s)
    CHECK ok 19-flash-drawn: drawn: region 0,83-550,481: colours 4096 hash ffc0c0b8 rows 398 uniform 0 light none blue none
    CHECK ok 20-plugin: plugin-container 1595: alive (state R, cpu ticks 2679 to 2899)

### enyo / flash-video-cartoon-end-of-the-world — pass

    enyo card on http://192.168.1.245:8097/title/end-of-the-world: connected at +2 s, load done at +10 s, 54 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 13-rect m
    WAIT ok 14-content m
    CHECK ok 15-flash-drawn: drawn: region 0,83-756,514: colours 169 hash f596d437 rows 431 uniform 0 light 83-513 blue none
    CHECK ok 16-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 18-quiet: no line zzzz-nothing for 3 s
    CHECK ok 19-flash-rate: content 0,83-756,514: 6.0 s, flips 141 (23.5/s), changes 141 (23.5/s), reads 142, distinct 142, spacing median 43 p90 48 max 118 ms (wanted 3..40/s)
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 21-sound: sound at the output sink: peak 23408 rms 3344 frames 45056 hz 227 env 14000,20782,23408,8514,14602,11056, the speaker amp on, the media volume 23
    CHECK ok 22-quiet: no line zzzz-nothing for 10 s
    CHECK ok 23-flash-rate: content 0,83-756,514: 6.0 s, flips 60 (10.0/s), changes 39 (6.5/s), reads 62, distinct 23, spacing median 72 p90 189 max 212 ms (wanted 3..40/s)
    CHECK ok 24-flash-drawn: drawn: region 0,83-756,514: colours 513 hash e86bc620 rows 431 uniform 0 light 342-395 blue none
    CHECK ok 25-plugin: plugin-container 5167: alive (state S, cpu ticks 1066 to 1138)

### enyo / flash-video-cartoon-salad-fingers — pass

    enyo card on http://192.168.1.245:8097/title/salad-fingers: connected at +2 s, load done at +9 s, 24 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-content m
    CHECK ok 15-flash-drawn: drawn: region 0,83-550,481: colours 128 hash 29a4b51e rows 398 uniform 19 light 83-480 blue none
    CHECK ok 16-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 18-quiet: no line zzzz-nothing for 3 s
    CHECK ok 19-flash-rate: content 0,83-550,481: 6.0 s, flips 83 (13.8/s), changes 83 (13.8/s), reads 84, distinct 64, spacing median 73 p90 79 max 149 ms (wanted 3..40/s)
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 21-sound: sound at the output sink: peak 14427 rms 2741 frames 45056 hz 450 env 12162,13570,14427,12659,2860,1984, the speaker amp on, the media volume 23
    CHECK ok 22-quiet: no line zzzz-nothing for 10 s
    CHECK ok 23-flash-rate: content 0,83-550,481: 6.0 s, flips 80 (13.3/s), changes 77 (12.8/s), reads 81, distinct 66, spacing median 73 p90 79 max 194 ms (wanted 3..40/s)
    CHECK ok 24-flash-drawn: drawn: region 0,83-550,481: colours 206 hash d62d8de5 rows 398 uniform 0 light 83-303 blue none
    CHECK ok 25-plugin: plugin-container 9593: alive (state S, cpu ticks 689 to 742)

### mochi / flash-video-bbb-512kb — pass

    mochi card on http://192.168.1.245:8097/title/bbb-h264-512kb: connected at +2 s, load done at +9 s, 6 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 13-rect m
    WAIT ok 14-content m
    CHECK ok 15-flash-rate: content 0,79-426,317: 6.0 s, flips 179 (29.8/s), changes 127 (21.2/s), reads 180, distinct 128, spacing median 29 p90 54 max 99 ms (wanted 6..40/s)
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-sound: sound at the output sink: peak 5092 rms 1296 frames 45056 hz 191 env 5092,3991,3813,3651,4366,2747, the speaker amp on, the media volume 23
    CHECK ok 18-quiet: no line zzzz-nothing for 14 s
    CHECK ok 19-flash-rate: content 0,79-426,317: 6.0 s, flips 188 (31.3/s), changes 141 (23.5/s), reads 189, distinct 142, spacing median 28 p90 52 max 109 ms (wanted 6..40/s)
    CHECK ok 20-flash-drawn: drawn: region 0,79-426,317: colours 4096 hash 0ab934cd rows 238 uniform 0 light none blue none
    CHECK ok 21-plugin: plugin-container 14258: alive (state S, cpu ticks 3516 to 3681)

### mochi / flash-video-cartoon-badger-2 — pass

    mochi card on http://192.168.1.245:8097/title/badger-2: connected at +1 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 12-rect m
    WAIT ok 13-content m
    CHECK ok 14-flash-rate: content 0,79-550,477: 6.0 s, flips 106 (17.7/s), changes 106 (17.7/s), reads 107, distinct 107, spacing median 51 p90 88 max 148 ms (wanted 6..40/s)
    CHECK ok 15-audio: the movie's audio: open running audible
    CHECK ok 16-sound: sound at the output sink: peak 32768 rms 12754 frames 45056 hz 84 env 32768,32768,32768,30531,32768,22376, the speaker amp on, the media volume 23
    CHECK ok 17-quiet: no line zzzz-nothing for 10 s
    CHECK ok 18-flash-rate: content 0,79-550,477: 6.0 s, flips 114 (19.0/s), changes 114 (19.0/s), reads 115, distinct 115, spacing median 48 p90 76 max 172 ms (wanted 6..40/s)
    CHECK ok 19-flash-drawn: drawn: region 0,79-550,477: colours 2132 hash 0714ed6f rows 398 uniform 0 light none blue none
    CHECK ok 20-plugin: plugin-container 17926: alive (state R, cpu ticks 2696 to 2924)

### mochi / flash-video-cartoon-end-of-the-world — pass

    mochi card on http://192.168.1.245:8097/title/end-of-the-world: connected at +1 s, load done at +9 s, 36 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 13-rect m
    WAIT ok 14-content m
    CHECK ok 15-flash-drawn: drawn: region 0,79-756,510: colours 169 hash f596d437 rows 431 uniform 0 light 79-509 blue none
    CHECK ok 16-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 18-quiet: no line zzzz-nothing for 3 s
    CHECK ok 19-flash-rate: content 0,79-756,510: 6.0 s, flips 142 (23.7/s), changes 142 (23.7/s), reads 143, distinct 143, spacing median 42 p90 48 max 117 ms (wanted 3..40/s)
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 21-sound: sound at the output sink: peak 16257 rms 3116 frames 45056 hz 248 env 12153,8334,6033,10738,16257,15695, the speaker amp on, the media volume 23
    CHECK ok 22-quiet: no line zzzz-nothing for 10 s
    CHECK ok 23-flash-rate: content 0,79-756,510: 6.0 s, flips 48 (8.0/s), changes 24 (4.0/s), reads 51, distinct 24, spacing median 160 p90 194 max 342 ms (wanted 3..40/s)
    CHECK ok 24-flash-drawn: drawn: region 0,79-756,510: colours 388 hash 323e21c4 rows 431 uniform 0 light 338-391 blue none
    CHECK ok 25-plugin: plugin-container 21492: alive (state S, cpu ticks 984 to 1088)

### mochi / flash-video-cartoon-salad-fingers — pass

    mochi card on http://192.168.1.245:8097/title/salad-fingers: connected at +1 s, load done at +8 s, 15 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 13-rect m
    WAIT ok 14-content m
    CHECK ok 15-flash-drawn: drawn: region 0,79-550,477: colours 107 hash cefc30fc rows 398 uniform 19 light 79-476 blue none
    CHECK ok 16-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 18-quiet: no line zzzz-nothing for 3 s
    CHECK ok 19-flash-rate: content 0,79-550,477: 6.0 s, flips 82 (13.7/s), changes 81 (13.5/s), reads 83, distinct 65, spacing median 73 p90 79 max 144 ms (wanted 3..40/s)
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 21-sound: sound at the output sink: peak 17548 rms 2489 frames 45056 hz 249 env 9231,2229,17548,8659,13502,1159, the speaker amp on, the media volume 23
    CHECK ok 22-quiet: no line zzzz-nothing for 10 s
    CHECK ok 23-flash-rate: content 0,79-550,477: 6.0 s, flips 83 (13.8/s), changes 79 (13.2/s), reads 84, distinct 59, spacing median 73 p90 78 max 117 ms (wanted 3..40/s)
    CHECK ok 24-flash-drawn: drawn: region 0,79-550,477: colours 245 hash 84854cda rows 398 uniform 69 light none blue none
    CHECK ok 25-plugin: plugin-container 25541: alive (state S, cpu ticks 698 to 763)

### mojo / flash-video-bbb-512kb — pass

    mojo card on http://192.168.1.245:8097/title/bbb-h264-512kb: connected at +4 s, load done at +10 s, 3 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 13-rect m
    WAIT ok 14-content m
    CHECK ok 15-flash-rate: content 0,74-426,312: 6.0 s, flips 166 (27.7/s), changes 121 (20.2/s), reads 167, distinct 122, spacing median 29 p90 66 max 134 ms (wanted 6..40/s)
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-sound: sound at the output sink: peak 4120 rms 1052 frames 45056 hz 330 env 2884,4035,4120,4072,3599,3452, the speaker amp on, the media volume 23
    CHECK ok 18-quiet: no line zzzz-nothing for 14 s
    CHECK ok 19-flash-rate: content 0,74-426,312: 6.0 s, flips 142 (23.7/s), changes 142 (23.7/s), reads 143, distinct 143, spacing median 41 p90 54 max 110 ms (wanted 6..40/s)
    CHECK ok 20-flash-drawn: drawn: region 0,74-426,312: colours 4096 hash 230bd18a rows 238 uniform 0 light none blue none
    CHECK ok 21-plugin: plugin-container 29863: alive (state S, cpu ticks 3005 to 3185)

### mojo / flash-video-cartoon-badger-2 — pass

    mojo card on http://192.168.1.245:8097/title/badger-2: connected at +1 s, load done at +7 s, 12 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 12-rect m
    WAIT ok 13-content m
    CHECK ok 14-flash-rate: content 0,74-550,472: 6.0 s, flips 119 (19.8/s), changes 119 (19.8/s), reads 120, distinct 120, spacing median 48 p90 73 max 118 ms (wanted 6..40/s)
    CHECK ok 15-audio: the movie's audio: open running audible
    CHECK ok 16-sound: sound at the output sink: peak 32768 rms 12598 frames 45056 hz 67 env 32768,32767,30531,32768,32768,21223, the speaker amp on, the media volume 23
    CHECK ok 17-quiet: no line zzzz-nothing for 10 s
    CHECK ok 18-flash-rate: content 0,74-550,472: 6.0 s, flips 113 (18.8/s), changes 113 (18.8/s), reads 114, distinct 114, spacing median 50 p90 73 max 113 ms (wanted 6..40/s)
    CHECK ok 19-flash-drawn: drawn: region 0,74-550,472: colours 1967 hash 2d49211a rows 398 uniform 0 light none blue none
    CHECK ok 20-plugin: plugin-container 1233: alive (state R, cpu ticks 2755 to 2984)

### mojo / flash-video-cartoon-end-of-the-world — pass

    mojo card on http://192.168.1.245:8097/title/end-of-the-world: connected at +1 s, load done at +9 s, 64 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 13-rect m
    WAIT ok 14-content m
    CHECK ok 15-flash-drawn: drawn: region 0,74-756,505: colours 255 hash dba8eadc rows 431 uniform 0 light 74-504 blue none
    CHECK ok 16-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 18-quiet: no line zzzz-nothing for 3 s
    CHECK ok 19-flash-rate: content 0,74-756,505: 6.0 s, flips 141 (23.5/s), changes 141 (23.5/s), reads 142, distinct 142, spacing median 42 p90 50 max 116 ms (wanted 3..40/s)
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 21-sound: sound at the output sink: peak 23408 rms 3667 frames 45056 hz 238 env 7414,23408,6429,8514,16502,16627, the speaker amp on, the media volume 23
    CHECK ok 22-quiet: no line zzzz-nothing for 10 s
    CHECK ok 23-flash-rate: content 0,74-756,505: 6.0 s, flips 64 (10.7/s), changes 45 (7.5/s), reads 69, distinct 24, spacing median 44 p90 196 max 345 ms (wanted 3..40/s)
    CHECK ok 24-flash-drawn: drawn: region 0,74-756,505: colours 204 hash 1e1096f5 rows 431 uniform 87 light none blue 74-403
    CHECK ok 25-plugin: plugin-container 4781: alive (state S, cpu ticks 1083 to 1170)

### mojo / flash-video-cartoon-salad-fingers — pass

    mojo card on http://192.168.1.245:8097/title/salad-fingers: connected at +1 s, load done at +7 s, 17 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-content m
    CHECK ok 15-flash-drawn: drawn: region 0,74-550,472: colours 107 hash cefc30fc rows 398 uniform 19 light 74-471 blue none
    CHECK ok 16-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 18-quiet: no line zzzz-nothing for 3 s
    CHECK ok 19-flash-rate: content 0,74-550,472: 6.0 s, flips 82 (13.7/s), changes 82 (13.7/s), reads 83, distinct 64, spacing median 74 p90 78 max 172 ms (wanted 3..40/s)
    CHECK ok 20-audio: the movie's audio: open running audible
    CHECK ok 21-sound: sound at the output sink: peak 14427 rms 2793 frames 45056 hz 482 env 11495,12584,14323,14427,12659,1918, the speaker amp on, the media volume 23
    CHECK ok 22-quiet: no line zzzz-nothing for 10 s
    CHECK ok 23-flash-rate: content 0,74-550,472: 6.0 s, flips 80 (13.3/s), changes 75 (12.5/s), reads 81, distinct 66, spacing median 73 p90 81 max 184 ms (wanted 3..40/s)
    CHECK ok 24-flash-drawn: drawn: region 0,74-550,472: colours 205 hash 8d6a8f31 rows 398 uniform 0 light 74-294 blue none
    CHECK ok 25-plugin: plugin-container 8778: alive (state R, cpu ticks 676 to 730)

