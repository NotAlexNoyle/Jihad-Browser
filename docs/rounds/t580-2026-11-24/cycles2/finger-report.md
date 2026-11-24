# Finger suite report — 2026-11-24T06:09:24

Shells: enyo, mochi, mojo. Scripts: 3. 5839 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-life-cycles-game | **fail** | 144 ok, 1 failed | CHECK FAIL 115-launch: no load done for about:blank; frames: kept/enyo-flash-life-cycles-game-115-launch_.jpg | cavekit-flash.md R10 |
| enyo | flash-life-cycles-instr | **fail** | 143 ok, 2 failed | CHECK FAIL 55-launch: no load done for about:blank / CHECK FAIL 135-launch: no load done for about:blank; frames: kept/enyo-flash-life-cycles-instr-55-launch_.jpg, kept/enyo-flash-life-cycles-instr-135-launch_.jpg | cavekit-flash.md R10 |
| enyo | flash-life-cycles-tone | **pass** | 166 ok, 0 failed | CHECK ok 239-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?) | cavekit-flash.md R10 |
| mochi | flash-life-cycles-game | **pass** | 145 ok, 0 failed | CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?) | cavekit-flash.md R10 |
| mochi | flash-life-cycles-instr | **pass** | 145 ok, 0 failed | CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?) | cavekit-flash.md R10 |
| mochi | flash-life-cycles-tone | **pass** | 166 ok, 0 failed | CHECK ok 239-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?) | cavekit-flash.md R10 |
| mojo | flash-life-cycles-game | **fail** | 144 ok, 1 failed | CHECK FAIL 65-launch: no load done for about:blank; frames: kept/mojo-flash-life-cycles-game-65-launch_.jpg | cavekit-flash.md R10 |
| mojo | flash-life-cycles-instr | **pass** | 145 ok, 0 failed | CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?) | cavekit-flash.md R10 |
| mojo | flash-life-cycles-tone | **pass** | 166 ok, 0 failed | CHECK ok 239-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?) | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (16328/245661729) jihad (start) running, process 18436
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (16332/22559506) jihad-mochi (start) running, process 22873
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (16335/904330468) jihad-mojo (start) running, process 4471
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

    enyo card on http://192.168.1.245:8097/title/bloxorz: connected at +3 s, load done at +9 s, 23 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_
    WAIT ok 12-rect m
    CHECK ok 13-plugin: plugin-container 9774: alive (state S, cpu ticks 155 to 220)
    WAIT ok 14-launch: load done
    WAIT ok 16-rect m
    WAIT ok 18-rect m
    WAIT ok 20-card-open: load done
    WAIT ok 21-rect m
    CHECK ok 22-plugins: plugin-containers: 9774:S (at most 1)
    CHECK ok 23-plugin: plugin-container 9774: alive (state R, cpu ticks 428 to 485)
    WAIT ok 25-launch: load done
    WAIT ok 27-rect m
    WAIT ok 29-rect m
    WAIT ok 31-card-open: load done
    WAIT ok 32-rect m
    CHECK ok 33-plugins: plugin-containers: 9774:S (at most 1)
    CHECK ok 34-plugin: plugin-container 9774: alive (state S, cpu ticks 674 to 732)
    WAIT ok 35-launch: load done
    WAIT ok 37-rect m
    WAIT ok 39-rect m
    WAIT ok 41-card-open: load done
    WAIT ok 42-rect m
    CHECK ok 43-plugins: plugin-containers: 9774:S (at most 1)
    CHECK ok 44-plugin: plugin-container 9774: alive (state S, cpu ticks 909 to 963)
    WAIT ok 45-launch: load done
    WAIT ok 47-rect m
    WAIT ok 49-rect m
    WAIT ok 51-card-open: load done
    WAIT ok 52-rect m
    CHECK ok 53-plugins: plugin-containers: 9774:S (at most 1)
    CHECK ok 54-plugin: plugin-container 9774: alive (state S, cpu ticks 1173 to 1232)
    WAIT ok 55-launch: load done
    WAIT ok 57-rect m
    WAIT ok 59-rect m
    WAIT ok 61-card-open: load done
    WAIT ok 62-rect m
    CHECK ok 63-plugins: plugin-containers: 9774:S (at most 1)
    CHECK ok 64-plugin: plugin-container 9774: alive (state S, cpu ticks 1450 to 1510)
    WAIT ok 65-launch: load done
    WAIT ok 67-rect m
    WAIT ok 69-rect m
    WAIT ok 71-card-open: load done
    WAIT ok 72-rect m
    CHECK ok 73-plugins: plugin-containers: 9774:S (at most 1)
    CHECK ok 74-plugin: plugin-container 9774: alive (state R, cpu ticks 1737 to 1799)
    WAIT ok 75-launch: load done
    WAIT ok 77-rect m
    WAIT ok 79-rect m
    WAIT ok 81-card-open: load done
    WAIT ok 82-rect m
    CHECK ok 83-plugins: plugin-containers: 9774:S (at most 1)
    CHECK ok 84-plugin: plugin-container 9774: alive (state S, cpu ticks 1992 to 2050)
    WAIT ok 85-launch: load done
    WAIT ok 87-rect m
    WAIT ok 89-rect m
    WAIT ok 91-card-open: load done
    WAIT ok 92-rect m
    CHECK ok 93-plugins: plugin-containers: 9774:S (at most 1)
    CHECK ok 94-plugin: plugin-container 9774: alive (state S, cpu ticks 2281 to 2340)
    WAIT ok 95-launch: load done
    WAIT ok 97-rect m
    WAIT ok 99-rect m
    WAIT ok 101-card-open: load done
    WAIT ok 102-rect m
    CHECK ok 103-plugins: plugin-containers: 9774:S (at most 1)
    CHECK ok 104-plugin: plugin-container 9774: alive (state S, cpu ticks 2559 to 2619)
    WAIT ok 105-launch: load done
    WAIT ok 107-rect m
    WAIT ok 109-rect m
    WAIT ok 111-card-open: load done
    WAIT ok 112-rect m
    CHECK ok 113-plugins: plugin-containers: 9774:S (at most 1)
    CHECK ok 114-plugin: plugin-container 9774: alive (state S, cpu ticks 2839 to 2899)
    CHECK FAIL 115-launch: no load done for about:blank
    WAIT ok 117-rect m
    WAIT ok 119-rect m
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect m
    CHECK ok 123-plugins: plugin-containers: 16507:S (at most 1)
    CHECK ok 124-plugin: plugin-container 16507: alive (state S, cpu ticks 259 to 319)
    WAIT ok 125-launch: load done
    WAIT ok 127-rect m
    WAIT ok 129-rect m
    WAIT ok 131-card-open: load done
    WAIT ok 132-rect m
    CHECK ok 133-plugins: plugin-containers: 16507:S (at most 1)
    CHECK ok 134-plugin: plugin-container 16507: alive (state S, cpu ticks 596 to 659)
    WAIT ok 135-launch: load done
    WAIT ok 137-rect m
    WAIT ok 139-rect m
    WAIT ok 141-card-open: load done
    WAIT ok 142-rect m
    CHECK ok 143-plugins: plugin-containers: 16507:S (at most 1)
    CHECK ok 144-plugin: plugin-container 16507: alive (state S, cpu ticks 958 to 1018)
    WAIT ok 145-launch: load done
    WAIT ok 147-rect m
    WAIT ok 149-rect m
    WAIT ok 151-card-open: load done
    WAIT ok 152-rect m
    CHECK ok 153-plugins: plugin-containers: 16507:S (at most 1)
    CHECK ok 154-plugin: plugin-container 16507: alive (state S, cpu ticks 1302 to 1354)
    WAIT ok 155-launch: load done
    WAIT ok 157-rect m
    WAIT ok 159-rect m
    WAIT ok 161-card-open: load done
    WAIT ok 162-rect m
    CHECK ok 163-plugins: plugin-containers: 16507:S (at most 1)
    CHECK ok 164-plugin: plugin-container 16507: alive (state S, cpu ticks 1694 to 1747)
    WAIT ok 165-launch: load done
    WAIT ok 167-rect m
    WAIT ok 169-rect m
    WAIT ok 171-card-open: load done
    WAIT ok 172-rect m
    CHECK ok 173-plugins: plugin-containers: 16507:R (at most 1)
    CHECK ok 174-plugin: plugin-container 16507: alive (state S, cpu ticks 2061 to 2118)
    WAIT ok 175-launch: load done
    WAIT ok 177-rect m
    WAIT ok 179-rect m
    WAIT ok 181-card-open: load done
    WAIT ok 182-rect m
    CHECK ok 183-plugins: plugin-containers: 16507:S (at most 1)
    CHECK ok 184-plugin: plugin-container 16507: alive (state S, cpu ticks 2464 to 2510)
    WAIT ok 185-launch: load done
    WAIT ok 187-rect m
    WAIT ok 189-rect m
    WAIT ok 191-card-open: load done
    WAIT ok 192-rect m
    CHECK ok 193-plugins: plugin-containers: 16507:S (at most 1)
    CHECK ok 194-plugin: plugin-container 16507: alive (state S, cpu ticks 2980 to 3030)
    WAIT ok 195-launch: load done
    WAIT ok 197-rect m
    WAIT ok 199-rect m
    WAIT ok 201-card-open: load done
    WAIT ok 202-rect m
    CHECK ok 203-plugins: plugin-containers: 16507:S (at most 1)
    CHECK ok 204-plugin: plugin-container 16507: alive (state S, cpu ticks 3486 to 3538)
    WAIT ok 205-launch: load done
    WAIT ok 207-rect m
    WAIT ok 209-rect m
    WAIT ok 211-card-open: load done
    WAIT ok 212-rect m
    CHECK ok 213-plugins: plugin-containers: 16507:R (at most 1)
    CHECK ok 214-plugin: plugin-container 16507: alive (state S, cpu ticks 3978 to 4034)
    CHECK ok 215-rss-within: the daemon's resident memory 110828 kB, 780 kB from the mark (at most 10240)
    CHECK ok 217-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### enyo / flash-life-cycles-instr — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +2 s, load done at +9 s, 12 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (
    WAIT ok 12-rect sel:embed
    CHECK ok 13-plugin: plugin-container 25376: alive (state S, cpu ticks 100 to 107)
    WAIT ok 14-launch: load done
    WAIT ok 16-rect sel:embed
    WAIT ok 18-rect sel:embed
    WAIT ok 20-card-open: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 25376:S (at most 1)
    CHECK ok 23-plugin: plugin-container 25376: alive (state S, cpu ticks 212 to 220)
    WAIT ok 25-launch: load done
    WAIT ok 27-rect sel:embed
    WAIT ok 29-rect sel:embed
    WAIT ok 31-card-open: load done
    WAIT ok 32-rect sel:embed
    CHECK ok 33-plugins: plugin-containers: 25376:S (at most 1)
    CHECK ok 34-plugin: plugin-container 25376: alive (state S, cpu ticks 322 to 328)
    WAIT ok 35-launch: load done
    WAIT ok 37-rect sel:embed
    WAIT ok 39-rect sel:embed
    WAIT ok 41-card-open: load done
    WAIT ok 42-rect sel:embed
    CHECK ok 43-plugins: plugin-containers: 25376:S (at most 1)
    CHECK ok 44-plugin: plugin-container 25376: alive (state S, cpu ticks 420 to 428)
    WAIT ok 45-launch: load done
    WAIT ok 47-rect sel:embed
    WAIT ok 49-rect sel:embed
    WAIT ok 51-card-open: load done
    WAIT ok 52-rect sel:embed
    CHECK ok 53-plugins: plugin-containers: 25376:S (at most 1)
    CHECK ok 54-plugin: plugin-container 25376: alive (state S, cpu ticks 486 to 494)
    CHECK FAIL 55-launch: no load done for about:blank
    WAIT ok 57-rect sel:embed
    WAIT ok 59-rect sel:embed
    WAIT ok 61-card-open: load done
    WAIT ok 62-rect sel:embed
    CHECK ok 63-plugins: plugin-containers: 28553:S (at most 1)
    CHECK ok 64-plugin: plugin-container 28553: alive (state S, cpu ticks 135 to 141)
    WAIT ok 65-launch: load done
    WAIT ok 67-rect sel:embed
    WAIT ok 69-rect sel:embed
    WAIT ok 71-card-open: load done
    WAIT ok 72-rect sel:embed
    CHECK ok 73-plugins: plugin-containers: 28553:S (at most 1)
    CHECK ok 74-plugin: plugin-container 28553: alive (state S, cpu ticks 207 to 215)
    WAIT ok 75-launch: load done
    WAIT ok 77-rect sel:embed
    WAIT ok 79-rect sel:embed
    WAIT ok 81-card-open: load done
    WAIT ok 82-rect sel:embed
    CHECK ok 83-plugins: plugin-containers: 28553:S (at most 1)
    CHECK ok 84-plugin: plugin-container 28553: alive (state S, cpu ticks 283 to 289)
    WAIT ok 85-launch: load done
    WAIT ok 87-rect sel:embed
    WAIT ok 89-rect sel:embed
    WAIT ok 91-card-open: load done
    WAIT ok 92-rect sel:embed
    CHECK ok 93-plugins: plugin-containers: 28553:S (at most 1)
    CHECK ok 94-plugin: plugin-container 28553: alive (state S, cpu ticks 366 to 374)
    WAIT ok 95-launch: load done
    WAIT ok 97-rect sel:embed
    WAIT ok 99-rect sel:embed
    WAIT ok 101-card-open: load done
    WAIT ok 102-rect sel:embed
    CHECK ok 103-plugins: plugin-containers: 28553:S (at most 1)
    CHECK ok 104-plugin: plugin-container 28553: alive (state S, cpu ticks 447 to 454)
    WAIT ok 105-launch: load done
    WAIT ok 107-rect sel:embed
    WAIT ok 109-rect sel:embed
    WAIT ok 111-card-open: load done
    WAIT ok 112-rect sel:embed
    CHECK ok 113-plugins: plugin-containers: 28553:S (at most 1)
    CHECK ok 114-plugin: plugin-container 28553: alive (state S, cpu ticks 556 to 563)
    WAIT ok 115-launch: load done
    WAIT ok 117-rect sel:embed
    WAIT ok 119-rect sel:embed
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect sel:embed
    CHECK ok 123-plugins: plugin-containers: 28553:S (at most 1)
    CHECK ok 124-plugin: plugin-container 28553: alive (state S, cpu ticks 642 to 648)
    WAIT ok 125-launch: load done
    WAIT ok 127-rect sel:embed
    WAIT ok 129-rect sel:embed
    WAIT ok 131-card-open: load done
    WAIT ok 132-rect sel:embed
    CHECK ok 133-plugins: plugin-containers: 28553:S (at most 1)
    CHECK ok 134-plugin: plugin-container 28553: alive (state S, cpu ticks 753 to 760)
    CHECK FAIL 135-launch: no load done for about:blank
    WAIT ok 137-rect sel:embed
    WAIT ok 139-rect sel:embed
    WAIT ok 141-card-open: load done
    WAIT ok 142-rect sel:embed
    CHECK ok 143-plugins: plugin-containers: 647:S (at most 1)
    CHECK ok 144-plugin: plugin-container 647: alive (state S, cpu ticks 113 to 120)
    WAIT ok 145-launch: load done
    WAIT ok 147-rect sel:embed
    WAIT ok 149-rect sel:embed
    WAIT ok 151-card-open: load done
    WAIT ok 152-rect sel:embed
    CHECK ok 153-plugins: plugin-containers: 647:S (at most 1)
    CHECK ok 154-plugin: plugin-container 647: alive (state S, cpu ticks 222 to 229)
    WAIT ok 155-launch: load done
    WAIT ok 157-rect sel:embed
    WAIT ok 159-rect sel:embed
    WAIT ok 161-card-open: load done
    WAIT ok 162-rect sel:embed
    CHECK ok 163-plugins: plugin-containers: 647:S (at most 1)
    CHECK ok 164-plugin: plugin-container 647: alive (state S, cpu ticks 332 to 339)
    WAIT ok 165-launch: load done
    WAIT ok 167-rect sel:embed
    WAIT ok 169-rect sel:embed
    WAIT ok 171-card-open: load done
    WAIT ok 172-rect sel:embed
    CHECK ok 173-plugins: plugin-containers: 647:S (at most 1)
    CHECK ok 174-plugin: plugin-container 647: alive (state S, cpu ticks 414 to 421)
    WAIT ok 175-launch: load done
    WAIT ok 177-rect sel:embed
    WAIT ok 179-rect sel:embed
    WAIT ok 181-card-open: load done
    WAIT ok 182-rect sel:embed
    CHECK ok 183-plugins: plugin-containers: 647:S (at most 1)
    CHECK ok 184-plugin: plugin-container 647: alive (state S, cpu ticks 519 to 526)
    WAIT ok 185-launch: load done
    WAIT ok 187-rect sel:embed
    WAIT ok 189-rect sel:embed
    WAIT ok 191-card-open: load done
    WAIT ok 192-rect sel:embed
    CHECK ok 193-plugins: plugin-containers: 647:S (at most 1)
    CHECK ok 194-plugin: plugin-container 647: alive (state S, cpu ticks 630 to 636)
    WAIT ok 195-launch: load done
    WAIT ok 197-rect sel:embed
    WAIT ok 199-rect sel:embed
    WAIT ok 201-card-open: load done
    WAIT ok 202-rect sel:embed
    CHECK ok 203-plugins: plugin-containers: 647:S (at most 1)
    CHECK ok 204-plugin: plugin-container 647: alive (state S, cpu ticks 734 to 741)
    WAIT ok 205-launch: load done
    WAIT ok 207-rect sel:embed
    WAIT ok 209-rect sel:embed
    WAIT ok 211-card-open: load done
    WAIT ok 212-rect sel:embed
    CHECK ok 213-plugins: plugin-containers: 647:S (at most 1)
    CHECK ok 214-plugin: plugin-container 647: alive (state S, cpu ticks 842 to 849)
    CHECK ok 215-rss-within: the daemon's resident memory 131108 kB, -2864 kB from the mark (at most 10240)
    CHECK ok 217-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### enyo / flash-life-cycles-tone — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 18 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect sel:embed
    CHECK ok 13-plugin: plugin-container 7527: alive (state S, cpu ticks 138 to 186)
    CHECK ok 14-audio: the movie's audio: open running audible
    WAIT ok 15-launch: load done
    WAIT ok 17-rect sel:embed
    WAIT ok 19-rect sel:embed
    WAIT ok 21-card-open: load done
    WAIT ok 22-rect sel:embed
    CHECK ok 23-plugins: plugin-containers: 7527:S (at most 1)
    CHECK ok 24-plugin: plugin-container 7527: alive (state S, cpu ticks 313 to 361)
    CHECK ok 25-audio: the movie's audio: open running audible
    WAIT ok 27-launch: load done
    WAIT ok 29-rect sel:embed
    WAIT ok 31-rect sel:embed
    WAIT ok 33-card-open: load done
    WAIT ok 34-rect sel:embed
    CHECK ok 35-plugins: plugin-containers: 7527:S (at most 1)
    CHECK ok 36-plugin: plugin-container 7527: alive (state S, cpu ticks 505 to 551)
    CHECK ok 37-audio: the movie's audio: open running audible
    WAIT ok 38-launch: load done
    WAIT ok 40-rect sel:embed
    WAIT ok 42-rect sel:embed
    WAIT ok 44-card-open: load done
    WAIT ok 45-rect sel:embed
    CHECK ok 46-plugins: plugin-containers: 7527:S (at most 1)
    CHECK ok 47-plugin: plugin-container 7527: alive (state S, cpu ticks 687 to 731)
    CHECK ok 48-audio: the movie's audio: open running audible
    WAIT ok 49-launch: load done
    WAIT ok 51-rect sel:embed
    WAIT ok 53-rect sel:embed
    WAIT ok 55-card-open: load done
    WAIT ok 56-rect sel:embed
    CHECK ok 57-plugins: plugin-containers: 7527:S (at most 1)
    CHECK ok 58-plugin: plugin-container 7527: alive (state S, cpu ticks 873 to 920)
    CHECK ok 59-audio: the movie's audio: open running audible
    WAIT ok 60-launch: load done
    WAIT ok 62-rect sel:embed
    WAIT ok 64-rect sel:embed
    WAIT ok 66-card-open: load done
    WAIT ok 67-rect sel:embed
    CHECK ok 68-plugins: plugin-containers: 7527:S (at most 1)
    CHECK ok 69-plugin: plugin-container 7527: alive (state S, cpu ticks 1055 to 1103)
    CHECK ok 70-audio: the movie's audio: open running audible
    WAIT ok 71-launch: load done
    WAIT ok 73-rect sel:embed
    WAIT ok 75-rect sel:embed
    WAIT ok 77-card-open: load done
    WAIT ok 78-rect sel:embed
    CHECK ok 79-plugins: plugin-containers: 7527:R (at most 1)
    CHECK ok 80-plugin: plugin-container 7527: alive (state S, cpu ticks 1285 to 1329)
    CHECK ok 81-audio: the movie's audio: open running audible
    WAIT ok 82-launch: load done
    WAIT ok 84-rect sel:embed
    WAIT ok 86-rect sel:embed
    WAIT ok 88-card-open: load done
    WAIT ok 89-rect sel:embed
    CHECK ok 90-plugins: plugin-containers: 7527:S (at most 1)
    CHECK ok 91-plugin: plugin-container 7527: alive (state S, cpu ticks 1491 to 1536)
    CHECK ok 92-audio: the movie's audio: open running audible
    WAIT ok 93-launch: load done
    WAIT ok 95-rect sel:embed
    WAIT ok 97-rect sel:embed
    WAIT ok 99-card-open: load done
    WAIT ok 100-rect sel:embed
    CHECK ok 101-plugins: plugin-containers: 7527:S (at most 1)
    CHECK ok 102-plugin: plugin-container 7527: alive (state S, cpu ticks 1746 to 1792)
    CHECK ok 103-audio: the movie's audio: open running audible
    WAIT ok 104-launch: load done
    WAIT ok 106-rect sel:embed
    WAIT ok 108-rect sel:embed
    WAIT ok 110-card-open: load done
    WAIT ok 111-rect sel:embed
    CHECK ok 112-plugins: plugin-containers: 7527:S (at most 1)
    CHECK ok 113-plugin: plugin-container 7527: alive (state S, cpu ticks 1978 to 2025)
    CHECK ok 114-audio: the movie's audio: open running audible
    WAIT ok 115-launch: load done
    WAIT ok 117-rect sel:embed
    WAIT ok 119-rect sel:embed
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect sel:embed
    CHECK ok 123-plugins: plugin-containers: 7527:S (at most 1)
    CHECK ok 124-plugin: plugin-container 7527: alive (state S, cpu ticks 2232 to 2278)
    CHECK ok 125-audio: the movie's audio: open running audible
    WAIT ok 126-launch: load done
    WAIT ok 128-rect sel:embed
    WAIT ok 130-rect sel:embed
    WAIT ok 132-card-open: load done
    WAIT ok 133-rect sel:embed
    CHECK ok 134-plugins: plugin-containers: 7527:S (at most 1)
    CHECK ok 135-plugin: plugin-container 7527: alive (state S, cpu ticks 2480 to 2527)
    CHECK ok 136-audio: the movie's audio: open running audible
    WAIT ok 137-launch: load done
    WAIT ok 139-rect sel:embed
    WAIT ok 141-rect sel:embed
    WAIT ok 143-card-open: load done
    WAIT ok 144-rect sel:embed
    CHECK ok 145-plugins: plugin-containers: 7527:S (at most 1)
    CHECK ok 146-plugin: plugin-container 7527: alive (state S, cpu ticks 2725 to 2773)
    CHECK ok 147-audio: the movie's audio: open running audible
    WAIT ok 148-launch: load done
    WAIT ok 150-rect sel:embed
    WAIT ok 152-rect sel:embed
    WAIT ok 154-card-open: load done
    WAIT ok 155-rect sel:embed
    CHECK ok 156-plugins: plugin-containers: 7527:S (at most 1)
    CHECK ok 157-plugin: plugin-container 7527: alive (state S, cpu ticks 2980 to 3026)
    CHECK ok 158-audio: the movie's audio: open running audible
    WAIT ok 159-launch: load done
    WAIT ok 161-rect sel:embed
    WAIT ok 163-rect sel:embed
    WAIT ok 165-card-open: load done
    WAIT ok 166-rect sel:embed
    CHECK ok 167-plugins: plugin-containers: 7527:S (at most 1)
    CHECK ok 168-plugin: plugin-container 7527: alive (state S, cpu ticks 3238 to 3283)
    CHECK ok 169-audio: the movie's audio: open running audible
    WAIT ok 170-launch: load done
    WAIT ok 172-rect sel:embed
    WAIT ok 174-rect sel:embed
    WAIT ok 176-card-open: load done
    WAIT ok 177-rect sel:embed
    CHECK ok 178-plugins: plugin-containers: 7527:S (at most 1)
    CHECK ok 179-plugin: plugin-container 7527: alive (state S, cpu ticks 3510 to 3558)
    CHECK ok 180-audio: the movie's audio: open running audible
    WAIT ok 181-launch: load done
    WAIT ok 183-rect sel:embed
    WAIT ok 185-rect sel:embed
    WAIT ok 187-card-open: load done
    WAIT ok 188-rect sel:embed
    CHECK ok 189-plugins: plugin-containers: 7527:S (at most 1)
    CHECK ok 190-plugin: plugin-container 7527: alive (state R, cpu ticks 3809 to 3852)
    CHECK ok 191-audio: the movie's audio: open running audible
    WAIT ok 192-launch: load done
    WAIT ok 194-rect sel:embed
    WAIT ok 196-rect sel:embed
    WAIT ok 198-card-open: load done
    WAIT ok 199-rect sel:embed
    CHECK ok 200-plugins: plugin-containers: 7527:S (at most 1)
    CHECK ok 201-plugin: plugin-container 7527: alive (state R, cpu ticks 4101 to 4150)
    CHECK ok 202-audio: the movie's audio: open running audible
    WAIT ok 203-launch: load done
    WAIT ok 205-rect sel:embed
    WAIT ok 207-rect sel:embed
    WAIT ok 209-card-open: load done
    WAIT ok 210-rect sel:embed
    CHECK ok 211-plugins: plugin-containers: 7527:S (at most 1)
    CHECK ok 212-plugin: plugin-container 7527: alive (state S, cpu ticks 4423 to 4469)
    CHECK ok 213-audio: the movie's audio: open running audible
    WAIT ok 214-launch: load done
    WAIT ok 216-rect sel:embed
    WAIT ok 218-rect sel:embed
    WAIT ok 220-card-open: load done
    WAIT ok 221-rect sel:embed
    CHECK ok 222-plugins: plugin-containers: 7527:S (at most 1)
    CHECK ok 223-plugin: plugin-container 7527: alive (state S, cpu ticks 4739 to 4784)
    CHECK ok 224-audio: the movie's audio: open running audible
    WAIT ok 225-launch: load done
    WAIT ok 227-rect sel:embed
    WAIT ok 229-rect sel:embed
    WAIT ok 231-card-open: load done
    WAIT ok 232-rect sel:embed
    CHECK ok 233-plugins: plugin-containers: 7527:S (at most 1)
    CHECK ok 234-plugin: plugin-container 7527: alive (state S, cpu ticks 5075 to 5122)
    CHECK ok 235-audio: the movie's audio: open running audible
    CHECK ok 236-rss-within: the daemon's resident memory 134096 kB, 9376 kB from the mark (at most 10240)
    CHECK ok 238-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 239-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### mochi / flash-life-cycles-game — pass

    mochi card on http://192.168.1.245:8097/title/bloxorz: connected at +2 s, load done at +10 s, 22 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_G
    WAIT ok 12-rect m
    CHECK ok 13-plugin: plugin-container 19816: alive (state S, cpu ticks 145 to 209)
    WAIT ok 14-launch: load done
    WAIT ok 16-rect m
    WAIT ok 18-rect m
    WAIT ok 20-card-open: load done
    WAIT ok 21-rect m
    CHECK ok 22-plugins: plugin-containers: 19816:S (at most 1)
    CHECK ok 23-plugin: plugin-container 19816: alive (state S, cpu ticks 405 to 462)
    WAIT ok 25-launch: load done
    WAIT ok 27-rect m
    WAIT ok 29-rect m
    WAIT ok 31-card-open: load done
    WAIT ok 32-rect m
    CHECK ok 33-plugins: plugin-containers: 19816:S (at most 1)
    CHECK ok 34-plugin: plugin-container 19816: alive (state R, cpu ticks 680 to 738)
    WAIT ok 35-launch: load done
    WAIT ok 37-rect m
    WAIT ok 39-rect m
    WAIT ok 41-card-open: load done
    WAIT ok 42-rect m
    CHECK ok 43-plugins: plugin-containers: 19816:S (at most 1)
    CHECK ok 44-plugin: plugin-container 19816: alive (state S, cpu ticks 960 to 1021)
    WAIT ok 45-launch: load done
    WAIT ok 47-rect m
    WAIT ok 49-rect m
    WAIT ok 51-card-open: load done
    WAIT ok 52-rect m
    CHECK ok 53-plugins: plugin-containers: 19816:S (at most 1)
    CHECK ok 54-plugin: plugin-container 19816: alive (state R, cpu ticks 1237 to 1297)
    WAIT ok 55-launch: load done
    WAIT ok 57-rect m
    WAIT ok 59-rect m
    WAIT ok 61-card-open: load done
    WAIT ok 62-rect m
    CHECK ok 63-plugins: plugin-containers: 19816:S (at most 1)
    CHECK ok 64-plugin: plugin-container 19816: alive (state S, cpu ticks 1511 to 1569)
    WAIT ok 65-launch: load done
    WAIT ok 67-rect m
    WAIT ok 69-rect m
    WAIT ok 71-card-open: load done
    WAIT ok 72-rect m
    CHECK ok 73-plugins: plugin-containers: 19816:S (at most 1)
    CHECK ok 74-plugin: plugin-container 19816: alive (state S, cpu ticks 1791 to 1847)
    WAIT ok 75-launch: load done
    WAIT ok 77-rect m
    WAIT ok 79-rect m
    WAIT ok 81-card-open: load done
    WAIT ok 82-rect m
    CHECK ok 83-plugins: plugin-containers: 19816:R (at most 1)
    CHECK ok 84-plugin: plugin-container 19816: alive (state S, cpu ticks 2099 to 2160)
    WAIT ok 85-launch: load done
    WAIT ok 87-rect m
    WAIT ok 89-rect m
    WAIT ok 91-card-open: load done
    WAIT ok 92-rect m
    CHECK ok 93-plugins: plugin-containers: 19816:S (at most 1)
    CHECK ok 94-plugin: plugin-container 19816: alive (state S, cpu ticks 2376 to 2436)
    WAIT ok 95-launch: load done
    WAIT ok 97-rect m
    WAIT ok 99-rect m
    WAIT ok 101-card-open: load done
    WAIT ok 102-rect m
    CHECK ok 103-plugins: plugin-containers: 19816:S (at most 1)
    CHECK ok 104-plugin: plugin-container 19816: alive (state S, cpu ticks 2671 to 2727)
    WAIT ok 105-launch: load done
    WAIT ok 107-rect m
    WAIT ok 109-rect m
    WAIT ok 111-card-open: load done
    WAIT ok 112-rect m
    CHECK ok 113-plugins: plugin-containers: 19816:S (at most 1)
    CHECK ok 114-plugin: plugin-container 19816: alive (state R, cpu ticks 2962 to 3024)
    WAIT ok 115-launch: load done
    WAIT ok 117-rect m
    WAIT ok 119-rect m
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect m
    CHECK ok 123-plugins: plugin-containers: 19816:R (at most 1)
    CHECK ok 124-plugin: plugin-container 19816: alive (state S, cpu ticks 3286 to 3349)
    WAIT ok 125-launch: load done
    WAIT ok 127-rect m
    WAIT ok 129-rect m
    WAIT ok 131-card-open: load done
    WAIT ok 132-rect m
    CHECK ok 133-plugins: plugin-containers: 19816:S (at most 1)
    CHECK ok 134-plugin: plugin-container 19816: alive (state S, cpu ticks 3611 to 3671)
    WAIT ok 135-launch: load done
    WAIT ok 137-rect m
    WAIT ok 139-rect m
    WAIT ok 141-card-open: load done
    WAIT ok 142-rect m
    CHECK ok 143-plugins: plugin-containers: 19816:S (at most 1)
    CHECK ok 144-plugin: plugin-container 19816: alive (state S, cpu ticks 3946 to 4007)
    WAIT ok 145-launch: load done
    WAIT ok 147-rect m
    WAIT ok 149-rect m
    WAIT ok 151-card-open: load done
    WAIT ok 152-rect m
    CHECK ok 153-plugins: plugin-containers: 19816:S (at most 1)
    CHECK ok 154-plugin: plugin-container 19816: alive (state S, cpu ticks 4276 to 4340)
    WAIT ok 155-launch: load done
    WAIT ok 157-rect m
    WAIT ok 159-rect m
    WAIT ok 161-card-open: load done
    WAIT ok 162-rect m
    CHECK ok 163-plugins: plugin-containers: 19816:S (at most 1)
    CHECK ok 164-plugin: plugin-container 19816: alive (state S, cpu ticks 4624 to 4680)
    WAIT ok 165-launch: load done
    WAIT ok 167-rect m
    WAIT ok 169-rect m
    WAIT ok 171-card-open: load done
    WAIT ok 172-rect m
    CHECK ok 173-plugins: plugin-containers: 19816:S (at most 1)
    CHECK ok 174-plugin: plugin-container 19816: alive (state R, cpu ticks 5015 to 5070)
    WAIT ok 175-launch: load done
    WAIT ok 177-rect m
    WAIT ok 179-rect m
    WAIT ok 181-card-open: load done
    WAIT ok 182-rect m
    CHECK ok 183-plugins: plugin-containers: 19816:S (at most 1)
    CHECK ok 184-plugin: plugin-container 19816: alive (state S, cpu ticks 5566 to 5626)
    WAIT ok 185-launch: load done
    WAIT ok 187-rect m
    WAIT ok 189-rect m
    WAIT ok 191-card-open: load done
    WAIT ok 192-rect m
    CHECK ok 193-plugins: plugin-containers: 19816:S (at most 1)
    CHECK ok 194-plugin: plugin-container 19816: alive (state S, cpu ticks 5970 to 6022)
    WAIT ok 195-launch: load done
    WAIT ok 197-rect m
    WAIT ok 199-rect m
    WAIT ok 201-card-open: load done
    WAIT ok 202-rect m
    CHECK ok 203-plugins: plugin-containers: 19816:S (at most 1)
    CHECK ok 204-plugin: plugin-container 19816: alive (state S, cpu ticks 6472 to 6525)
    WAIT ok 205-launch: load done
    WAIT ok 207-rect m
    WAIT ok 209-rect m
    WAIT ok 211-card-open: load done
    WAIT ok 212-rect m
    CHECK ok 213-plugins: plugin-containers: 19816:S (at most 1)
    CHECK ok 214-plugin: plugin-container 19816: alive (state S, cpu ticks 6940 to 6993)
    CHECK ok 215-rss-within: the daemon's resident memory 111704 kB, -6604 kB from the mark (at most 10240)
    CHECK ok 217-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### mochi / flash-life-cycles-instr — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +2 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (
    WAIT ok 12-rect sel:embed
    CHECK ok 13-plugin: plugin-container 1452: alive (state S, cpu ticks 97 to 104)
    WAIT ok 14-launch: load done
    WAIT ok 16-rect sel:embed
    WAIT ok 18-rect sel:embed
    WAIT ok 20-card-open: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 1452:S (at most 1)
    CHECK ok 23-plugin: plugin-container 1452: alive (state S, cpu ticks 196 to 202)
    WAIT ok 25-launch: load done
    WAIT ok 27-rect sel:embed
    WAIT ok 29-rect sel:embed
    WAIT ok 31-card-open: load done
    WAIT ok 32-rect sel:embed
    CHECK ok 33-plugins: plugin-containers: 1452:S (at most 1)
    CHECK ok 34-plugin: plugin-container 1452: alive (state S, cpu ticks 303 to 310)
    WAIT ok 35-launch: load done
    WAIT ok 37-rect sel:embed
    WAIT ok 39-rect sel:embed
    WAIT ok 41-card-open: load done
    WAIT ok 42-rect sel:embed
    CHECK ok 43-plugins: plugin-containers: 1452:S (at most 1)
    CHECK ok 44-plugin: plugin-container 1452: alive (state S, cpu ticks 407 to 414)
    WAIT ok 45-launch: load done
    WAIT ok 47-rect sel:embed
    WAIT ok 49-rect sel:embed
    WAIT ok 51-card-open: load done
    WAIT ok 52-rect sel:embed
    CHECK ok 53-plugins: plugin-containers: 1452:S (at most 1)
    CHECK ok 54-plugin: plugin-container 1452: alive (state S, cpu ticks 513 to 521)
    WAIT ok 55-launch: load done
    WAIT ok 57-rect sel:embed
    WAIT ok 59-rect sel:embed
    WAIT ok 61-card-open: load done
    WAIT ok 62-rect sel:embed
    CHECK ok 63-plugins: plugin-containers: 1452:S (at most 1)
    CHECK ok 64-plugin: plugin-container 1452: alive (state S, cpu ticks 621 to 628)
    WAIT ok 65-launch: load done
    WAIT ok 67-rect sel:embed
    WAIT ok 69-rect sel:embed
    WAIT ok 71-card-open: load done
    WAIT ok 72-rect sel:embed
    CHECK ok 73-plugins: plugin-containers: 1452:S (at most 1)
    CHECK ok 74-plugin: plugin-container 1452: alive (state S, cpu ticks 724 to 730)
    WAIT ok 75-launch: load done
    WAIT ok 77-rect sel:embed
    WAIT ok 79-rect sel:embed
    WAIT ok 81-card-open: load done
    WAIT ok 82-rect sel:embed
    CHECK ok 83-plugins: plugin-containers: 1452:S (at most 1)
    CHECK ok 84-plugin: plugin-container 1452: alive (state S, cpu ticks 832 to 839)
    WAIT ok 85-launch: load done
    WAIT ok 87-rect sel:embed
    WAIT ok 89-rect sel:embed
    WAIT ok 91-card-open: load done
    WAIT ok 92-rect sel:embed
    CHECK ok 93-plugins: plugin-containers: 1452:S (at most 1)
    CHECK ok 94-plugin: plugin-container 1452: alive (state S, cpu ticks 931 to 938)
    WAIT ok 95-launch: load done
    WAIT ok 97-rect sel:embed
    WAIT ok 99-rect sel:embed
    WAIT ok 101-card-open: load done
    WAIT ok 102-rect sel:embed
    CHECK ok 103-plugins: plugin-containers: 1452:S (at most 1)
    CHECK ok 104-plugin: plugin-container 1452: alive (state S, cpu ticks 1041 to 1049)
    WAIT ok 105-launch: load done
    WAIT ok 107-rect sel:embed
    WAIT ok 109-rect sel:embed
    WAIT ok 111-card-open: load done
    WAIT ok 112-rect sel:embed
    CHECK ok 113-plugins: plugin-containers: 1452:S (at most 1)
    CHECK ok 114-plugin: plugin-container 1452: alive (state S, cpu ticks 1145 to 1151)
    WAIT ok 115-launch: load done
    WAIT ok 117-rect sel:embed
    WAIT ok 119-rect sel:embed
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect sel:embed
    CHECK ok 123-plugins: plugin-containers: 1452:S (at most 1)
    CHECK ok 124-plugin: plugin-container 1452: alive (state S, cpu ticks 1252 to 1260)
    WAIT ok 125-launch: load done
    WAIT ok 127-rect sel:embed
    WAIT ok 129-rect sel:embed
    WAIT ok 131-card-open: load done
    WAIT ok 132-rect sel:embed
    CHECK ok 133-plugins: plugin-containers: 1452:S (at most 1)
    CHECK ok 134-plugin: plugin-container 1452: alive (state S, cpu ticks 1365 to 1372)
    WAIT ok 135-launch: load done
    WAIT ok 137-rect sel:embed
    WAIT ok 139-rect sel:embed
    WAIT ok 141-card-open: load done
    WAIT ok 142-rect sel:embed
    CHECK ok 143-plugins: plugin-containers: 1452:S (at most 1)
    CHECK ok 144-plugin: plugin-container 1452: alive (state S, cpu ticks 1473 to 1480)
    WAIT ok 145-launch: load done
    WAIT ok 147-rect sel:embed
    WAIT ok 149-rect sel:embed
    WAIT ok 151-card-open: load done
    WAIT ok 152-rect sel:embed
    CHECK ok 153-plugins: plugin-containers: 1452:S (at most 1)
    CHECK ok 154-plugin: plugin-container 1452: alive (state S, cpu ticks 1582 to 1589)
    WAIT ok 155-launch: load done
    WAIT ok 157-rect sel:embed
    WAIT ok 159-rect sel:embed
    WAIT ok 161-card-open: load done
    WAIT ok 162-rect sel:embed
    CHECK ok 163-plugins: plugin-containers: 1452:S (at most 1)
    CHECK ok 164-plugin: plugin-container 1452: alive (state S, cpu ticks 1694 to 1701)
    WAIT ok 165-launch: load done
    WAIT ok 167-rect sel:embed
    WAIT ok 169-rect sel:embed
    WAIT ok 171-card-open: load done
    WAIT ok 172-rect sel:embed
    CHECK ok 173-plugins: plugin-containers: 1452:S (at most 1)
    CHECK ok 174-plugin: plugin-container 1452: alive (state S, cpu ticks 1803 to 1810)
    WAIT ok 175-launch: load done
    WAIT ok 177-rect sel:embed
    WAIT ok 179-rect sel:embed
    WAIT ok 181-card-open: load done
    WAIT ok 182-rect sel:embed
    CHECK ok 183-plugins: plugin-containers: 1452:S (at most 1)
    CHECK ok 184-plugin: plugin-container 1452: alive (state S, cpu ticks 1909 to 1917)
    WAIT ok 185-launch: load done
    WAIT ok 187-rect sel:embed
    WAIT ok 189-rect sel:embed
    WAIT ok 191-card-open: load done
    WAIT ok 192-rect sel:embed
    CHECK ok 193-plugins: plugin-containers: 1452:S (at most 1)
    CHECK ok 194-plugin: plugin-container 1452: alive (state S, cpu ticks 2011 to 2018)
    WAIT ok 195-launch: load done
    WAIT ok 197-rect sel:embed
    WAIT ok 199-rect sel:embed
    WAIT ok 201-card-open: load done
    WAIT ok 202-rect sel:embed
    CHECK ok 203-plugins: plugin-containers: 1452:S (at most 1)
    CHECK ok 204-plugin: plugin-container 1452: alive (state S, cpu ticks 2103 to 2110)
    WAIT ok 205-launch: load done
    WAIT ok 207-rect sel:embed
    WAIT ok 209-rect sel:embed
    WAIT ok 211-card-open: load done
    WAIT ok 212-rect sel:embed
    CHECK ok 213-plugins: plugin-containers: 1452:S (at most 1)
    CHECK ok 214-plugin: plugin-container 1452: alive (state S, cpu ticks 2207 to 2214)
    CHECK ok 215-rss-within: the daemon's resident memory 131628 kB, -2160 kB from the mark (at most 10240)
    CHECK ok 217-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### mochi / flash-life-cycles-tone — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect sel:embed
    CHECK ok 13-plugin: plugin-container 12740: alive (state S, cpu ticks 100 to 147)
    CHECK ok 14-audio: the movie's audio: open running audible
    WAIT ok 15-launch: load done
    WAIT ok 17-rect sel:embed
    WAIT ok 19-rect sel:embed
    WAIT ok 21-card-open: load done
    WAIT ok 22-rect sel:embed
    CHECK ok 23-plugins: plugin-containers: 12740:S (at most 1)
    CHECK ok 24-plugin: plugin-container 12740: alive (state S, cpu ticks 264 to 312)
    CHECK ok 25-audio: the movie's audio: open running audible
    WAIT ok 27-launch: load done
    WAIT ok 29-rect sel:embed
    WAIT ok 31-rect sel:embed
    WAIT ok 33-card-open: load done
    WAIT ok 34-rect sel:embed
    CHECK ok 35-plugins: plugin-containers: 12740:S (at most 1)
    CHECK ok 36-plugin: plugin-container 12740: alive (state S, cpu ticks 433 to 479)
    CHECK ok 37-audio: the movie's audio: open running audible
    WAIT ok 38-launch: load done
    WAIT ok 40-rect sel:embed
    WAIT ok 42-rect sel:embed
    WAIT ok 44-card-open: load done
    WAIT ok 45-rect sel:embed
    CHECK ok 46-plugins: plugin-containers: 12740:S (at most 1)
    CHECK ok 47-plugin: plugin-container 12740: alive (state S, cpu ticks 589 to 637)
    CHECK ok 48-audio: the movie's audio: open running audible
    WAIT ok 49-launch: load done
    WAIT ok 51-rect sel:embed
    WAIT ok 53-rect sel:embed
    WAIT ok 55-card-open: load done
    WAIT ok 56-rect sel:embed
    CHECK ok 57-plugins: plugin-containers: 12740:R (at most 1)
    CHECK ok 58-plugin: plugin-container 12740: alive (state S, cpu ticks 755 to 800)
    CHECK ok 59-audio: the movie's audio: open running audible
    WAIT ok 60-launch: load done
    WAIT ok 62-rect sel:embed
    WAIT ok 64-rect sel:embed
    WAIT ok 66-card-open: load done
    WAIT ok 67-rect sel:embed
    CHECK ok 68-plugins: plugin-containers: 12740:S (at most 1)
    CHECK ok 69-plugin: plugin-container 12740: alive (state S, cpu ticks 950 to 996)
    CHECK ok 70-audio: the movie's audio: open running audible
    WAIT ok 71-launch: load done
    WAIT ok 73-rect sel:embed
    WAIT ok 75-rect sel:embed
    WAIT ok 77-card-open: load done
    WAIT ok 78-rect sel:embed
    CHECK ok 79-plugins: plugin-containers: 12740:S (at most 1)
    CHECK ok 80-plugin: plugin-container 12740: alive (state S, cpu ticks 1147 to 1195)
    CHECK ok 81-audio: the movie's audio: open running audible
    WAIT ok 82-launch: load done
    WAIT ok 84-rect sel:embed
    WAIT ok 86-rect sel:embed
    WAIT ok 88-card-open: load done
    WAIT ok 89-rect sel:embed
    CHECK ok 90-plugins: plugin-containers: 12740:S (at most 1)
    CHECK ok 91-plugin: plugin-container 12740: alive (state S, cpu ticks 1322 to 1366)
    CHECK ok 92-audio: the movie's audio: open running audible
    WAIT ok 93-launch: load done
    WAIT ok 95-rect sel:embed
    WAIT ok 97-rect sel:embed
    WAIT ok 99-card-open: load done
    WAIT ok 100-rect sel:embed
    CHECK ok 101-plugins: plugin-containers: 12740:S (at most 1)
    CHECK ok 102-plugin: plugin-container 12740: alive (state S, cpu ticks 1556 to 1603)
    CHECK ok 103-audio: the movie's audio: open running audible
    WAIT ok 104-launch: load done
    WAIT ok 106-rect sel:embed
    WAIT ok 108-rect sel:embed
    WAIT ok 110-card-open: load done
    WAIT ok 111-rect sel:embed
    CHECK ok 112-plugins: plugin-containers: 12740:S (at most 1)
    CHECK ok 113-plugin: plugin-container 12740: alive (state S, cpu ticks 1759 to 1805)
    CHECK ok 114-audio: the movie's audio: open running audible
    WAIT ok 115-launch: load done
    WAIT ok 117-rect sel:embed
    WAIT ok 119-rect sel:embed
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect sel:embed
    CHECK ok 123-plugins: plugin-containers: 12740:S (at most 1)
    CHECK ok 124-plugin: plugin-container 12740: alive (state S, cpu ticks 1998 to 2043)
    CHECK ok 125-audio: the movie's audio: open running audible
    WAIT ok 126-launch: load done
    WAIT ok 128-rect sel:embed
    WAIT ok 130-rect sel:embed
    WAIT ok 132-card-open: load done
    WAIT ok 133-rect sel:embed
    CHECK ok 134-plugins: plugin-containers: 12740:S (at most 1)
    CHECK ok 135-plugin: plugin-container 12740: alive (state S, cpu ticks 2221 to 2268)
    CHECK ok 136-audio: the movie's audio: open running audible
    WAIT ok 137-launch: load done
    WAIT ok 139-rect sel:embed
    WAIT ok 141-rect sel:embed
    WAIT ok 143-card-open: load done
    WAIT ok 144-rect sel:embed
    CHECK ok 145-plugins: plugin-containers: 12740:S (at most 1)
    CHECK ok 146-plugin: plugin-container 12740: alive (state S, cpu ticks 2449 to 2496)
    CHECK ok 147-audio: the movie's audio: open running audible
    WAIT ok 148-launch: load done
    WAIT ok 150-rect sel:embed
    WAIT ok 152-rect sel:embed
    WAIT ok 154-card-open: load done
    WAIT ok 155-rect sel:embed
    CHECK ok 156-plugins: plugin-containers: 12740:S (at most 1)
    CHECK ok 157-plugin: plugin-container 12740: alive (state S, cpu ticks 2699 to 2741)
    CHECK ok 158-audio: the movie's audio: open running audible
    WAIT ok 159-launch: load done
    WAIT ok 161-rect sel:embed
    WAIT ok 163-rect sel:embed
    WAIT ok 165-card-open: load done
    WAIT ok 166-rect sel:embed
    CHECK ok 167-plugins: plugin-containers: 12740:S (at most 1)
    CHECK ok 168-plugin: plugin-container 12740: alive (state S, cpu ticks 2926 to 2972)
    CHECK ok 169-audio: the movie's audio: open running audible
    WAIT ok 170-launch: load done
    WAIT ok 172-rect sel:embed
    WAIT ok 174-rect sel:embed
    WAIT ok 176-card-open: load done
    WAIT ok 177-rect sel:embed
    CHECK ok 178-plugins: plugin-containers: 12740:S (at most 1)
    CHECK ok 179-plugin: plugin-container 12740: alive (state S, cpu ticks 3164 to 3210)
    CHECK ok 180-audio: the movie's audio: open running audible
    WAIT ok 181-launch: load done
    WAIT ok 183-rect sel:embed
    WAIT ok 185-rect sel:embed
    WAIT ok 187-card-open: load done
    WAIT ok 188-rect sel:embed
    CHECK ok 189-plugins: plugin-containers: 12740:S (at most 1)
    CHECK ok 190-plugin: plugin-container 12740: alive (state S, cpu ticks 3424 to 3470)
    CHECK ok 191-audio: the movie's audio: open running audible
    WAIT ok 192-launch: load done
    WAIT ok 194-rect sel:embed
    WAIT ok 196-rect sel:embed
    WAIT ok 198-card-open: load done
    WAIT ok 199-rect sel:embed
    CHECK ok 200-plugins: plugin-containers: 12740:S (at most 1)
    CHECK ok 201-plugin: plugin-container 12740: alive (state S, cpu ticks 3679 to 3725)
    CHECK ok 202-audio: the movie's audio: open running audible
    WAIT ok 203-launch: load done
    WAIT ok 205-rect sel:embed
    WAIT ok 207-rect sel:embed
    WAIT ok 209-card-open: load done
    WAIT ok 210-rect sel:embed
    CHECK ok 211-plugins: plugin-containers: 12740:S (at most 1)
    CHECK ok 212-plugin: plugin-container 12740: alive (state S, cpu ticks 3945 to 3990)
    CHECK ok 213-audio: the movie's audio: open running audible
    WAIT ok 214-launch: load done
    WAIT ok 216-rect sel:embed
    WAIT ok 218-rect sel:embed
    WAIT ok 220-card-open: load done
    WAIT ok 221-rect sel:embed
    CHECK ok 222-plugins: plugin-containers: 12740:S (at most 1)
    CHECK ok 223-plugin: plugin-container 12740: alive (state S, cpu ticks 4252 to 4297)
    CHECK ok 224-audio: the movie's audio: open running audible
    WAIT ok 225-launch: load done
    WAIT ok 227-rect sel:embed
    WAIT ok 229-rect sel:embed
    WAIT ok 231-card-open: load done
    WAIT ok 232-rect sel:embed
    CHECK ok 233-plugins: plugin-containers: 12740:S (at most 1)
    CHECK ok 234-plugin: plugin-container 12740: alive (state S, cpu ticks 4558 to 4604)
    CHECK ok 235-audio: the movie's audio: open running audible
    CHECK ok 236-rss-within: the daemon's resident memory 123452 kB, 660 kB from the mark (at most 10240)
    CHECK ok 238-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 239-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### mojo / flash-life-cycles-game — fail

    mojo card on http://192.168.1.245:8097/title/bloxorz: connected at +1 s, load done at +7 s, 14 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_
    WAIT ok 12-rect m
    CHECK ok 13-plugin: plugin-container 24286: alive (state S, cpu ticks 135 to 194)
    WAIT ok 14-launch: load done
    WAIT ok 16-rect m
    WAIT ok 18-rect m
    WAIT ok 20-card-open: load done
    WAIT ok 21-rect m
    CHECK ok 22-plugins: plugin-containers: 24286:S (at most 1)
    CHECK ok 23-plugin: plugin-container 24286: alive (state R, cpu ticks 485 to 540)
    WAIT ok 25-launch: load done
    WAIT ok 27-rect m
    WAIT ok 29-rect m
    WAIT ok 31-card-open: load done
    WAIT ok 32-rect m
    CHECK ok 33-plugins: plugin-containers: 24286:R (at most 1)
    CHECK ok 34-plugin: plugin-container 24286: alive (state S, cpu ticks 827 to 877)
    WAIT ok 35-launch: load done
    WAIT ok 37-rect m
    WAIT ok 39-rect m
    WAIT ok 41-card-open: load done
    WAIT ok 42-rect m
    CHECK ok 43-plugins: plugin-containers: 24286:S (at most 1)
    CHECK ok 44-plugin: plugin-container 24286: alive (state S, cpu ticks 1175 to 1233)
    WAIT ok 45-launch: load done
    WAIT ok 47-rect m
    WAIT ok 49-rect m
    WAIT ok 51-card-open: load done
    WAIT ok 52-rect m
    CHECK ok 53-plugins: plugin-containers: 24286:S (at most 1)
    CHECK ok 54-plugin: plugin-container 24286: alive (state S, cpu ticks 1540 to 1596)
    WAIT ok 55-launch: load done
    WAIT ok 57-rect m
    WAIT ok 59-rect m
    WAIT ok 61-card-open: load done
    WAIT ok 62-rect m
    CHECK ok 63-plugins: plugin-containers: 24286:S (at most 1)
    CHECK ok 64-plugin: plugin-container 24286: alive (state S, cpu ticks 1917 to 1974)
    CHECK FAIL 65-launch: no load done for about:blank
    WAIT ok 67-rect m
    WAIT ok 69-rect m
    WAIT ok 71-card-open: load done
    WAIT ok 72-rect m
    CHECK ok 73-plugins: plugin-containers: 28523:S (at most 1)
    CHECK ok 74-plugin: plugin-container 28523: alive (state S, cpu ticks 386 to 441)
    WAIT ok 75-launch: load done
    WAIT ok 77-rect m
    WAIT ok 79-rect m
    WAIT ok 81-card-open: load done
    WAIT ok 82-rect m
    CHECK ok 83-plugins: plugin-containers: 28523:S (at most 1)
    CHECK ok 84-plugin: plugin-container 28523: alive (state S, cpu ticks 801 to 861)
    WAIT ok 85-launch: load done
    WAIT ok 87-rect m
    WAIT ok 89-rect m
    WAIT ok 91-card-open: load done
    WAIT ok 92-rect m
    CHECK ok 93-plugins: plugin-containers: 28523:S (at most 1)
    CHECK ok 94-plugin: plugin-container 28523: alive (state R, cpu ticks 1277 to 1336)
    WAIT ok 95-launch: load done
    WAIT ok 97-rect m
    WAIT ok 99-rect m
    WAIT ok 101-card-open: load done
    WAIT ok 102-rect m
    CHECK ok 103-plugins: plugin-containers: 28523:S (at most 1)
    CHECK ok 104-plugin: plugin-container 28523: alive (state R, cpu ticks 1848 to 1910)
    WAIT ok 105-launch: load done
    WAIT ok 107-rect m
    WAIT ok 109-rect m
    WAIT ok 111-card-open: load done
    WAIT ok 112-rect m
    CHECK ok 113-plugins: plugin-containers: 28523:R (at most 1)
    CHECK ok 114-plugin: plugin-container 28523: alive (state R, cpu ticks 2469 to 2530)
    WAIT ok 115-launch: load done
    WAIT ok 117-rect m
    WAIT ok 119-rect m
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect m
    CHECK ok 123-plugins: plugin-containers: 28523:S (at most 1)
    CHECK ok 124-plugin: plugin-container 28523: alive (state S, cpu ticks 3104 to 3164)
    WAIT ok 125-launch: load done
    WAIT ok 127-rect m
    WAIT ok 129-rect m
    WAIT ok 131-card-open: load done
    WAIT ok 132-rect m
    CHECK ok 133-plugins: plugin-containers: 28523:S (at most 1)
    CHECK ok 134-plugin: plugin-container 28523: alive (state S, cpu ticks 3835 to 3894)
    WAIT ok 135-launch: load done
    WAIT ok 137-rect m
    WAIT ok 139-rect m
    WAIT ok 141-card-open: load done
    WAIT ok 142-rect m
    CHECK ok 143-plugins: plugin-containers: 28523:S (at most 1)
    CHECK ok 144-plugin: plugin-container 28523: alive (state S, cpu ticks 4520 to 4585)
    WAIT ok 145-launch: load done
    WAIT ok 147-rect m
    WAIT ok 149-rect m
    WAIT ok 151-card-open: load done
    WAIT ok 152-rect m
    CHECK ok 153-plugins: plugin-containers: 28523:S (at most 1)
    CHECK ok 154-plugin: plugin-container 28523: alive (state S, cpu ticks 5277 to 5340)
    WAIT ok 155-launch: load done
    WAIT ok 157-rect m
    WAIT ok 159-rect m
    WAIT ok 161-card-open: load done
    WAIT ok 162-rect m
    CHECK ok 163-plugins: plugin-containers: 28523:S (at most 1)
    CHECK ok 164-plugin: plugin-container 28523: alive (state S, cpu ticks 6248 to 6313)
    WAIT ok 165-launch: load done
    WAIT ok 167-rect m
    WAIT ok 169-rect m
    WAIT ok 171-card-open: load done
    WAIT ok 172-rect m
    CHECK ok 173-plugins: plugin-containers: 28523:S (at most 1)
    CHECK ok 174-plugin: plugin-container 28523: alive (state S, cpu ticks 7273 to 7322)
    WAIT ok 175-launch: load done
    WAIT ok 177-rect m
    WAIT ok 179-rect m
    WAIT ok 181-card-open: load done
    WAIT ok 182-rect m
    CHECK ok 183-plugins: plugin-containers: 28523:S (at most 1)
    CHECK ok 184-plugin: plugin-container 28523: alive (state S, cpu ticks 8482 to 8531)
    WAIT ok 185-launch: load done
    WAIT ok 187-rect m
    WAIT ok 189-rect m
    WAIT ok 191-card-open: load done
    WAIT ok 192-rect m
    CHECK ok 193-plugins: plugin-containers: 28523:R (at most 1)
    CHECK ok 194-plugin: plugin-container 28523: alive (state R, cpu ticks 9694 to 9750)
    WAIT ok 195-launch: load done
    WAIT ok 197-rect m
    WAIT ok 199-rect m
    WAIT ok 201-card-open: load done
    WAIT ok 202-rect m
    CHECK ok 203-plugins: plugin-containers: 28523:R (at most 1)
    CHECK ok 204-plugin: plugin-container 28523: alive (state S, cpu ticks 11037 to 11090)
    WAIT ok 205-launch: load done
    WAIT ok 207-rect m
    WAIT ok 209-rect m
    WAIT ok 211-card-open: load done
    WAIT ok 212-rect m
    CHECK ok 213-plugins: plugin-containers: 28523:S (at most 1)
    CHECK ok 214-plugin: plugin-container 28523: alive (state S, cpu ticks 12389 to 12439)
    CHECK ok 215-rss-within: the daemon's resident memory 116460 kB, 7784 kB from the mark (at most 10240)
    CHECK ok 217-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### mojo / flash-life-cycles-instr — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +1 s, load done at +7 s, 9 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 12-rect sel:embed
    CHECK ok 13-plugin: plugin-container 9184: alive (state S, cpu ticks 88 to 95)
    WAIT ok 14-launch: load done
    WAIT ok 16-rect sel:embed
    WAIT ok 18-rect sel:embed
    WAIT ok 20-card-open: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 9184:S (at most 1)
    CHECK ok 23-plugin: plugin-container 9184: alive (state S, cpu ticks 200 to 207)
    WAIT ok 25-launch: load done
    WAIT ok 27-rect sel:embed
    WAIT ok 29-rect sel:embed
    WAIT ok 31-card-open: load done
    WAIT ok 32-rect sel:embed
    CHECK ok 33-plugins: plugin-containers: 9184:S (at most 1)
    CHECK ok 34-plugin: plugin-container 9184: alive (state S, cpu ticks 311 to 318)
    WAIT ok 35-launch: load done
    WAIT ok 37-rect sel:embed
    WAIT ok 39-rect sel:embed
    WAIT ok 41-card-open: load done
    WAIT ok 42-rect sel:embed
    CHECK ok 43-plugins: plugin-containers: 9184:S (at most 1)
    CHECK ok 44-plugin: plugin-container 9184: alive (state S, cpu ticks 418 to 425)
    WAIT ok 45-launch: load done
    WAIT ok 47-rect sel:embed
    WAIT ok 49-rect sel:embed
    WAIT ok 51-card-open: load done
    WAIT ok 52-rect sel:embed
    CHECK ok 53-plugins: plugin-containers: 9184:S (at most 1)
    CHECK ok 54-plugin: plugin-container 9184: alive (state S, cpu ticks 533 to 541)
    WAIT ok 55-launch: load done
    WAIT ok 57-rect sel:embed
    WAIT ok 59-rect sel:embed
    WAIT ok 61-card-open: load done
    WAIT ok 62-rect sel:embed
    CHECK ok 63-plugins: plugin-containers: 9184:S (at most 1)
    CHECK ok 64-plugin: plugin-container 9184: alive (state S, cpu ticks 646 to 653)
    WAIT ok 65-launch: load done
    WAIT ok 67-rect sel:embed
    WAIT ok 69-rect sel:embed
    WAIT ok 71-card-open: load done
    WAIT ok 72-rect sel:embed
    CHECK ok 73-plugins: plugin-containers: 9184:S (at most 1)
    CHECK ok 74-plugin: plugin-container 9184: alive (state S, cpu ticks 756 to 763)
    WAIT ok 75-launch: load done
    WAIT ok 77-rect sel:embed
    WAIT ok 79-rect sel:embed
    WAIT ok 81-card-open: load done
    WAIT ok 82-rect sel:embed
    CHECK ok 83-plugins: plugin-containers: 9184:S (at most 1)
    CHECK ok 84-plugin: plugin-container 9184: alive (state S, cpu ticks 871 to 877)
    WAIT ok 85-launch: load done
    WAIT ok 87-rect sel:embed
    WAIT ok 89-rect sel:embed
    WAIT ok 91-card-open: load done
    WAIT ok 92-rect sel:embed
    CHECK ok 93-plugins: plugin-containers: 9184:S (at most 1)
    CHECK ok 94-plugin: plugin-container 9184: alive (state S, cpu ticks 984 to 991)
    WAIT ok 95-launch: load done
    WAIT ok 97-rect sel:embed
    WAIT ok 99-rect sel:embed
    WAIT ok 101-card-open: load done
    WAIT ok 102-rect sel:embed
    CHECK ok 103-plugins: plugin-containers: 9184:S (at most 1)
    CHECK ok 104-plugin: plugin-container 9184: alive (state S, cpu ticks 1103 to 1110)
    WAIT ok 105-launch: load done
    WAIT ok 107-rect sel:embed
    WAIT ok 109-rect sel:embed
    WAIT ok 111-card-open: load done
    WAIT ok 112-rect sel:embed
    CHECK ok 113-plugins: plugin-containers: 9184:S (at most 1)
    CHECK ok 114-plugin: plugin-container 9184: alive (state S, cpu ticks 1221 to 1228)
    WAIT ok 115-launch: load done
    WAIT ok 117-rect sel:embed
    WAIT ok 119-rect sel:embed
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect sel:embed
    CHECK ok 123-plugins: plugin-containers: 9184:S (at most 1)
    CHECK ok 124-plugin: plugin-container 9184: alive (state S, cpu ticks 1339 to 1347)
    WAIT ok 125-launch: load done
    WAIT ok 127-rect sel:embed
    WAIT ok 129-rect sel:embed
    WAIT ok 131-card-open: load done
    WAIT ok 132-rect sel:embed
    CHECK ok 133-plugins: plugin-containers: 9184:S (at most 1)
    CHECK ok 134-plugin: plugin-container 9184: alive (state S, cpu ticks 1459 to 1466)
    WAIT ok 135-launch: load done
    WAIT ok 137-rect sel:embed
    WAIT ok 139-rect sel:embed
    WAIT ok 141-card-open: load done
    WAIT ok 142-rect sel:embed
    CHECK ok 143-plugins: plugin-containers: 9184:S (at most 1)
    CHECK ok 144-plugin: plugin-container 9184: alive (state S, cpu ticks 1577 to 1584)
    WAIT ok 145-launch: load done
    WAIT ok 147-rect sel:embed
    WAIT ok 149-rect sel:embed
    WAIT ok 151-card-open: load done
    WAIT ok 152-rect sel:embed
    CHECK ok 153-plugins: plugin-containers: 9184:S (at most 1)
    CHECK ok 154-plugin: plugin-container 9184: alive (state S, cpu ticks 1699 to 1706)
    WAIT ok 155-launch: load done
    WAIT ok 157-rect sel:embed
    WAIT ok 159-rect sel:embed
    WAIT ok 161-card-open: load done
    WAIT ok 162-rect sel:embed
    CHECK ok 163-plugins: plugin-containers: 9184:S (at most 1)
    CHECK ok 164-plugin: plugin-container 9184: alive (state R, cpu ticks 1825 to 1832)
    WAIT ok 165-launch: load done
    WAIT ok 167-rect sel:embed
    WAIT ok 169-rect sel:embed
    WAIT ok 171-card-open: load done
    WAIT ok 172-rect sel:embed
    CHECK ok 173-plugins: plugin-containers: 9184:S (at most 1)
    CHECK ok 174-plugin: plugin-container 9184: alive (state S, cpu ticks 1947 to 1954)
    WAIT ok 175-launch: load done
    WAIT ok 177-rect sel:embed
    WAIT ok 179-rect sel:embed
    WAIT ok 181-card-open: load done
    WAIT ok 182-rect sel:embed
    CHECK ok 183-plugins: plugin-containers: 9184:S (at most 1)
    CHECK ok 184-plugin: plugin-container 9184: alive (state S, cpu ticks 2071 to 2078)
    WAIT ok 185-launch: load done
    WAIT ok 187-rect sel:embed
    WAIT ok 189-rect sel:embed
    WAIT ok 191-card-open: load done
    WAIT ok 192-rect sel:embed
    CHECK ok 193-plugins: plugin-containers: 9184:S (at most 1)
    CHECK ok 194-plugin: plugin-container 9184: alive (state S, cpu ticks 2195 to 2202)
    WAIT ok 195-launch: load done
    WAIT ok 197-rect sel:embed
    WAIT ok 199-rect sel:embed
    WAIT ok 201-card-open: load done
    WAIT ok 202-rect sel:embed
    CHECK ok 203-plugins: plugin-containers: 9184:S (at most 1)
    CHECK ok 204-plugin: plugin-container 9184: alive (state S, cpu ticks 2334 to 2341)
    WAIT ok 205-launch: load done
    WAIT ok 207-rect sel:embed
    WAIT ok 209-rect sel:embed
    WAIT ok 211-card-open: load done
    WAIT ok 212-rect sel:embed
    CHECK ok 213-plugins: plugin-containers: 9184:S (at most 1)
    CHECK ok 214-plugin: plugin-container 9184: alive (state S, cpu ticks 2464 to 2471)
    CHECK ok 215-rss-within: the daemon's resident memory 132704 kB, 6348 kB from the mark (at most 10240)
    CHECK ok 217-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### mojo / flash-life-cycles-tone — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +7 s, 24 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect sel:embed
    CHECK ok 13-plugin: plugin-container 22885: alive (state S, cpu ticks 142 to 187)
    CHECK ok 14-audio: the movie's audio: open running audible
    WAIT ok 15-launch: load done
    WAIT ok 17-rect sel:embed
    WAIT ok 19-rect sel:embed
    WAIT ok 21-card-open: load done
    WAIT ok 22-rect sel:embed
    CHECK ok 23-plugins: plugin-containers: 22885:S (at most 1)
    CHECK ok 24-plugin: plugin-container 22885: alive (state S, cpu ticks 489 to 536)
    CHECK ok 25-audio: the movie's audio: open running audible
    WAIT ok 27-launch: load done
    WAIT ok 29-rect sel:embed
    WAIT ok 31-rect sel:embed
    WAIT ok 33-card-open: load done
    WAIT ok 34-rect sel:embed
    CHECK ok 35-plugins: plugin-containers: 22885:S (at most 1)
    CHECK ok 36-plugin: plugin-container 22885: alive (state S, cpu ticks 816 to 863)
    CHECK ok 37-audio: the movie's audio: open running audible
    WAIT ok 38-launch: load done
    WAIT ok 40-rect sel:embed
    WAIT ok 42-rect sel:embed
    WAIT ok 44-card-open: load done
    WAIT ok 45-rect sel:embed
    CHECK ok 46-plugins: plugin-containers: 22885:S (at most 1)
    CHECK ok 47-plugin: plugin-container 22885: alive (state S, cpu ticks 1155 to 1201)
    CHECK ok 48-audio: the movie's audio: open running audible
    WAIT ok 49-launch: load done
    WAIT ok 51-rect sel:embed
    WAIT ok 53-rect sel:embed
    WAIT ok 55-card-open: load done
    WAIT ok 56-rect sel:embed
    CHECK ok 57-plugins: plugin-containers: 22885:S (at most 1)
    CHECK ok 58-plugin: plugin-container 22885: alive (state S, cpu ticks 1517 to 1564)
    CHECK ok 59-audio: the movie's audio: open running audible
    WAIT ok 60-launch: load done
    WAIT ok 62-rect sel:embed
    WAIT ok 64-rect sel:embed
    WAIT ok 66-card-open: load done
    WAIT ok 67-rect sel:embed
    CHECK ok 68-plugins: plugin-containers: 22885:S (at most 1)
    CHECK ok 69-plugin: plugin-container 22885: alive (state S, cpu ticks 1890 to 1937)
    CHECK ok 70-audio: the movie's audio: open running audible
    WAIT ok 71-launch: load done
    WAIT ok 73-rect sel:embed
    WAIT ok 75-rect sel:embed
    WAIT ok 77-card-open: load done
    WAIT ok 78-rect sel:embed
    CHECK ok 79-plugins: plugin-containers: 22885:S (at most 1)
    CHECK ok 80-plugin: plugin-container 22885: alive (state S, cpu ticks 2278 to 2324)
    CHECK ok 81-audio: the movie's audio: open running audible
    WAIT ok 82-launch: load done
    WAIT ok 84-rect sel:embed
    WAIT ok 86-rect sel:embed
    WAIT ok 88-card-open: load done
    WAIT ok 89-rect sel:embed
    CHECK ok 90-plugins: plugin-containers: 22885:S (at most 1)
    CHECK ok 91-plugin: plugin-container 22885: alive (state R, cpu ticks 2692 to 2738)
    CHECK ok 92-audio: the movie's audio: open running audible
    WAIT ok 93-launch: load done
    WAIT ok 95-rect sel:embed
    WAIT ok 97-rect sel:embed
    WAIT ok 99-card-open: load done
    WAIT ok 100-rect sel:embed
    CHECK ok 101-plugins: plugin-containers: 22885:S (at most 1)
    CHECK ok 102-plugin: plugin-container 22885: alive (state S, cpu ticks 3120 to 3166)
    CHECK ok 103-audio: the movie's audio: open running audible
    WAIT ok 104-launch: load done
    WAIT ok 106-rect sel:embed
    WAIT ok 108-rect sel:embed
    WAIT ok 110-card-open: load done
    WAIT ok 111-rect sel:embed
    CHECK ok 112-plugins: plugin-containers: 22885:S (at most 1)
    CHECK ok 113-plugin: plugin-container 22885: alive (state S, cpu ticks 3578 to 3623)
    CHECK ok 114-audio: the movie's audio: open running audible
    WAIT ok 115-launch: load done
    WAIT ok 117-rect sel:embed
    WAIT ok 119-rect sel:embed
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect sel:embed
    CHECK ok 123-plugins: plugin-containers: 22885:S (at most 1)
    CHECK ok 124-plugin: plugin-container 22885: alive (state S, cpu ticks 4054 to 4099)
    CHECK ok 125-audio: the movie's audio: open running audible
    WAIT ok 126-launch: load done
    WAIT ok 128-rect sel:embed
    WAIT ok 130-rect sel:embed
    WAIT ok 132-card-open: load done
    WAIT ok 133-rect sel:embed
    CHECK ok 134-plugins: plugin-containers: 22885:S (at most 1)
    CHECK ok 135-plugin: plugin-container 22885: alive (state S, cpu ticks 4585 to 4629)
    CHECK ok 136-audio: the movie's audio: open running audible
    WAIT ok 137-launch: load done
    WAIT ok 139-rect sel:embed
    WAIT ok 141-rect sel:embed
    WAIT ok 143-card-open: load done
    WAIT ok 144-rect sel:embed
    CHECK ok 145-plugins: plugin-containers: 22885:R (at most 1)
    CHECK ok 146-plugin: plugin-container 22885: alive (state S, cpu ticks 5138 to 5184)
    CHECK ok 147-audio: the movie's audio: open running audible
    WAIT ok 148-launch: load done
    WAIT ok 150-rect sel:embed
    WAIT ok 152-rect sel:embed
    WAIT ok 154-card-open: load done
    WAIT ok 155-rect sel:embed
    CHECK ok 156-plugins: plugin-containers: 22885:S (at most 1)
    CHECK ok 157-plugin: plugin-container 22885: alive (state S, cpu ticks 5705 to 5752)
    CHECK ok 158-audio: the movie's audio: open running audible
    WAIT ok 159-launch: load done
    WAIT ok 161-rect sel:embed
    WAIT ok 163-rect sel:embed
    WAIT ok 165-card-open: load done
    WAIT ok 166-rect sel:embed
    CHECK ok 167-plugins: plugin-containers: 22885:S (at most 1)
    CHECK ok 168-plugin: plugin-container 22885: alive (state S, cpu ticks 6119 to 6167)
    CHECK ok 169-audio: the movie's audio: open running audible
    WAIT ok 170-launch: load done
    WAIT ok 172-rect sel:embed
    WAIT ok 174-rect sel:embed
    WAIT ok 176-card-open: load done
    WAIT ok 177-rect sel:embed
    CHECK ok 178-plugins: plugin-containers: 22885:S (at most 1)
    CHECK ok 179-plugin: plugin-container 22885: alive (state S, cpu ticks 6468 to 6516)
    CHECK ok 180-audio: the movie's audio: open running audible
    WAIT ok 181-launch: load done
    WAIT ok 183-rect sel:embed
    WAIT ok 185-rect sel:embed
    WAIT ok 187-card-open: load done
    WAIT ok 188-rect sel:embed
    CHECK ok 189-plugins: plugin-containers: 22885:S (at most 1)
    CHECK ok 190-plugin: plugin-container 22885: alive (state S, cpu ticks 6790 to 6836)
    CHECK ok 191-audio: the movie's audio: open running audible
    WAIT ok 192-launch: load done
    WAIT ok 194-rect sel:embed
    WAIT ok 196-rect sel:embed
    WAIT ok 198-card-open: load done
    WAIT ok 199-rect sel:embed
    CHECK ok 200-plugins: plugin-containers: 22885:S (at most 1)
    CHECK ok 201-plugin: plugin-container 22885: alive (state S, cpu ticks 7120 to 7167)
    CHECK ok 202-audio: the movie's audio: open running audible
    WAIT ok 203-launch: load done
    WAIT ok 205-rect sel:embed
    WAIT ok 207-rect sel:embed
    WAIT ok 209-card-open: load done
    WAIT ok 210-rect sel:embed
    CHECK ok 211-plugins: plugin-containers: 22885:S (at most 1)
    CHECK ok 212-plugin: plugin-container 22885: alive (state R, cpu ticks 7494 to 7540)
    CHECK ok 213-audio: the movie's audio: open running audible
    WAIT ok 214-launch: load done
    WAIT ok 216-rect sel:embed
    WAIT ok 218-rect sel:embed
    WAIT ok 220-card-open: load done
    WAIT ok 221-rect sel:embed
    CHECK ok 222-plugins: plugin-containers: 22885:S (at most 1)
    CHECK ok 223-plugin: plugin-container 22885: alive (state S, cpu ticks 7875 to 7923)
    CHECK ok 224-audio: the movie's audio: open running audible
    WAIT ok 225-launch: load done
    WAIT ok 227-rect sel:embed
    WAIT ok 229-rect sel:embed
    WAIT ok 231-card-open: load done
    WAIT ok 232-rect sel:embed
    CHECK ok 233-plugins: plugin-containers: 22885:R (at most 1)
    CHECK ok 234-plugin: plugin-container 22885: alive (state S, cpu ticks 8306 to 8352)
    CHECK ok 235-audio: the movie's audio: open running audible
    CHECK ok 236-rss-within: the daemon's resident memory 127388 kB, 3100 kB from the mark (at most 10240)
    CHECK ok 238-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 239-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

