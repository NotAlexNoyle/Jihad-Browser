# Finger suite report — 2026-11-27T10:55:34

Shells: mochi. Scripts: 1. 113 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | flash-video-cartoon-end-of-the-world | **pass** | 13 ok, 0 failed | CHECK ok 31-plugin: plugin-container 16424: alive (state S, cpu ticks 948 to 1060) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (132864/908555302) jihad (start) running, process 21826
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (132869/587369670) jihad-mochi (start) running, process 19355
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (132873/946793965) jihad-mojo (start) running, process 13720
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

### mochi / flash-video-cartoon-end-of-the-world — pass

    mochi card on http://192.168.1.245:8097/title/end-of-the-world: connected at +2 s, load done at +10 s, 41 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 18-rect m
    WAIT ok 19-content m
    WAIT ok 20-still m
    CHECK ok 21-flash-drawn: drawn: region 0,79-756,510: colours 169 hash f596d437 rows 431 uniform 0 light 79-509 blue none
    CHECK ok 22-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 24-quiet: no line zzzz-nothing for 3 s
    CHECK ok 25-flash-rate: content 0,79-756,510: 6.0 s, flips 142 (23.7/s), changes 142 (23.7/s), reads 143, distinct 143, spacing median 42 p90 49 max 147 ms (wanted 17..40/s)
    CHECK ok 26-audio: the movie's audio: open running audible
    CHECK ok 27-sound: sound at the output sink: peak 23408 rms 3557 frames 45056 hz 217 env 16257,8620,14000,22713,23408,1874, the speaker amp on, the media volume 23
    CHECK ok 28-quiet: no line zzzz-nothing for 10 s
    CHECK ok 29-flash-rate: content 0,79-756,510: 6.0 s, flips 40 (6.7/s), changes 16 (2.7/s), reads 42, distinct 16, spacing median 175 p90 194 max 222 ms (wanted 1..40/s)
    CHECK ok 30-flash-drawn: drawn: region 0,79-756,510: colours 335 hash 400a030e rows 431 uniform 0 light 182-391 blue none
    CHECK ok 31-plugin: plugin-container 16424: alive (state S, cpu ticks 948 to 1060)

