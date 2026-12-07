# Finger suite report — 2026-12-07T12:30:10

Shells: mojo. Scripts: 1. 111 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | settings-hwvideo-row | **pass** | 13 ok, 0 failed | WAIT ok 37-log: [jihad-omx] create: 854x480 (shown 854x480), BT.601, limited range; swap-chroma 0, flush mode 1, split-headers 1 | cavekit-youtube-acceleration.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (34690/390438024) jihad (start) running, process 11342
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (34695/41327949) jihad-mochi (start) running, process 18486
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (34700/9983651) jihad-mojo (start) running, process 26188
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

### mojo / settings-hwvideo-row — pass

    mojo card on about:settings: connected at +2 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITOR)
    WAIT ok 17-rect page-title
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 108 landed on document y 35)
    WAIT ok 20-rect sel:button.pane-tab.on[data-pane='general']
    WAIT ok 22-pref media.jihad-omx.enabled = [false]
    WAIT ok 23-launch: load done
    WAIT ok 24-text st = [playing]
    CHECK ok 27-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (116553 bytes) lacks [jihad-omx. create]
    WAIT ok 28-launch: load done
    WAIT ok 29-rect page-title
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 108 landed on document y 35)
    WAIT ok 32-rect sel:button.pane-tab.on[data-pane='general']
    WAIT ok 34-pref media.jihad-omx.enabled = [true]
    WAIT ok 35-launch: load done
    WAIT ok 36-text st = [playing]
    WAIT ok 37-log: [jihad-omx] create: 854x480 (shown 854x480), BT.601, limited range; swap-chroma 0, flush mode 1, split-headers 1

