# Finger suite report — 2026-11-25T01:12:35

Shells: enyo, mochi, mojo. Scripts: 1. 3024 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-app-music-10min | **fail** | 6 ok, 1 failed | CHECK FAIL 20-sound: sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0, the speaker amp on, the media volume unread; wanted heard; frames: kept/enyo-flash-app-music-10min-20-sound_.jpg | cavekit-flash.md R9 |
| mochi | flash-app-music-10min | **fail** | 6 ok, 1 failed | CHECK FAIL 20-sound: sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0, the speaker amp on, the media volume unread; wanted heard; frames: kept/mochi-flash-app-music-10min-20-sound_.jpg | cavekit-flash.md R9 |
| mojo | flash-app-music-10min | **fail** | 6 ok, 1 failed | CHECK FAIL 20-sound: sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0, the speaker amp on, the media volume unread; wanted heard; frames: kept/mojo-flash-app-music-10min-20-sound_.jpg | cavekit-flash.md R9 |

## The device at the end

```
DEVICE ok job-enyo: (52756/934211264) jihad (start) running, process 2555
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (52762/835991708) jihad-mochi (start) running, process 4938
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (52767/321252448) jihad-mojo (start) running, process 6739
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

### enyo / flash-app-music-10min — fail

    enyo card on http://192.168.1.245:8097/title/mp3-player-multi?mp3=/asset/tone-630s.mp3: connected at +2 s, load done at +9 s, 13 content frames at +9 s; the GPU path, frames off the main thread (the e
    WAIT ok 12-rect m
    WAIT ok 13-still m
    CHECK ok 15-audio: the movie's audio: open running audible
    CHECK ok 17-quiet: no line FATAL SIGNAL for 600 s
    CHECK ok 18-audio-watched: the audio watched: 600 readings over 655 s, all running, the stream the plugin's
    CHECK ok 19-plugin: plugin-container 1453: alive (state S, cpu ticks 11329 to 11357)
    CHECK FAIL 20-sound: sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0, the speaker amp on, the media volume unread; wanted heard

### mochi / flash-app-music-10min — fail

    mochi card on http://192.168.1.245:8097/title/mp3-player-multi?mp3=/asset/tone-630s.mp3: connected at +1 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the e
    WAIT ok 12-rect m
    WAIT ok 13-still m
    CHECK ok 15-audio: the movie's audio: open running audible
    CHECK ok 17-quiet: no line FATAL SIGNAL for 600 s
    CHECK ok 18-audio-watched: the audio watched: 600 readings over 654 s, all running, the stream the plugin's
    CHECK ok 19-plugin: plugin-container 3922: alive (state S, cpu ticks 11252 to 11282)
    CHECK FAIL 20-sound: sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0, the speaker amp on, the media volume unread; wanted heard

### mojo / flash-app-music-10min — fail

    mojo card on http://192.168.1.245:8097/title/mp3-player-multi?mp3=/asset/tone-630s.mp3: connected at +1 s, load done at +7 s, 9 content frames at +7 s; the GPU path, frames off the main thread (the ex
    WAIT ok 12-rect m
    WAIT ok 13-still m
    CHECK ok 15-audio: the movie's audio: open running audible
    CHECK ok 17-quiet: no line FATAL SIGNAL for 600 s
    CHECK ok 18-audio-watched: the audio watched: 600 readings over 654 s, all running, the stream the plugin's
    CHECK ok 19-plugin: plugin-container 6420: alive (state R, cpu ticks 11372 to 11400)
    CHECK FAIL 20-sound: sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0, the speaker amp on, the media volume unread; wanted heard

