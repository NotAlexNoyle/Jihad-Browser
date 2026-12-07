# Finger suite report — 2026-12-07T11:43:49

Shells: mojo. Scripts: 1. 115 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | flash-after-html-video | **pass** | 15 ok, 0 failed | CHECK ok 31-plugin: plugin-container 20016: alive (state S, cpu ticks 1535 to 1556) | cavekit-youtube-acceleration.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (31914/339943598) jihad (start) running, process 6475
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (31919/354612042) jihad-mochi (start) running, process 15728
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (31923/880584930) jihad-mojo (start) running, process 22610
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

### mojo / flash-after-html-video — pass

    mojo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-480-high.mp4&play=0&loop=1: connected at +1 s, load done at +7 s, 11 content frames at +7 s; the GPU path, frames off the main th
    WAIT ok 15-text info = [size=854x480 t=0.000 dur=30.02 rs=4 frames=0/0 first=1318ms painted=1 decoded=11 stall=0 ok EV resize@0.00+570 loadedmetadata@0.00+572 canplay@0.00+1240]
    WAIT ok 17-text st = [playing]
    WAIT ok 18-log: [jihad-omx] open: executing, 488 ms in all
    CHECK ok 19-quiet: no line FATAL SIGNAL for 4 s
    WAIT ok 21-text st = [paused]
    WAIT ok 22-line: [jihad-omx] give back: the video is paused
    WAIT ok 23-card-second: load done
    WAIT ok 24-text vmeta = [vmeta codec=7 w=640 h=360 d=20.025]
    WAIT ok 25-text video = [video t=0.627 dropped=0 fps=50.847457627118644]
    CHECK ok 26-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 27-flash-drawn: drawn: region 40,114-440,412: colours 3631 hash a7a75899 rows 298 uniform 0 light none blue 114-411
    WAIT ok 28-text vend = [vend NetStream.Play.Stop t=19.983 after video t=19.644 dropped=47 fps=66.96428571428571 508 ms before]
    CHECK ok 29-number: vendtime = 19.644 (wanted 17.5..20.5)
    CHECK ok 30-flash-drawn: drawn: region 40,114-440,412: colours 3581 hash 0222bbd0 rows 298 uniform 0 light none blue 114-411
    CHECK ok 31-plugin: plugin-container 20016: alive (state S, cpu ticks 1535 to 1556)

