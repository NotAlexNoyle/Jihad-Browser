# Finger suite report — 2026-11-25T02:03:00

Shells: enyo, mochi, mojo. Scripts: 1. 255 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-game-sound | **pass** | 3 ok, 0 failed | CHECK ok 18-sound: sound at the output sink: peak 17343 rms 4115 frames 45056 hz 155 env 9216,15420,17343,14731,15122,6258, the speaker amp on, the media volume 23; frames: kept/enyo-flash-game-sound-game_.jpg | cavekit-flash.md R9 |
| mochi | flash-game-sound | **pass** | 3 ok, 0 failed | CHECK ok 18-sound: sound at the output sink: peak 15808 rms 3161 frames 45056 hz 337 env 7430,15122,9312,15808,10273,6792, the speaker amp on, the media volume 23; frames: kept/mochi-flash-game-sound-game_.jpg | cavekit-flash.md R9 |
| mojo | flash-game-sound | **pass** | 3 ok, 0 failed | CHECK ok 18-sound: sound at the output sink: peak 15751 rms 3057 frames 45056 hz 141 env 7430,15122,2148,15751,10000,6495, the speaker amp on, the media volume 23; frames: kept/mojo-flash-game-sound-game_.jpg | cavekit-flash.md R9 |

## The device at the end

```
DEVICE ok job-enyo: (53011/106357142) jihad (start) running, process 12355
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (53017/431860104) jihad-mochi (start) running, process 15742
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (53023/378261732) jihad-mojo (start) running, process 18952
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

### enyo / flash-game-sound — pass

    enyo card on http://www.ferryhalim.com/orisinal/g3/bells.htm: connected at +2 s, load done at +10 s, 11 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 10-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 17343 rms 4115 frames 45056 hz 155 env 9216,15420,17343,14731,15122,6258, the speaker amp on, the media volume 23

### mochi / flash-game-sound — pass

    mochi card on http://www.ferryhalim.com/orisinal/g3/bells.htm: connected at +1 s, load done at +10 s, 12 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 10-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 15808 rms 3161 frames 45056 hz 337 env 7430,15122,9312,15808,10273,6792, the speaker amp on, the media volume 23

### mojo / flash-game-sound — pass

    mojo card on http://www.ferryhalim.com/orisinal/g3/bells.htm: connected at +1 s, load done at +9 s, 14 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 10-rect sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 15751 rms 3057 frames 45056 hz 141 env 7430,15122,2148,15751,10000,6495, the speaker amp on, the media volume 23

