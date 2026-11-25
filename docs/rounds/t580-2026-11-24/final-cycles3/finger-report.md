# Finger suite report — 2026-11-24T21:33:15

Shells: mojo. Scripts: 1. 906 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | flash-life-cycles-game | **pass** | 145 ok, 0 failed | CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?) | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (37482/640673630) jihad (start) running, process 22422
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (37486/835014666) jihad-mochi (start) running, process 28319
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (37490/412101184) jihad-mojo (start) running, process 30061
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

### mojo / flash-life-cycles-game — pass

    mojo card on http://192.168.1.245:8097/title/bloxorz: connected at +1 s, load done at +7 s, 30 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_
    WAIT ok 12-rect m
    CHECK ok 13-plugin: plugin-container 13559: alive (state S, cpu ticks 145 to 213)
    WAIT ok 14-launch: load done
    WAIT ok 16-rect m
    WAIT ok 18-rect m
    WAIT ok 20-card-open: load done
    WAIT ok 21-rect m
    CHECK ok 22-plugins: plugin-containers: 13559:S (at most 1)
    CHECK ok 23-plugin: plugin-container 13559: alive (state S, cpu ticks 514 to 568)
    WAIT ok 25-launch: load done
    WAIT ok 27-rect m
    WAIT ok 29-rect m
    WAIT ok 31-card-open: load done
    WAIT ok 32-rect m
    CHECK ok 33-plugins: plugin-containers: 13559:S (at most 1)
    CHECK ok 34-plugin: plugin-container 13559: alive (state S, cpu ticks 918 to 974)
    WAIT ok 35-launch: load done
    WAIT ok 37-rect m
    WAIT ok 39-rect m
    WAIT ok 41-card-open: load done
    WAIT ok 42-rect m
    CHECK ok 43-plugins: plugin-containers: 13559:S (at most 1)
    CHECK ok 44-plugin: plugin-container 13559: alive (state S, cpu ticks 1341 to 1395)
    WAIT ok 45-launch: load done
    WAIT ok 47-rect m
    WAIT ok 49-rect m
    WAIT ok 51-card-open: load done
    WAIT ok 52-rect m
    CHECK ok 53-plugins: plugin-containers: 13559:S (at most 1)
    CHECK ok 54-plugin: plugin-container 13559: alive (state S, cpu ticks 1735 to 1793)
    WAIT ok 55-launch: load done
    WAIT ok 57-rect m
    WAIT ok 59-rect m
    WAIT ok 61-card-open: load done
    WAIT ok 62-rect m
    CHECK ok 63-plugins: plugin-containers: 13559:S (at most 1)
    CHECK ok 64-plugin: plugin-container 13559: alive (state S, cpu ticks 2168 to 2229)
    WAIT ok 65-launch: load done
    WAIT ok 67-rect m
    WAIT ok 69-rect m
    WAIT ok 71-card-open: load done
    WAIT ok 72-rect m
    CHECK ok 73-plugins: plugin-containers: 13559:S (at most 1)
    CHECK ok 74-plugin: plugin-container 13559: alive (state S, cpu ticks 2710 to 2768)
    WAIT ok 75-launch: load done
    WAIT ok 77-rect m
    WAIT ok 79-rect m
    WAIT ok 81-card-open: load done
    WAIT ok 82-rect m
    CHECK ok 83-plugins: plugin-containers: 13559:R (at most 1)
    CHECK ok 84-plugin: plugin-container 13559: alive (state S, cpu ticks 3255 to 3312)
    WAIT ok 85-launch: load done
    WAIT ok 87-rect m
    WAIT ok 89-rect m
    WAIT ok 91-card-open: load done
    WAIT ok 92-rect m
    CHECK ok 93-plugins: plugin-containers: 13559:S (at most 1)
    CHECK ok 94-plugin: plugin-container 13559: alive (state S, cpu ticks 3880 to 3941)
    WAIT ok 95-launch: load done
    WAIT ok 97-rect m
    WAIT ok 99-rect m
    WAIT ok 101-card-open: load done
    WAIT ok 102-rect m
    CHECK ok 103-plugins: plugin-containers: 13559:S (at most 1)
    CHECK ok 104-plugin: plugin-container 13559: alive (state S, cpu ticks 4483 to 4548)
    WAIT ok 105-launch: load done
    WAIT ok 107-rect m
    WAIT ok 109-rect m
    WAIT ok 111-card-open: load done
    WAIT ok 112-rect m
    CHECK ok 113-plugins: plugin-containers: 13559:S (at most 1)
    CHECK ok 114-plugin: plugin-container 13559: alive (state S, cpu ticks 5311 to 5380)
    WAIT ok 115-launch: load done
    WAIT ok 117-rect m
    WAIT ok 119-rect m
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect m
    CHECK ok 123-plugins: plugin-containers: 13559:S (at most 1)
    CHECK ok 124-plugin: plugin-container 13559: alive (state S, cpu ticks 6043 to 6101)
    WAIT ok 125-launch: load done
    WAIT ok 127-rect m
    WAIT ok 129-rect m
    WAIT ok 131-card-open: load done
    WAIT ok 132-rect m
    CHECK ok 133-plugins: plugin-containers: 13559:S (at most 1)
    CHECK ok 134-plugin: plugin-container 13559: alive (state S, cpu ticks 7002 to 7062)
    WAIT ok 135-launch: load done
    WAIT ok 137-rect m
    WAIT ok 139-rect m
    WAIT ok 141-card-open: load done
    WAIT ok 142-rect m
    CHECK ok 143-plugins: plugin-containers: 13559:S (at most 1)
    CHECK ok 144-plugin: plugin-container 13559: alive (state S, cpu ticks 8100 to 8153)
    WAIT ok 145-launch: load done
    WAIT ok 147-rect m
    WAIT ok 149-rect m
    WAIT ok 151-card-open: load done
    WAIT ok 152-rect m
    CHECK ok 153-plugins: plugin-containers: 13559:R (at most 1)
    CHECK ok 154-plugin: plugin-container 13559: alive (state S, cpu ticks 9293 to 9339)
    WAIT ok 155-launch: load done
    WAIT ok 157-rect m
    WAIT ok 159-rect m
    WAIT ok 161-card-open: load done
    WAIT ok 162-rect m
    CHECK ok 163-plugins: plugin-containers: 13559:S (at most 1)
    CHECK ok 164-plugin: plugin-container 13559: alive (state S, cpu ticks 10456 to 10508)
    WAIT ok 165-launch: load done
    WAIT ok 167-rect m
    WAIT ok 169-rect m
    WAIT ok 171-card-open: load done
    WAIT ok 172-rect m
    CHECK ok 173-plugins: plugin-containers: 13559:S (at most 1)
    CHECK ok 174-plugin: plugin-container 13559: alive (state S, cpu ticks 11709 to 11758)
    WAIT ok 175-launch: load done
    WAIT ok 177-rect m
    WAIT ok 179-rect m
    WAIT ok 181-card-open: load done
    WAIT ok 182-rect m
    CHECK ok 183-plugins: plugin-containers: 13559:R (at most 1)
    CHECK ok 184-plugin: plugin-container 13559: alive (state S, cpu ticks 13145 to 13206)
    WAIT ok 185-launch: load done
    WAIT ok 187-rect m
    WAIT ok 189-rect m
    WAIT ok 191-card-open: load done
    WAIT ok 192-rect m
    CHECK ok 193-plugins: plugin-containers: 13559:R (at most 1)
    CHECK ok 194-plugin: plugin-container 13559: alive (state S, cpu ticks 14626 to 14676)
    WAIT ok 195-launch: load done
    WAIT ok 197-rect m
    WAIT ok 199-rect m
    WAIT ok 201-card-open: load done
    WAIT ok 202-rect m
    CHECK ok 203-plugins: plugin-containers: 13559:S (at most 1)
    CHECK ok 204-plugin: plugin-container 13559: alive (state S, cpu ticks 16068 to 16126)
    WAIT ok 205-launch: load done
    WAIT ok 207-rect m
    WAIT ok 209-rect m
    WAIT ok 211-card-open: load done
    WAIT ok 212-rect m
    CHECK ok 213-plugins: plugin-containers: 13559:S (at most 1)
    CHECK ok 214-plugin: plugin-container 13559: alive (state R, cpu ticks 17648 to 17734)
    CHECK ok 215-rss-within: the daemon's resident memory 116456 kB, 7900 kB from the mark (at most 10240)
    CHECK ok 217-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

