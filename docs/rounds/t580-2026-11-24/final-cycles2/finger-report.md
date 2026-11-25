# Finger suite report — 2026-11-24T20:02:09

Shells: enyo, mochi, mojo. Scripts: 3. 5389 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-life-cycles-game | **pass** | 145 ok, 0 failed | CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?) | cavekit-flash.md R10 |
| enyo | flash-life-cycles-instr | **pass** | 145 ok, 0 failed | CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?) | cavekit-flash.md R10 |
| enyo | flash-life-cycles-tone | **pass** | 166 ok, 0 failed | CHECK ok 239-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?) | cavekit-flash.md R10 |
| mochi | flash-life-cycles-game | **pass** | 145 ok, 0 failed | CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?) | cavekit-flash.md R10 |
| mochi | flash-life-cycles-instr | **pass** | 145 ok, 0 failed | CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?) | cavekit-flash.md R10 |
| mochi | flash-life-cycles-tone | **pass** | 166 ok, 0 failed | CHECK ok 239-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?) | cavekit-flash.md R10 |
| mojo | flash-life-cycles-game | **fail** | 144 ok, 1 failed | CHECK FAIL 215-rss-within: the daemon is another process than at the mark (process 29541, marked 30631); frames: kept/mojo-flash-life-cycles-game-215-rss-within_.jpg | cavekit-flash.md R10 |
| mojo | flash-life-cycles-instr | **pass** | 145 ok, 0 failed | CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?) | cavekit-flash.md R10 |
| mojo | flash-life-cycles-tone | **pass** | 166 ok, 0 failed | CHECK ok 239-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?) | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (36496/859247747) jihad (start) running, process 22422
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (36501/303796635) jihad-mochi (start) running, process 28319
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (36506/865767745) jihad-mojo (start) running, process 9767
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

