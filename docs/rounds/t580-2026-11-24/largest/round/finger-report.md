# Finger suite report — 2026-11-24T08:55:15

Shells: enyo, mochi, mojo. Scripts: 1. 1260 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-largest-title | **fail** | 25 ok, 1 failed | CHECK FAIL 27-wait-changed: the region sel:embed did not change within the bound; frames: kept/enyo-flash-largest-title-27-wait-changed_.jpg, kept/enyo-flash-largest-title-meteors_.jpg, kept/enyo-flash-largest-title-bloons_.jpg | cavekit-flash.md R10 |
| mochi | flash-largest-title | **pass** | 26 ok, 0 failed | CHECK ok 58-rss-within: the daemon's resident memory 130604 kB, 14348 kB from the mark (at most 102400); frames: kept/mochi-flash-largest-title-meteors_.jpg, kept/mochi-flash-largest-title-bloons_.jpg | cavekit-flash.md R10 |
| mojo | flash-largest-title | **fail** | 25 ok, 1 failed | CHECK FAIL 27-wait-changed: the region sel:embed did not change within the bound; frames: kept/mojo-flash-largest-title-27-wait-changed_.jpg, kept/mojo-flash-largest-title-meteors_.jpg, kept/mojo-flash-largest-title-bloons_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (21697/529332539) jihad (start) running, process 20904
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (21702/617674761) jihad-mochi (start) running, process 30954
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (21707/293598612) jihad-mojo (start) running, process 10450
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

### enyo / flash-largest-title — fail

    enyo card on http://192.168.1.245:8097/title/effing-meteors: connected at +3 s, load done at +16 s, 85 content frames at +16 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 13-rect sel:embed
    CHECK ok 14-plugin: plugin-container 10967: alive (state R, cpu ticks 802 to 973)
    WAIT ok 18-changed sel:embed
    CHECK ok 21-quiet: no line no such line xyzzy for 20 s
    CHECK ok 23-quiet: no line no such line xyzzy for 20 s
    CHECK ok 25-quiet: no line no such line xyzzy for 20 s
    CHECK FAIL 27-wait-changed: the region sel:embed did not change within the bound
    CHECK ok 28-plugin: plugin-container 10967: alive (state S, cpu ticks 1674 to 1685)
    CHECK ok 29-plugins: plugin-containers: 10967:S (at most 1)
    CHECK ok 30-memory-left: left 961228 kB (free 257720, cached 225880, free swap 477628), the player's resident memory 54304 kB, the daemon's 121884 kB, the kernel's kills for memory since the script began: 0 (at least 153600 left)
    WAIT ok 32-launch: load done
    WAIT ok 33-rect sel:embed
    CHECK ok 34-plugin: plugin-container 10967: alive (state R, cpu ticks 2167 to 2444)
    CHECK ok 37-quiet: no line no such line xyzzy for 6 s
    CHECK ok 39-quiet: no line no such line xyzzy for 5 s
    CHECK ok 41-quiet: no line no such line xyzzy for 6 s
    CHECK ok 43-quiet: no line no such line xyzzy for 8 s
    CHECK ok 45-quiet: no line no such line xyzzy for 6 s
    CHECK ok 47-quiet: no line no such line xyzzy for 20 s
    CHECK ok 49-quiet: no line no such line xyzzy for 20 s
    CHECK ok 51-quiet: no line no such line xyzzy for 20 s
    WAIT ok 53-changed sel:embed
    CHECK ok 54-plugin: plugin-container 10967: alive (state R, cpu ticks 17808 to 18075)
    CHECK ok 55-plugins: plugin-containers: 10967:R (at most 1)
    CHECK ok 56-memory-left: left 898064 kB (free 183104, cached 237304, free swap 477656), the player's resident memory 119672 kB, the daemon's 133828 kB, the kernel's kills for memory since the script began: 0 (at least 153600 left)
    CHECK ok 58-rss-within: the daemon's resident memory 133828 kB, 12532 kB from the mark (at most 102400)

