# Finger suite report — 2026-11-24T07:48:31

Shells: enyo. Scripts: 2. 1098 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-life-cycles-game | **pass** | 145 ok, 0 failed | CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?) | cavekit-flash.md R10 |
| enyo | flash-life-cycles-instr | **pass** | 145 ok, 0 failed | CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?) | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (17533/314083865) jihad (start) running, process 31499
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (17537/328500754) jihad-mochi (start) running, process 22873
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (17540/864729346) jihad-mojo (start) running, process 4471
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
DEVICE ok overall: 3% of /tmp used
```

## Every test's lines

### enyo / flash-life-cycles-game — pass

    enyo card on http://192.168.1.245:8097/title/bloxorz: connected at +4 s, load done at +11 s, 38 content frames at +11 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 12-rect m
    CHECK ok 13-plugin: plugin-container 8414: alive (state S, cpu ticks 168 to 228)
    WAIT ok 14-launch: load done
    WAIT ok 16-rect m
    WAIT ok 18-rect m
    WAIT ok 20-card-open: load done
    WAIT ok 21-rect m
    CHECK ok 22-plugins: plugin-containers: 8414:R (at most 1)
    CHECK ok 23-plugin: plugin-container 8414: alive (state S, cpu ticks 440 to 496)
    WAIT ok 25-launch: load done
    WAIT ok 27-rect m
    WAIT ok 29-rect m
    WAIT ok 31-card-open: load done
    WAIT ok 32-rect m
    CHECK ok 33-plugins: plugin-containers: 8414:S (at most 1)
    CHECK ok 34-plugin: plugin-container 8414: alive (state S, cpu ticks 725 to 782)
    WAIT ok 35-launch: load done
    WAIT ok 37-rect m
    WAIT ok 39-rect m
    WAIT ok 41-card-open: load done
    WAIT ok 42-rect m
    CHECK ok 43-plugins: plugin-containers: 8414:S (at most 1)
    CHECK ok 44-plugin: plugin-container 8414: alive (state S, cpu ticks 985 to 1043)
    WAIT ok 45-launch: load done
    WAIT ok 47-rect m
    WAIT ok 49-rect m
    WAIT ok 51-card-open: load done
    WAIT ok 52-rect m
    CHECK ok 53-plugins: plugin-containers: 8414:S (at most 1)
    CHECK ok 54-plugin: plugin-container 8414: alive (state S, cpu ticks 1269 to 1332)
    WAIT ok 55-launch: load done
    WAIT ok 57-rect m
    WAIT ok 59-rect m
    WAIT ok 61-card-open: load done
    WAIT ok 62-rect m
    CHECK ok 63-plugins: plugin-containers: 8414:S (at most 1)
    CHECK ok 64-plugin: plugin-container 8414: alive (state S, cpu ticks 1578 to 1636)
    WAIT ok 65-launch: load done
    WAIT ok 67-rect m
    WAIT ok 69-rect m
    WAIT ok 71-card-open: load done
    WAIT ok 72-rect m
    CHECK ok 73-plugins: plugin-containers: 8414:S (at most 1)
    CHECK ok 74-plugin: plugin-container 8414: alive (state R, cpu ticks 1903 to 1965)
    WAIT ok 75-launch: load done
    WAIT ok 77-rect m
    WAIT ok 79-rect m
    WAIT ok 81-card-open: load done
    WAIT ok 82-rect m
    CHECK ok 83-plugins: plugin-containers: 8414:S (at most 1)
    CHECK ok 84-plugin: plugin-container 8414: alive (state S, cpu ticks 2225 to 2285)
    WAIT ok 85-launch: load done
    WAIT ok 87-rect m
    WAIT ok 89-rect m
    WAIT ok 91-card-open: load done
    WAIT ok 92-rect m
    CHECK ok 93-plugins: plugin-containers: 8414:S (at most 1)
    CHECK ok 94-plugin: plugin-container 8414: alive (state S, cpu ticks 2573 to 2638)
    WAIT ok 95-launch: load done
    WAIT ok 97-rect m
    WAIT ok 99-rect m
    WAIT ok 101-card-open: load done
    WAIT ok 102-rect m
    CHECK ok 103-plugins: plugin-containers: 8414:S (at most 1)
    CHECK ok 104-plugin: plugin-container 8414: alive (state S, cpu ticks 3935 to 3999)
    WAIT ok 105-launch: load done
    WAIT ok 107-rect m
    WAIT ok 109-rect m
    WAIT ok 111-card-open: load done
    WAIT ok 112-rect m
    CHECK ok 113-plugins: plugin-containers: 8414:S (at most 1)
    CHECK ok 114-plugin: plugin-container 8414: alive (state R, cpu ticks 4292 to 4357)
    WAIT ok 115-launch: load done
    WAIT ok 117-rect m
    WAIT ok 119-rect m
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect m
    CHECK ok 123-plugins: plugin-containers: 8414:S (at most 1)
    CHECK ok 124-plugin: plugin-container 8414: alive (state S, cpu ticks 4625 to 4686)
    WAIT ok 125-launch: load done
    WAIT ok 127-rect m
    WAIT ok 129-rect m
    WAIT ok 131-card-open: load done
    WAIT ok 132-rect m
    CHECK ok 133-plugins: plugin-containers: 8414:S (at most 1)
    CHECK ok 134-plugin: plugin-container 8414: alive (state S, cpu ticks 4884 to 4946)
    WAIT ok 135-launch: load done
    WAIT ok 137-rect m
    WAIT ok 139-rect m
    WAIT ok 141-card-open: load done
    WAIT ok 142-rect m
    CHECK ok 143-plugins: plugin-containers: 8414:S (at most 1)
    CHECK ok 144-plugin: plugin-container 8414: alive (state S, cpu ticks 5145 to 5206)
    WAIT ok 145-launch: load done
    WAIT ok 147-rect m
    WAIT ok 149-rect m
    WAIT ok 151-card-open: load done
    WAIT ok 152-rect m
    CHECK ok 153-plugins: plugin-containers: 8414:S (at most 1)
    CHECK ok 154-plugin: plugin-container 8414: alive (state S, cpu ticks 5403 to 5464)
    WAIT ok 155-launch: load done
    WAIT ok 157-rect m
    WAIT ok 159-rect m
    WAIT ok 161-card-open: load done
    WAIT ok 162-rect m
    CHECK ok 163-plugins: plugin-containers: 8414:S (at most 1)
    CHECK ok 164-plugin: plugin-container 8414: alive (state S, cpu ticks 5684 to 5746)
    WAIT ok 165-launch: load done
    WAIT ok 167-rect m
    WAIT ok 169-rect m
    WAIT ok 171-card-open: load done
    WAIT ok 172-rect m
    CHECK ok 173-plugins: plugin-containers: 8414:S (at most 1)
    CHECK ok 174-plugin: plugin-container 8414: alive (state S, cpu ticks 5935 to 5996)
    WAIT ok 175-launch: load done
    WAIT ok 177-rect m
    WAIT ok 179-rect m
    WAIT ok 181-card-open: load done
    WAIT ok 182-rect m
    CHECK ok 183-plugins: plugin-containers: 8414:S (at most 1)
    CHECK ok 184-plugin: plugin-container 8414: alive (state R, cpu ticks 6192 to 6253)
    WAIT ok 185-launch: load done
    WAIT ok 187-rect m
    WAIT ok 189-rect m
    WAIT ok 191-card-open: load done
    WAIT ok 192-rect m
    CHECK ok 193-plugins: plugin-containers: 8414:S (at most 1)
    CHECK ok 194-plugin: plugin-container 8414: alive (state S, cpu ticks 6487 to 6549)
    WAIT ok 195-launch: load done
    WAIT ok 197-rect m
    WAIT ok 199-rect m
    WAIT ok 201-card-open: load done
    WAIT ok 202-rect m
    CHECK ok 203-plugins: plugin-containers: 8414:S (at most 1)
    CHECK ok 204-plugin: plugin-container 8414: alive (state S, cpu ticks 6773 to 6830)
    WAIT ok 205-launch: load done
    WAIT ok 207-rect m
    WAIT ok 209-rect m
    WAIT ok 211-card-open: load done
    WAIT ok 212-rect m
    CHECK ok 213-plugins: plugin-containers: 8414:S (at most 1)
    CHECK ok 214-plugin: plugin-container 8414: alive (state S, cpu ticks 7076 to 7140)
    CHECK ok 215-rss-within: the daemon's resident memory 120208 kB, 4368 kB from the mark (at most 10240)
    CHECK ok 217-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### enyo / flash-life-cycles-instr — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +2 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 12-rect sel:embed
    CHECK ok 13-plugin: plugin-container 21824: alive (state S, cpu ticks 87 to 95)
    WAIT ok 14-launch: load done
    WAIT ok 16-rect sel:embed
    WAIT ok 18-rect sel:embed
    WAIT ok 20-card-open: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 21824:S (at most 1)
    CHECK ok 23-plugin: plugin-container 21824: alive (state S, cpu ticks 163 to 170)
    WAIT ok 25-launch: load done
    WAIT ok 27-rect sel:embed
    WAIT ok 29-rect sel:embed
    WAIT ok 31-card-open: load done
    WAIT ok 32-rect sel:embed
    CHECK ok 33-plugins: plugin-containers: 21824:S (at most 1)
    CHECK ok 34-plugin: plugin-container 21824: alive (state S, cpu ticks 245 to 253)
    WAIT ok 35-launch: load done
    WAIT ok 37-rect sel:embed
    WAIT ok 39-rect sel:embed
    WAIT ok 41-card-open: load done
    WAIT ok 42-rect sel:embed
    CHECK ok 43-plugins: plugin-containers: 21824:S (at most 1)
    CHECK ok 44-plugin: plugin-container 21824: alive (state S, cpu ticks 319 to 328)
    WAIT ok 45-launch: load done
    WAIT ok 47-rect sel:embed
    WAIT ok 49-rect sel:embed
    WAIT ok 51-card-open: load done
    WAIT ok 52-rect sel:embed
    CHECK ok 53-plugins: plugin-containers: 21824:S (at most 1)
    CHECK ok 54-plugin: plugin-container 21824: alive (state S, cpu ticks 396 to 403)
    WAIT ok 55-launch: load done
    WAIT ok 57-rect sel:embed
    WAIT ok 59-rect sel:embed
    WAIT ok 61-card-open: load done
    WAIT ok 62-rect sel:embed
    CHECK ok 63-plugins: plugin-containers: 21824:S (at most 1)
    CHECK ok 64-plugin: plugin-container 21824: alive (state S, cpu ticks 472 to 479)
    WAIT ok 65-launch: load done
    WAIT ok 67-rect sel:embed
    WAIT ok 69-rect sel:embed
    WAIT ok 71-card-open: load done
    WAIT ok 72-rect sel:embed
    CHECK ok 73-plugins: plugin-containers: 21824:S (at most 1)
    CHECK ok 74-plugin: plugin-container 21824: alive (state S, cpu ticks 550 to 557)
    WAIT ok 75-launch: load done
    WAIT ok 77-rect sel:embed
    WAIT ok 79-rect sel:embed
    WAIT ok 81-card-open: load done
    WAIT ok 82-rect sel:embed
    CHECK ok 83-plugins: plugin-containers: 21824:S (at most 1)
    CHECK ok 84-plugin: plugin-container 21824: alive (state S, cpu ticks 656 to 663)
    WAIT ok 85-launch: load done
    WAIT ok 87-rect sel:embed
    WAIT ok 89-rect sel:embed
    WAIT ok 91-card-open: load done
    WAIT ok 92-rect sel:embed
    CHECK ok 93-plugins: plugin-containers: 21824:S (at most 1)
    CHECK ok 94-plugin: plugin-container 21824: alive (state S, cpu ticks 760 to 767)
    WAIT ok 95-launch: load done
    WAIT ok 97-rect sel:embed
    WAIT ok 99-rect sel:embed
    WAIT ok 101-card-open: load done
    WAIT ok 102-rect sel:embed
    CHECK ok 103-plugins: plugin-containers: 21824:S (at most 1)
    CHECK ok 104-plugin: plugin-container 21824: alive (state S, cpu ticks 841 to 849)
    WAIT ok 105-launch: load done
    WAIT ok 107-rect sel:embed
    WAIT ok 109-rect sel:embed
    WAIT ok 111-card-open: load done
    WAIT ok 112-rect sel:embed
    CHECK ok 113-plugins: plugin-containers: 21824:S (at most 1)
    CHECK ok 114-plugin: plugin-container 21824: alive (state S, cpu ticks 920 to 927)
    WAIT ok 115-launch: load done
    WAIT ok 117-rect sel:embed
    WAIT ok 119-rect sel:embed
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect sel:embed
    CHECK ok 123-plugins: plugin-containers: 21824:S (at most 1)
    CHECK ok 124-plugin: plugin-container 21824: alive (state S, cpu ticks 1029 to 1036)
    WAIT ok 125-launch: load done
    WAIT ok 127-rect sel:embed
    WAIT ok 129-rect sel:embed
    WAIT ok 131-card-open: load done
    WAIT ok 132-rect sel:embed
    CHECK ok 133-plugins: plugin-containers: 21824:S (at most 1)
    CHECK ok 134-plugin: plugin-container 21824: alive (state S, cpu ticks 1131 to 1138)
    WAIT ok 135-launch: load done
    WAIT ok 137-rect sel:embed
    WAIT ok 139-rect sel:embed
    WAIT ok 141-card-open: load done
    WAIT ok 142-rect sel:embed
    CHECK ok 143-plugins: plugin-containers: 21824:S (at most 1)
    CHECK ok 144-plugin: plugin-container 21824: alive (state S, cpu ticks 1216 to 1223)
    WAIT ok 145-launch: load done
    WAIT ok 147-rect sel:embed
    WAIT ok 149-rect sel:embed
    WAIT ok 151-card-open: load done
    WAIT ok 152-rect sel:embed
    CHECK ok 153-plugins: plugin-containers: 21824:S (at most 1)
    CHECK ok 154-plugin: plugin-container 21824: alive (state S, cpu ticks 1299 to 1306)
    WAIT ok 155-launch: load done
    WAIT ok 157-rect sel:embed
    WAIT ok 159-rect sel:embed
    WAIT ok 161-card-open: load done
    WAIT ok 162-rect sel:embed
    CHECK ok 163-plugins: plugin-containers: 21824:S (at most 1)
    CHECK ok 164-plugin: plugin-container 21824: alive (state S, cpu ticks 1402 to 1409)
    WAIT ok 165-launch: load done
    WAIT ok 167-rect sel:embed
    WAIT ok 169-rect sel:embed
    WAIT ok 171-card-open: load done
    WAIT ok 172-rect sel:embed
    CHECK ok 173-plugins: plugin-containers: 21824:S (at most 1)
    CHECK ok 174-plugin: plugin-container 21824: alive (state S, cpu ticks 1507 to 1514)
    WAIT ok 175-launch: load done
    WAIT ok 177-rect sel:embed
    WAIT ok 179-rect sel:embed
    WAIT ok 181-card-open: load done
    WAIT ok 182-rect sel:embed
    CHECK ok 183-plugins: plugin-containers: 21824:S (at most 1)
    CHECK ok 184-plugin: plugin-container 21824: alive (state S, cpu ticks 1619 to 1626)
    WAIT ok 185-launch: load done
    WAIT ok 187-rect sel:embed
    WAIT ok 189-rect sel:embed
    WAIT ok 191-card-open: load done
    WAIT ok 192-rect sel:embed
    CHECK ok 193-plugins: plugin-containers: 21824:S (at most 1)
    CHECK ok 194-plugin: plugin-container 21824: alive (state S, cpu ticks 1719 to 1727)
    WAIT ok 195-launch: load done
    WAIT ok 197-rect sel:embed
    WAIT ok 199-rect sel:embed
    WAIT ok 201-card-open: load done
    WAIT ok 202-rect sel:embed
    CHECK ok 203-plugins: plugin-containers: 21824:S (at most 1)
    CHECK ok 204-plugin: plugin-container 21824: alive (state S, cpu ticks 1837 to 1844)
    WAIT ok 205-launch: load done
    WAIT ok 207-rect sel:embed
    WAIT ok 209-rect sel:embed
    WAIT ok 211-card-open: load done
    WAIT ok 212-rect sel:embed
    CHECK ok 213-plugins: plugin-containers: 21824:S (at most 1)
    CHECK ok 214-plugin: plugin-container 21824: alive (state S, cpu ticks 1953 to 1961)
    CHECK ok 215-rss-within: the daemon's resident memory 128052 kB, -6104 kB from the mark (at most 10240)
    CHECK ok 217-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