### enyo / flash-life-cycles-game — pass

    enyo card on http://192.168.1.245:8097/title/bloxorz: connected at +1 s, load done at +8 s, 20 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_
    WAIT ok 12-rect m
    CHECK ok 13-plugin: plugin-container 19572: alive (state S, cpu ticks 142 to 204)
    WAIT ok 14-launch: load done
    WAIT ok 16-rect m
    WAIT ok 18-rect m
    WAIT ok 20-card-open: load done
    WAIT ok 21-rect m
    CHECK ok 22-plugins: plugin-containers: 19572:S (at most 1)
    CHECK ok 23-plugin: plugin-container 19572: alive (state S, cpu ticks 416 to 473)
    WAIT ok 25-launch: load done
    WAIT ok 27-rect m
    WAIT ok 29-rect m
    WAIT ok 31-card-open: load done
    WAIT ok 32-rect m
    CHECK ok 33-plugins: plugin-containers: 19572:S (at most 1)
    CHECK ok 34-plugin: plugin-container 19572: alive (state S, cpu ticks 661 to 720)
    WAIT ok 35-launch: load done
    WAIT ok 37-rect m
    WAIT ok 39-rect m
    WAIT ok 41-card-open: load done
    WAIT ok 42-rect m
    CHECK ok 43-plugins: plugin-containers: 19572:S (at most 1)
    CHECK ok 44-plugin: plugin-container 19572: alive (state S, cpu ticks 890 to 948)
    WAIT ok 45-launch: load done
    WAIT ok 47-rect m
    WAIT ok 49-rect m
    WAIT ok 51-card-open: load done
    WAIT ok 52-rect m
    CHECK ok 53-plugins: plugin-containers: 19572:R (at most 1)
    CHECK ok 54-plugin: plugin-container 19572: alive (state S, cpu ticks 1141 to 1199)
    WAIT ok 55-launch: load done
    WAIT ok 57-rect m
    WAIT ok 59-rect m
    WAIT ok 61-card-open: load done
    WAIT ok 62-rect m
    CHECK ok 63-plugins: plugin-containers: 19572:S (at most 1)
    CHECK ok 64-plugin: plugin-container 19572: alive (state S, cpu ticks 1375 to 1431)
    WAIT ok 65-launch: load done
    WAIT ok 67-rect m
    WAIT ok 69-rect m
    WAIT ok 71-card-open: load done
    WAIT ok 72-rect m
    CHECK ok 73-plugins: plugin-containers: 19572:S (at most 1)
    CHECK ok 74-plugin: plugin-container 19572: alive (state S, cpu ticks 1630 to 1686)
    WAIT ok 75-launch: load done
    WAIT ok 77-rect m
    WAIT ok 79-rect m
    WAIT ok 81-card-open: load done
    WAIT ok 82-rect m
    CHECK ok 83-plugins: plugin-containers: 19572:S (at most 1)
    CHECK ok 84-plugin: plugin-container 19572: alive (state S, cpu ticks 1880 to 1940)
    WAIT ok 85-launch: load done
    WAIT ok 87-rect m
    WAIT ok 89-rect m
    WAIT ok 91-card-open: load done
    WAIT ok 92-rect m
    CHECK ok 93-plugins: plugin-containers: 19572:S (at most 1)
    CHECK ok 94-plugin: plugin-container 19572: alive (state S, cpu ticks 2135 to 2194)
    WAIT ok 95-launch: load done
    WAIT ok 97-rect m
    WAIT ok 99-rect m
    WAIT ok 101-card-open: load done
    WAIT ok 102-rect m
    CHECK ok 103-plugins: plugin-containers: 19572:S (at most 1)
    CHECK ok 104-plugin: plugin-container 19572: alive (state R, cpu ticks 2391 to 2452)
    WAIT ok 105-launch: load done
    WAIT ok 107-rect m
    WAIT ok 109-rect m
    WAIT ok 111-card-open: load done
    WAIT ok 112-rect m
    CHECK ok 113-plugins: plugin-containers: 19572:S (at most 1)
    CHECK ok 114-plugin: plugin-container 19572: alive (state S, cpu ticks 2660 to 2718)
    WAIT ok 115-launch: load done
    WAIT ok 117-rect m
    WAIT ok 119-rect m
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect m
    CHECK ok 123-plugins: plugin-containers: 19572:S (at most 1)
    CHECK ok 124-plugin: plugin-container 19572: alive (state S, cpu ticks 2936 to 2996)
    WAIT ok 125-launch: load done
    WAIT ok 127-rect m
    WAIT ok 129-rect m
    WAIT ok 131-card-open: load done
    WAIT ok 132-rect m
    CHECK ok 133-plugins: plugin-containers: 19572:R (at most 1)
    CHECK ok 134-plugin: plugin-container 19572: alive (state S, cpu ticks 3216 to 3277)
    WAIT ok 135-launch: load done
    WAIT ok 137-rect m
    WAIT ok 139-rect m
    WAIT ok 141-card-open: load done
    WAIT ok 142-rect m
    CHECK ok 143-plugins: plugin-containers: 19572:S (at most 1)
    CHECK ok 144-plugin: plugin-container 19572: alive (state R, cpu ticks 3490 to 3550)
    WAIT ok 145-launch: load done
    WAIT ok 147-rect m
    WAIT ok 149-rect m
    WAIT ok 151-card-open: load done
    WAIT ok 152-rect m
    CHECK ok 153-plugins: plugin-containers: 19572:S (at most 1)
    CHECK ok 154-plugin: plugin-container 19572: alive (state S, cpu ticks 3793 to 3858)
    WAIT ok 155-launch: load done
    WAIT ok 157-rect m
    WAIT ok 159-rect m
    WAIT ok 161-card-open: load done
    WAIT ok 162-rect m
    CHECK ok 163-plugins: plugin-containers: 19572:S (at most 1)
    CHECK ok 164-plugin: plugin-container 19572: alive (state S, cpu ticks 4108 to 4174)
    WAIT ok 165-launch: load done
    WAIT ok 167-rect m
    WAIT ok 169-rect m
    WAIT ok 171-card-open: load done
    WAIT ok 172-rect m
    CHECK ok 173-plugins: plugin-containers: 19572:S (at most 1)
    CHECK ok 174-plugin: plugin-container 19572: alive (state S, cpu ticks 4443 to 4503)
    WAIT ok 175-launch: load done
    WAIT ok 177-rect m
    WAIT ok 179-rect m
    WAIT ok 181-card-open: load done
    WAIT ok 182-rect m
    CHECK ok 183-plugins: plugin-containers: 19572:S (at most 1)
    CHECK ok 184-plugin: plugin-container 19572: alive (state S, cpu ticks 4765 to 4822)
    WAIT ok 185-launch: load done
    WAIT ok 187-rect m
    WAIT ok 189-rect m
    WAIT ok 191-card-open: load done
    WAIT ok 192-rect m
    CHECK ok 193-plugins: plugin-containers: 19572:R (at most 1)
    CHECK ok 194-plugin: plugin-container 19572: alive (state S, cpu ticks 5091 to 5150)
    WAIT ok 195-launch: load done
    WAIT ok 197-rect m
    WAIT ok 199-rect m
    WAIT ok 201-card-open: load done
    WAIT ok 202-rect m
    CHECK ok 203-plugins: plugin-containers: 19572:S (at most 1)
    CHECK ok 204-plugin: plugin-container 19572: alive (state S, cpu ticks 5445 to 5500)
    WAIT ok 205-launch: load done
    WAIT ok 207-rect m
    WAIT ok 209-rect m
    WAIT ok 211-card-open: load done
    WAIT ok 212-rect m
    CHECK ok 213-plugins: plugin-containers: 19572:S (at most 1)
    CHECK ok 214-plugin: plugin-container 19572: alive (state S, cpu ticks 5812 to 5866)
    CHECK ok 215-rss-within: the daemon's resident memory 121128 kB, 5812 kB from the mark (at most 10240)
    CHECK ok 217-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### enyo / flash-life-cycles-instr — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +2 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 12-rect sel:embed
    CHECK ok 13-plugin: plugin-container 32562: alive (state S, cpu ticks 86 to 94)
    WAIT ok 14-launch: load done
    WAIT ok 16-rect sel:embed
    WAIT ok 18-rect sel:embed
    WAIT ok 20-card-open: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 32562:S (at most 1)
    CHECK ok 23-plugin: plugin-container 32562: alive (state S, cpu ticks 169 to 176)
    WAIT ok 25-launch: load done
    WAIT ok 27-rect sel:embed
    WAIT ok 29-rect sel:embed
    WAIT ok 31-card-open: load done
    WAIT ok 32-rect sel:embed
    CHECK ok 33-plugins: plugin-containers: 32562:S (at most 1)
    CHECK ok 34-plugin: plugin-container 32562: alive (state S, cpu ticks 269 to 276)
    WAIT ok 35-launch: load done
    WAIT ok 37-rect sel:embed
    WAIT ok 39-rect sel:embed
    WAIT ok 41-card-open: load done
    WAIT ok 42-rect sel:embed
    CHECK ok 43-plugins: plugin-containers: 32562:S (at most 1)
    CHECK ok 44-plugin: plugin-container 32562: alive (state S, cpu ticks 350 to 357)
    WAIT ok 45-launch: load done
    WAIT ok 47-rect sel:embed
    WAIT ok 49-rect sel:embed
    WAIT ok 51-card-open: load done
    WAIT ok 52-rect sel:embed
    CHECK ok 53-plugins: plugin-containers: 32562:S (at most 1)
    CHECK ok 54-plugin: plugin-container 32562: alive (state S, cpu ticks 454 to 461)
    WAIT ok 55-launch: load done
    WAIT ok 57-rect sel:embed
    WAIT ok 59-rect sel:embed
    WAIT ok 61-card-open: load done
    WAIT ok 62-rect sel:embed
    CHECK ok 63-plugins: plugin-containers: 32562:S (at most 1)
    CHECK ok 64-plugin: plugin-container 32562: alive (state S, cpu ticks 560 to 568)
    WAIT ok 65-launch: load done
    WAIT ok 67-rect sel:embed
    WAIT ok 69-rect sel:embed
    WAIT ok 71-card-open: load done
    WAIT ok 72-rect sel:embed
    CHECK ok 73-plugins: plugin-containers: 32562:S (at most 1)
    CHECK ok 74-plugin: plugin-container 32562: alive (state S, cpu ticks 666 to 673)
    WAIT ok 75-launch: load done
    WAIT ok 77-rect sel:embed
    WAIT ok 79-rect sel:embed
    WAIT ok 81-card-open: load done
    WAIT ok 82-rect sel:embed
    CHECK ok 83-plugins: plugin-containers: 32562:S (at most 1)
    CHECK ok 84-plugin: plugin-container 32562: alive (state S, cpu ticks 770 to 777)
    WAIT ok 85-launch: load done
    WAIT ok 87-rect sel:embed
    WAIT ok 89-rect sel:embed
    WAIT ok 91-card-open: load done
    WAIT ok 92-rect sel:embed
    CHECK ok 93-plugins: plugin-containers: 32562:S (at most 1)
    CHECK ok 94-plugin: plugin-container 32562: alive (state S, cpu ticks 879 to 884)
    WAIT ok 95-launch: load done
    WAIT ok 97-rect sel:embed
    WAIT ok 99-rect sel:embed
    WAIT ok 101-card-open: load done
    WAIT ok 102-rect sel:embed
    CHECK ok 103-plugins: plugin-containers: 32562:S (at most 1)
    CHECK ok 104-plugin: plugin-container 32562: alive (state S, cpu ticks 994 to 1000)
    WAIT ok 105-launch: load done
    WAIT ok 107-rect sel:embed
    WAIT ok 109-rect sel:embed
    WAIT ok 111-card-open: load done
    WAIT ok 112-rect sel:embed
    CHECK ok 113-plugins: plugin-containers: 32562:S (at most 1)
    CHECK ok 114-plugin: plugin-container 32562: alive (state S, cpu ticks 1102 to 1110)
    WAIT ok 115-launch: load done
    WAIT ok 117-rect sel:embed
    WAIT ok 119-rect sel:embed
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect sel:embed
    CHECK ok 123-plugins: plugin-containers: 32562:S (at most 1)
    CHECK ok 124-plugin: plugin-container 32562: alive (state S, cpu ticks 1214 to 1222)
    WAIT ok 125-launch: load done
    WAIT ok 127-rect sel:embed
    WAIT ok 129-rect sel:embed
    WAIT ok 131-card-open: load done
    WAIT ok 132-rect sel:embed
    CHECK ok 133-plugins: plugin-containers: 32562:S (at most 1)
    CHECK ok 134-plugin: plugin-container 32562: alive (state S, cpu ticks 1325 to 1331)
    WAIT ok 135-launch: load done
    WAIT ok 137-rect sel:embed
    WAIT ok 139-rect sel:embed
    WAIT ok 141-card-open: load done
    WAIT ok 142-rect sel:embed
    CHECK ok 143-plugins: plugin-containers: 32562:S (at most 1)
    CHECK ok 144-plugin: plugin-container 32562: alive (state S, cpu ticks 1426 to 1433)
    WAIT ok 145-launch: load done
    WAIT ok 147-rect sel:embed
    WAIT ok 149-rect sel:embed
    WAIT ok 151-card-open: load done
    WAIT ok 152-rect sel:embed
    CHECK ok 153-plugins: plugin-containers: 32562:S (at most 1)
    CHECK ok 154-plugin: plugin-container 32562: alive (state S, cpu ticks 1540 to 1547)
    WAIT ok 155-launch: load done
    WAIT ok 157-rect sel:embed
    WAIT ok 159-rect sel:embed
    WAIT ok 161-card-open: load done
    WAIT ok 162-rect sel:embed
    CHECK ok 163-plugins: plugin-containers: 32562:S (at most 1)
    CHECK ok 164-plugin: plugin-container 32562: alive (state S, cpu ticks 1652 to 1659)
    WAIT ok 165-launch: load done
    WAIT ok 167-rect sel:embed
    WAIT ok 169-rect sel:embed
    WAIT ok 171-card-open: load done
    WAIT ok 172-rect sel:embed
    CHECK ok 173-plugins: plugin-containers: 32562:S (at most 1)
    CHECK ok 174-plugin: plugin-container 32562: alive (state S, cpu ticks 1764 to 1771)
    WAIT ok 175-launch: load done
    WAIT ok 177-rect sel:embed
    WAIT ok 179-rect sel:embed
    WAIT ok 181-card-open: load done
    WAIT ok 182-rect sel:embed
    CHECK ok 183-plugins: plugin-containers: 32562:S (at most 1)
    CHECK ok 184-plugin: plugin-container 32562: alive (state S, cpu ticks 1876 to 1883)
    WAIT ok 185-launch: load done
    WAIT ok 187-rect sel:embed
    WAIT ok 189-rect sel:embed
    WAIT ok 191-card-open: load done
    WAIT ok 192-rect sel:embed
    CHECK ok 193-plugins: plugin-containers: 32562:S (at most 1)
    CHECK ok 194-plugin: plugin-container 32562: alive (state S, cpu ticks 1985 to 1992)
    WAIT ok 195-launch: load done
    WAIT ok 197-rect sel:embed
    WAIT ok 199-rect sel:embed
    WAIT ok 201-card-open: load done
    WAIT ok 202-rect sel:embed
    CHECK ok 203-plugins: plugin-containers: 32562:S (at most 1)
    CHECK ok 204-plugin: plugin-container 32562: alive (state S, cpu ticks 2070 to 2078)
    WAIT ok 205-launch: load done
    WAIT ok 207-rect sel:embed
    WAIT ok 209-rect sel:embed
    WAIT ok 211-card-open: load done
    WAIT ok 212-rect sel:embed
    CHECK ok 213-plugins: plugin-containers: 32562:S (at most 1)
    CHECK ok 214-plugin: plugin-container 32562: alive (state S, cpu ticks 2182 to 2189)
    CHECK ok 215-rss-within: the daemon's resident memory 127028 kB, -7576 kB from the mark (at most 10240)
    CHECK ok 217-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### enyo / flash-life-cycles-tone — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +8 s, 13 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect sel:embed
    CHECK ok 13-plugin: plugin-container 11955: alive (state S, cpu ticks 117 to 166)
    CHECK ok 14-audio: the movie's audio: open running audible
    WAIT ok 15-launch: load done
    WAIT ok 17-rect sel:embed
    WAIT ok 19-rect sel:embed
    WAIT ok 21-card-open: load done
    WAIT ok 22-rect sel:embed
    CHECK ok 23-plugins: plugin-containers: 11955:S (at most 1)
    CHECK ok 24-plugin: plugin-container 11955: alive (state S, cpu ticks 277 to 324)
    CHECK ok 25-audio: the movie's audio: open running audible
    WAIT ok 27-launch: load done
    WAIT ok 29-rect sel:embed
    WAIT ok 31-rect sel:embed
    WAIT ok 33-card-open: load done
    WAIT ok 34-rect sel:embed
    CHECK ok 35-plugins: plugin-containers: 11955:S (at most 1)
    CHECK ok 36-plugin: plugin-container 11955: alive (state S, cpu ticks 452 to 500)
    CHECK ok 37-audio: the movie's audio: open running audible
    WAIT ok 38-launch: load done
    WAIT ok 40-rect sel:embed
    WAIT ok 42-rect sel:embed
    WAIT ok 44-card-open: load done
    WAIT ok 45-rect sel:embed
    CHECK ok 46-plugins: plugin-containers: 11955:S (at most 1)
    CHECK ok 47-plugin: plugin-container 11955: alive (state S, cpu ticks 635 to 683)
    CHECK ok 48-audio: the movie's audio: open running audible
    WAIT ok 49-launch: load done
    WAIT ok 51-rect sel:embed
    WAIT ok 53-rect sel:embed
    WAIT ok 55-card-open: load done
    WAIT ok 56-rect sel:embed
    CHECK ok 57-plugins: plugin-containers: 11955:S (at most 1)
    CHECK ok 58-plugin: plugin-container 11955: alive (state S, cpu ticks 810 to 853)
    CHECK ok 59-audio: the movie's audio: open running audible
    WAIT ok 60-launch: load done
    WAIT ok 62-rect sel:embed
    WAIT ok 64-rect sel:embed
    WAIT ok 66-card-open: load done
    WAIT ok 67-rect sel:embed
    CHECK ok 68-plugins: plugin-containers: 11955:S (at most 1)
    CHECK ok 69-plugin: plugin-container 11955: alive (state S, cpu ticks 992 to 1040)
    CHECK ok 70-audio: the movie's audio: open running audible
    WAIT ok 71-launch: load done
    WAIT ok 73-rect sel:embed
    WAIT ok 75-rect sel:embed
    WAIT ok 77-card-open: load done
    WAIT ok 78-rect sel:embed
    CHECK ok 79-plugins: plugin-containers: 11955:S (at most 1)
    CHECK ok 80-plugin: plugin-container 11955: alive (state R, cpu ticks 1178 to 1225)
    CHECK ok 81-audio: the movie's audio: open running audible
    WAIT ok 82-launch: load done
    WAIT ok 84-rect sel:embed
    WAIT ok 86-rect sel:embed
    WAIT ok 88-card-open: load done
    WAIT ok 89-rect sel:embed
    CHECK ok 90-plugins: plugin-containers: 11955:S (at most 1)
    CHECK ok 91-plugin: plugin-container 11955: alive (state S, cpu ticks 1376 to 1425)
    CHECK ok 92-audio: the movie's audio: open running audible
    WAIT ok 93-launch: load done
    WAIT ok 95-rect sel:embed
    WAIT ok 97-rect sel:embed
    WAIT ok 99-card-open: load done
    WAIT ok 100-rect sel:embed
    CHECK ok 101-plugins: plugin-containers: 11955:S (at most 1)
    CHECK ok 102-plugin: plugin-container 11955: alive (state S, cpu ticks 1570 to 1616)
    CHECK ok 103-audio: the movie's audio: open running audible
    WAIT ok 104-launch: load done
    WAIT ok 106-rect sel:embed
    WAIT ok 108-rect sel:embed
    WAIT ok 110-card-open: load done
    WAIT ok 111-rect sel:embed
    CHECK ok 112-plugins: plugin-containers: 11955:S (at most 1)
    CHECK ok 113-plugin: plugin-container 11955: alive (state R, cpu ticks 1754 to 1804)
    CHECK ok 114-audio: the movie's audio: open running audible
    WAIT ok 115-launch: load done
    WAIT ok 117-rect sel:embed
    WAIT ok 119-rect sel:embed
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect sel:embed
    CHECK ok 123-plugins: plugin-containers: 11955:S (at most 1)
    CHECK ok 124-plugin: plugin-container 11955: alive (state S, cpu ticks 1971 to 2020)
    CHECK ok 125-audio: the movie's audio: open running audible
    WAIT ok 126-launch: load done
    WAIT ok 128-rect sel:embed
    WAIT ok 130-rect sel:embed
    WAIT ok 132-card-open: load done
    WAIT ok 133-rect sel:embed
    CHECK ok 134-plugins: plugin-containers: 11955:S (at most 1)
    CHECK ok 135-plugin: plugin-container 11955: alive (state S, cpu ticks 2217 to 2267)
    CHECK ok 136-audio: the movie's audio: open running audible
    WAIT ok 137-launch: load done
    WAIT ok 139-rect sel:embed
    WAIT ok 141-rect sel:embed
    WAIT ok 143-card-open: load done
    WAIT ok 144-rect sel:embed
    CHECK ok 145-plugins: plugin-containers: 11955:S (at most 1)
    CHECK ok 146-plugin: plugin-container 11955: alive (state S, cpu ticks 2469 to 2514)
    CHECK ok 147-audio: the movie's audio: open running audible
    WAIT ok 148-launch: load done
    WAIT ok 150-rect sel:embed
    WAIT ok 152-rect sel:embed
    WAIT ok 154-card-open: load done
    WAIT ok 155-rect sel:embed
    CHECK ok 156-plugins: plugin-containers: 11955:S (at most 1)
    CHECK ok 157-plugin: plugin-container 11955: alive (state S, cpu ticks 2696 to 2744)
    CHECK ok 158-audio: the movie's audio: open running audible
    WAIT ok 159-launch: load done
    WAIT ok 161-rect sel:embed
    WAIT ok 163-rect sel:embed
    WAIT ok 165-card-open: load done
    WAIT ok 166-rect sel:embed
    CHECK ok 167-plugins: plugin-containers: 11955:S (at most 1)
    CHECK ok 168-plugin: plugin-container 11955: alive (state S, cpu ticks 2987 to 3036)
    CHECK ok 169-audio: the movie's audio: open running audible
    WAIT ok 170-launch: load done
    WAIT ok 172-rect sel:embed
    WAIT ok 174-rect sel:embed
    WAIT ok 176-card-open: load done
    WAIT ok 177-rect sel:embed
    CHECK ok 178-plugins: plugin-containers: 11955:S (at most 1)
    CHECK ok 179-plugin: plugin-container 11955: alive (state S, cpu ticks 3233 to 3282)
    CHECK ok 180-audio: the movie's audio: open running audible
    WAIT ok 181-launch: load done
    WAIT ok 183-rect sel:embed
    WAIT ok 185-rect sel:embed
    WAIT ok 187-card-open: load done
    WAIT ok 188-rect sel:embed
    CHECK ok 189-plugins: plugin-containers: 11955:S (at most 1)
    CHECK ok 190-plugin: plugin-container 11955: alive (state S, cpu ticks 3502 to 3547)
    CHECK ok 191-audio: the movie's audio: open running audible
    WAIT ok 192-launch: load done
    WAIT ok 194-rect sel:embed
    WAIT ok 196-rect sel:embed
    WAIT ok 198-card-open: load done
    WAIT ok 199-rect sel:embed
    CHECK ok 200-plugins: plugin-containers: 11955:S (at most 1)
    CHECK ok 201-plugin: plugin-container 11955: alive (state S, cpu ticks 3777 to 3825)
    CHECK ok 202-audio: the movie's audio: open running audible
    WAIT ok 203-launch: load done
    WAIT ok 205-rect sel:embed
    WAIT ok 207-rect sel:embed
    WAIT ok 209-card-open: load done
    WAIT ok 210-rect sel:embed
    CHECK ok 211-plugins: plugin-containers: 11955:S (at most 1)
    CHECK ok 212-plugin: plugin-container 11955: alive (state S, cpu ticks 4056 to 4106)
    CHECK ok 213-audio: the movie's audio: open running audible
    WAIT ok 214-launch: load done
    WAIT ok 216-rect sel:embed
    WAIT ok 218-rect sel:embed
    WAIT ok 220-card-open: load done
    WAIT ok 221-rect sel:embed
    CHECK ok 222-plugins: plugin-containers: 11955:S (at most 1)
    CHECK ok 223-plugin: plugin-container 11955: alive (state S, cpu ticks 4348 to 4397)
    CHECK ok 224-audio: the movie's audio: open running audible
    WAIT ok 225-launch: load done
    WAIT ok 227-rect sel:embed
    WAIT ok 229-rect sel:embed
    WAIT ok 231-card-open: load done
    WAIT ok 232-rect sel:embed
    CHECK ok 233-plugins: plugin-containers: 11955:S (at most 1)
    CHECK ok 234-plugin: plugin-container 11955: alive (state S, cpu ticks 4658 to 4707)
    CHECK ok 235-audio: the movie's audio: open running audible
    CHECK ok 236-rss-within: the daemon's resident memory 124168 kB, -172 kB from the mark (at most 10240)
    CHECK ok 238-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 239-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### mochi / flash-life-cycles-game — pass

    mochi card on http://192.168.1.245:8097/title/bloxorz: connected at +2 s, load done at +10 s, 39 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_G
    WAIT ok 12-rect m
    CHECK ok 13-plugin: plugin-container 23886: alive (state S, cpu ticks 151 to 217)
    WAIT ok 14-launch: load done
    WAIT ok 16-rect m
    WAIT ok 18-rect m
    WAIT ok 20-card-open: load done
    WAIT ok 21-rect m
    CHECK ok 22-plugins: plugin-containers: 23886:S (at most 1)
    CHECK ok 23-plugin: plugin-container 23886: alive (state R, cpu ticks 413 to 464)
    WAIT ok 25-launch: load done
    WAIT ok 27-rect m
    WAIT ok 29-rect m
    WAIT ok 31-card-open: load done
    WAIT ok 32-rect m
    CHECK ok 33-plugins: plugin-containers: 23886:S (at most 1)
    CHECK ok 34-plugin: plugin-container 23886: alive (state R, cpu ticks 679 to 735)
    WAIT ok 35-launch: load done
    WAIT ok 37-rect m
    WAIT ok 39-rect m
    WAIT ok 41-card-open: load done
    WAIT ok 42-rect m
    CHECK ok 43-plugins: plugin-containers: 23886:S (at most 1)
    CHECK ok 44-plugin: plugin-container 23886: alive (state S, cpu ticks 947 to 1010)
    WAIT ok 45-launch: load done
    WAIT ok 47-rect m
    WAIT ok 49-rect m
    WAIT ok 51-card-open: load done
    WAIT ok 52-rect m
    CHECK ok 53-plugins: plugin-containers: 23886:S (at most 1)
    CHECK ok 54-plugin: plugin-container 23886: alive (state S, cpu ticks 1186 to 1241)
    WAIT ok 55-launch: load done
    WAIT ok 57-rect m
    WAIT ok 59-rect m
    WAIT ok 61-card-open: load done
    WAIT ok 62-rect m
    CHECK ok 63-plugins: plugin-containers: 23886:R (at most 1)
    CHECK ok 64-plugin: plugin-container 23886: alive (state S, cpu ticks 1454 to 1509)
    WAIT ok 65-launch: load done
    WAIT ok 67-rect m
    WAIT ok 69-rect m
    WAIT ok 71-card-open: load done
    WAIT ok 72-rect m
    CHECK ok 73-plugins: plugin-containers: 23886:S (at most 1)
    CHECK ok 74-plugin: plugin-container 23886: alive (state S, cpu ticks 1731 to 1789)
    WAIT ok 75-launch: load done
    WAIT ok 77-rect m
    WAIT ok 79-rect m
    WAIT ok 81-card-open: load done
    WAIT ok 82-rect m
    CHECK ok 83-plugins: plugin-containers: 23886:S (at most 1)
    CHECK ok 84-plugin: plugin-container 23886: alive (state S, cpu ticks 2017 to 2076)
    WAIT ok 85-launch: load done
    WAIT ok 87-rect m
    WAIT ok 89-rect m
    WAIT ok 91-card-open: load done
    WAIT ok 92-rect m
    CHECK ok 93-plugins: plugin-containers: 23886:S (at most 1)
    CHECK ok 94-plugin: plugin-container 23886: alive (state S, cpu ticks 2285 to 2341)
    WAIT ok 95-launch: load done
    WAIT ok 97-rect m
    WAIT ok 99-rect m
    WAIT ok 101-card-open: load done
    WAIT ok 102-rect m
    CHECK ok 103-plugins: plugin-containers: 23886:R (at most 1)
    CHECK ok 104-plugin: plugin-container 23886: alive (state S, cpu ticks 2554 to 2616)
    WAIT ok 105-launch: load done
    WAIT ok 107-rect m
    WAIT ok 109-rect m
    WAIT ok 111-card-open: load done
    WAIT ok 112-rect m
    CHECK ok 113-plugins: plugin-containers: 23886:S (at most 1)
    CHECK ok 114-plugin: plugin-container 23886: alive (state R, cpu ticks 2851 to 2912)
    WAIT ok 115-launch: load done
    WAIT ok 117-rect m
    WAIT ok 119-rect m
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect m
    CHECK ok 123-plugins: plugin-containers: 23886:S (at most 1)
    CHECK ok 124-plugin: plugin-container 23886: alive (state S, cpu ticks 3139 to 3196)
    WAIT ok 125-launch: load done
    WAIT ok 127-rect m
    WAIT ok 129-rect m
    WAIT ok 131-card-open: load done
    WAIT ok 132-rect m
    CHECK ok 133-plugins: plugin-containers: 23886:S (at most 1)
    CHECK ok 134-plugin: plugin-container 23886: alive (state S, cpu ticks 3431 to 3490)
    WAIT ok 135-launch: load done
    WAIT ok 137-rect m
    WAIT ok 139-rect m
    WAIT ok 141-card-open: load done
    WAIT ok 142-rect m
    CHECK ok 143-plugins: plugin-containers: 23886:S (at most 1)
    CHECK ok 144-plugin: plugin-container 23886: alive (state S, cpu ticks 3709 to 3768)
    WAIT ok 145-launch: load done
    WAIT ok 147-rect m
    WAIT ok 149-rect m
    WAIT ok 151-card-open: load done
    WAIT ok 152-rect m
    CHECK ok 153-plugins: plugin-containers: 23886:S (at most 1)
    CHECK ok 154-plugin: plugin-container 23886: alive (state R, cpu ticks 4024 to 4084)
    WAIT ok 155-launch: load done
    WAIT ok 157-rect m
    WAIT ok 159-rect m
    WAIT ok 161-card-open: load done
    WAIT ok 162-rect m
    CHECK ok 163-plugins: plugin-containers: 23886:S (at most 1)
    CHECK ok 164-plugin: plugin-container 23886: alive (state S, cpu ticks 4340 to 4400)
    WAIT ok 165-launch: load done
    WAIT ok 167-rect m
    WAIT ok 169-rect m
    WAIT ok 171-card-open: load done
    WAIT ok 172-rect m
    CHECK ok 173-plugins: plugin-containers: 23886:S (at most 1)
    CHECK ok 174-plugin: plugin-container 23886: alive (state S, cpu ticks 4661 to 4720)
    WAIT ok 175-launch: load done
    WAIT ok 177-rect m
    WAIT ok 179-rect m
    WAIT ok 181-card-open: load done
    WAIT ok 182-rect m
    CHECK ok 183-plugins: plugin-containers: 23886:S (at most 1)
    CHECK ok 184-plugin: plugin-container 23886: alive (state S, cpu ticks 4985 to 5048)
    WAIT ok 185-launch: load done
    WAIT ok 187-rect m
    WAIT ok 189-rect m
    WAIT ok 191-card-open: load done
    WAIT ok 192-rect m
    CHECK ok 193-plugins: plugin-containers: 23886:S (at most 1)
    CHECK ok 194-plugin: plugin-container 23886: alive (state S, cpu ticks 5316 to 5377)
    WAIT ok 195-launch: load done
    WAIT ok 197-rect m
    WAIT ok 199-rect m
    WAIT ok 201-card-open: load done
    WAIT ok 202-rect m
    CHECK ok 203-plugins: plugin-containers: 23886:S (at most 1)
    CHECK ok 204-plugin: plugin-container 23886: alive (state S, cpu ticks 5648 to 5710)
    WAIT ok 205-launch: load done
    WAIT ok 207-rect m
    WAIT ok 209-rect m
    WAIT ok 211-card-open: load done
    WAIT ok 212-rect m
    CHECK ok 213-plugins: plugin-containers: 23886:R (at most 1)
    CHECK ok 214-plugin: plugin-container 23886: alive (state S, cpu ticks 6004 to 6050)
    CHECK ok 215-rss-within: the daemon's resident memory 125576 kB, 1420 kB from the mark (at most 10240)
    CHECK ok 217-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### mochi / flash-life-cycles-instr — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (
    WAIT ok 12-rect sel:embed
    CHECK ok 13-plugin: plugin-container 5526: alive (state S, cpu ticks 103 to 110)
    WAIT ok 14-launch: load done
    WAIT ok 16-rect sel:embed
    WAIT ok 18-rect sel:embed
    WAIT ok 20-card-open: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 5526:S (at most 1)
    CHECK ok 23-plugin: plugin-container 5526: alive (state S, cpu ticks 204 to 211)
    WAIT ok 25-launch: load done
    WAIT ok 27-rect sel:embed
    WAIT ok 29-rect sel:embed
    WAIT ok 31-card-open: load done
    WAIT ok 32-rect sel:embed
    CHECK ok 33-plugins: plugin-containers: 5526:S (at most 1)
    CHECK ok 34-plugin: plugin-container 5526: alive (state S, cpu ticks 307 to 314)
    WAIT ok 35-launch: load done
    WAIT ok 37-rect sel:embed
    WAIT ok 39-rect sel:embed
    WAIT ok 41-card-open: load done
    WAIT ok 42-rect sel:embed
    CHECK ok 43-plugins: plugin-containers: 5526:S (at most 1)
    CHECK ok 44-plugin: plugin-container 5526: alive (state S, cpu ticks 414 to 421)
    WAIT ok 45-launch: load done
    WAIT ok 47-rect sel:embed
    WAIT ok 49-rect sel:embed
    WAIT ok 51-card-open: load done
    WAIT ok 52-rect sel:embed
    CHECK ok 53-plugins: plugin-containers: 5526:S (at most 1)
    CHECK ok 54-plugin: plugin-container 5526: alive (state S, cpu ticks 516 to 523)
    WAIT ok 55-launch: load done
    WAIT ok 57-rect sel:embed
    WAIT ok 59-rect sel:embed
    WAIT ok 61-card-open: load done
    WAIT ok 62-rect sel:embed
    CHECK ok 63-plugins: plugin-containers: 5526:S (at most 1)
    CHECK ok 64-plugin: plugin-container 5526: alive (state S, cpu ticks 619 to 627)
    WAIT ok 65-launch: load done
    WAIT ok 67-rect sel:embed
    WAIT ok 69-rect sel:embed
    WAIT ok 71-card-open: load done
    WAIT ok 72-rect sel:embed
    CHECK ok 73-plugins: plugin-containers: 5526:S (at most 1)
    CHECK ok 74-plugin: plugin-container 5526: alive (state S, cpu ticks 726 to 733)
    WAIT ok 75-launch: load done
    WAIT ok 77-rect sel:embed
    WAIT ok 79-rect sel:embed
    WAIT ok 81-card-open: load done
    WAIT ok 82-rect sel:embed
    CHECK ok 83-plugins: plugin-containers: 5526:S (at most 1)
    CHECK ok 84-plugin: plugin-container 5526: alive (state S, cpu ticks 833 to 840)
    WAIT ok 85-launch: load done
    WAIT ok 87-rect sel:embed
    WAIT ok 89-rect sel:embed
    WAIT ok 91-card-open: load done
    WAIT ok 92-rect sel:embed
    CHECK ok 93-plugins: plugin-containers: 5526:S (at most 1)
    CHECK ok 94-plugin: plugin-container 5526: alive (state S, cpu ticks 933 to 940)
    WAIT ok 95-launch: load done
    WAIT ok 97-rect sel:embed
    WAIT ok 99-rect sel:embed
    WAIT ok 101-card-open: load done
    WAIT ok 102-rect sel:embed
    CHECK ok 103-plugins: plugin-containers: 5526:S (at most 1)
    CHECK ok 104-plugin: plugin-container 5526: alive (state S, cpu ticks 1035 to 1042)
    WAIT ok 105-launch: load done
    WAIT ok 107-rect sel:embed
    WAIT ok 109-rect sel:embed
    WAIT ok 111-card-open: load done
    WAIT ok 112-rect sel:embed
    CHECK ok 113-plugins: plugin-containers: 5526:S (at most 1)
    CHECK ok 114-plugin: plugin-container 5526: alive (state R, cpu ticks 1138 to 1145)
    WAIT ok 115-launch: load done
    WAIT ok 117-rect sel:embed
    WAIT ok 119-rect sel:embed
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect sel:embed
    CHECK ok 123-plugins: plugin-containers: 5526:S (at most 1)
    CHECK ok 124-plugin: plugin-container 5526: alive (state S, cpu ticks 1243 to 1251)
    WAIT ok 125-launch: load done
    WAIT ok 127-rect sel:embed
    WAIT ok 129-rect sel:embed
    WAIT ok 131-card-open: load done
    WAIT ok 132-rect sel:embed
    CHECK ok 133-plugins: plugin-containers: 5526:S (at most 1)
    CHECK ok 134-plugin: plugin-container 5526: alive (state S, cpu ticks 1350 to 1357)
    WAIT ok 135-launch: load done
    WAIT ok 137-rect sel:embed
    WAIT ok 139-rect sel:embed
    WAIT ok 141-card-open: load done
    WAIT ok 142-rect sel:embed
    CHECK ok 143-plugins: plugin-containers: 5526:S (at most 1)
    CHECK ok 144-plugin: plugin-container 5526: alive (state S, cpu ticks 1457 to 1464)
    WAIT ok 145-launch: load done
    WAIT ok 147-rect sel:embed
    WAIT ok 149-rect sel:embed
    WAIT ok 151-card-open: load done
    WAIT ok 152-rect sel:embed
    CHECK ok 153-plugins: plugin-containers: 5526:S (at most 1)
    CHECK ok 154-plugin: plugin-container 5526: alive (state S, cpu ticks 1562 to 1569)
    WAIT ok 155-launch: load done
    WAIT ok 157-rect sel:embed
    WAIT ok 159-rect sel:embed
    WAIT ok 161-card-open: load done
    WAIT ok 162-rect sel:embed
    CHECK ok 163-plugins: plugin-containers: 5526:S (at most 1)
    CHECK ok 164-plugin: plugin-container 5526: alive (state S, cpu ticks 1667 to 1674)
    WAIT ok 165-launch: load done
    WAIT ok 167-rect sel:embed
    WAIT ok 169-rect sel:embed
    WAIT ok 171-card-open: load done
    WAIT ok 172-rect sel:embed
    CHECK ok 173-plugins: plugin-containers: 5526:S (at most 1)
    CHECK ok 174-plugin: plugin-container 5526: alive (state S, cpu ticks 1775 to 1782)
    WAIT ok 175-launch: load done
    WAIT ok 177-rect sel:embed
    WAIT ok 179-rect sel:embed
    WAIT ok 181-card-open: load done
    WAIT ok 182-rect sel:embed
    CHECK ok 183-plugins: plugin-containers: 5526:S (at most 1)
    CHECK ok 184-plugin: plugin-container 5526: alive (state S, cpu ticks 1884 to 1890)
    WAIT ok 185-launch: load done
    WAIT ok 187-rect sel:embed
    WAIT ok 189-rect sel:embed
    WAIT ok 191-card-open: load done
    WAIT ok 192-rect sel:embed
    CHECK ok 193-plugins: plugin-containers: 5526:S (at most 1)
    CHECK ok 194-plugin: plugin-container 5526: alive (state S, cpu ticks 1996 to 2003)
    WAIT ok 195-launch: load done
    WAIT ok 197-rect sel:embed
    WAIT ok 199-rect sel:embed
    WAIT ok 201-card-open: load done
    WAIT ok 202-rect sel:embed
    CHECK ok 203-plugins: plugin-containers: 5526:S (at most 1)
    CHECK ok 204-plugin: plugin-container 5526: alive (state S, cpu ticks 2103 to 2109)
    WAIT ok 205-launch: load done
    WAIT ok 207-rect sel:embed
    WAIT ok 209-rect sel:embed
    WAIT ok 211-card-open: load done
    WAIT ok 212-rect sel:embed
    CHECK ok 213-plugins: plugin-containers: 5526:S (at most 1)
    CHECK ok 214-plugin: plugin-container 5526: alive (state S, cpu ticks 2215 to 2222)
    CHECK ok 215-rss-within: the daemon's resident memory 131052 kB, -2656 kB from the mark (at most 10240)
    CHECK ok 217-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### mochi / flash-life-cycles-tone — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect sel:embed
    CHECK ok 13-plugin: plugin-container 17126: alive (state S, cpu ticks 138 to 186)
    CHECK ok 14-audio: the movie's audio: open running audible
    WAIT ok 15-launch: load done
    WAIT ok 17-rect sel:embed
    WAIT ok 19-rect sel:embed
    WAIT ok 21-card-open: load done
    WAIT ok 22-rect sel:embed
    CHECK ok 23-plugins: plugin-containers: 17126:S (at most 1)
    CHECK ok 24-plugin: plugin-container 17126: alive (state S, cpu ticks 361 to 401)
    CHECK ok 25-audio: the movie's audio: open running audible
    WAIT ok 27-launch: load done
    WAIT ok 29-rect sel:embed
    WAIT ok 31-rect sel:embed
    WAIT ok 33-card-open: load done
    WAIT ok 34-rect sel:embed
    CHECK ok 35-plugins: plugin-containers: 17126:S (at most 1)
    CHECK ok 36-plugin: plugin-container 17126: alive (state S, cpu ticks 582 to 630)
    CHECK ok 37-audio: the movie's audio: open running audible
    WAIT ok 38-launch: load done
    WAIT ok 40-rect sel:embed
    WAIT ok 42-rect sel:embed
    WAIT ok 44-card-open: load done
    WAIT ok 45-rect sel:embed
    CHECK ok 46-plugins: plugin-containers: 17126:S (at most 1)
    CHECK ok 47-plugin: plugin-container 17126: alive (state R, cpu ticks 809 to 855)
    CHECK ok 48-audio: the movie's audio: open running audible
    WAIT ok 49-launch: load done
    WAIT ok 51-rect sel:embed
    WAIT ok 53-rect sel:embed
    WAIT ok 55-card-open: load done
    WAIT ok 56-rect sel:embed
    CHECK ok 57-plugins: plugin-containers: 17126:R (at most 1)
    CHECK ok 58-plugin: plugin-container 17126: alive (state S, cpu ticks 1053 to 1101)
    CHECK ok 59-audio: the movie's audio: open running audible
    WAIT ok 60-launch: load done
    WAIT ok 62-rect sel:embed
    WAIT ok 64-rect sel:embed
    WAIT ok 66-card-open: load done
    WAIT ok 67-rect sel:embed
    CHECK ok 68-plugins: plugin-containers: 17126:S (at most 1)
    CHECK ok 69-plugin: plugin-container 17126: alive (state S, cpu ticks 1303 to 1352)
    CHECK ok 70-audio: the movie's audio: open running audible
    WAIT ok 71-launch: load done
    WAIT ok 73-rect sel:embed
    WAIT ok 75-rect sel:embed
    WAIT ok 77-card-open: load done
    WAIT ok 78-rect sel:embed
    CHECK ok 79-plugins: plugin-containers: 17126:S (at most 1)
    CHECK ok 80-plugin: plugin-container 17126: alive (state S, cpu ticks 1565 to 1609)
    CHECK ok 81-audio: the movie's audio: open running audible
    WAIT ok 82-launch: load done
    WAIT ok 84-rect sel:embed
    WAIT ok 86-rect sel:embed
    WAIT ok 88-card-open: load done
    WAIT ok 89-rect sel:embed
    CHECK ok 90-plugins: plugin-containers: 17126:R (at most 1)
    CHECK ok 91-plugin: plugin-container 17126: alive (state S, cpu ticks 1834 to 1882)
    CHECK ok 92-audio: the movie's audio: open running audible
    WAIT ok 93-launch: load done
    WAIT ok 95-rect sel:embed
    WAIT ok 97-rect sel:embed
    WAIT ok 99-card-open: load done
    WAIT ok 100-rect sel:embed
    CHECK ok 101-plugins: plugin-containers: 17126:R (at most 1)
    CHECK ok 102-plugin: plugin-container 17126: alive (state S, cpu ticks 2123 to 2171)
    CHECK ok 103-audio: the movie's audio: open running audible
    WAIT ok 104-launch: load done
    WAIT ok 106-rect sel:embed
    WAIT ok 108-rect sel:embed
    WAIT ok 110-card-open: load done
    WAIT ok 111-rect sel:embed
    CHECK ok 112-plugins: plugin-containers: 17126:S (at most 1)
    CHECK ok 113-plugin: plugin-container 17126: alive (state S, cpu ticks 2409 to 2457)
    CHECK ok 114-audio: the movie's audio: open running audible
    WAIT ok 115-launch: load done
    WAIT ok 117-rect sel:embed
    WAIT ok 119-rect sel:embed
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect sel:embed
    CHECK ok 123-plugins: plugin-containers: 17126:R (at most 1)
    CHECK ok 124-plugin: plugin-container 17126: alive (state S, cpu ticks 2711 to 2758)
    CHECK ok 125-audio: the movie's audio: open running audible
    WAIT ok 126-launch: load done
    WAIT ok 128-rect sel:embed
    WAIT ok 130-rect sel:embed
    WAIT ok 132-card-open: load done
    WAIT ok 133-rect sel:embed
    CHECK ok 134-plugins: plugin-containers: 17126:S (at most 1)
    CHECK ok 135-plugin: plugin-container 17126: alive (state S, cpu ticks 3015 to 3064)
    CHECK ok 136-audio: the movie's audio: open running audible
    WAIT ok 137-launch: load done
    WAIT ok 139-rect sel:embed
    WAIT ok 141-rect sel:embed
    WAIT ok 143-card-open: load done
    WAIT ok 144-rect sel:embed
    CHECK ok 145-plugins: plugin-containers: 17126:S (at most 1)
    CHECK ok 146-plugin: plugin-container 17126: alive (state S, cpu ticks 3323 to 3371)
    CHECK ok 147-audio: the movie's audio: open running audible
    WAIT ok 148-launch: load done
    WAIT ok 150-rect sel:embed
    WAIT ok 152-rect sel:embed
    WAIT ok 154-card-open: load done
    WAIT ok 155-rect sel:embed
    CHECK ok 156-plugins: plugin-containers: 17126:S (at most 1)
    CHECK ok 157-plugin: plugin-container 17126: alive (state R, cpu ticks 3640 to 3687)
    CHECK ok 158-audio: the movie's audio: open running audible
    WAIT ok 159-launch: load done
    WAIT ok 161-rect sel:embed
    WAIT ok 163-rect sel:embed
    WAIT ok 165-card-open: load done
    WAIT ok 166-rect sel:embed
    CHECK ok 167-plugins: plugin-containers: 17126:S (at most 1)
    CHECK ok 168-plugin: plugin-container 17126: alive (state S, cpu ticks 3967 to 4016)
    CHECK ok 169-audio: the movie's audio: open running audible
    WAIT ok 170-launch: load done
    WAIT ok 172-rect sel:embed
    WAIT ok 174-rect sel:embed
    WAIT ok 176-card-open: load done
    WAIT ok 177-rect sel:embed
    CHECK ok 178-plugins: plugin-containers: 17126:S (at most 1)
    CHECK ok 179-plugin: plugin-container 17126: alive (state S, cpu ticks 4308 to 4356)
    CHECK ok 180-audio: the movie's audio: open running audible
    WAIT ok 181-launch: load done
    WAIT ok 183-rect sel:embed
    WAIT ok 185-rect sel:embed
    WAIT ok 187-card-open: load done
    WAIT ok 188-rect sel:embed
    CHECK ok 189-plugins: plugin-containers: 17126:S (at most 1)
    CHECK ok 190-plugin: plugin-container 17126: alive (state S, cpu ticks 4665 to 4713)
    CHECK ok 191-audio: the movie's audio: open running audible
    WAIT ok 192-launch: load done
    WAIT ok 194-rect sel:embed
    WAIT ok 196-rect sel:embed
    WAIT ok 198-card-open: load done
    WAIT ok 199-rect sel:embed
    CHECK ok 200-plugins: plugin-containers: 17126:S (at most 1)
    CHECK ok 201-plugin: plugin-container 17126: alive (state S, cpu ticks 5023 to 5074)
    CHECK ok 202-audio: the movie's audio: open running audible
    WAIT ok 203-launch: load done
    WAIT ok 205-rect sel:embed
    WAIT ok 207-rect sel:embed
    WAIT ok 209-card-open: load done
    WAIT ok 210-rect sel:embed
    CHECK ok 211-plugins: plugin-containers: 17126:S (at most 1)
    CHECK ok 212-plugin: plugin-container 17126: alive (state S, cpu ticks 5409 to 5459)
    CHECK ok 213-audio: the movie's audio: open running audible
    WAIT ok 214-launch: load done
    WAIT ok 216-rect sel:embed
    WAIT ok 218-rect sel:embed
    WAIT ok 220-card-open: load done
    WAIT ok 221-rect sel:embed
    CHECK ok 222-plugins: plugin-containers: 17126:S (at most 1)
    CHECK ok 223-plugin: plugin-container 17126: alive (state S, cpu ticks 5701 to 5747)
    CHECK ok 224-audio: the movie's audio: open running audible
    WAIT ok 225-launch: load done
    WAIT ok 227-rect sel:embed
    WAIT ok 229-rect sel:embed
    WAIT ok 231-card-open: load done
    WAIT ok 232-rect sel:embed
    CHECK ok 233-plugins: plugin-containers: 17126:S (at most 1)
    CHECK ok 234-plugin: plugin-container 17126: alive (state S, cpu ticks 5939 to 5986)
    CHECK ok 235-audio: the movie's audio: open running audible
    CHECK ok 236-rss-within: the daemon's resident memory 125116 kB, -1428 kB from the mark (at most 10240)
    CHECK ok 238-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 239-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### mojo / flash-life-cycles-game — fail

    mojo card on http://192.168.1.245:8097/title/bloxorz: connected at +1 s, load done at +8 s, 28 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_
    WAIT ok 12-rect m
    CHECK ok 13-plugin: plugin-container 29796: alive (state S, cpu ticks 173 to 240)
    WAIT ok 14-launch: load done
    WAIT ok 16-rect m
    WAIT ok 18-rect m
    WAIT ok 20-card-open: load done
    WAIT ok 21-rect m
    CHECK ok 22-plugins: plugin-containers: 29796:S (at most 1)
    CHECK ok 23-plugin: plugin-container 29796: alive (state S, cpu ticks 705 to 757)
    WAIT ok 25-launch: load done
    WAIT ok 27-rect m
    WAIT ok 29-rect m
    WAIT ok 31-card-open: load done
    WAIT ok 32-rect m
    CHECK ok 33-plugins: plugin-containers: 29796:S (at most 1)
    CHECK ok 34-plugin: plugin-container 29796: alive (state R, cpu ticks 1356 to 1415)
    WAIT ok 35-launch: load done
    WAIT ok 37-rect m
    WAIT ok 39-rect m
    WAIT ok 41-card-open: load done
    WAIT ok 42-rect m
    CHECK ok 43-plugins: plugin-containers: 29796:S (at most 1)
    CHECK ok 44-plugin: plugin-container 29796: alive (state R, cpu ticks 1967 to 2028)
    WAIT ok 45-launch: load done
    WAIT ok 47-rect m
    WAIT ok 49-rect m
    WAIT ok 51-card-open: load done
    WAIT ok 52-rect m
    CHECK ok 53-plugins: plugin-containers: 29796:R (at most 1)
    CHECK ok 54-plugin: plugin-container 29796: alive (state S, cpu ticks 2670 to 2731)
    WAIT ok 55-launch: load done
    WAIT ok 57-rect m
    WAIT ok 59-rect m
    WAIT ok 61-card-open: load done
    WAIT ok 62-rect m
    CHECK ok 63-plugins: plugin-containers: 29796:S (at most 1)
    CHECK ok 64-plugin: plugin-container 29796: alive (state S, cpu ticks 3473 to 3533)
    WAIT ok 65-launch: load done
    WAIT ok 67-rect m
    WAIT ok 69-rect m
    WAIT ok 71-card-open: load done
    WAIT ok 72-rect m
    CHECK ok 73-plugins: plugin-containers: 29796:S (at most 1)
    CHECK ok 74-plugin: plugin-container 29796: alive (state S, cpu ticks 4313 to 4369)
    WAIT ok 75-launch: load done
    WAIT ok 77-rect m
    WAIT ok 79-rect m
    WAIT ok 81-card-open: load done
    WAIT ok 82-rect m
    CHECK ok 83-plugins: plugin-containers: 29796:S (at most 1)
    CHECK ok 84-plugin: plugin-container 29796: alive (state S, cpu ticks 4685 to 4741)
    WAIT ok 85-launch: load done
    WAIT ok 87-rect m
    WAIT ok 89-rect m
    WAIT ok 91-card-open: load done
    WAIT ok 92-rect m
    CHECK ok 93-plugins: plugin-containers: 29796:S (at most 1)
    CHECK ok 94-plugin: plugin-container 29796: alive (state S, cpu ticks 5070 to 5133)
    WAIT ok 95-launch: load done
    WAIT ok 97-rect m
    WAIT ok 99-rect m
    WAIT ok 101-card-open: load done
    WAIT ok 102-rect m
    CHECK ok 103-plugins: plugin-containers: 29796:S (at most 1)
    CHECK ok 104-plugin: plugin-container 29796: alive (state R, cpu ticks 5482 to 5536)
    WAIT ok 105-launch: load done
    WAIT ok 107-rect m
    WAIT ok 109-rect m
    WAIT ok 111-card-open: load done
    WAIT ok 112-rect m
    CHECK ok 113-plugins: plugin-containers: 29796:S (at most 1)
    CHECK ok 114-plugin: plugin-container 29796: alive (state S, cpu ticks 5951 to 6014)
    WAIT ok 115-launch: load done
    WAIT ok 117-rect m
    WAIT ok 119-rect m
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect m
    CHECK ok 123-plugins: plugin-containers: 29796:S (at most 1)
    CHECK ok 124-plugin: plugin-container 29796: alive (state S, cpu ticks 6357 to 6419)
    WAIT ok 125-launch: load done
    WAIT ok 127-rect m
    WAIT ok 129-rect m
    WAIT ok 131-card-open: load done
    WAIT ok 132-rect m
    CHECK ok 133-plugins: plugin-containers: 29796:S (at most 1)
    CHECK ok 134-plugin: plugin-container 29796: alive (state S, cpu ticks 6902 to 6963)
    WAIT ok 135-launch: load done
    WAIT ok 137-rect m
    WAIT ok 139-rect m
    WAIT ok 141-card-open: load done
    WAIT ok 142-rect m
    CHECK ok 143-plugins: plugin-containers: 29796:S (at most 1)
    CHECK ok 144-plugin: plugin-container 29796: alive (state S, cpu ticks 7499 to 7561)
    WAIT ok 145-launch: load done
    WAIT ok 147-rect m
    WAIT ok 149-rect m
    WAIT ok 151-card-open: load done
    WAIT ok 152-rect m
    CHECK ok 153-plugins: plugin-containers: 29796:S (at most 1)
    CHECK ok 154-plugin: plugin-container 29796: alive (state S, cpu ticks 8136 to 8195)
    WAIT ok 155-launch: load done
    WAIT ok 157-rect m
    WAIT ok 159-rect m
    WAIT ok 161-card-open: load done
    WAIT ok 162-rect m
    CHECK ok 163-plugins: plugin-containers: 29796:S (at most 1)
    CHECK ok 164-plugin: plugin-container 29796: alive (state S, cpu ticks 8793 to 8847)
    WAIT ok 165-launch: load done
    WAIT ok 167-rect m
    WAIT ok 169-rect m
    WAIT ok 171-card-open: load done
    WAIT ok 172-rect m
    CHECK ok 173-plugins: plugin-containers: 29796:S (at most 1)
    CHECK ok 174-plugin: plugin-container 29796: alive (state S, cpu ticks 9552 to 9614)
    WAIT ok 175-launch: load done
    WAIT ok 177-rect m
    WAIT ok 179-rect m
    WAIT ok 181-card-open: load done
    WAIT ok 182-rect m
    CHECK ok 183-plugins: plugin-containers: 29796:S (at most 1)
    CHECK ok 184-plugin: plugin-container 29796: alive (state S, cpu ticks 10291 to 10352)
    WAIT ok 185-launch: load done
    WAIT ok 187-rect m
    WAIT ok 189-rect m
    WAIT ok 191-card-open: load done
    WAIT ok 192-rect m
    CHECK ok 193-plugins: plugin-containers: 29796:R (at most 1)
    CHECK ok 194-plugin: plugin-container 29796: alive (state S, cpu ticks 11086 to 11137)
    WAIT ok 195-launch: load done
    WAIT ok 197-rect m
    WAIT ok 199-rect m
    WAIT ok 201-card-open: load done
    WAIT ok 202-rect m
    CHECK ok 203-plugins: plugin-containers: 29796:S (at most 1)
    CHECK ok 204-plugin: plugin-container 29796: alive (state R, cpu ticks 12136 to 12190)
    WAIT ok 205-launch: load done
    WAIT ok 207-rect m
    WAIT ok 209-rect m
    WAIT ok 211-card-open: load done
    WAIT ok 212-rect m
    CHECK ok 213-plugins: plugin-containers: 29796:S (at most 1)
    CHECK ok 214-plugin: plugin-container 29796: alive (state S, cpu ticks 13269 to 13321)
    CHECK FAIL 215-rss-within: the daemon is another process than at the mark (process 29541, marked 30631)
    CHECK ok 217-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### mojo / flash-life-cycles-instr — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +1 s, load done at +7 s, 11 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (
    WAIT ok 12-rect sel:embed
    CHECK ok 13-plugin: plugin-container 14873: alive (state S, cpu ticks 97 to 104)
    WAIT ok 14-launch: load done
    WAIT ok 16-rect sel:embed
    WAIT ok 18-rect sel:embed
    WAIT ok 20-card-open: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 14873:S (at most 1)
    CHECK ok 23-plugin: plugin-container 14873: alive (state S, cpu ticks 178 to 183)
    WAIT ok 25-launch: load done
    WAIT ok 27-rect sel:embed
    WAIT ok 29-rect sel:embed
    WAIT ok 31-card-open: load done
    WAIT ok 32-rect sel:embed
    CHECK ok 33-plugins: plugin-containers: 14873:S (at most 1)
    CHECK ok 34-plugin: plugin-container 14873: alive (state S, cpu ticks 289 to 296)
    WAIT ok 35-launch: load done
    WAIT ok 37-rect sel:embed
    WAIT ok 39-rect sel:embed
    WAIT ok 41-card-open: load done
    WAIT ok 42-rect sel:embed
    CHECK ok 43-plugins: plugin-containers: 14873:S (at most 1)
    CHECK ok 44-plugin: plugin-container 14873: alive (state S, cpu ticks 377 to 385)
    WAIT ok 45-launch: load done
    WAIT ok 47-rect sel:embed
    WAIT ok 49-rect sel:embed
    WAIT ok 51-card-open: load done
    WAIT ok 52-rect sel:embed
    CHECK ok 53-plugins: plugin-containers: 14873:S (at most 1)
    CHECK ok 54-plugin: plugin-container 14873: alive (state S, cpu ticks 466 to 473)
    WAIT ok 55-launch: load done
    WAIT ok 57-rect sel:embed
    WAIT ok 59-rect sel:embed
    WAIT ok 61-card-open: load done
    WAIT ok 62-rect sel:embed
    CHECK ok 63-plugins: plugin-containers: 14873:S (at most 1)
    CHECK ok 64-plugin: plugin-container 14873: alive (state S, cpu ticks 572 to 579)
    WAIT ok 65-launch: load done
    WAIT ok 67-rect sel:embed
    WAIT ok 69-rect sel:embed
    WAIT ok 71-card-open: load done
    WAIT ok 72-rect sel:embed
    CHECK ok 73-plugins: plugin-containers: 14873:S (at most 1)
    CHECK ok 74-plugin: plugin-container 14873: alive (state S, cpu ticks 680 to 686)
    WAIT ok 75-launch: load done
    WAIT ok 77-rect sel:embed
    WAIT ok 79-rect sel:embed
    WAIT ok 81-card-open: load done
    WAIT ok 82-rect sel:embed
    CHECK ok 83-plugins: plugin-containers: 14873:S (at most 1)
    CHECK ok 84-plugin: plugin-container 14873: alive (state S, cpu ticks 768 to 774)
    WAIT ok 85-launch: load done
    WAIT ok 87-rect sel:embed
    WAIT ok 89-rect sel:embed
    WAIT ok 91-card-open: load done
    WAIT ok 92-rect sel:embed
    CHECK ok 93-plugins: plugin-containers: 14873:S (at most 1)
    CHECK ok 94-plugin: plugin-container 14873: alive (state S, cpu ticks 882 to 889)
    WAIT ok 95-launch: load done
    WAIT ok 97-rect sel:embed
    WAIT ok 99-rect sel:embed
    WAIT ok 101-card-open: load done
    WAIT ok 102-rect sel:embed
    CHECK ok 103-plugins: plugin-containers: 14873:S (at most 1)
    CHECK ok 104-plugin: plugin-container 14873: alive (state S, cpu ticks 995 to 1002)
    WAIT ok 105-launch: load done
    WAIT ok 107-rect sel:embed
    WAIT ok 109-rect sel:embed
    WAIT ok 111-card-open: load done
    WAIT ok 112-rect sel:embed
    CHECK ok 113-plugins: plugin-containers: 14873:S (at most 1)
    CHECK ok 114-plugin: plugin-container 14873: alive (state S, cpu ticks 1107 to 1114)
    WAIT ok 115-launch: load done
    WAIT ok 117-rect sel:embed
    WAIT ok 119-rect sel:embed
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect sel:embed
    CHECK ok 123-plugins: plugin-containers: 14873:S (at most 1)
    CHECK ok 124-plugin: plugin-container 14873: alive (state S, cpu ticks 1213 to 1221)
    WAIT ok 125-launch: load done
    WAIT ok 127-rect sel:embed
    WAIT ok 129-rect sel:embed
    WAIT ok 131-card-open: load done
    WAIT ok 132-rect sel:embed
    CHECK ok 133-plugins: plugin-containers: 14873:S (at most 1)
    CHECK ok 134-plugin: plugin-container 14873: alive (state S, cpu ticks 1333 to 1340)
    WAIT ok 135-launch: load done
    WAIT ok 137-rect sel:embed
    WAIT ok 139-rect sel:embed
    WAIT ok 141-card-open: load done
    WAIT ok 142-rect sel:embed
    CHECK ok 143-plugins: plugin-containers: 14873:S (at most 1)
    CHECK ok 144-plugin: plugin-container 14873: alive (state S, cpu ticks 1454 to 1461)
    WAIT ok 145-launch: load done
    WAIT ok 147-rect sel:embed
    WAIT ok 149-rect sel:embed
    WAIT ok 151-card-open: load done
    WAIT ok 152-rect sel:embed
    CHECK ok 153-plugins: plugin-containers: 14873:S (at most 1)
    CHECK ok 154-plugin: plugin-container 14873: alive (state S, cpu ticks 1572 to 1579)
    WAIT ok 155-launch: load done
    WAIT ok 157-rect sel:embed
    WAIT ok 159-rect sel:embed
    WAIT ok 161-card-open: load done
    WAIT ok 162-rect sel:embed
    CHECK ok 163-plugins: plugin-containers: 14873:S (at most 1)
    CHECK ok 164-plugin: plugin-container 14873: alive (state S, cpu ticks 1688 to 1695)
    WAIT ok 165-launch: load done
    WAIT ok 167-rect sel:embed
    WAIT ok 169-rect sel:embed
    WAIT ok 171-card-open: load done
    WAIT ok 172-rect sel:embed
    CHECK ok 173-plugins: plugin-containers: 14873:S (at most 1)
    CHECK ok 174-plugin: plugin-container 14873: alive (state S, cpu ticks 1812 to 1819)
    WAIT ok 175-launch: load done
    WAIT ok 177-rect sel:embed
    WAIT ok 179-rect sel:embed
    WAIT ok 181-card-open: load done
    WAIT ok 182-rect sel:embed
    CHECK ok 183-plugins: plugin-containers: 14873:S (at most 1)
    CHECK ok 184-plugin: plugin-container 14873: alive (state S, cpu ticks 1931 to 1939)
    WAIT ok 185-launch: load done
    WAIT ok 187-rect sel:embed
    WAIT ok 189-rect sel:embed
    WAIT ok 191-card-open: load done
    WAIT ok 192-rect sel:embed
    CHECK ok 193-plugins: plugin-containers: 14873:S (at most 1)
    CHECK ok 194-plugin: plugin-container 14873: alive (state S, cpu ticks 2049 to 2056)
    WAIT ok 195-launch: load done
    WAIT ok 197-rect sel:embed
    WAIT ok 199-rect sel:embed
    WAIT ok 201-card-open: load done
    WAIT ok 202-rect sel:embed
    CHECK ok 203-plugins: plugin-containers: 14873:S (at most 1)
    CHECK ok 204-plugin: plugin-container 14873: alive (state S, cpu ticks 2170 to 2177)
    WAIT ok 205-launch: load done
    WAIT ok 207-rect sel:embed
    WAIT ok 209-rect sel:embed
    WAIT ok 211-card-open: load done
    WAIT ok 212-rect sel:embed
    CHECK ok 213-plugins: plugin-containers: 14873:S (at most 1)
    CHECK ok 214-plugin: plugin-container 14873: alive (state S, cpu ticks 2296 to 2303)
    CHECK ok 215-rss-within: the daemon's resident memory 128880 kB, -28948 kB from the mark (at most 10240)
    CHECK ok 217-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### mojo / flash-life-cycles-tone — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +8 s, 19 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect sel:embed
    CHECK ok 13-plugin: plugin-container 28736: alive (state S, cpu ticks 135 to 183)
    CHECK ok 14-audio: the movie's audio: open running audible
    WAIT ok 15-launch: load done
    WAIT ok 17-rect sel:embed
    WAIT ok 19-rect sel:embed
    WAIT ok 21-card-open: load done
    WAIT ok 22-rect sel:embed
    CHECK ok 23-plugins: plugin-containers: 28736:R (at most 1)
    CHECK ok 24-plugin: plugin-container 28736: alive (state S, cpu ticks 424 to 473)
    CHECK ok 25-audio: the movie's audio: open running audible
    WAIT ok 27-launch: load done
    WAIT ok 29-rect sel:embed
    WAIT ok 31-rect sel:embed
    WAIT ok 33-card-open: load done
    WAIT ok 34-rect sel:embed
    CHECK ok 35-plugins: plugin-containers: 28736:S (at most 1)
    CHECK ok 36-plugin: plugin-container 28736: alive (state S, cpu ticks 735 to 783)
    CHECK ok 37-audio: the movie's audio: open running audible
    WAIT ok 38-launch: load done
    WAIT ok 40-rect sel:embed
    WAIT ok 42-rect sel:embed
    WAIT ok 44-card-open: load done
    WAIT ok 45-rect sel:embed
    CHECK ok 46-plugins: plugin-containers: 28736:S (at most 1)
    CHECK ok 47-plugin: plugin-container 28736: alive (state R, cpu ticks 1032 to 1076)
    CHECK ok 48-audio: the movie's audio: open running audible
    WAIT ok 49-launch: load done
    WAIT ok 51-rect sel:embed
    WAIT ok 53-rect sel:embed
    WAIT ok 55-card-open: load done
    WAIT ok 56-rect sel:embed
    CHECK ok 57-plugins: plugin-containers: 28736:S (at most 1)
    CHECK ok 58-plugin: plugin-container 28736: alive (state S, cpu ticks 1367 to 1416)
    CHECK ok 59-audio: the movie's audio: open running audible
    WAIT ok 60-launch: load done
    WAIT ok 62-rect sel:embed
    WAIT ok 64-rect sel:embed
    WAIT ok 66-card-open: load done
    WAIT ok 67-rect sel:embed
    CHECK ok 68-plugins: plugin-containers: 28736:R (at most 1)
    CHECK ok 69-plugin: plugin-container 28736: alive (state S, cpu ticks 1699 to 1747)
    CHECK ok 70-audio: the movie's audio: open running audible
    WAIT ok 71-launch: load done
    WAIT ok 73-rect sel:embed
    WAIT ok 75-rect sel:embed
    WAIT ok 77-card-open: load done
    WAIT ok 78-rect sel:embed
    CHECK ok 79-plugins: plugin-containers: 28736:S (at most 1)
    CHECK ok 80-plugin: plugin-container 28736: alive (state S, cpu ticks 2047 to 2095)
    CHECK ok 81-audio: the movie's audio: open running audible
    WAIT ok 82-launch: load done
    WAIT ok 84-rect sel:embed
    WAIT ok 86-rect sel:embed
    WAIT ok 88-card-open: load done
    WAIT ok 89-rect sel:embed
    CHECK ok 90-plugins: plugin-containers: 28736:R (at most 1)
    CHECK ok 91-plugin: plugin-container 28736: alive (state S, cpu ticks 2415 to 2461)
    CHECK ok 92-audio: the movie's audio: open running audible
    WAIT ok 93-launch: load done
    WAIT ok 95-rect sel:embed
    WAIT ok 97-rect sel:embed
    WAIT ok 99-card-open: load done
    WAIT ok 100-rect sel:embed
    CHECK ok 101-plugins: plugin-containers: 28736:S (at most 1)
    CHECK ok 102-plugin: plugin-container 28736: alive (state S, cpu ticks 2804 to 2852)
    CHECK ok 103-audio: the movie's audio: open running audible
    WAIT ok 104-launch: load done
    WAIT ok 106-rect sel:embed
    WAIT ok 108-rect sel:embed
    WAIT ok 110-card-open: load done
    WAIT ok 111-rect sel:embed
    CHECK ok 112-plugins: plugin-containers: 28736:S (at most 1)
    CHECK ok 113-plugin: plugin-container 28736: alive (state R, cpu ticks 3203 to 3251)
    CHECK ok 114-audio: the movie's audio: open running audible
    WAIT ok 115-launch: load done
    WAIT ok 117-rect sel:embed
    WAIT ok 119-rect sel:embed
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect sel:embed
    CHECK ok 123-plugins: plugin-containers: 28736:S (at most 1)
    CHECK ok 124-plugin: plugin-container 28736: alive (state S, cpu ticks 3617 to 3660)
    CHECK ok 125-audio: the movie's audio: open running audible
    WAIT ok 126-launch: load done
    WAIT ok 128-rect sel:embed
    WAIT ok 130-rect sel:embed
    WAIT ok 132-card-open: load done
    WAIT ok 133-rect sel:embed
    CHECK ok 134-plugins: plugin-containers: 28736:R (at most 1)
    CHECK ok 135-plugin: plugin-container 28736: alive (state S, cpu ticks 4098 to 4145)
    CHECK ok 136-audio: the movie's audio: open running audible
    WAIT ok 137-launch: load done
    WAIT ok 139-rect sel:embed
    WAIT ok 141-rect sel:embed
    WAIT ok 143-card-open: load done
    WAIT ok 144-rect sel:embed
    CHECK ok 145-plugins: plugin-containers: 28736:S (at most 1)
    CHECK ok 146-plugin: plugin-container 28736: alive (state S, cpu ticks 4604 to 4650)
    CHECK ok 147-audio: the movie's audio: open running audible
    WAIT ok 148-launch: load done
    WAIT ok 150-rect sel:embed
    WAIT ok 152-rect sel:embed
    WAIT ok 154-card-open: load done
    WAIT ok 155-rect sel:embed
    CHECK ok 156-plugins: plugin-containers: 28736:S (at most 1)
    CHECK ok 157-plugin: plugin-container 28736: alive (state S, cpu ticks 5154 to 5203)
    CHECK ok 158-audio: the movie's audio: open running audible
    WAIT ok 159-launch: load done
    WAIT ok 161-rect sel:embed
    WAIT ok 163-rect sel:embed
    WAIT ok 165-card-open: load done
    WAIT ok 166-rect sel:embed
    CHECK ok 167-plugins: plugin-containers: 28736:S (at most 1)
    CHECK ok 168-plugin: plugin-container 28736: alive (state S, cpu ticks 5699 to 5747)
    CHECK ok 169-audio: the movie's audio: open running audible
    WAIT ok 170-launch: load done
    WAIT ok 172-rect sel:embed
    WAIT ok 174-rect sel:embed
    WAIT ok 176-card-open: load done
    WAIT ok 177-rect sel:embed
    CHECK ok 178-plugins: plugin-containers: 28736:S (at most 1)
    CHECK ok 179-plugin: plugin-container 28736: alive (state S, cpu ticks 5977 to 6025)
    CHECK ok 180-audio: the movie's audio: open running audible
    WAIT ok 181-launch: load done
    WAIT ok 183-rect sel:embed
    WAIT ok 185-rect sel:embed
    WAIT ok 187-card-open: load done
    WAIT ok 188-rect sel:embed
    CHECK ok 189-plugins: plugin-containers: 28736:S (at most 1)
    CHECK ok 190-plugin: plugin-container 28736: alive (state S, cpu ticks 6256 to 6303)
    CHECK ok 191-audio: the movie's audio: open running audible
    WAIT ok 192-launch: load done
    WAIT ok 194-rect sel:embed
    WAIT ok 196-rect sel:embed
    WAIT ok 198-card-open: load done
    WAIT ok 199-rect sel:embed
    CHECK ok 200-plugins: plugin-containers: 28736:S (at most 1)
    CHECK ok 201-plugin: plugin-container 28736: alive (state S, cpu ticks 6531 to 6579)
    CHECK ok 202-audio: the movie's audio: open running audible
    WAIT ok 203-launch: load done
    WAIT ok 205-rect sel:embed
    WAIT ok 207-rect sel:embed
    WAIT ok 209-card-open: load done
    WAIT ok 210-rect sel:embed
    CHECK ok 211-plugins: plugin-containers: 28736:R (at most 1)
    CHECK ok 212-plugin: plugin-container 28736: alive (state S, cpu ticks 6854 to 6903)
    CHECK ok 213-audio: the movie's audio: open running audible
    WAIT ok 214-launch: load done
    WAIT ok 216-rect sel:embed
    WAIT ok 218-rect sel:embed
    WAIT ok 220-card-open: load done
    WAIT ok 221-rect sel:embed
    CHECK ok 222-plugins: plugin-containers: 28736:S (at most 1)
    CHECK ok 223-plugin: plugin-container 28736: alive (state S, cpu ticks 7202 to 7251)
    CHECK ok 224-audio: the movie's audio: open running audible
    WAIT ok 225-launch: load done
    WAIT ok 227-rect sel:embed
    WAIT ok 229-rect sel:embed
    WAIT ok 231-card-open: load done
    WAIT ok 232-rect sel:embed
    CHECK ok 233-plugins: plugin-containers: 28736:S (at most 1)
    CHECK ok 234-plugin: plugin-container 28736: alive (state S, cpu ticks 7541 to 7590)
    CHECK ok 235-audio: the movie's audio: open running audible
    CHECK ok 236-rss-within: the daemon's resident memory 125800 kB, -1728 kB from the mark (at most 10240)
    CHECK ok 238-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 239-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

