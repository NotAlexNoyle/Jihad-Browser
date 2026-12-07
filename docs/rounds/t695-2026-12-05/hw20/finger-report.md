# Finger suite report — 2026-12-07T10:56:49

Shells: mojo. Scripts: 1. 193 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | flash-after-html-video | **fail** | 11 ok, 4 failed | CHECK FAIL 14-wait-line: no line jihad-omx. open: executing within the bound / CHECK FAIL 15-wait-text: st never read playing within the bound / CHECK FAIL 18-wait-text: st never read paused within the bound / CHECK FAIL 19-wait-line: no line jihad-omx. give back: the video is paused within the boun; frames: kept/mojo-flash-after-html-video-14-wait-line_.jpg, kept/mojo-flash-after-html-video-15-wait-text_.jpg, kept/mojo-flash-after-html-video-18-wait-text_.jpg, kept/mojo-flash-after-html-video-19-wait-line_.jpg | cavekit-youtube-acceleration.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (29168/349582648) jihad (start) running, process 30809
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (29174/169725906) jihad-mochi (start) running, process 8276
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (29181/202197165) jihad-mojo (start) running, process 17797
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
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### mojo / flash-after-html-video — fail

    mojo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-480-high.mp4: connected at +1 s, load done at +8 s, 24 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 13-text info = [size=854x480 t=2.383 dur=30.02 rs=4 frames=75/47 first=2108ms painted=19 decoded=76 stall=70 ok EV waiting@0.00+310 resize@0.00+1282 loadedmetadata@0.00+1284 canplay@0.00+1944 playing@0.00+1944]
    CHECK FAIL 14-wait-line: no line jihad-omx. open: executing within the bound
    CHECK FAIL 15-wait-text: st never read playing within the bound
    CHECK ok 16-quiet: no line FATAL SIGNAL for 4 s
    CHECK FAIL 18-wait-text: st never read paused within the bound
    CHECK FAIL 19-wait-line: no line jihad-omx. give back: the video is paused within the bound
    WAIT ok 20-card-second: load done
    WAIT ok 21-text vmeta = [vmeta codec=7 w=640 h=360 d=20.025]
    WAIT ok 22-text video = [video t=1.608 dropped=0 fps=53.380782918149464]
    CHECK ok 23-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 24-flash-drawn: drawn: region 40,114-440,412: colours 3539 hash eb2e7fd9 rows 298 uniform 0 light none blue 114-411
    WAIT ok 25-text vend = [vend NetStream.Play.Stop t=19.983 after video t=19.226 dropped=42 fps=55.35055350553505 920 ms before]
    CHECK ok 26-number: vendtime = 19.226 (wanted 17.5..20.5)
    CHECK ok 27-flash-drawn: drawn: region 40,114-440,412: colours 3581 hash 0222bbd0 rows 298 uniform 0 light none blue 114-411
    CHECK ok 28-plugin: plugin-container 15183: alive (state S, cpu ticks 1535 to 1556)

