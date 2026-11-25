# Finger suite report — 2026-11-25T03:45:34

Shells: enyo. Scripts: 3. 370 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-title-crimson-room | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-app-clock | **pass** | 5 ok, 0 failed | CHECK ok 16-region-changed: region 0,83-300,381: colours 1354 hash 1666b155 rows 298 uniform 41 light 215-216 blue 101-364 against the sample's hash 372660d0 | cavekit-flash.md R7 |
| enyo | flash-video-h264-240 | **pass** | 14 ok, 0 failed | CHECK ok 30-plugin: plugin-container 6656: alive (state S, cpu ticks 1540 to 1551) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (59280/657750001) jihad (start) running, process 9032
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (59286/415502148) jihad-mochi (start) running, process 27802
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (59291/345501850) jihad-mojo (start) running, process 28653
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
    CHECK ok spacing: shown frames' p90 69 ms (at most 83, twice the authored period, or within a tenth of the stock's 72)
    CHECK ok baseline: content 6.4/s against this shell's stored 6.4 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 69 ms against this shell's stored 67 (more than twice it fails)
    CHECK ok drawn: 152 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-app-clock — pass

    enyo card on http://192.168.1.245:8097/title/flash-clock: connected at +2 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 10-rect m
    CHECK ok 11-flash-drawn: drawn: region 0,83-300,381: colours 1358 hash 18d402cf rows 298 uniform 41 light 215-216 blue 101-364
    WAIT ok 13-differs m
    WAIT ok 15-differs m
    CHECK ok 16-region-changed: region 0,83-300,381: colours 1354 hash 1666b155 rows 298 uniform 41 light 215-216 blue 101-364 against the sample's hash 372660d0

### enyo / flash-video-h264-240 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-240.flv: connected at +2 s, load done at +8 s, 6 content frames at +8 s
    WAIT ok 16-text vmeta = [vmeta codec=7 w=426 h=240 d=20.025]
    WAIT ok 17-text video = [video t=3.788 dropped=13 fps=54.54545454545455]
    CHECK ok 19-flash-rate: content 40,123-440,421: 6.0 s, flips 133 (22.2/s), changes 103 (17.2/s), reads 135, distinct 101, spacing median 35 p90 88 max 209 ms (wanted 11.8..40/s)
    CHECK ok 20-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 21-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash e9a7a8b8 rows 298 uniform 0 light none blue 372-391
    CHECK ok 22-audio: the movie's audio: open running audible
    CHECK ok 23-sound: sound at the output sink: peak 3899 rms 2750 frames 45056 hz 440 env 3895,3894,3896,3899,3897,3891, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 24-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash adafdba2 rows 298 uniform 0 light none blue none
    WAIT ok 25-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=64 fps=20.080321285140563 62 ms before]
    CHECK ok 26-audio-watched: the audio watched: 13 readings over 13 s, all running, the stream the plugin's
    CHECK ok 27-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 28-number: venddropped = 64 (wanted 0..288)
    CHECK ok 29-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 042cbf30 rows 298 uniform 0 light none blue none
    CHECK ok 30-plugin: plugin-container 6656: alive (state S, cpu ticks 1540 to 1551)

