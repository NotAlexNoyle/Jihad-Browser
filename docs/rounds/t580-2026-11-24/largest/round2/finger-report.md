# Finger suite report — 2026-11-24T09:49:16

Shells: enyo, mojo. Scripts: 1. 738 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-largest-title | **pass** | 26 ok, 0 failed | CHECK ok 60-rss-within: the daemon's resident memory 123120 kB, 7660 kB from the mark (at most 102400); frames: kept/enyo-flash-largest-title-meteors_.jpg, kept/enyo-flash-largest-title-bloons_.jpg | cavekit-flash.md R10 |
| mojo | flash-largest-title | **fail** | 25 ok, 1 failed | CHECK FAIL 29-wait-changed: the region sel:embed did not change within the bound; frames: kept/mojo-flash-largest-title-29-wait-changed_.jpg, kept/mojo-flash-largest-title-meteors_.jpg, kept/mojo-flash-largest-title-bloons_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (24415/798447568) jihad (start) running, process 31984
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (24420/168273790) jihad-mochi (start) running, process 11990
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (24425/428428160) jihad-mojo (start) running, process 10982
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

    enyo card on http://192.168.1.245:8097/title/effing-meteors: connected at +2 s, load done at +14 s, 74 content frames at +14 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 15-rect sel:embed
    CHECK ok 16-plugin: plugin-container 25237: alive (state S, cpu ticks 677 to 941)
    WAIT ok 20-changed sel:embed
    CHECK ok 23-quiet: no line no such line xyzzy for 20 s
    CHECK ok 25-quiet: no line no such line xyzzy for 20 s
    CHECK ok 27-quiet: no line no such line xyzzy for 20 s
    WAIT ok 29-changed sel:embed
    CHECK ok 30-plugin: plugin-container 25237: alive (state S, cpu ticks 1410 to 1421)
    CHECK ok 31-plugins: plugin-containers: 25237:S (at most 1)
    CHECK ok 32-memory-left: left 936476 kB (free 196384, cached 278700, free swap 461392), the player's resident memory 52564 kB, the daemon's 117660 kB, the kernel's kills for memory since the script began: 0 (at least 153600 left)
    WAIT ok 34-launch: load done
    WAIT ok 35-rect sel:embed
    CHECK ok 36-plugin: plugin-container 25237: alive (state R, cpu ticks 1806 to 2082)
    CHECK ok 39-quiet: no line no such line xyzzy for 6 s
    CHECK ok 41-quiet: no line no such line xyzzy for 5 s
    CHECK ok 43-quiet: no line no such line xyzzy for 6 s
    CHECK ok 45-quiet: no line no such line xyzzy for 8 s
    CHECK ok 47-quiet: no line no such line xyzzy for 6 s
    CHECK ok 49-quiet: no line no such line xyzzy for 20 s
    CHECK ok 51-quiet: no line no such line xyzzy for 20 s
    CHECK ok 53-quiet: no line no such line xyzzy for 20 s
    WAIT ok 55-changed sel:embed
    CHECK ok 56-plugin: plugin-container 25237: alive (state R, cpu ticks 15405 to 15671)
    CHECK ok 57-plugins: plugin-containers: 25237:R (at most 1)
    CHECK ok 58-memory-left: left 869896 kB (free 121264, cached 287240, free swap 461392), the player's resident memory 118840 kB, the daemon's 123120 kB, the kernel's kills for memory since the script began: 0 (at least 153600 left)
    CHECK ok 60-rss-within: the daemon's resident memory 123120 kB, 7660 kB from the mark (at most 102400)

### mojo / flash-largest-title — fail

    mojo card on http://192.168.1.245:8097/title/effing-meteors: connected at +1 s, load done at +14 s, 100 content frames at +14 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 15-rect sel:embed
    CHECK ok 16-plugin: plugin-container 890: alive (state R, cpu ticks 582 to 846)
    WAIT ok 20-changed sel:embed
    CHECK ok 23-quiet: no line no such line xyzzy for 20 s
    CHECK ok 25-quiet: no line no such line xyzzy for 20 s
    CHECK ok 27-quiet: no line no such line xyzzy for 20 s
    CHECK FAIL 29-wait-changed: the region sel:embed did not change within the bound
    CHECK ok 30-plugin: plugin-container 890: alive (state S, cpu ticks 1613 to 1625)
    CHECK ok 31-plugins: plugin-containers: 890:S (at most 1)
    CHECK ok 32-memory-left: left 837556 kB (free 87440, cached 288660, free swap 461456), the player's resident memory 54040 kB, the daemon's 203544 kB, the kernel's kills for memory since the script began: 0 (at least 153600 left)
    WAIT ok 34-launch: load done
    WAIT ok 35-rect sel:embed
    CHECK ok 36-plugin: plugin-container 890: alive (state R, cpu ticks 1985 to 2254)
    CHECK ok 39-quiet: no line no such line xyzzy for 6 s
    CHECK ok 41-quiet: no line no such line xyzzy for 5 s
    CHECK ok 43-quiet: no line no such line xyzzy for 6 s
    CHECK ok 45-quiet: no line no such line xyzzy for 8 s
    CHECK ok 47-quiet: no line no such line xyzzy for 6 s
    CHECK ok 49-quiet: no line no such line xyzzy for 20 s
    CHECK ok 51-quiet: no line no such line xyzzy for 20 s
    CHECK ok 53-quiet: no line no such line xyzzy for 20 s
    WAIT ok 55-changed sel:embed
    CHECK ok 56-plugin: plugin-container 890: alive (state R, cpu ticks 15769 to 16034)
    CHECK ok 57-plugins: plugin-containers: 890:R (at most 1)
    CHECK ok 58-memory-left: left 835248 kB (free 77500, cached 296288, free swap 461460), the player's resident memory 118740 kB, the daemon's 154408 kB, the kernel's kills for memory since the script began: 0 (at least 153600 left)
    CHECK ok 60-rss-within: the daemon's resident memory 154408 kB, 30608 kB from the mark (at most 102400)