### mochi / flash-largest-title — pass

    mochi card on http://192.168.1.245:8097/title/effing-meteors: connected at +3 s, load done at +19 s, 116 content frames at +19 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 13-rect sel:embed
    CHECK ok 14-plugin: plugin-container 22442: alive (state R, cpu ticks 883 to 1068)
    WAIT ok 18-changed sel:embed
    CHECK ok 21-quiet: no line no such line xyzzy for 20 s
    CHECK ok 23-quiet: no line no such line xyzzy for 20 s
    CHECK ok 25-quiet: no line no such line xyzzy for 20 s
    WAIT ok 27-changed sel:embed
    CHECK ok 28-plugin: plugin-container 22442: alive (state S, cpu ticks 1627 to 1638)
    CHECK ok 29-plugins: plugin-containers: 22442:S (at most 1)
    CHECK ok 30-memory-left: left 964484 kB (free 239584, cached 247188, free swap 477712), the player's resident memory 53776 kB, the daemon's 116548 kB, the kernel's kills for memory since the script began: 0 (at least 153600 left)
    WAIT ok 32-launch: load done
    WAIT ok 33-rect sel:embed
    CHECK ok 34-plugin: plugin-container 22442: alive (state R, cpu ticks 2096 to 2350)
    CHECK ok 37-quiet: no line no such line xyzzy for 6 s
    CHECK ok 39-quiet: no line no such line xyzzy for 5 s
    CHECK ok 41-quiet: no line no such line xyzzy for 6 s
    CHECK ok 43-quiet: no line no such line xyzzy for 8 s
    CHECK ok 45-quiet: no line no such line xyzzy for 6 s
    CHECK ok 47-quiet: no line no such line xyzzy for 20 s
    CHECK ok 49-quiet: no line no such line xyzzy for 20 s
    CHECK ok 51-quiet: no line no such line xyzzy for 20 s
    WAIT ok 53-changed sel:embed
    CHECK ok 54-plugin: plugin-container 22442: alive (state R, cpu ticks 16848 to 17115)
    CHECK ok 55-plugins: plugin-containers: 22442:R (at most 1)
    CHECK ok 56-memory-left: left 888868 kB (free 156248, cached 254908, free swap 477712), the player's resident memory 120456 kB, the daemon's 130604 kB, the kernel's kills for memory since the script began: 0 (at least 153600 left)
    CHECK ok 58-rss-within: the daemon's resident memory 130604 kB, 14348 kB from the mark (at most 102400)

### mojo / flash-largest-title — fail

    mojo card on http://192.168.1.245:8097/title/effing-meteors: connected at +1 s, load done at +14 s, 136 content frames at +14 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 13-rect sel:embed
    CHECK ok 14-plugin: plugin-container 32375: alive (state R, cpu ticks 681 to 930)
    WAIT ok 18-changed sel:embed
    CHECK ok 21-quiet: no line no such line xyzzy for 20 s
    CHECK ok 23-quiet: no line no such line xyzzy for 20 s
    CHECK ok 25-quiet: no line no such line xyzzy for 20 s
    CHECK FAIL 27-wait-changed: the region sel:embed did not change within the bound
    CHECK ok 28-plugin: plugin-container 32375: alive (state R, cpu ticks 1716 to 1728)
    CHECK ok 29-plugins: plugin-containers: 32375:S (at most 1)
    CHECK ok 30-memory-left: left 896660 kB (free 163828, cached 255116, free swap 477716), the player's resident memory 52592 kB, the daemon's 175920 kB, the kernel's kills for memory since the script began: 0 (at least 153600 left)
    WAIT ok 32-launch: load done
    WAIT ok 33-rect sel:embed
    CHECK ok 34-plugin: plugin-container 32375: alive (state R, cpu ticks 2249 to 2499)
    CHECK ok 37-quiet: no line no such line xyzzy for 6 s
    CHECK ok 39-quiet: no line no such line xyzzy for 5 s
    CHECK ok 41-quiet: no line no such line xyzzy for 6 s
    CHECK ok 43-quiet: no line no such line xyzzy for 8 s
    CHECK ok 45-quiet: no line no such line xyzzy for 6 s
    CHECK ok 47-quiet: no line no such line xyzzy for 20 s
    CHECK ok 49-quiet: no line no such line xyzzy for 20 s
    CHECK ok 51-quiet: no line no such line xyzzy for 20 s
    WAIT ok 53-changed sel:embed
    CHECK ok 54-plugin: plugin-container 32375: alive (state R, cpu ticks 18193 to 18446)
    CHECK ok 55-plugins: plugin-containers: 32375:R (at most 1)
    CHECK ok 56-memory-left: left 873780 kB (free 132716, cached 263300, free swap 477764), the player's resident memory 117996 kB, the daemon's 146916 kB, the kernel's kills for memory since the script began: 0 (at least 153600 left)
    CHECK ok 58-rss-within: the daemon's resident memory 146916 kB, 26060 kB from the mark (at most 102400)

