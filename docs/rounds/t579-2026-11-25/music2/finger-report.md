# Finger suite report — 2026-11-25T02:21:12

Shells: enyo, mochi, mojo. Scripts: 1. 2012 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-app-music-10min | **pass** | 7 ok, 0 failed | CHECK ok 20-sound: sound at the output sink: peak 3896 rms 2750 frames 45056 hz 440 env 3895,3896,3894,3894,3895,3892, the speaker amp on, the media volume 23 | cavekit-flash.md R9 |
| mochi | flash-app-music-10min | **pass** | 7 ok, 0 failed | CHECK ok 20-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3895,3895,3894,3894,3897,3897, the speaker amp on, the media volume 23 | cavekit-flash.md R9 |
| mojo | flash-app-music-10min | **pass** | 7 ok, 0 failed | CHECK ok 20-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3897,3894,3895,3896,3895,3892, the speaker amp on, the media volume 23 | cavekit-flash.md R9 |

## The device at the end

```
DEVICE ok job-enyo: (55861/536946959) jihad (start) running, process 7617
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (55866/675817181) jihad-mochi (start) running, process 1840
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (55871/88981920) jihad-mojo (start) running, process 28496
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

### enyo / flash-app-music-10min — pass

    enyo card on http://192.168.1.245:8097/title/mp3-player-multi?mp3=/asset/tone-630s.mp3: connected at +3 s, load done at +9 s, 22 content frames at +9 s; the GPU path, frames off the main thread (the e
    WAIT ok 12-rect m
    WAIT ok 13-still m
    CHECK ok 15-audio: the movie's audio: open running audible
    CHECK ok 17-quiet: no line FATAL SIGNAL for 600 s
    CHECK ok 18-audio-watched: the audio watched: 547 readings over 597 s, all running, the stream the plugin's
    CHECK ok 19-plugin: plugin-container 14760: alive (state S, cpu ticks 8026 to 8063)
    CHECK ok 20-sound: sound at the output sink: peak 3896 rms 2750 frames 45056 hz 440 env 3895,3896,3894,3894,3895,3892, the speaker amp on, the media volume 23

### mochi / flash-app-music-10min — pass

    mochi card on http://192.168.1.245:8097/title/mp3-player-multi?mp3=/asset/tone-630s.mp3: connected at +2 s, load done at +9 s, 20 content frames at +9 s; the GPU path, frames off the main thread (the 
    WAIT ok 12-rect m
    WAIT ok 13-still m
    CHECK ok 15-audio: the movie's audio: open running audible
    CHECK ok 17-quiet: no line FATAL SIGNAL for 600 s
    CHECK ok 18-audio-watched: the audio watched: 547 readings over 598 s, all running, the stream the plugin's
    CHECK ok 19-plugin: plugin-container 8982: alive (state S, cpu ticks 7965 to 8002)
    CHECK ok 20-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3895,3895,3894,3894,3897,3897, the speaker amp on, the media volume 23

### mojo / flash-app-music-10min — pass

    mojo card on http://192.168.1.245:8097/title/mp3-player-multi?mp3=/asset/tone-630s.mp3: connected at +1 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the ex
    WAIT ok 12-rect m
    WAIT ok 13-still m
    CHECK ok 15-audio: the movie's audio: open running audible
    CHECK ok 17-quiet: no line FATAL SIGNAL for 600 s
    CHECK ok 18-audio-watched: the audio watched: 546 readings over 598 s, all running, the stream the plugin's
    CHECK ok 19-plugin: plugin-container 3333: alive (state S, cpu ticks 8012 to 8050)
    CHECK ok 20-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3897,3894,3895,3896,3895,3892, the speaker amp on, the media volume 23

