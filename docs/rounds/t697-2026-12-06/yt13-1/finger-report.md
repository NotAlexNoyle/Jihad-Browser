# Finger suite report — 2026-12-07T10:14:01

Shells: mojo. Scripts: 1. 240 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | youtube-480 | **pass** | 9 ok, 0 failed | CHECK ok 34-probe-has: the probe's answer holds [size=854x480]; frames: kept/mojo-youtube-480-yt-land_.jpg | cavekit-youtube-acceleration.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (26649/564740026) jihad (start) running, process 31090
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (26655/848450839) jihad-mochi (start) running, process 8217
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (26661/154130246) jihad-mojo (start) running, process 16729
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

### mojo / youtube-480 — pass

    mojo card on https://m.youtube.com/watch?v=dQw4w9WgXcQ: connected at +1 s, load done at +21 s, 13 content frames at +21 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 15-rect sel:video
    WAIT ok 17-line: [jihad-omx] create: 854x480 (shown 854x480), BT.709, limited range; swap-chroma 0, flush mode 1, split-headers 1
    CHECK ok 18-quiet: no line FATAL SIGNAL for 20 s
    CHECK ok 20-quiet: no line FATAL SIGNAL for 5 s
    CHECK ok 22-quiet: no line FATAL SIGNAL for 20 s
    CHECK ok 24-quiet: no line FATAL SIGNAL for 10 s
    CHECK ok 28-quiet: no line FATAL SIGNAL for 60 s
    CHECK ok 33-probe-has: the probe's answer holds [paused=false]
    CHECK ok 34-probe-has: the probe's answer holds [size=854x480]

