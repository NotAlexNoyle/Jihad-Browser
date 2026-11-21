# Finger suite report — 2026-11-20T22:35:29

Shells: mojo. Scripts: 3. 328 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | appmenu-find | **fail** | 3 ok, 1 failed | CHECK FAIL 16-wait-log: no line ebrafind' -> 1 in the daemon log within the bound; frames: kept/mojo-appmenu-find-16-wait-log_.jpg | cavekit-ui-shell.md R7 |
| mojo | flash-video-controls | **pass** | 18 ok, 0 failed | CHECK ok 35-plugin: plugin-container 23533: alive (state S, cpu ticks 2639 to 2650) | cavekit-flash.md R8 |
| mojo | screen-lock | **pass** | 5 ok, 0 failed | WAIT ok 34-text status = [paused t=41.4]; frames: kept/mojo-screen-lock-lock-button_.jpg, kept/mojo-screen-lock-locked_.jpg, kept/mojo-screen-lock-ask_.jpg, kept/mojo-screen-lock-unlocked_.jpg | cavekit-gre-widgets.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (01354/146543296) jihad (start) running, process 4042
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (01367/537114404) jihad-mochi (start) running, process 4056
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (01374/358560181) jihad-mojo (start) running, process 30935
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

### mojo / appmenu-find — fail

    mojo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +1 s, load done at +5 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 104 landed on document y 31)
    WAIT ok 10-differs 0,30,300,180
    WAIT ok 11-still 0,30,300,180
    CHECK ok 13-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK FAIL 16-wait-log: no line ebrafind' -> 1 in the daemon log within the bound

### mojo / flash-video-controls — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +1 s, load done at +7 s, 7 content frame
    WAIT ok 13-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 14-text video = [video t=2.403 dropped=4 fps=24.922118380062305]
    WAIT ok 15-content m
    CHECK ok 16-sound: sound at the output sink: peak 1292 rms 254 frames 45056 hz 147 env 306,870,858,1292,1085,1132, the speaker amp on, the media volume 23
    WAIT ok 18-text vctl = [vctl pause t=10.292]
    WAIT ok 19-still m
    CHECK ok 21-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 22-region-near: the picture against the sample paused: difference 0.1 (2 or less)
    WAIT ok 24-text vctl = [vctl resume t=10.292]
    WAIT ok 25-differs m
    CHECK ok 26-sound: sound at the output sink: peak 4231 rms 1148 frames 45056 hz 146 env 3734,4231,2948,3581,2830,2570, the speaker amp on, the media volume 23
    WAIT ok 29-text vctl = [vctl seek 40 t=23.457]
    WAIT ok 30-differs m
    WAIT ok 31-text video = [video t=44.329 dropped=23 fps=25.559105431309906]
    CHECK ok 32-number: vtime = 46.367 (wanted 38..58)
    WAIT ok 33-text vend = [vend NetStream.Play.Stop t=86.833 after video t=86.778 dropped=66 fps=23.80952380952381]
    CHECK ok 34-number: vendtime = 86.778 (wanted 84.3..87.3)
    CHECK ok 35-plugin: plugin-container 23533: alive (state S, cpu ticks 2639 to 2650)

### mojo / screen-lock — pass

    mojo card on http://192.168.1.245:8077/jihad-media-test.html?src=clip60av.webm&wide=1: connected at +1 s, load done at +7 s, 25 content frames at +7 s; the GPU path, frames off the main thread (the ex
    WAIT ok 9-rect v
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 93 landed on document y 25)
    WAIT ok 11-text status = [playing]
    WAIT ok 20-text status = [playing]
    CHECK ok 22-text: status = [playing]
    WAIT ok 34-text status = [paused t=41.4]

