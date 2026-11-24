# Finger suite report — 2026-11-24T03:24:12

Shells: enyo. Scripts: 3. 1713 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-life-cycles-game | **fail** | 144 ok, 1 failed | CHECK FAIL 215-rss-within: no reading (marked none, now none); frames: kept/enyo-flash-life-cycles-game-215-rss-within_.jpg | cavekit-flash.md R10 |
| enyo | flash-life-cycles-instr | **fail** | 144 ok, 1 failed | CHECK FAIL 215-rss-within: no reading (marked none, now none); frames: kept/enyo-flash-life-cycles-instr-215-rss-within_.jpg | cavekit-flash.md R10 |
| enyo | flash-life-cycles-tone | **fail** | 165 ok, 1 failed | CHECK FAIL 236-rss-within: no reading (marked none, now none); frames: kept/enyo-flash-life-cycles-tone-236-rss-within_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (02290/705740597) jihad (start) running, process 27056
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (02294/884689633) jihad-mochi (start) running, process 13539
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (02299/70347853) jihad-mojo (start) running, process 19196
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

### enyo / flash-life-cycles-game — fail

    enyo card on http://192.168.1.245:8097/title/bloxorz: connected at +2 s, load done at +9 s, 32 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_
    WAIT ok 12-rect m
    CHECK ok 13-plugin: plugin-container 23525: alive (state S, cpu ticks 160 to 228)
    WAIT ok 14-launch: load done
    WAIT ok 16-rect m
    WAIT ok 18-rect m
    WAIT ok 20-card-open: load done
    WAIT ok 21-rect m
    CHECK ok 22-plugins: plugin-containers: 23525:S (at most 1)
    CHECK ok 23-plugin: plugin-container 23525: alive (state S, cpu ticks 415 to 470)
    WAIT ok 25-launch: load done
    WAIT ok 27-rect m
    WAIT ok 29-rect m
    WAIT ok 31-card-open: load done
    WAIT ok 32-rect m
    CHECK ok 33-plugins: plugin-containers: 23525:S (at most 1)
    CHECK ok 34-plugin: plugin-container 23525: alive (state S, cpu ticks 710 to 762)
    WAIT ok 35-launch: load done
    WAIT ok 37-rect m
    WAIT ok 39-rect m
    WAIT ok 41-card-open: load done
    WAIT ok 42-rect m
    CHECK ok 43-plugins: plugin-containers: 23525:S (at most 1)
    CHECK ok 44-plugin: plugin-container 23525: alive (state S, cpu ticks 969 to 1025)
    WAIT ok 45-launch: load done
    WAIT ok 47-rect m
    WAIT ok 49-rect m
    WAIT ok 51-card-open: load done
    WAIT ok 52-rect m
    CHECK ok 53-plugins: plugin-containers: 23525:S (at most 1)
    CHECK ok 54-plugin: plugin-container 23525: alive (state S, cpu ticks 1256 to 1316)
    WAIT ok 55-launch: load done
    WAIT ok 57-rect m
    WAIT ok 59-rect m
    WAIT ok 61-card-open: load done
    WAIT ok 62-rect m
    CHECK ok 63-plugins: plugin-containers: 23525:S (at most 1)
    CHECK ok 64-plugin: plugin-container 23525: alive (state S, cpu ticks 1541 to 1601)
    WAIT ok 65-launch: load done
    WAIT ok 67-rect m
    WAIT ok 69-rect m
    WAIT ok 71-card-open: load done
    WAIT ok 72-rect m
    CHECK ok 73-plugins: plugin-containers: 23525:S (at most 1)
    CHECK ok 74-plugin: plugin-container 23525: alive (state S, cpu ticks 1825 to 1884)
    WAIT ok 75-launch: load done
    WAIT ok 77-rect m
    WAIT ok 79-rect m
    WAIT ok 81-card-open: load done
    WAIT ok 82-rect m
    CHECK ok 83-plugins: plugin-containers: 23525:S (at most 1)
    CHECK ok 84-plugin: plugin-container 23525: alive (state R, cpu ticks 2139 to 2198)
    WAIT ok 85-launch: load done
    WAIT ok 87-rect m
    WAIT ok 89-rect m
    WAIT ok 91-card-open: load done
    WAIT ok 92-rect m
    CHECK ok 93-plugins: plugin-containers: 23525:S (at most 1)
    CHECK ok 94-plugin: plugin-container 23525: alive (state S, cpu ticks 2435 to 2496)
    WAIT ok 95-launch: load done
    WAIT ok 97-rect m
    WAIT ok 99-rect m
    WAIT ok 101-card-open: load done
    WAIT ok 102-rect m
    CHECK ok 103-plugins: plugin-containers: 23525:S (at most 1)
    CHECK ok 104-plugin: plugin-container 23525: alive (state S, cpu ticks 2741 to 2802)
    WAIT ok 105-launch: load done
    WAIT ok 107-rect m
    WAIT ok 109-rect m
    WAIT ok 111-card-open: load done
    WAIT ok 112-rect m
    CHECK ok 113-plugins: plugin-containers: 23525:S (at most 1)
    CHECK ok 114-plugin: plugin-container 23525: alive (state S, cpu ticks 3051 to 3112)
    WAIT ok 115-launch: load done
    WAIT ok 117-rect m
    WAIT ok 119-rect m
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect m
    CHECK ok 123-plugins: plugin-containers: 23525:S (at most 1)
    CHECK ok 124-plugin: plugin-container 23525: alive (state S, cpu ticks 3381 to 3442)
    WAIT ok 125-launch: load done
    WAIT ok 127-rect m
    WAIT ok 129-rect m
    WAIT ok 131-card-open: load done
    WAIT ok 132-rect m
    CHECK ok 133-plugins: plugin-containers: 23525:S (at most 1)
    CHECK ok 134-plugin: plugin-container 23525: alive (state S, cpu ticks 3739 to 3794)
    WAIT ok 135-launch: load done
    WAIT ok 137-rect m
    WAIT ok 139-rect m
    WAIT ok 141-card-open: load done
    WAIT ok 142-rect m
    CHECK ok 143-plugins: plugin-containers: 23525:S (at most 1)
    CHECK ok 144-plugin: plugin-container 23525: alive (state S, cpu ticks 4103 to 4153)
    WAIT ok 145-launch: load done
    WAIT ok 147-rect m
    WAIT ok 149-rect m
    WAIT ok 151-card-open: load done
    WAIT ok 152-rect m
    CHECK ok 153-plugins: plugin-containers: 23525:R (at most 1)
    CHECK ok 154-plugin: plugin-container 23525: alive (state S, cpu ticks 4501 to 4559)
    WAIT ok 155-launch: load done
    WAIT ok 157-rect m
    WAIT ok 159-rect m
    WAIT ok 161-card-open: load done
    WAIT ok 162-rect m
    CHECK ok 163-plugins: plugin-containers: 23525:S (at most 1)
    CHECK ok 164-plugin: plugin-container 23525: alive (state S, cpu ticks 4874 to 4931)
    WAIT ok 165-launch: load done
    WAIT ok 167-rect m
    WAIT ok 169-rect m
    WAIT ok 171-card-open: load done
    WAIT ok 172-rect m
    CHECK ok 173-plugins: plugin-containers: 23525:R (at most 1)
    CHECK ok 174-plugin: plugin-container 23525: alive (state S, cpu ticks 5266 to 5322)
    WAIT ok 175-launch: load done
    WAIT ok 177-rect m
    WAIT ok 179-rect m
    WAIT ok 181-card-open: load done
    WAIT ok 182-rect m
    CHECK ok 183-plugins: plugin-containers: 23525:S (at most 1)
    CHECK ok 184-plugin: plugin-container 23525: alive (state S, cpu ticks 5636 to 5694)
    WAIT ok 185-launch: load done
    WAIT ok 187-rect m
    WAIT ok 189-rect m
    WAIT ok 191-card-open: load done
    WAIT ok 192-rect m
    CHECK ok 193-plugins: plugin-containers: 23525:S (at most 1)
    CHECK ok 194-plugin: plugin-container 23525: alive (state S, cpu ticks 5919 to 5980)
    WAIT ok 195-launch: load done
    WAIT ok 197-rect m
    WAIT ok 199-rect m
    WAIT ok 201-card-open: load done
    WAIT ok 202-rect m
    CHECK ok 203-plugins: plugin-containers: 23525:S (at most 1)
    CHECK ok 204-plugin: plugin-container 23525: alive (state S, cpu ticks 6208 to 6268)
    WAIT ok 205-launch: load done
    WAIT ok 207-rect m
    WAIT ok 209-rect m
    WAIT ok 211-card-open: load done
    WAIT ok 212-rect m
    CHECK ok 213-plugins: plugin-containers: 23525:S (at most 1)
    CHECK ok 214-plugin: plugin-container 23525: alive (state S, cpu ticks 6531 to 6587)
    CHECK FAIL 215-rss-within: no reading (marked none, now none)
    CHECK ok 217-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### enyo / flash-life-cycles-instr — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +2 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 12-rect sel:embed
    CHECK ok 13-plugin: plugin-container 5046: alive (state S, cpu ticks 95 to 102)
    WAIT ok 14-launch: load done
    WAIT ok 16-rect sel:embed
    WAIT ok 18-rect sel:embed
    WAIT ok 20-card-open: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 5046:S (at most 1)
    CHECK ok 23-plugin: plugin-container 5046: alive (state S, cpu ticks 170 to 177)
    WAIT ok 25-launch: load done
    WAIT ok 27-rect sel:embed
    WAIT ok 29-rect sel:embed
    WAIT ok 31-card-open: load done
    WAIT ok 32-rect sel:embed
    CHECK ok 33-plugins: plugin-containers: 5046:S (at most 1)
    CHECK ok 34-plugin: plugin-container 5046: alive (state S, cpu ticks 242 to 251)
    WAIT ok 35-launch: load done
    WAIT ok 37-rect sel:embed
    WAIT ok 39-rect sel:embed
    WAIT ok 41-card-open: load done
    WAIT ok 42-rect sel:embed
    CHECK ok 43-plugins: plugin-containers: 5046:S (at most 1)
    CHECK ok 44-plugin: plugin-container 5046: alive (state S, cpu ticks 318 to 325)
    WAIT ok 45-launch: load done
    WAIT ok 47-rect sel:embed
    WAIT ok 49-rect sel:embed
    WAIT ok 51-card-open: load done
    WAIT ok 52-rect sel:embed
    CHECK ok 53-plugins: plugin-containers: 5046:S (at most 1)
    CHECK ok 54-plugin: plugin-container 5046: alive (state S, cpu ticks 395 to 402)
    WAIT ok 55-launch: load done
    WAIT ok 57-rect sel:embed
    WAIT ok 59-rect sel:embed
    WAIT ok 61-card-open: load done
    WAIT ok 62-rect sel:embed
    CHECK ok 63-plugins: plugin-containers: 5046:S (at most 1)
    CHECK ok 64-plugin: plugin-container 5046: alive (state S, cpu ticks 468 to 475)
    WAIT ok 65-launch: load done
    WAIT ok 67-rect sel:embed
    WAIT ok 69-rect sel:embed
    WAIT ok 71-card-open: load done
    WAIT ok 72-rect sel:embed
    CHECK ok 73-plugins: plugin-containers: 5046:S (at most 1)
    CHECK ok 74-plugin: plugin-container 5046: alive (state S, cpu ticks 544 to 551)
    WAIT ok 75-launch: load done
    WAIT ok 77-rect sel:embed
    WAIT ok 79-rect sel:embed
    WAIT ok 81-card-open: load done
    WAIT ok 82-rect sel:embed
    CHECK ok 83-plugins: plugin-containers: 5046:S (at most 1)
    CHECK ok 84-plugin: plugin-container 5046: alive (state S, cpu ticks 621 to 628)
    WAIT ok 85-launch: load done
    WAIT ok 87-rect sel:embed
    WAIT ok 89-rect sel:embed
    WAIT ok 91-card-open: load done
    WAIT ok 92-rect sel:embed
    CHECK ok 93-plugins: plugin-containers: 5046:S (at most 1)
    CHECK ok 94-plugin: plugin-container 5046: alive (state S, cpu ticks 698 to 705)
    WAIT ok 95-launch: load done
    WAIT ok 97-rect sel:embed
    WAIT ok 99-rect sel:embed
    WAIT ok 101-card-open: load done
    WAIT ok 102-rect sel:embed
    CHECK ok 103-plugins: plugin-containers: 5046:S (at most 1)
    CHECK ok 104-plugin: plugin-container 5046: alive (state R, cpu ticks 777 to 784)
    WAIT ok 105-launch: load done
    WAIT ok 107-rect sel:embed
    WAIT ok 109-rect sel:embed
    WAIT ok 111-card-open: load done
    WAIT ok 112-rect sel:embed
    CHECK ok 113-plugins: plugin-containers: 5046:S (at most 1)
    CHECK ok 114-plugin: plugin-container 5046: alive (state S, cpu ticks 852 to 858)
    WAIT ok 115-launch: load done
    WAIT ok 117-rect sel:embed
    WAIT ok 119-rect sel:embed
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect sel:embed
    CHECK ok 123-plugins: plugin-containers: 5046:S (at most 1)
    CHECK ok 124-plugin: plugin-container 5046: alive (state S, cpu ticks 937 to 944)
    WAIT ok 125-launch: load done
    WAIT ok 127-rect sel:embed
    WAIT ok 129-rect sel:embed
    WAIT ok 131-card-open: load done
    WAIT ok 132-rect sel:embed
    CHECK ok 133-plugins: plugin-containers: 5046:S (at most 1)
    CHECK ok 134-plugin: plugin-container 5046: alive (state S, cpu ticks 1014 to 1023)
    WAIT ok 135-launch: load done
    WAIT ok 137-rect sel:embed
    WAIT ok 139-rect sel:embed
    WAIT ok 141-card-open: load done
    WAIT ok 142-rect sel:embed
    CHECK ok 143-plugins: plugin-containers: 5046:S (at most 1)
    CHECK ok 144-plugin: plugin-container 5046: alive (state S, cpu ticks 1098 to 1105)
    WAIT ok 145-launch: load done
    WAIT ok 147-rect sel:embed
    WAIT ok 149-rect sel:embed
    WAIT ok 151-card-open: load done
    WAIT ok 152-rect sel:embed
    CHECK ok 153-plugins: plugin-containers: 5046:S (at most 1)
    CHECK ok 154-plugin: plugin-container 5046: alive (state S, cpu ticks 1204 to 1210)
    WAIT ok 155-launch: load done
    WAIT ok 157-rect sel:embed
    WAIT ok 159-rect sel:embed
    WAIT ok 161-card-open: load done
    WAIT ok 162-rect sel:embed
    CHECK ok 163-plugins: plugin-containers: 5046:S (at most 1)
    CHECK ok 164-plugin: plugin-container 5046: alive (state S, cpu ticks 1285 to 1292)
    WAIT ok 165-launch: load done
    WAIT ok 167-rect sel:embed
    WAIT ok 169-rect sel:embed
    WAIT ok 171-card-open: load done
    WAIT ok 172-rect sel:embed
    CHECK ok 173-plugins: plugin-containers: 5046:S (at most 1)
    CHECK ok 174-plugin: plugin-container 5046: alive (state S, cpu ticks 1366 to 1374)
    WAIT ok 175-launch: load done
    WAIT ok 177-rect sel:embed
    WAIT ok 179-rect sel:embed
    WAIT ok 181-card-open: load done
    WAIT ok 182-rect sel:embed
    CHECK ok 183-plugins: plugin-containers: 5046:S (at most 1)
    CHECK ok 184-plugin: plugin-container 5046: alive (state S, cpu ticks 1471 to 1479)
    WAIT ok 185-launch: load done
    WAIT ok 187-rect sel:embed
    WAIT ok 189-rect sel:embed
    WAIT ok 191-card-open: load done
    WAIT ok 192-rect sel:embed
    CHECK ok 193-plugins: plugin-containers: 5046:S (at most 1)
    CHECK ok 194-plugin: plugin-container 5046: alive (state S, cpu ticks 1570 to 1577)
    WAIT ok 195-launch: load done
    WAIT ok 197-rect sel:embed
    WAIT ok 199-rect sel:embed
    WAIT ok 201-card-open: load done
    WAIT ok 202-rect sel:embed
    CHECK ok 203-plugins: plugin-containers: 5046:S (at most 1)
    CHECK ok 204-plugin: plugin-container 5046: alive (state S, cpu ticks 1675 to 1682)
    WAIT ok 205-launch: load done
    WAIT ok 207-rect sel:embed
    WAIT ok 209-rect sel:embed
    WAIT ok 211-card-open: load done
    WAIT ok 212-rect sel:embed
    CHECK ok 213-plugins: plugin-containers: 5046:S (at most 1)
    CHECK ok 214-plugin: plugin-container 5046: alive (state S, cpu ticks 1774 to 1781)
    CHECK FAIL 215-rss-within: no reading (marked none, now none)
    CHECK ok 217-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### enyo / flash-life-cycles-tone — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect sel:embed
    CHECK ok 13-plugin: plugin-container 15976: alive (state S, cpu ticks 129 to 168)
    CHECK ok 14-audio: the movie's audio: open running audible
    WAIT ok 15-launch: load done
    WAIT ok 17-rect sel:embed
    WAIT ok 19-rect sel:embed
    WAIT ok 21-card-open: load done
    WAIT ok 22-rect sel:embed
    CHECK ok 23-plugins: plugin-containers: 15976:S (at most 1)
    CHECK ok 24-plugin: plugin-container 15976: alive (state R, cpu ticks 305 to 351)
    CHECK ok 25-audio: the movie's audio: open running audible
    WAIT ok 27-launch: load done
    WAIT ok 29-rect sel:embed
    WAIT ok 31-rect sel:embed
    WAIT ok 33-card-open: load done
    WAIT ok 34-rect sel:embed
    CHECK ok 35-plugins: plugin-containers: 15976:S (at most 1)
    CHECK ok 36-plugin: plugin-container 15976: alive (state S, cpu ticks 498 to 545)
    CHECK ok 37-audio: the movie's audio: open running audible
    WAIT ok 38-launch: load done
    WAIT ok 40-rect sel:embed
    WAIT ok 42-rect sel:embed
    WAIT ok 44-card-open: load done
    WAIT ok 45-rect sel:embed
    CHECK ok 46-plugins: plugin-containers: 15976:S (at most 1)
    CHECK ok 47-plugin: plugin-container 15976: alive (state S, cpu ticks 703 to 749)
    CHECK ok 48-audio: the movie's audio: open running audible
    WAIT ok 49-launch: load done
    WAIT ok 51-rect sel:embed
    WAIT ok 53-rect sel:embed
    WAIT ok 55-card-open: load done
    WAIT ok 56-rect sel:embed
    CHECK ok 57-plugins: plugin-containers: 15976:S (at most 1)
    CHECK ok 58-plugin: plugin-container 15976: alive (state S, cpu ticks 910 to 959)
    CHECK ok 59-audio: the movie's audio: open running audible
    WAIT ok 60-launch: load done
    WAIT ok 62-rect sel:embed
    WAIT ok 64-rect sel:embed
    WAIT ok 66-card-open: load done
    WAIT ok 67-rect sel:embed
    CHECK ok 68-plugins: plugin-containers: 15976:S (at most 1)
    CHECK ok 69-plugin: plugin-container 15976: alive (state S, cpu ticks 1141 to 1186)
    CHECK ok 70-audio: the movie's audio: open running audible
    WAIT ok 71-launch: load done
    WAIT ok 73-rect sel:embed
    WAIT ok 75-rect sel:embed
    WAIT ok 77-card-open: load done
    WAIT ok 78-rect sel:embed
    CHECK ok 79-plugins: plugin-containers: 15976:S (at most 1)
    CHECK ok 80-plugin: plugin-container 15976: alive (state S, cpu ticks 1378 to 1428)
    CHECK ok 81-audio: the movie's audio: open running audible
    WAIT ok 82-launch: load done
    WAIT ok 84-rect sel:embed
    WAIT ok 86-rect sel:embed
    WAIT ok 88-card-open: load done
    WAIT ok 89-rect sel:embed
    CHECK ok 90-plugins: plugin-containers: 15976:S (at most 1)
    CHECK ok 91-plugin: plugin-container 15976: alive (state S, cpu ticks 1613 to 1661)
    CHECK ok 92-audio: the movie's audio: open running audible
    WAIT ok 93-launch: load done
    WAIT ok 95-rect sel:embed
    WAIT ok 97-rect sel:embed
    WAIT ok 99-card-open: load done
    WAIT ok 100-rect sel:embed
    CHECK ok 101-plugins: plugin-containers: 15976:S (at most 1)
    CHECK ok 102-plugin: plugin-container 15976: alive (state S, cpu ticks 1897 to 1945)
    CHECK ok 103-audio: the movie's audio: open running audible
    WAIT ok 104-launch: load done
    WAIT ok 106-rect sel:embed
    WAIT ok 108-rect sel:embed
    WAIT ok 110-card-open: load done
    WAIT ok 111-rect sel:embed
    CHECK ok 112-plugins: plugin-containers: 15976:S (at most 1)
    CHECK ok 113-plugin: plugin-container 15976: alive (state S, cpu ticks 2152 to 2198)
    CHECK ok 114-audio: the movie's audio: open running audible
    WAIT ok 115-launch: load done
    WAIT ok 117-rect sel:embed
    WAIT ok 119-rect sel:embed
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect sel:embed
    CHECK ok 123-plugins: plugin-containers: 15976:S (at most 1)
    CHECK ok 124-plugin: plugin-container 15976: alive (state S, cpu ticks 2429 to 2477)
    CHECK ok 125-audio: the movie's audio: open running audible
    WAIT ok 126-launch: load done
    WAIT ok 128-rect sel:embed
    WAIT ok 130-rect sel:embed
    WAIT ok 132-card-open: load done
    WAIT ok 133-rect sel:embed
    CHECK ok 134-plugins: plugin-containers: 15976:S (at most 1)
    CHECK ok 135-plugin: plugin-container 15976: alive (state S, cpu ticks 2713 to 2762)
    CHECK ok 136-audio: the movie's audio: open running audible
    WAIT ok 137-launch: load done
    WAIT ok 139-rect sel:embed
    WAIT ok 141-rect sel:embed
    WAIT ok 143-card-open: load done
    WAIT ok 144-rect sel:embed
    CHECK ok 145-plugins: plugin-containers: 15976:S (at most 1)
    CHECK ok 146-plugin: plugin-container 15976: alive (state S, cpu ticks 2990 to 3037)
    CHECK ok 147-audio: the movie's audio: open running audible
    WAIT ok 148-launch: load done
    WAIT ok 150-rect sel:embed
    WAIT ok 152-rect sel:embed
    WAIT ok 154-card-open: load done
    WAIT ok 155-rect sel:embed
    CHECK ok 156-plugins: plugin-containers: 15976:S (at most 1)
    CHECK ok 157-plugin: plugin-container 15976: alive (state S, cpu ticks 3267 to 3315)
    CHECK ok 158-audio: the movie's audio: open running audible
    WAIT ok 159-launch: load done
    WAIT ok 161-rect sel:embed
    WAIT ok 163-rect sel:embed
    WAIT ok 165-card-open: load done
    WAIT ok 166-rect sel:embed
    CHECK ok 167-plugins: plugin-containers: 15976:S (at most 1)
    CHECK ok 168-plugin: plugin-container 15976: alive (state S, cpu ticks 3599 to 3649)
    CHECK ok 169-audio: the movie's audio: open running audible
    WAIT ok 170-launch: load done
    WAIT ok 172-rect sel:embed
    WAIT ok 174-rect sel:embed
    WAIT ok 176-card-open: load done
    WAIT ok 177-rect sel:embed
    CHECK ok 178-plugins: plugin-containers: 15976:R (at most 1)
    CHECK ok 179-plugin: plugin-container 15976: alive (state S, cpu ticks 3897 to 3942)
    CHECK ok 180-audio: the movie's audio: open running audible
    WAIT ok 181-launch: load done
    WAIT ok 183-rect sel:embed
    WAIT ok 185-rect sel:embed
    WAIT ok 187-card-open: load done
    WAIT ok 188-rect sel:embed
    CHECK ok 189-plugins: plugin-containers: 15976:S (at most 1)
    CHECK ok 190-plugin: plugin-container 15976: alive (state S, cpu ticks 4198 to 4244)
    CHECK ok 191-audio: the movie's audio: open running audible
    WAIT ok 192-launch: load done
    WAIT ok 194-rect sel:embed
    WAIT ok 196-rect sel:embed
    WAIT ok 198-card-open: load done
    WAIT ok 199-rect sel:embed
    CHECK ok 200-plugins: plugin-containers: 15976:S (at most 1)
    CHECK ok 201-plugin: plugin-container 15976: alive (state S, cpu ticks 4524 to 4572)
    CHECK ok 202-audio: the movie's audio: open running audible
    WAIT ok 203-launch: load done
    WAIT ok 205-rect sel:embed
    WAIT ok 207-rect sel:embed
    WAIT ok 209-card-open: load done
    WAIT ok 210-rect sel:embed
    CHECK ok 211-plugins: plugin-containers: 15976:S (at most 1)
    CHECK ok 212-plugin: plugin-container 15976: alive (state S, cpu ticks 4853 to 4900)
    CHECK ok 213-audio: the movie's audio: open running audible
    WAIT ok 214-launch: load done
    WAIT ok 216-rect sel:embed
    WAIT ok 218-rect sel:embed
    WAIT ok 220-card-open: load done
    WAIT ok 221-rect sel:embed
    CHECK ok 222-plugins: plugin-containers: 15976:S (at most 1)
    CHECK ok 223-plugin: plugin-container 15976: alive (state S, cpu ticks 5171 to 5220)
    CHECK ok 224-audio: the movie's audio: open running audible
    WAIT ok 225-launch: load done
    WAIT ok 227-rect sel:embed
    WAIT ok 229-rect sel:embed
    WAIT ok 231-card-open: load done
    WAIT ok 232-rect sel:embed
    CHECK ok 233-plugins: plugin-containers: 15976:R (at most 1)
    CHECK ok 234-plugin: plugin-container 15976: alive (state S, cpu ticks 5528 to 5576)
    CHECK ok 235-audio: the movie's audio: open running audible
    CHECK FAIL 236-rss-within: no reading (marked none, now none)
    CHECK ok 238-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 239-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

