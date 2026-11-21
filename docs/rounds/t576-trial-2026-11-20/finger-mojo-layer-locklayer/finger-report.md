# Finger suite report — 2026-11-20T20:31:04

Shells: mojo. Scripts: 3. 538 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | flash-video-controls | **fail** | 16 ok, 2 failed | CHECK FAIL 31-wait-text: video never read video t=4 within the bound / CHECK FAIL 32-number: vtime = [73.952] (wanted 38..58); frames: kept/mojo-flash-video-controls-31-wait-text_.jpg, kept/mojo-flash-video-controls-32-number_.jpg | cavekit-flash.md R8 |
| mojo | screen-lock | **fail** | 2 ok, 3 failed | CHECK FAIL 20-wait-text: status never read playing within the bound / CHECK FAIL 22-text: status = [ended t=60.0 dur=60.0 decoded=900 painted=581 dropped=48 total=900], want [playing] / CHECK FAIL 34-wait-text: status never read paused within the bound; frames: kept/mojo-screen-lock-lock-button_.jpg, kept/mojo-screen-lock-locked_.jpg, kept/mojo-screen-lock-20-wait-text_.jpg, kept/mojo-screen-lock-22-text_.jpg, kept/mojo-screen-lock-ask_.jpg, kept/mojo-screen-lock-unlocked_.jpg, kept/mojo-screen-lock-34-wait-text_.jpg | cavekit-gre-widgets.md R1 |
| mojo | video-controls | **pass** | 6 ok, 0 failed | CHECK ok 18-region-equal: region 16,167-517,447: colours 2439 hash 55cdaeb7 rows 280 uniform 0 light 435-439 blue none = the sample's hash | cavekit-gre-widgets.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (128664/959797302) jihad (start) running, process 8591
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (128669/706719227) jihad-mochi (start) running, process 2361
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (128674/135447669) jihad-mojo (start) running, process 3612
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
DEVICE ok overall: 47% of /tmp used
```

## Every test's lines

### mojo / flash-video-controls — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/harrypotter-vp6.flv%26seek=40: connected at +3 s, load done at +22 s, 5 content fram
    WAIT ok 13-text vmeta = [vmeta codec=4 w=480 h=272 d=86.833]
    WAIT ok 14-text video = [video t=9.639 dropped=131 fps=24.883359253499222]
    WAIT ok 15-content m
    CHECK ok 16-sound: sound at the output sink: peak 4231 rms 1147 frames 45056 hz 150 env 3034,3734,4231,3581,3456,1656, the speaker amp on, the media volume 23
    WAIT ok 18-text vctl = [vctl pause t=25.443]
    WAIT ok 19-still m
    CHECK ok 21-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    CHECK ok 22-region-near: the picture against the sample paused: difference 0.1 (2 or less)
    WAIT ok 24-text vctl = [vctl resume t=25.443]
    WAIT ok 25-differs m
    CHECK ok 26-sound: sound at the output sink: peak 11447 rms 1984 frames 45056 hz 616 env 5493,11447,10889,5985,6514,6340, the speaker amp on, the media volume 23
    WAIT ok 29-text vctl = [vctl seek 40 t=54.752]
    WAIT ok 30-differs m
    CHECK FAIL 31-wait-text: video never read video t=4 within the bound
    CHECK FAIL 32-number: vtime = [73.952] (wanted 38..58)
    WAIT ok 33-text vend = [vend NetStream.Play.Stop t=86.833 after video t=85.759 dropped=690 fps=26.446280991735538]
    CHECK ok 34-number: vendtime = 85.759 (wanted 84.3..87.3)
    CHECK ok 35-plugin: plugin-container 23083: alive (state S, cpu ticks 2723 to 2733)

### mojo / screen-lock — fail

    mojo card on http://192.168.1.245:8077/jihad-media-test.html?src=clip60av.webm&wide=1: connected at +1 s, load done at +9 s, 14 content frames at +9 s; the GPU path, frames off the main thread (the ex
    WAIT ok 9-rect v
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 93 landed on document y 25)
    WAIT ok 11-text status = [playing]
    CHECK FAIL 20-wait-text: status never read playing within the bound
    CHECK FAIL 22-text: status = [ended t=60.0 dur=60.0 decoded=900 painted=581 dropped=48 total=900], want [playing]
    CHECK FAIL 34-wait-text: status never read paused within the bound

### mojo / video-controls — pass

    mojo card on http://192.168.1.245:8077/jihad-media-test.html: connected at +1 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 9-rect status
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 93 landed on document y 25)
    WAIT ok 12-changed sel:video
    WAIT ok 13-changed sel:video
    WAIT ok 15-still sel:video
    WAIT ok 17-still sel:video
    CHECK ok 18-region-equal: region 16,167-517,447: colours 2439 hash 55cdaeb7 rows 280 uniform 0 light 435-439 blue none = the sample's hash

