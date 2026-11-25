# Finger suite report — 2026-11-24T23:57:15

Shells: enyo, mojo. Scripts: 1. 832 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-largest-title | **pass** | 25 ok, 0 failed | CHECK ok 58-rss-within: the daemon's resident memory 133592 kB, 13468 kB from the mark (at most 102400); frames: kept/enyo-flash-largest-title-meteors_.jpg, kept/enyo-flash-largest-title-bloons_.jpg | cavekit-flash.md R10 |
| mojo | flash-largest-title | **pass** | 25 ok, 0 failed | CHECK ok 58-rss-within: the daemon's resident memory 155300 kB, 34412 kB from the mark (at most 102400); frames: kept/mojo-flash-largest-title-meteors_.jpg, kept/mojo-flash-largest-title-bloons_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (46044/637707676) jihad (start) running, process 29423
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (46049/434788861) jihad-mochi (start) running, process 16011
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (46054/229288119) jihad-mojo (start) running, process 5484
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

### enyo / flash-largest-title — pass

    enyo card on http://192.168.1.245:8097/title/effing-meteors: connected at +2 s, load done at +18 s, 132 content frames at +18 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 15-rect sel:embed
    CHECK ok 16-plugin: plugin-container 22376: alive (state S, cpu ticks 918 to 1056)
    CHECK ok 20-quiet: no line no such line xyzzy for 6 s
    CHECK ok 23-quiet: no line no such line xyzzy for 20 s
    CHECK ok 25-quiet: no line no such line xyzzy for 20 s
    CHECK ok 27-quiet: no line no such line xyzzy for 20 s
    CHECK ok 28-plugin: plugin-container 22376: alive (state R, cpu ticks 8303 to 8566)
    CHECK ok 29-plugins: plugin-containers: 22376:R (at most 1)
    CHECK ok 30-memory-left: left 951048 kB (free 176148, cached 273568, free swap 501332), the player's resident memory 68052 kB, the daemon's 121704 kB, the kernel's kills for memory since the script began: 0 (at least 153600 left)
    WAIT ok 32-launch: load done
    WAIT ok 33-rect sel:embed
    CHECK ok 34-plugin: plugin-container 22376: alive (state R, cpu ticks 9496 to 9759)
    CHECK ok 37-quiet: no line no such line xyzzy for 6 s
    CHECK ok 39-quiet: no line no such line xyzzy for 5 s
    CHECK ok 41-quiet: no line no such line xyzzy for 6 s
    CHECK ok 43-quiet: no line no such line xyzzy for 8 s
    CHECK ok 45-quiet: no line no such line xyzzy for 6 s
    CHECK ok 47-quiet: no line no such line xyzzy for 20 s
    CHECK ok 49-quiet: no line no such line xyzzy for 20 s
    CHECK ok 51-quiet: no line no such line xyzzy for 20 s
    WAIT ok 53-changed sel:embed
    CHECK ok 54-plugin: plugin-container 22376: alive (state R, cpu ticks 27529 to 27805)
    CHECK ok 55-plugins: plugin-containers: 22376:R (at most 1)
    CHECK ok 56-memory-left: left 888796 kB (free 106488, cached 280976, free swap 501332), the player's resident memory 122560 kB, the daemon's 133592 kB, the kernel's kills for memory since the script began: 0 (at least 153600 left)
    CHECK ok 58-rss-within: the daemon's resident memory 133592 kB, 13468 kB from the mark (at most 102400)

### mojo / flash-largest-title — pass

    mojo card on http://192.168.1.245:8097/title/effing-meteors: connected at +1 s, load done at +17 s, 143 content frames at +17 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 15-rect sel:embed
    CHECK ok 16-plugin: plugin-container 30834: alive (state S, cpu ticks 925 to 1085)
    CHECK ok 20-quiet: no line no such line xyzzy for 6 s
    CHECK ok 23-quiet: no line no such line xyzzy for 20 s
    CHECK ok 25-quiet: no line no such line xyzzy for 20 s
    CHECK ok 27-quiet: no line no such line xyzzy for 20 s
    CHECK ok 28-plugin: plugin-container 30834: alive (state R, cpu ticks 8562 to 8799)
    CHECK ok 29-plugins: plugin-containers: 30834:R (at most 1)
    CHECK ok 30-memory-left: left 902140 kB (free 126608, cached 274200, free swap 501332), the player's resident memory 62720 kB, the daemon's 173764 kB, the kernel's kills for memory since the script began: 0 (at least 153600 left)
    WAIT ok 32-launch: load done
    WAIT ok 33-rect sel:embed
    CHECK ok 34-plugin: plugin-container 30834: alive (state R, cpu ticks 9694 to 9969)
    CHECK ok 37-quiet: no line no such line xyzzy for 6 s
    CHECK ok 39-quiet: no line no such line xyzzy for 5 s
    CHECK ok 41-quiet: no line no such line xyzzy for 6 s
    CHECK ok 43-quiet: no line no such line xyzzy for 8 s
    CHECK ok 45-quiet: no line no such line xyzzy for 6 s
    CHECK ok 47-quiet: no line no such line xyzzy for 20 s
    CHECK ok 49-quiet: no line no such line xyzzy for 20 s
    CHECK ok 51-quiet: no line no such line xyzzy for 20 s
    WAIT ok 53-changed sel:embed
    CHECK ok 54-plugin: plugin-container 30834: alive (state R, cpu ticks 27056 to 27320)
    CHECK ok 55-plugins: plugin-containers: 30834:R (at most 1)
    CHECK ok 56-memory-left: left 866352 kB (free 83352, cached 281668, free swap 501332), the player's resident memory 121500 kB, the daemon's 155300 kB, the kernel's kills for memory since the script began: 0 (at least 153600 left)
    CHECK ok 58-rss-within: the daemon's resident memory 155300 kB, 34412 kB from the mark (at most 102400)

