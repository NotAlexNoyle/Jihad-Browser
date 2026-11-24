# Finger suite report — 2026-11-24T03:56:31

Shells: enyo, mochi, mojo. Scripts: 3. 5830 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-life-cycles-game | **fail** | 144 ok, 1 failed | CHECK FAIL 145-launch: no load done for about:blank; frames: kept/enyo-flash-life-cycles-game-145-launch_.jpg | cavekit-flash.md R10 |
| enyo | flash-life-cycles-instr | **fail** | 144 ok, 1 failed | CHECK FAIL 14-launch: no load done for about:blank; frames: kept/enyo-flash-life-cycles-instr-14-launch_.jpg | cavekit-flash.md R10 |
| enyo | flash-life-cycles-tone | **pass** | 166 ok, 0 failed | CHECK ok 239-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?) | cavekit-flash.md R10 |
| mochi | flash-life-cycles-game | **pass** | 145 ok, 0 failed | CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?) | cavekit-flash.md R10 |
| mochi | flash-life-cycles-instr | **pass** | 145 ok, 0 failed | CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?) | cavekit-flash.md R10 |
| mochi | flash-life-cycles-tone | **pass** | 166 ok, 0 failed | CHECK ok 239-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?) | cavekit-flash.md R10 |
| mojo | flash-life-cycles-game | **fail** | 144 ok, 1 failed | CHECK FAIL 165-launch: no load done for about:blank; frames: kept/mojo-flash-life-cycles-game-165-launch_.jpg | cavekit-flash.md R10 |
| mojo | flash-life-cycles-instr | **pass** | 145 ok, 0 failed | CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?) | cavekit-flash.md R10 |
| mojo | flash-life-cycles-tone | **fail** | 164 ok, 2 failed | CHECK FAIL 159-launch: no load done for about:blank / CHECK FAIL 236-rss-within: the daemon is another process than at the mark; frames: kept/mojo-flash-life-cycles-tone-159-launch_.jpg, kept/mojo-flash-life-cycles-tone-236-rss-within_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (08346/465030237) jihad (start) running, process 15008
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (08350/238168755) jihad-mochi (start) running, process 17752
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (08354/262084754) jihad-mojo (start) running, process 2355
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

    enyo card on http://192.168.1.245:8097/title/bloxorz: connected at +2 s, load done at +8 s, 23 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_
    WAIT ok 12-rect m
    CHECK ok 13-plugin: plugin-container 7899: alive (state S, cpu ticks 149 to 214)
    WAIT ok 14-launch: load done
    WAIT ok 16-rect m
    WAIT ok 18-rect m
    WAIT ok 20-card-open: load done
    WAIT ok 21-rect m
    CHECK ok 22-plugins: plugin-containers: 7899:S (at most 1)
    CHECK ok 23-plugin: plugin-container 7899: alive (state S, cpu ticks 422 to 477)
    WAIT ok 25-launch: load done
    WAIT ok 27-rect m
    WAIT ok 29-rect m
    WAIT ok 31-card-open: load done
    WAIT ok 32-rect m
    CHECK ok 33-plugins: plugin-containers: 7899:S (at most 1)
    CHECK ok 34-plugin: plugin-container 7899: alive (state S, cpu ticks 712 to 767)
    WAIT ok 35-launch: load done
    WAIT ok 37-rect m
    WAIT ok 39-rect m
    WAIT ok 41-card-open: load done
    WAIT ok 42-rect m
    CHECK ok 43-plugins: plugin-containers: 7899:S (at most 1)
    CHECK ok 44-plugin: plugin-container 7899: alive (state S, cpu ticks 996 to 1050)
    WAIT ok 45-launch: load done
    WAIT ok 47-rect m
    WAIT ok 49-rect m
    WAIT ok 51-card-open: load done
    WAIT ok 52-rect m
    CHECK ok 53-plugins: plugin-containers: 7899:S (at most 1)
    CHECK ok 54-plugin: plugin-container 7899: alive (state S, cpu ticks 1295 to 1354)
    WAIT ok 55-launch: load done
    WAIT ok 57-rect m
    WAIT ok 59-rect m
    WAIT ok 61-card-open: load done
    WAIT ok 62-rect m
    CHECK ok 63-plugins: plugin-containers: 7899:S (at most 1)
    CHECK ok 64-plugin: plugin-container 7899: alive (state S, cpu ticks 1580 to 1643)
    WAIT ok 65-launch: load done
    WAIT ok 67-rect m
    WAIT ok 69-rect m
    WAIT ok 71-card-open: load done
    WAIT ok 72-rect m
    CHECK ok 73-plugins: plugin-containers: 7899:S (at most 1)
    CHECK ok 74-plugin: plugin-container 7899: alive (state S, cpu ticks 1860 to 1916)
    WAIT ok 75-launch: load done
    WAIT ok 77-rect m
    WAIT ok 79-rect m
    WAIT ok 81-card-open: load done
    WAIT ok 82-rect m
    CHECK ok 83-plugins: plugin-containers: 7899:S (at most 1)
    CHECK ok 84-plugin: plugin-container 7899: alive (state S, cpu ticks 2144 to 2198)
    WAIT ok 85-launch: load done
    WAIT ok 87-rect m
    WAIT ok 89-rect m
    WAIT ok 91-card-open: load done
    WAIT ok 92-rect m
    CHECK ok 93-plugins: plugin-containers: 7899:S (at most 1)
    CHECK ok 94-plugin: plugin-container 7899: alive (state R, cpu ticks 2365 to 2420)
    WAIT ok 95-launch: load done
    WAIT ok 97-rect m
    WAIT ok 99-rect m
    WAIT ok 101-card-open: load done
    WAIT ok 102-rect m
    CHECK ok 103-plugins: plugin-containers: 7899:S (at most 1)
    CHECK ok 104-plugin: plugin-container 7899: alive (state S, cpu ticks 2613 to 2671)
    WAIT ok 105-launch: load done
    WAIT ok 107-rect m
    WAIT ok 109-rect m
    WAIT ok 111-card-open: load done
    WAIT ok 112-rect m
    CHECK ok 113-plugins: plugin-containers: 7899:S (at most 1)
    CHECK ok 114-plugin: plugin-container 7899: alive (state S, cpu ticks 2822 to 2877)
    WAIT ok 115-launch: load done
    WAIT ok 117-rect m
    WAIT ok 119-rect m
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect m
    CHECK ok 123-plugins: plugin-containers: 7899:S (at most 1)
    CHECK ok 124-plugin: plugin-container 7899: alive (state R, cpu ticks 3074 to 3133)
    WAIT ok 125-launch: load done
    WAIT ok 127-rect m
    WAIT ok 129-rect m
    WAIT ok 131-card-open: load done
    WAIT ok 132-rect m
    CHECK ok 133-plugins: plugin-containers: 7899:S (at most 1)
    CHECK ok 134-plugin: plugin-container 7899: alive (state S, cpu ticks 3309 to 3365)
    WAIT ok 135-launch: load done
    WAIT ok 137-rect m
    WAIT ok 139-rect m
    WAIT ok 141-card-open: load done
    WAIT ok 142-rect m
    CHECK ok 143-plugins: plugin-containers: 7899:S (at most 1)
    CHECK ok 144-plugin: plugin-container 7899: alive (state S, cpu ticks 3560 to 3617)
    CHECK FAIL 145-launch: no load done for about:blank
    WAIT ok 147-rect m
    WAIT ok 149-rect m
    WAIT ok 151-card-open: load done
    WAIT ok 152-rect m
    CHECK ok 153-plugins: plugin-containers: 16360:S (at most 1)
    CHECK ok 154-plugin: plugin-container 16360: alive (state S, cpu ticks 164 to 227)
    WAIT ok 155-launch: load done
    WAIT ok 157-rect m
    WAIT ok 159-rect m
    WAIT ok 161-card-open: load done
    WAIT ok 162-rect m
    CHECK ok 163-plugins: plugin-containers: 16360:S (at most 1)
    CHECK ok 164-plugin: plugin-container 16360: alive (state S, cpu ticks 448 to 508)
    WAIT ok 165-launch: load done
    WAIT ok 167-rect m
    WAIT ok 169-rect m
    WAIT ok 171-card-open: load done
    WAIT ok 172-rect m
    CHECK ok 173-plugins: plugin-containers: 16360:S (at most 1)
    CHECK ok 174-plugin: plugin-container 16360: alive (state R, cpu ticks 704 to 763)
    WAIT ok 175-launch: load done
    WAIT ok 177-rect m
    WAIT ok 179-rect m
    WAIT ok 181-card-open: load done
    WAIT ok 182-rect m
    CHECK ok 183-plugins: plugin-containers: 16360:S (at most 1)
    CHECK ok 184-plugin: plugin-container 16360: alive (state S, cpu ticks 975 to 1035)
    WAIT ok 185-launch: load done
    WAIT ok 187-rect m
    WAIT ok 189-rect m
    WAIT ok 191-card-open: load done
    WAIT ok 192-rect m
    CHECK ok 193-plugins: plugin-containers: 16360:S (at most 1)
    CHECK ok 194-plugin: plugin-container 16360: alive (state S, cpu ticks 1259 to 1318)
    WAIT ok 195-launch: load done
    WAIT ok 197-rect m
    WAIT ok 199-rect m
    WAIT ok 201-card-open: load done
    WAIT ok 202-rect m
    CHECK ok 203-plugins: plugin-containers: 16360:S (at most 1)
    CHECK ok 204-plugin: plugin-container 16360: alive (state S, cpu ticks 1548 to 1607)
    WAIT ok 205-launch: load done
    WAIT ok 207-rect m
    WAIT ok 209-rect m
    WAIT ok 211-card-open: load done
    WAIT ok 212-rect m
    CHECK ok 213-plugins: plugin-containers: 16360:S (at most 1)
    CHECK ok 214-plugin: plugin-container 16360: alive (state S, cpu ticks 1825 to 1885)
    CHECK ok 215-rss-within: the daemon's resident memory 119972 kB, 9336 kB from the mark (at most 10240)
    CHECK ok 217-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### enyo / flash-life-cycles-instr — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +2 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 12-rect sel:embed
    CHECK ok 13-plugin: plugin-container 23501: alive (state S, cpu ticks 93 to 101)
    CHECK FAIL 14-launch: no load done for about:blank
    WAIT ok 16-rect sel:embed
    WAIT ok 18-rect sel:embed
    WAIT ok 20-card-open: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 24940:S (at most 1)
    CHECK ok 23-plugin: plugin-container 24940: alive (state S, cpu ticks 140 to 147)
    WAIT ok 25-launch: load done
    WAIT ok 27-rect sel:embed
    WAIT ok 29-rect sel:embed
    WAIT ok 31-card-open: load done
    WAIT ok 32-rect sel:embed
    CHECK ok 33-plugins: plugin-containers: 24940:S (at most 1)
    CHECK ok 34-plugin: plugin-container 24940: alive (state S, cpu ticks 216 to 223)
    WAIT ok 35-launch: load done
    WAIT ok 37-rect sel:embed
    WAIT ok 39-rect sel:embed
    WAIT ok 41-card-open: load done
    WAIT ok 42-rect sel:embed
    CHECK ok 43-plugins: plugin-containers: 24940:S (at most 1)
    CHECK ok 44-plugin: plugin-container 24940: alive (state S, cpu ticks 312 to 318)
    WAIT ok 45-launch: load done
    WAIT ok 47-rect sel:embed
    WAIT ok 49-rect sel:embed
    WAIT ok 51-card-open: load done
    WAIT ok 52-rect sel:embed
    CHECK ok 53-plugins: plugin-containers: 24940:S (at most 1)
    CHECK ok 54-plugin: plugin-container 24940: alive (state S, cpu ticks 409 to 417)
    WAIT ok 55-launch: load done
    WAIT ok 57-rect sel:embed
    WAIT ok 59-rect sel:embed
    WAIT ok 61-card-open: load done
    WAIT ok 62-rect sel:embed
    CHECK ok 63-plugins: plugin-containers: 24940:S (at most 1)
    CHECK ok 64-plugin: plugin-container 24940: alive (state S, cpu ticks 489 to 496)
    WAIT ok 65-launch: load done
    WAIT ok 67-rect sel:embed
    WAIT ok 69-rect sel:embed
    WAIT ok 71-card-open: load done
    WAIT ok 72-rect sel:embed
    CHECK ok 73-plugins: plugin-containers: 24940:S (at most 1)
    CHECK ok 74-plugin: plugin-container 24940: alive (state S, cpu ticks 566 to 574)
    WAIT ok 75-launch: load done
    WAIT ok 77-rect sel:embed
    WAIT ok 79-rect sel:embed
    WAIT ok 81-card-open: load done
    WAIT ok 82-rect sel:embed
    CHECK ok 83-plugins: plugin-containers: 24940:S (at most 1)
    CHECK ok 84-plugin: plugin-container 24940: alive (state S, cpu ticks 670 to 677)
    WAIT ok 85-launch: load done
    WAIT ok 87-rect sel:embed
    WAIT ok 89-rect sel:embed
    WAIT ok 91-card-open: load done
    WAIT ok 92-rect sel:embed
    CHECK ok 93-plugins: plugin-containers: 24940:S (at most 1)
    CHECK ok 94-plugin: plugin-container 24940: alive (state S, cpu ticks 749 to 756)
    WAIT ok 95-launch: load done
    WAIT ok 97-rect sel:embed
    WAIT ok 99-rect sel:embed
    WAIT ok 101-card-open: load done
    WAIT ok 102-rect sel:embed
    CHECK ok 103-plugins: plugin-containers: 24940:S (at most 1)
    CHECK ok 104-plugin: plugin-container 24940: alive (state S, cpu ticks 830 to 838)
    WAIT ok 105-launch: load done
    WAIT ok 107-rect sel:embed
    WAIT ok 109-rect sel:embed
    WAIT ok 111-card-open: load done
    WAIT ok 112-rect sel:embed
    CHECK ok 113-plugins: plugin-containers: 24940:S (at most 1)
    CHECK ok 114-plugin: plugin-container 24940: alive (state S, cpu ticks 941 to 948)
    WAIT ok 115-launch: load done
    WAIT ok 117-rect sel:embed
    WAIT ok 119-rect sel:embed
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect sel:embed
    CHECK ok 123-plugins: plugin-containers: 24940:S (at most 1)
    CHECK ok 124-plugin: plugin-container 24940: alive (state S, cpu ticks 1024 to 1031)
    WAIT ok 125-launch: load done
    WAIT ok 127-rect sel:embed
    WAIT ok 129-rect sel:embed
    WAIT ok 131-card-open: load done
    WAIT ok 132-rect sel:embed
    CHECK ok 133-plugins: plugin-containers: 24940:S (at most 1)
    CHECK ok 134-plugin: plugin-container 24940: alive (state S, cpu ticks 1132 to 1140)
    WAIT ok 135-launch: load done
    WAIT ok 137-rect sel:embed
    WAIT ok 139-rect sel:embed
    WAIT ok 141-card-open: load done
    WAIT ok 142-rect sel:embed
    CHECK ok 143-plugins: plugin-containers: 24940:S (at most 1)
    CHECK ok 144-plugin: plugin-container 24940: alive (state S, cpu ticks 1239 to 1245)
    WAIT ok 145-launch: load done
    WAIT ok 147-rect sel:embed
    WAIT ok 149-rect sel:embed
    WAIT ok 151-card-open: load done
    WAIT ok 152-rect sel:embed
    CHECK ok 153-plugins: plugin-containers: 24940:S (at most 1)
    CHECK ok 154-plugin: plugin-container 24940: alive (state S, cpu ticks 1355 to 1362)
    WAIT ok 155-launch: load done
    WAIT ok 157-rect sel:embed
    WAIT ok 159-rect sel:embed
    WAIT ok 161-card-open: load done
    WAIT ok 162-rect sel:embed
    CHECK ok 163-plugins: plugin-containers: 24940:S (at most 1)
    CHECK ok 164-plugin: plugin-container 24940: alive (state S, cpu ticks 1460 to 1467)
    WAIT ok 165-launch: load done
    WAIT ok 167-rect sel:embed
    WAIT ok 169-rect sel:embed
    WAIT ok 171-card-open: load done
    WAIT ok 172-rect sel:embed
    CHECK ok 173-plugins: plugin-containers: 24940:S (at most 1)
    CHECK ok 174-plugin: plugin-container 24940: alive (state S, cpu ticks 1566 to 1573)
    WAIT ok 175-launch: load done
    WAIT ok 177-rect sel:embed
    WAIT ok 179-rect sel:embed
    WAIT ok 181-card-open: load done
    WAIT ok 182-rect sel:embed
    CHECK ok 183-plugins: plugin-containers: 24940:S (at most 1)
    CHECK ok 184-plugin: plugin-container 24940: alive (state S, cpu ticks 1671 to 1678)
    WAIT ok 185-launch: load done
    WAIT ok 187-rect sel:embed
    WAIT ok 189-rect sel:embed
    WAIT ok 191-card-open: load done
    WAIT ok 192-rect sel:embed
    CHECK ok 193-plugins: plugin-containers: 24940:S (at most 1)
    CHECK ok 194-plugin: plugin-container 24940: alive (state S, cpu ticks 1777 to 1784)
    WAIT ok 195-launch: load done
    WAIT ok 197-rect sel:embed
    WAIT ok 199-rect sel:embed
    WAIT ok 201-card-open: load done
    WAIT ok 202-rect sel:embed
    CHECK ok 203-plugins: plugin-containers: 24940:S (at most 1)
    CHECK ok 204-plugin: plugin-container 24940: alive (state S, cpu ticks 1887 to 1895)
    WAIT ok 205-launch: load done
    WAIT ok 207-rect sel:embed
    WAIT ok 209-rect sel:embed
    WAIT ok 211-card-open: load done
    WAIT ok 212-rect sel:embed
    CHECK ok 213-plugins: plugin-containers: 24940:S (at most 1)
    CHECK ok 214-plugin: plugin-container 24940: alive (state S, cpu ticks 1996 to 2003)
    CHECK ok 215-rss-within: the daemon's resident memory 128948 kB, -8496 kB from the mark (at most 10240)
    CHECK ok 217-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### enyo / flash-life-cycles-tone — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +8 s, 20 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect sel:embed
    CHECK ok 13-plugin: plugin-container 3790: alive (state S, cpu ticks 139 to 185)
    CHECK ok 14-audio: the movie's audio: open running audible
    WAIT ok 15-launch: load done
    WAIT ok 17-rect sel:embed
    WAIT ok 19-rect sel:embed
    WAIT ok 21-card-open: load done
    WAIT ok 22-rect sel:embed
    CHECK ok 23-plugins: plugin-containers: 3790:S (at most 1)
    CHECK ok 24-plugin: plugin-container 3790: alive (state S, cpu ticks 375 to 422)
    CHECK ok 25-audio: the movie's audio: open running audible
    WAIT ok 27-launch: load done
    WAIT ok 29-rect sel:embed
    WAIT ok 31-rect sel:embed
    WAIT ok 33-card-open: load done
    WAIT ok 34-rect sel:embed
    CHECK ok 35-plugins: plugin-containers: 3790:S (at most 1)
    CHECK ok 36-plugin: plugin-container 3790: alive (state S, cpu ticks 612 to 657)
    CHECK ok 37-audio: the movie's audio: open running audible
    WAIT ok 38-launch: load done
    WAIT ok 40-rect sel:embed
    WAIT ok 42-rect sel:embed
    WAIT ok 44-card-open: load done
    WAIT ok 45-rect sel:embed
    CHECK ok 46-plugins: plugin-containers: 3790:R (at most 1)
    CHECK ok 47-plugin: plugin-container 3790: alive (state S, cpu ticks 862 to 911)
    CHECK ok 48-audio: the movie's audio: open running audible
    WAIT ok 49-launch: load done
    WAIT ok 51-rect sel:embed
    WAIT ok 53-rect sel:embed
    WAIT ok 55-card-open: load done
    WAIT ok 56-rect sel:embed
    CHECK ok 57-plugins: plugin-containers: 3790:S (at most 1)
    CHECK ok 58-plugin: plugin-container 3790: alive (state S, cpu ticks 1087 to 1134)
    CHECK ok 59-audio: the movie's audio: open running audible
    WAIT ok 60-launch: load done
    WAIT ok 62-rect sel:embed
    WAIT ok 64-rect sel:embed
    WAIT ok 66-card-open: load done
    WAIT ok 67-rect sel:embed
    CHECK ok 68-plugins: plugin-containers: 3790:S (at most 1)
    CHECK ok 69-plugin: plugin-container 3790: alive (state S, cpu ticks 1332 to 1380)
    CHECK ok 70-audio: the movie's audio: open running audible
    WAIT ok 71-launch: load done
    WAIT ok 73-rect sel:embed
    WAIT ok 75-rect sel:embed
    WAIT ok 77-card-open: load done
    WAIT ok 78-rect sel:embed
    CHECK ok 79-plugins: plugin-containers: 3790:S (at most 1)
    CHECK ok 80-plugin: plugin-container 3790: alive (state S, cpu ticks 1566 to 1611)
    CHECK ok 81-audio: the movie's audio: open running audible
    WAIT ok 82-launch: load done
    WAIT ok 84-rect sel:embed
    WAIT ok 86-rect sel:embed
    WAIT ok 88-card-open: load done
    WAIT ok 89-rect sel:embed
    CHECK ok 90-plugins: plugin-containers: 3790:S (at most 1)
    CHECK ok 91-plugin: plugin-container 3790: alive (state S, cpu ticks 1817 to 1866)
    CHECK ok 92-audio: the movie's audio: open running audible
    WAIT ok 93-launch: load done
    WAIT ok 95-rect sel:embed
    WAIT ok 97-rect sel:embed
    WAIT ok 99-card-open: load done
    WAIT ok 100-rect sel:embed
    CHECK ok 101-plugins: plugin-containers: 3790:S (at most 1)
    CHECK ok 102-plugin: plugin-container 3790: alive (state S, cpu ticks 2077 to 2124)
    CHECK ok 103-audio: the movie's audio: open running audible
    WAIT ok 104-launch: load done
    WAIT ok 106-rect sel:embed
    WAIT ok 108-rect sel:embed
    WAIT ok 110-card-open: load done
    WAIT ok 111-rect sel:embed
    CHECK ok 112-plugins: plugin-containers: 3790:S (at most 1)
    CHECK ok 113-plugin: plugin-container 3790: alive (state S, cpu ticks 2361 to 2407)
    CHECK ok 114-audio: the movie's audio: open running audible
    WAIT ok 115-launch: load done
    WAIT ok 117-rect sel:embed
    WAIT ok 119-rect sel:embed
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect sel:embed
    CHECK ok 123-plugins: plugin-containers: 3790:S (at most 1)
    CHECK ok 124-plugin: plugin-container 3790: alive (state S, cpu ticks 2631 to 2680)
    CHECK ok 125-audio: the movie's audio: open running audible
    WAIT ok 126-launch: load done
    WAIT ok 128-rect sel:embed
    WAIT ok 130-rect sel:embed
    WAIT ok 132-card-open: load done
    WAIT ok 133-rect sel:embed
    CHECK ok 134-plugins: plugin-containers: 3790:S (at most 1)
    CHECK ok 135-plugin: plugin-container 3790: alive (state S, cpu ticks 2920 to 2964)
    CHECK ok 136-audio: the movie's audio: open running audible
    WAIT ok 137-launch: load done
    WAIT ok 139-rect sel:embed
    WAIT ok 141-rect sel:embed
    WAIT ok 143-card-open: load done
    WAIT ok 144-rect sel:embed
    CHECK ok 145-plugins: plugin-containers: 3790:S (at most 1)
    CHECK ok 146-plugin: plugin-container 3790: alive (state R, cpu ticks 3210 to 3256)
    CHECK ok 147-audio: the movie's audio: open running audible
    WAIT ok 148-launch: load done
    WAIT ok 150-rect sel:embed
    WAIT ok 152-rect sel:embed
    WAIT ok 154-card-open: load done
    WAIT ok 155-rect sel:embed
    CHECK ok 156-plugins: plugin-containers: 3790:S (at most 1)
    CHECK ok 157-plugin: plugin-container 3790: alive (state S, cpu ticks 3519 to 3566)
    CHECK ok 158-audio: the movie's audio: open running audible
    WAIT ok 159-launch: load done
    WAIT ok 161-rect sel:embed
    WAIT ok 163-rect sel:embed
    WAIT ok 165-card-open: load done
    WAIT ok 166-rect sel:embed
    CHECK ok 167-plugins: plugin-containers: 3790:S (at most 1)
    CHECK ok 168-plugin: plugin-container 3790: alive (state S, cpu ticks 3819 to 3866)
    CHECK ok 169-audio: the movie's audio: open running audible
    WAIT ok 170-launch: load done
    WAIT ok 172-rect sel:embed
    WAIT ok 174-rect sel:embed
    WAIT ok 176-card-open: load done
    WAIT ok 177-rect sel:embed
    CHECK ok 178-plugins: plugin-containers: 3790:S (at most 1)
    CHECK ok 179-plugin: plugin-container 3790: alive (state S, cpu ticks 4126 to 4175)
    CHECK ok 180-audio: the movie's audio: open running audible
    WAIT ok 181-launch: load done
    WAIT ok 183-rect sel:embed
    WAIT ok 185-rect sel:embed
    WAIT ok 187-card-open: load done
    WAIT ok 188-rect sel:embed
    CHECK ok 189-plugins: plugin-containers: 3790:S (at most 1)
    CHECK ok 190-plugin: plugin-container 3790: alive (state S, cpu ticks 4470 to 4519)
    CHECK ok 191-audio: the movie's audio: open running audible
    WAIT ok 192-launch: load done
    WAIT ok 194-rect sel:embed
    WAIT ok 196-rect sel:embed
    WAIT ok 198-card-open: load done
    WAIT ok 199-rect sel:embed
    CHECK ok 200-plugins: plugin-containers: 3790:S (at most 1)
    CHECK ok 201-plugin: plugin-container 3790: alive (state S, cpu ticks 4829 to 4878)
    CHECK ok 202-audio: the movie's audio: open running audible
    WAIT ok 203-launch: load done
    WAIT ok 205-rect sel:embed
    WAIT ok 207-rect sel:embed
    WAIT ok 209-card-open: load done
    WAIT ok 210-rect sel:embed
    CHECK ok 211-plugins: plugin-containers: 3790:S (at most 1)
    CHECK ok 212-plugin: plugin-container 3790: alive (state S, cpu ticks 5175 to 5217)
    CHECK ok 213-audio: the movie's audio: open running audible
    WAIT ok 214-launch: load done
    WAIT ok 216-rect sel:embed
    WAIT ok 218-rect sel:embed
    WAIT ok 220-card-open: load done
    WAIT ok 221-rect sel:embed
    CHECK ok 222-plugins: plugin-containers: 3790:S (at most 1)
    CHECK ok 223-plugin: plugin-container 3790: alive (state S, cpu ticks 5503 to 5552)
    CHECK ok 224-audio: the movie's audio: open running audible
    WAIT ok 225-launch: load done
    WAIT ok 227-rect sel:embed
    WAIT ok 229-rect sel:embed
    WAIT ok 231-card-open: load done
    WAIT ok 232-rect sel:embed
    CHECK ok 233-plugins: plugin-containers: 3790:S (at most 1)
    CHECK ok 234-plugin: plugin-container 3790: alive (state S, cpu ticks 5820 to 5869)
    CHECK ok 235-audio: the movie's audio: open running audible
    CHECK ok 236-rss-within: the daemon's resident memory 127840 kB, 776 kB from the mark (at most 10240)
    CHECK ok 238-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 239-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### mochi / flash-life-cycles-game — pass

    mochi card on http://192.168.1.245:8097/title/bloxorz: connected at +2 s, load done at +10 s, 45 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_G
    WAIT ok 12-rect m
    CHECK ok 13-plugin: plugin-container 16332: alive (state S, cpu ticks 192 to 242)
    WAIT ok 14-launch: load done
    WAIT ok 16-rect m
    WAIT ok 18-rect m
    WAIT ok 20-card-open: load done
    WAIT ok 21-rect m
    CHECK ok 22-plugins: plugin-containers: 16332:R (at most 1)
    CHECK ok 23-plugin: plugin-container 16332: alive (state S, cpu ticks 493 to 553)
    WAIT ok 25-launch: load done
    WAIT ok 27-rect m
    WAIT ok 29-rect m
    WAIT ok 31-card-open: load done
    WAIT ok 32-rect m
    CHECK ok 33-plugins: plugin-containers: 16332:S (at most 1)
    CHECK ok 34-plugin: plugin-container 16332: alive (state S, cpu ticks 793 to 852)
    WAIT ok 35-launch: load done
    WAIT ok 37-rect m
    WAIT ok 39-rect m
    WAIT ok 41-card-open: load done
    WAIT ok 42-rect m
    CHECK ok 43-plugins: plugin-containers: 16332:R (at most 1)
    CHECK ok 44-plugin: plugin-container 16332: alive (state R, cpu ticks 1111 to 1173)
    WAIT ok 45-launch: load done
    WAIT ok 47-rect m
    WAIT ok 49-rect m
    WAIT ok 51-card-open: load done
    WAIT ok 52-rect m
    CHECK ok 53-plugins: plugin-containers: 16332:S (at most 1)
    CHECK ok 54-plugin: plugin-container 16332: alive (state S, cpu ticks 1417 to 1479)
    WAIT ok 55-launch: load done
    WAIT ok 57-rect m
    WAIT ok 59-rect m
    WAIT ok 61-card-open: load done
    WAIT ok 62-rect m
    CHECK ok 63-plugins: plugin-containers: 16332:S (at most 1)
    CHECK ok 64-plugin: plugin-container 16332: alive (state S, cpu ticks 1702 to 1755)
    WAIT ok 65-launch: load done
    WAIT ok 67-rect m
    WAIT ok 69-rect m
    WAIT ok 71-card-open: load done
    WAIT ok 72-rect m
    CHECK ok 73-plugins: plugin-containers: 16332:S (at most 1)
    CHECK ok 74-plugin: plugin-container 16332: alive (state R, cpu ticks 1936 to 1989)
    WAIT ok 75-launch: load done
    WAIT ok 77-rect m
    WAIT ok 79-rect m
    WAIT ok 81-card-open: load done
    WAIT ok 82-rect m
    CHECK ok 83-plugins: plugin-containers: 16332:S (at most 1)
    CHECK ok 84-plugin: plugin-container 16332: alive (state S, cpu ticks 2139 to 2202)
    WAIT ok 85-launch: load done
    WAIT ok 87-rect m
    WAIT ok 89-rect m
    WAIT ok 91-card-open: load done
    WAIT ok 92-rect m
    CHECK ok 93-plugins: plugin-containers: 16332:S (at most 1)
    CHECK ok 94-plugin: plugin-container 16332: alive (state S, cpu ticks 2377 to 2433)
    WAIT ok 95-launch: load done
    WAIT ok 97-rect m
    WAIT ok 99-rect m
    WAIT ok 101-card-open: load done
    WAIT ok 102-rect m
    CHECK ok 103-plugins: plugin-containers: 16332:S (at most 1)
    CHECK ok 104-plugin: plugin-container 16332: alive (state S, cpu ticks 2639 to 2691)
    WAIT ok 105-launch: load done
    WAIT ok 107-rect m
    WAIT ok 109-rect m
    WAIT ok 111-card-open: load done
    WAIT ok 112-rect m
    CHECK ok 113-plugins: plugin-containers: 16332:S (at most 1)
    CHECK ok 114-plugin: plugin-container 16332: alive (state S, cpu ticks 2895 to 2951)
    WAIT ok 115-launch: load done
    WAIT ok 117-rect m
    WAIT ok 119-rect m
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect m
    CHECK ok 123-plugins: plugin-containers: 16332:S (at most 1)
    CHECK ok 124-plugin: plugin-container 16332: alive (state S, cpu ticks 3142 to 3196)
    WAIT ok 125-launch: load done
    WAIT ok 127-rect m
    WAIT ok 129-rect m
    WAIT ok 131-card-open: load done
    WAIT ok 132-rect m
    CHECK ok 133-plugins: plugin-containers: 16332:S (at most 1)
    CHECK ok 134-plugin: plugin-container 16332: alive (state R, cpu ticks 3410 to 3464)
    WAIT ok 135-launch: load done
    WAIT ok 137-rect m
    WAIT ok 139-rect m
    WAIT ok 141-card-open: load done
    WAIT ok 142-rect m
    CHECK ok 143-plugins: plugin-containers: 16332:S (at most 1)
    CHECK ok 144-plugin: plugin-container 16332: alive (state S, cpu ticks 3680 to 3739)
    WAIT ok 145-launch: load done
    WAIT ok 147-rect m
    WAIT ok 149-rect m
    WAIT ok 151-card-open: load done
    WAIT ok 152-rect m
    CHECK ok 153-plugins: plugin-containers: 16332:S (at most 1)
    CHECK ok 154-plugin: plugin-container 16332: alive (state S, cpu ticks 3956 to 4017)
    WAIT ok 155-launch: load done
    WAIT ok 157-rect m
    WAIT ok 159-rect m
    WAIT ok 161-card-open: load done
    WAIT ok 162-rect m
    CHECK ok 163-plugins: plugin-containers: 16332:S (at most 1)
    CHECK ok 164-plugin: plugin-container 16332: alive (state R, cpu ticks 4221 to 4279)
    WAIT ok 165-launch: load done
    WAIT ok 167-rect m
    WAIT ok 169-rect m
    WAIT ok 171-card-open: load done
    WAIT ok 172-rect m
    CHECK ok 173-plugins: plugin-containers: 16332:S (at most 1)
    CHECK ok 174-plugin: plugin-container 16332: alive (state S, cpu ticks 4518 to 4578)
    WAIT ok 175-launch: load done
    WAIT ok 177-rect m
    WAIT ok 179-rect m
    WAIT ok 181-card-open: load done
    WAIT ok 182-rect m
    CHECK ok 183-plugins: plugin-containers: 16332:S (at most 1)
    CHECK ok 184-plugin: plugin-container 16332: alive (state S, cpu ticks 4796 to 4860)
    WAIT ok 185-launch: load done
    WAIT ok 187-rect m
    WAIT ok 189-rect m
    WAIT ok 191-card-open: load done
    WAIT ok 192-rect m
    CHECK ok 193-plugins: plugin-containers: 16332:S (at most 1)
    CHECK ok 194-plugin: plugin-container 16332: alive (state S, cpu ticks 5072 to 5132)
    WAIT ok 195-launch: load done
    WAIT ok 197-rect m
    WAIT ok 199-rect m
    WAIT ok 201-card-open: load done
    WAIT ok 202-rect m
    CHECK ok 203-plugins: plugin-containers: 16332:R (at most 1)
    CHECK ok 204-plugin: plugin-container 16332: alive (state S, cpu ticks 5374 to 5433)
    WAIT ok 205-launch: load done
    WAIT ok 207-rect m
    WAIT ok 209-rect m
    WAIT ok 211-card-open: load done
    WAIT ok 212-rect m
    CHECK ok 213-plugins: plugin-containers: 16332:R (at most 1)
    CHECK ok 214-plugin: plugin-container 16332: alive (state S, cpu ticks 5684 to 5745)
    CHECK ok 215-rss-within: the daemon's resident memory 113576 kB, 256 kB from the mark (at most 10240)
    CHECK ok 217-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### mochi / flash-life-cycles-instr — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +2 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off the main thread (the express lane) 
    WAIT ok 12-rect sel:embed
    CHECK ok 13-plugin: plugin-container 29057: alive (state S, cpu ticks 100 to 106)
    WAIT ok 14-launch: load done
    WAIT ok 16-rect sel:embed
    WAIT ok 18-rect sel:embed
    WAIT ok 20-card-open: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 29057:S (at most 1)
    CHECK ok 23-plugin: plugin-container 29057: alive (state S, cpu ticks 174 to 181)
    WAIT ok 25-launch: load done
    WAIT ok 27-rect sel:embed
    WAIT ok 29-rect sel:embed
    WAIT ok 31-card-open: load done
    WAIT ok 32-rect sel:embed
    CHECK ok 33-plugins: plugin-containers: 29057:S (at most 1)
    CHECK ok 34-plugin: plugin-container 29057: alive (state S, cpu ticks 252 to 259)
    WAIT ok 35-launch: load done
    WAIT ok 37-rect sel:embed
    WAIT ok 39-rect sel:embed
    WAIT ok 41-card-open: load done
    WAIT ok 42-rect sel:embed
    CHECK ok 43-plugins: plugin-containers: 29057:S (at most 1)
    CHECK ok 44-plugin: plugin-container 29057: alive (state S, cpu ticks 325 to 332)
    WAIT ok 45-launch: load done
    WAIT ok 47-rect sel:embed
    WAIT ok 49-rect sel:embed
    WAIT ok 51-card-open: load done
    WAIT ok 52-rect sel:embed
    CHECK ok 53-plugins: plugin-containers: 29057:S (at most 1)
    CHECK ok 54-plugin: plugin-container 29057: alive (state S, cpu ticks 397 to 404)
    WAIT ok 55-launch: load done
    WAIT ok 57-rect sel:embed
    WAIT ok 59-rect sel:embed
    WAIT ok 61-card-open: load done
    WAIT ok 62-rect sel:embed
    CHECK ok 63-plugins: plugin-containers: 29057:S (at most 1)
    CHECK ok 64-plugin: plugin-container 29057: alive (state S, cpu ticks 493 to 500)
    WAIT ok 65-launch: load done
    WAIT ok 67-rect sel:embed
    WAIT ok 69-rect sel:embed
    WAIT ok 71-card-open: load done
    WAIT ok 72-rect sel:embed
    CHECK ok 73-plugins: plugin-containers: 29057:S (at most 1)
    CHECK ok 74-plugin: plugin-container 29057: alive (state S, cpu ticks 583 to 590)
    WAIT ok 75-launch: load done
    WAIT ok 77-rect sel:embed
    WAIT ok 79-rect sel:embed
    WAIT ok 81-card-open: load done
    WAIT ok 82-rect sel:embed
    CHECK ok 83-plugins: plugin-containers: 29057:S (at most 1)
    CHECK ok 84-plugin: plugin-container 29057: alive (state S, cpu ticks 677 to 683)
    WAIT ok 85-launch: load done
    WAIT ok 87-rect sel:embed
    WAIT ok 89-rect sel:embed
    WAIT ok 91-card-open: load done
    WAIT ok 92-rect sel:embed
    CHECK ok 93-plugins: plugin-containers: 29057:S (at most 1)
    CHECK ok 94-plugin: plugin-container 29057: alive (state S, cpu ticks 764 to 771)
    WAIT ok 95-launch: load done
    WAIT ok 97-rect sel:embed
    WAIT ok 99-rect sel:embed
    WAIT ok 101-card-open: load done
    WAIT ok 102-rect sel:embed
    CHECK ok 103-plugins: plugin-containers: 29057:S (at most 1)
    CHECK ok 104-plugin: plugin-container 29057: alive (state S, cpu ticks 857 to 864)
    WAIT ok 105-launch: load done
    WAIT ok 107-rect sel:embed
    WAIT ok 109-rect sel:embed
    WAIT ok 111-card-open: load done
    WAIT ok 112-rect sel:embed
    CHECK ok 113-plugins: plugin-containers: 29057:S (at most 1)
    CHECK ok 114-plugin: plugin-container 29057: alive (state S, cpu ticks 955 to 962)
    WAIT ok 115-launch: load done
    WAIT ok 117-rect sel:embed
    WAIT ok 119-rect sel:embed
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect sel:embed
    CHECK ok 123-plugins: plugin-containers: 29057:S (at most 1)
    CHECK ok 124-plugin: plugin-container 29057: alive (state S, cpu ticks 1036 to 1042)
    WAIT ok 125-launch: load done
    WAIT ok 127-rect sel:embed
    WAIT ok 129-rect sel:embed
    WAIT ok 131-card-open: load done
    WAIT ok 132-rect sel:embed
    CHECK ok 133-plugins: plugin-containers: 29057:S (at most 1)
    CHECK ok 134-plugin: plugin-container 29057: alive (state S, cpu ticks 1141 to 1148)
    WAIT ok 135-launch: load done
    WAIT ok 137-rect sel:embed
    WAIT ok 139-rect sel:embed
    WAIT ok 141-card-open: load done
    WAIT ok 142-rect sel:embed
    CHECK ok 143-plugins: plugin-containers: 29057:S (at most 1)
    CHECK ok 144-plugin: plugin-container 29057: alive (state S, cpu ticks 1242 to 1249)
    WAIT ok 145-launch: load done
    WAIT ok 147-rect sel:embed
    WAIT ok 149-rect sel:embed
    WAIT ok 151-card-open: load done
    WAIT ok 152-rect sel:embed
    CHECK ok 153-plugins: plugin-containers: 29057:S (at most 1)
    CHECK ok 154-plugin: plugin-container 29057: alive (state S, cpu ticks 1340 to 1347)
    WAIT ok 155-launch: load done
    WAIT ok 157-rect sel:embed
    WAIT ok 159-rect sel:embed
    WAIT ok 161-card-open: load done
    WAIT ok 162-rect sel:embed
    CHECK ok 163-plugins: plugin-containers: 29057:S (at most 1)
    CHECK ok 164-plugin: plugin-container 29057: alive (state S, cpu ticks 1444 to 1451)
    WAIT ok 165-launch: load done
    WAIT ok 167-rect sel:embed
    WAIT ok 169-rect sel:embed
    WAIT ok 171-card-open: load done
    WAIT ok 172-rect sel:embed
    CHECK ok 173-plugins: plugin-containers: 29057:S (at most 1)
    CHECK ok 174-plugin: plugin-container 29057: alive (state S, cpu ticks 1543 to 1550)
    WAIT ok 175-launch: load done
    WAIT ok 177-rect sel:embed
    WAIT ok 179-rect sel:embed
    WAIT ok 181-card-open: load done
    WAIT ok 182-rect sel:embed
    CHECK ok 183-plugins: plugin-containers: 29057:S (at most 1)
    CHECK ok 184-plugin: plugin-container 29057: alive (state S, cpu ticks 1639 to 1646)
    WAIT ok 185-launch: load done
    WAIT ok 187-rect sel:embed
    WAIT ok 189-rect sel:embed
    WAIT ok 191-card-open: load done
    WAIT ok 192-rect sel:embed
    CHECK ok 193-plugins: plugin-containers: 29057:S (at most 1)
    CHECK ok 194-plugin: plugin-container 29057: alive (state S, cpu ticks 1743 to 1750)
    WAIT ok 195-launch: load done
    WAIT ok 197-rect sel:embed
    WAIT ok 199-rect sel:embed
    WAIT ok 201-card-open: load done
    WAIT ok 202-rect sel:embed
    CHECK ok 203-plugins: plugin-containers: 29057:S (at most 1)
    CHECK ok 204-plugin: plugin-container 29057: alive (state S, cpu ticks 1847 to 1854)
    WAIT ok 205-launch: load done
    WAIT ok 207-rect sel:embed
    WAIT ok 209-rect sel:embed
    WAIT ok 211-card-open: load done
    WAIT ok 212-rect sel:embed
    CHECK ok 213-plugins: plugin-containers: 29057:S (at most 1)
    CHECK ok 214-plugin: plugin-container 29057: alive (state S, cpu ticks 1952 to 1959)
    CHECK ok 215-rss-within: the daemon's resident memory 133896 kB, 4192 kB from the mark (at most 10240)
    CHECK ok 217-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### mochi / flash-life-cycles-tone — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 18 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect sel:embed
    CHECK ok 13-plugin: plugin-container 6978: alive (state R, cpu ticks 152 to 200)
    CHECK ok 14-audio: the movie's audio: open running audible
    WAIT ok 15-launch: load done
    WAIT ok 17-rect sel:embed
    WAIT ok 19-rect sel:embed
    WAIT ok 21-card-open: load done
    WAIT ok 22-rect sel:embed
    CHECK ok 23-plugins: plugin-containers: 6978:S (at most 1)
    CHECK ok 24-plugin: plugin-container 6978: alive (state S, cpu ticks 344 to 390)
    CHECK ok 25-audio: the movie's audio: open running audible
    WAIT ok 27-launch: load done
    WAIT ok 29-rect sel:embed
    WAIT ok 31-rect sel:embed
    WAIT ok 33-card-open: load done
    WAIT ok 34-rect sel:embed
    CHECK ok 35-plugins: plugin-containers: 6978:S (at most 1)
    CHECK ok 36-plugin: plugin-container 6978: alive (state R, cpu ticks 551 to 598)
    CHECK ok 37-audio: the movie's audio: open running audible
    WAIT ok 38-launch: load done
    WAIT ok 40-rect sel:embed
    WAIT ok 42-rect sel:embed
    WAIT ok 44-card-open: load done
    WAIT ok 45-rect sel:embed
    CHECK ok 46-plugins: plugin-containers: 6978:S (at most 1)
    CHECK ok 47-plugin: plugin-container 6978: alive (state S, cpu ticks 753 to 798)
    CHECK ok 48-audio: the movie's audio: open running audible
    WAIT ok 49-launch: load done
    WAIT ok 51-rect sel:embed
    WAIT ok 53-rect sel:embed
    WAIT ok 55-card-open: load done
    WAIT ok 56-rect sel:embed
    CHECK ok 57-plugins: plugin-containers: 6978:S (at most 1)
    CHECK ok 58-plugin: plugin-container 6978: alive (state S, cpu ticks 972 to 1020)
    CHECK ok 59-audio: the movie's audio: open running audible
    WAIT ok 60-launch: load done
    WAIT ok 62-rect sel:embed
    WAIT ok 64-rect sel:embed
    WAIT ok 66-card-open: load done
    WAIT ok 67-rect sel:embed
    CHECK ok 68-plugins: plugin-containers: 6978:S (at most 1)
    CHECK ok 69-plugin: plugin-container 6978: alive (state S, cpu ticks 1189 to 1237)
    CHECK ok 70-audio: the movie's audio: open running audible
    WAIT ok 71-launch: load done
    WAIT ok 73-rect sel:embed
    WAIT ok 75-rect sel:embed
    WAIT ok 77-card-open: load done
    WAIT ok 78-rect sel:embed
    CHECK ok 79-plugins: plugin-containers: 6978:S (at most 1)
    CHECK ok 80-plugin: plugin-container 6978: alive (state S, cpu ticks 1406 to 1455)
    CHECK ok 81-audio: the movie's audio: open running audible
    WAIT ok 82-launch: load done
    WAIT ok 84-rect sel:embed
    WAIT ok 86-rect sel:embed
    WAIT ok 88-card-open: load done
    WAIT ok 89-rect sel:embed
    CHECK ok 90-plugins: plugin-containers: 6978:S (at most 1)
    CHECK ok 91-plugin: plugin-container 6978: alive (state S, cpu ticks 1659 to 1707)
    CHECK ok 92-audio: the movie's audio: open running audible
    WAIT ok 93-launch: load done
    WAIT ok 95-rect sel:embed
    WAIT ok 97-rect sel:embed
    WAIT ok 99-card-open: load done
    WAIT ok 100-rect sel:embed
    CHECK ok 101-plugins: plugin-containers: 6978:S (at most 1)
    CHECK ok 102-plugin: plugin-container 6978: alive (state S, cpu ticks 1892 to 1941)
    CHECK ok 103-audio: the movie's audio: open running audible
    WAIT ok 104-launch: load done
    WAIT ok 106-rect sel:embed
    WAIT ok 108-rect sel:embed
    WAIT ok 110-card-open: load done
    WAIT ok 111-rect sel:embed
    CHECK ok 112-plugins: plugin-containers: 6978:R (at most 1)
    CHECK ok 113-plugin: plugin-container 6978: alive (state S, cpu ticks 2126 to 2174)
    CHECK ok 114-audio: the movie's audio: open running audible
    WAIT ok 115-launch: load done
    WAIT ok 117-rect sel:embed
    WAIT ok 119-rect sel:embed
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect sel:embed
    CHECK ok 123-plugins: plugin-containers: 6978:S (at most 1)
    CHECK ok 124-plugin: plugin-container 6978: alive (state S, cpu ticks 2379 to 2426)
    CHECK ok 125-audio: the movie's audio: open running audible
    WAIT ok 126-launch: load done
    WAIT ok 128-rect sel:embed
    WAIT ok 130-rect sel:embed
    WAIT ok 132-card-open: load done
    WAIT ok 133-rect sel:embed
    CHECK ok 134-plugins: plugin-containers: 6978:R (at most 1)
    CHECK ok 135-plugin: plugin-container 6978: alive (state S, cpu ticks 2658 to 2708)
    CHECK ok 136-audio: the movie's audio: open running audible
    WAIT ok 137-launch: load done
    WAIT ok 139-rect sel:embed
    WAIT ok 141-rect sel:embed
    WAIT ok 143-card-open: load done
    WAIT ok 144-rect sel:embed
    CHECK ok 145-plugins: plugin-containers: 6978:S (at most 1)
    CHECK ok 146-plugin: plugin-container 6978: alive (state S, cpu ticks 2913 to 2961)
    CHECK ok 147-audio: the movie's audio: open running audible
    WAIT ok 148-launch: load done
    WAIT ok 150-rect sel:embed
    WAIT ok 152-rect sel:embed
    WAIT ok 154-card-open: load done
    WAIT ok 155-rect sel:embed
    CHECK ok 156-plugins: plugin-containers: 6978:S (at most 1)
    CHECK ok 157-plugin: plugin-container 6978: alive (state S, cpu ticks 3156 to 3202)
    CHECK ok 158-audio: the movie's audio: open running audible
    WAIT ok 159-launch: load done
    WAIT ok 161-rect sel:embed
    WAIT ok 163-rect sel:embed
    WAIT ok 165-card-open: load done
    WAIT ok 166-rect sel:embed
    CHECK ok 167-plugins: plugin-containers: 6978:S (at most 1)
    CHECK ok 168-plugin: plugin-container 6978: alive (state S, cpu ticks 3423 to 3472)
    CHECK ok 169-audio: the movie's audio: open running audible
    WAIT ok 170-launch: load done
    WAIT ok 172-rect sel:embed
    WAIT ok 174-rect sel:embed
    WAIT ok 176-card-open: load done
    WAIT ok 177-rect sel:embed
    CHECK ok 178-plugins: plugin-containers: 6978:S (at most 1)
    CHECK ok 179-plugin: plugin-container 6978: alive (state S, cpu ticks 3692 to 3741)
    CHECK ok 180-audio: the movie's audio: open running audible
    WAIT ok 181-launch: load done
    WAIT ok 183-rect sel:embed
    WAIT ok 185-rect sel:embed
    WAIT ok 187-card-open: load done
    WAIT ok 188-rect sel:embed
    CHECK ok 189-plugins: plugin-containers: 6978:S (at most 1)
    CHECK ok 190-plugin: plugin-container 6978: alive (state S, cpu ticks 3989 to 4037)
    CHECK ok 191-audio: the movie's audio: open running audible
    WAIT ok 192-launch: load done
    WAIT ok 194-rect sel:embed
    WAIT ok 196-rect sel:embed
    WAIT ok 198-card-open: load done
    WAIT ok 199-rect sel:embed
    CHECK ok 200-plugins: plugin-containers: 6978:S (at most 1)
    CHECK ok 201-plugin: plugin-container 6978: alive (state S, cpu ticks 4276 to 4324)
    CHECK ok 202-audio: the movie's audio: open running audible
    WAIT ok 203-launch: load done
    WAIT ok 205-rect sel:embed
    WAIT ok 207-rect sel:embed
    WAIT ok 209-card-open: load done
    WAIT ok 210-rect sel:embed
    CHECK ok 211-plugins: plugin-containers: 6978:S (at most 1)
    CHECK ok 212-plugin: plugin-container 6978: alive (state S, cpu ticks 4567 to 4616)
    CHECK ok 213-audio: the movie's audio: open running audible
    WAIT ok 214-launch: load done
    WAIT ok 216-rect sel:embed
    WAIT ok 218-rect sel:embed
    WAIT ok 220-card-open: load done
    WAIT ok 221-rect sel:embed
    CHECK ok 222-plugins: plugin-containers: 6978:R (at most 1)
    CHECK ok 223-plugin: plugin-container 6978: alive (state S, cpu ticks 4887 to 4934)
    CHECK ok 224-audio: the movie's audio: open running audible
    WAIT ok 225-launch: load done
    WAIT ok 227-rect sel:embed
    WAIT ok 229-rect sel:embed
    WAIT ok 231-card-open: load done
    WAIT ok 232-rect sel:embed
    CHECK ok 233-plugins: plugin-containers: 6978:S (at most 1)
    CHECK ok 234-plugin: plugin-container 6978: alive (state S, cpu ticks 5193 to 5241)
    CHECK ok 235-audio: the movie's audio: open running audible
    CHECK ok 236-rss-within: the daemon's resident memory 125956 kB, 3552 kB from the mark (at most 10240)
    CHECK ok 238-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 239-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### mojo / flash-life-cycles-game — fail

    mojo card on http://192.168.1.245:8097/title/bloxorz: connected at +1 s, load done at +9 s, 39 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_
    WAIT ok 12-rect m
    CHECK ok 13-plugin: plugin-container 19247: alive (state S, cpu ticks 158 to 223)
    WAIT ok 14-launch: load done
    WAIT ok 16-rect m
    WAIT ok 18-rect m
    WAIT ok 20-card-open: load done
    WAIT ok 21-rect m
    CHECK ok 22-plugins: plugin-containers: 19247:S (at most 1)
    CHECK ok 23-plugin: plugin-container 19247: alive (state S, cpu ticks 505 to 561)
    WAIT ok 25-launch: load done
    WAIT ok 27-rect m
    WAIT ok 29-rect m
    WAIT ok 31-card-open: load done
    WAIT ok 32-rect m
    CHECK ok 33-plugins: plugin-containers: 19247:S (at most 1)
    CHECK ok 34-plugin: plugin-container 19247: alive (state R, cpu ticks 887 to 943)
    WAIT ok 35-launch: load done
    WAIT ok 37-rect m
    WAIT ok 39-rect m
    WAIT ok 41-card-open: load done
    WAIT ok 42-rect m
    CHECK ok 43-plugins: plugin-containers: 19247:S (at most 1)
    CHECK ok 44-plugin: plugin-container 19247: alive (state S, cpu ticks 1303 to 1361)
    WAIT ok 45-launch: load done
    WAIT ok 47-rect m
    WAIT ok 49-rect m
    WAIT ok 51-card-open: load done
    WAIT ok 52-rect m
    CHECK ok 53-plugins: plugin-containers: 19247:S (at most 1)
    CHECK ok 54-plugin: plugin-container 19247: alive (state S, cpu ticks 1806 to 1862)
    WAIT ok 55-launch: load done
    WAIT ok 57-rect m
    WAIT ok 59-rect m
    WAIT ok 61-card-open: load done
    WAIT ok 62-rect m
    CHECK ok 63-plugins: plugin-containers: 19247:S (at most 1)
    CHECK ok 64-plugin: plugin-container 19247: alive (state R, cpu ticks 2266 to 2323)
    WAIT ok 65-launch: load done
    WAIT ok 67-rect m
    WAIT ok 69-rect m
    WAIT ok 71-card-open: load done
    WAIT ok 72-rect m
    CHECK ok 73-plugins: plugin-containers: 19247:S (at most 1)
    CHECK ok 74-plugin: plugin-container 19247: alive (state S, cpu ticks 2781 to 2850)
    WAIT ok 75-launch: load done
    WAIT ok 77-rect m
    WAIT ok 79-rect m
    WAIT ok 81-card-open: load done
    WAIT ok 82-rect m
    CHECK ok 83-plugins: plugin-containers: 19247:S (at most 1)
    CHECK ok 84-plugin: plugin-container 19247: alive (state S, cpu ticks 3375 to 3435)
    WAIT ok 85-launch: load done
    WAIT ok 87-rect m
    WAIT ok 89-rect m
    WAIT ok 91-card-open: load done
    WAIT ok 92-rect m
    CHECK ok 93-plugins: plugin-containers: 19247:S (at most 1)
    CHECK ok 94-plugin: plugin-container 19247: alive (state S, cpu ticks 4083 to 4143)
    WAIT ok 95-launch: load done
    WAIT ok 97-rect m
    WAIT ok 99-rect m
    WAIT ok 101-card-open: load done
    WAIT ok 102-rect m
    CHECK ok 103-plugins: plugin-containers: 19247:S (at most 1)
    CHECK ok 104-plugin: plugin-container 19247: alive (state S, cpu ticks 4782 to 4842)
    WAIT ok 105-launch: load done
    WAIT ok 107-rect m
    WAIT ok 109-rect m
    WAIT ok 111-card-open: load done
    WAIT ok 112-rect m
    CHECK ok 113-plugins: plugin-containers: 19247:S (at most 1)
    CHECK ok 114-plugin: plugin-container 19247: alive (state S, cpu ticks 5516 to 5572)
    WAIT ok 115-launch: load done
    WAIT ok 117-rect m
    WAIT ok 119-rect m
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect m
    CHECK ok 123-plugins: plugin-containers: 19247:S (at most 1)
    CHECK ok 124-plugin: plugin-container 19247: alive (state S, cpu ticks 6317 to 6382)
    WAIT ok 125-launch: load done
    WAIT ok 127-rect m
    WAIT ok 129-rect m
    WAIT ok 131-card-open: load done
    WAIT ok 132-rect m
    CHECK ok 133-plugins: plugin-containers: 19247:R (at most 1)
    CHECK ok 134-plugin: plugin-container 19247: alive (state S, cpu ticks 7215 to 7269)
    WAIT ok 135-launch: load done
    WAIT ok 137-rect m
    WAIT ok 139-rect m
    WAIT ok 141-card-open: load done
    WAIT ok 142-rect m
    CHECK ok 143-plugins: plugin-containers: 19247:S (at most 1)
    CHECK ok 144-plugin: plugin-container 19247: alive (state S, cpu ticks 8147 to 8210)
    WAIT ok 145-launch: load done
    WAIT ok 147-rect m
    WAIT ok 149-rect m
    WAIT ok 151-card-open: load done
    WAIT ok 152-rect m
    CHECK ok 153-plugins: plugin-containers: 19247:R (at most 1)
    CHECK ok 154-plugin: plugin-container 19247: alive (state S, cpu ticks 9159 to 9211)
    WAIT ok 155-launch: load done
    WAIT ok 157-rect m
    WAIT ok 159-rect m
    WAIT ok 161-card-open: load done
    WAIT ok 162-rect m
    CHECK ok 163-plugins: plugin-containers: 19247:S (at most 1)
    CHECK ok 164-plugin: plugin-container 19247: alive (state S, cpu ticks 10369 to 10422)
    CHECK FAIL 165-launch: no load done for about:blank
    WAIT ok 167-rect m
    WAIT ok 169-rect m
    WAIT ok 171-card-open: load done
    WAIT ok 172-rect m
    CHECK ok 173-plugins: plugin-containers: 30820:S (at most 1)
    CHECK ok 174-plugin: plugin-container 30820: alive (state R, cpu ticks 960 to 1011)
    WAIT ok 175-launch: load done
    WAIT ok 177-rect m
    WAIT ok 179-rect m
    WAIT ok 181-card-open: load done
    WAIT ok 182-rect m
    CHECK ok 183-plugins: plugin-containers: 30820:R (at most 1)
    CHECK ok 184-plugin: plugin-container 30820: alive (state S, cpu ticks 2294 to 2343)
    WAIT ok 185-launch: load done
    WAIT ok 187-rect m
    WAIT ok 189-rect m
    WAIT ok 191-card-open: load done
    WAIT ok 192-rect m
    CHECK ok 193-plugins: plugin-containers: 30820:R (at most 1)
    CHECK ok 194-plugin: plugin-container 30820: alive (state S, cpu ticks 3744 to 3796)
    WAIT ok 195-launch: load done
    WAIT ok 197-rect m
    WAIT ok 199-rect m
    WAIT ok 201-card-open: load done
    WAIT ok 202-rect m
    CHECK ok 203-plugins: plugin-containers: 30820:S (at most 1)
    CHECK ok 204-plugin: plugin-container 30820: alive (state S, cpu ticks 5204 to 5270)
    WAIT ok 205-launch: load done
    WAIT ok 207-rect m
    WAIT ok 209-rect m
    WAIT ok 211-card-open: load done
    WAIT ok 212-rect m
    CHECK ok 213-plugins: plugin-containers: 30820:R (at most 1)
    CHECK ok 214-plugin: plugin-container 30820: alive (state S, cpu ticks 6872 to 6918)
    CHECK ok 215-rss-within: the daemon's resident memory 116264 kB, 7148 kB from the mark (at most 10240)
    CHECK ok 217-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### mojo / flash-life-cycles-instr — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +1 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 12-rect sel:embed
    CHECK ok 13-plugin: plugin-container 6055: alive (state S, cpu ticks 100 to 107)
    WAIT ok 14-launch: load done
    WAIT ok 16-rect sel:embed
    WAIT ok 18-rect sel:embed
    WAIT ok 20-card-open: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 6055:S (at most 1)
    CHECK ok 23-plugin: plugin-container 6055: alive (state S, cpu ticks 214 to 221)
    WAIT ok 25-launch: load done
    WAIT ok 27-rect sel:embed
    WAIT ok 29-rect sel:embed
    WAIT ok 31-card-open: load done
    WAIT ok 32-rect sel:embed
    CHECK ok 33-plugins: plugin-containers: 6055:S (at most 1)
    CHECK ok 34-plugin: plugin-container 6055: alive (state S, cpu ticks 333 to 340)
    WAIT ok 35-launch: load done
    WAIT ok 37-rect sel:embed
    WAIT ok 39-rect sel:embed
    WAIT ok 41-card-open: load done
    WAIT ok 42-rect sel:embed
    CHECK ok 43-plugins: plugin-containers: 6055:S (at most 1)
    CHECK ok 44-plugin: plugin-container 6055: alive (state S, cpu ticks 455 to 463)
    WAIT ok 45-launch: load done
    WAIT ok 47-rect sel:embed
    WAIT ok 49-rect sel:embed
    WAIT ok 51-card-open: load done
    WAIT ok 52-rect sel:embed
    CHECK ok 53-plugins: plugin-containers: 6055:S (at most 1)
    CHECK ok 54-plugin: plugin-container 6055: alive (state S, cpu ticks 576 to 583)
    WAIT ok 55-launch: load done
    WAIT ok 57-rect sel:embed
    WAIT ok 59-rect sel:embed
    WAIT ok 61-card-open: load done
    WAIT ok 62-rect sel:embed
    CHECK ok 63-plugins: plugin-containers: 6055:S (at most 1)
    CHECK ok 64-plugin: plugin-container 6055: alive (state S, cpu ticks 698 to 705)
    WAIT ok 65-launch: load done
    WAIT ok 67-rect sel:embed
    WAIT ok 69-rect sel:embed
    WAIT ok 71-card-open: load done
    WAIT ok 72-rect sel:embed
    CHECK ok 73-plugins: plugin-containers: 6055:S (at most 1)
    CHECK ok 74-plugin: plugin-container 6055: alive (state S, cpu ticks 818 to 825)
    WAIT ok 75-launch: load done
    WAIT ok 77-rect sel:embed
    WAIT ok 79-rect sel:embed
    WAIT ok 81-card-open: load done
    WAIT ok 82-rect sel:embed
    CHECK ok 83-plugins: plugin-containers: 6055:S (at most 1)
    CHECK ok 84-plugin: plugin-container 6055: alive (state S, cpu ticks 938 to 945)
    WAIT ok 85-launch: load done
    WAIT ok 87-rect sel:embed
    WAIT ok 89-rect sel:embed
    WAIT ok 91-card-open: load done
    WAIT ok 92-rect sel:embed
    CHECK ok 93-plugins: plugin-containers: 6055:S (at most 1)
    CHECK ok 94-plugin: plugin-container 6055: alive (state S, cpu ticks 1061 to 1069)
    WAIT ok 95-launch: load done
    WAIT ok 97-rect sel:embed
    WAIT ok 99-rect sel:embed
    WAIT ok 101-card-open: load done
    WAIT ok 102-rect sel:embed
    CHECK ok 103-plugins: plugin-containers: 6055:S (at most 1)
    CHECK ok 104-plugin: plugin-container 6055: alive (state S, cpu ticks 1184 to 1191)
    WAIT ok 105-launch: load done
    WAIT ok 107-rect sel:embed
    WAIT ok 109-rect sel:embed
    WAIT ok 111-card-open: load done
    WAIT ok 112-rect sel:embed
    CHECK ok 113-plugins: plugin-containers: 6055:S (at most 1)
    CHECK ok 114-plugin: plugin-container 6055: alive (state S, cpu ticks 1310 to 1318)
    WAIT ok 115-launch: load done
    WAIT ok 117-rect sel:embed
    WAIT ok 119-rect sel:embed
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect sel:embed
    CHECK ok 123-plugins: plugin-containers: 6055:S (at most 1)
    CHECK ok 124-plugin: plugin-container 6055: alive (state S, cpu ticks 1431 to 1438)
    WAIT ok 125-launch: load done
    WAIT ok 127-rect sel:embed
    WAIT ok 129-rect sel:embed
    WAIT ok 131-card-open: load done
    WAIT ok 132-rect sel:embed
    CHECK ok 133-plugins: plugin-containers: 6055:S (at most 1)
    CHECK ok 134-plugin: plugin-container 6055: alive (state S, cpu ticks 1558 to 1565)
    WAIT ok 135-launch: load done
    WAIT ok 137-rect sel:embed
    WAIT ok 139-rect sel:embed
    WAIT ok 141-card-open: load done
    WAIT ok 142-rect sel:embed
    CHECK ok 143-plugins: plugin-containers: 6055:S (at most 1)
    CHECK ok 144-plugin: plugin-container 6055: alive (state S, cpu ticks 1692 to 1699)
    WAIT ok 145-launch: load done
    WAIT ok 147-rect sel:embed
    WAIT ok 149-rect sel:embed
    WAIT ok 151-card-open: load done
    WAIT ok 152-rect sel:embed
    CHECK ok 153-plugins: plugin-containers: 6055:S (at most 1)
    CHECK ok 154-plugin: plugin-container 6055: alive (state S, cpu ticks 1824 to 1831)
    WAIT ok 155-launch: load done
    WAIT ok 157-rect sel:embed
    WAIT ok 159-rect sel:embed
    WAIT ok 161-card-open: load done
    WAIT ok 162-rect sel:embed
    CHECK ok 163-plugins: plugin-containers: 6055:S (at most 1)
    CHECK ok 164-plugin: plugin-container 6055: alive (state S, cpu ticks 1958 to 1964)
    WAIT ok 165-launch: load done
    WAIT ok 167-rect sel:embed
    WAIT ok 169-rect sel:embed
    WAIT ok 171-card-open: load done
    WAIT ok 172-rect sel:embed
    CHECK ok 173-plugins: plugin-containers: 6055:S (at most 1)
    CHECK ok 174-plugin: plugin-container 6055: alive (state S, cpu ticks 2097 to 2104)
    WAIT ok 175-launch: load done
    WAIT ok 177-rect sel:embed
    WAIT ok 179-rect sel:embed
    WAIT ok 181-card-open: load done
    WAIT ok 182-rect sel:embed
    CHECK ok 183-plugins: plugin-containers: 6055:S (at most 1)
    CHECK ok 184-plugin: plugin-container 6055: alive (state S, cpu ticks 2234 to 2241)
    WAIT ok 185-launch: load done
    WAIT ok 187-rect sel:embed
    WAIT ok 189-rect sel:embed
    WAIT ok 191-card-open: load done
    WAIT ok 192-rect sel:embed
    CHECK ok 193-plugins: plugin-containers: 6055:S (at most 1)
    CHECK ok 194-plugin: plugin-container 6055: alive (state S, cpu ticks 2373 to 2380)
    WAIT ok 195-launch: load done
    WAIT ok 197-rect sel:embed
    WAIT ok 199-rect sel:embed
    WAIT ok 201-card-open: load done
    WAIT ok 202-rect sel:embed
    CHECK ok 203-plugins: plugin-containers: 6055:S (at most 1)
    CHECK ok 204-plugin: plugin-container 6055: alive (state S, cpu ticks 2519 to 2526)
    WAIT ok 205-launch: load done
    WAIT ok 207-rect sel:embed
    WAIT ok 209-rect sel:embed
    WAIT ok 211-card-open: load done
    WAIT ok 212-rect sel:embed
    CHECK ok 213-plugins: plugin-containers: 6055:S (at most 1)
    CHECK ok 214-plugin: plugin-container 6055: alive (state S, cpu ticks 2653 to 2660)
    CHECK ok 215-rss-within: the daemon's resident memory 129952 kB, -2796 kB from the mark (at most 10240)
    CHECK ok 217-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 218-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

### mojo / flash-life-cycles-tone — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 12-rect sel:embed
    CHECK ok 13-plugin: plugin-container 20130: alive (state S, cpu ticks 151 to 196)
    CHECK ok 14-audio: the movie's audio: open running audible
    WAIT ok 15-launch: load done
    WAIT ok 17-rect sel:embed
    WAIT ok 19-rect sel:embed
    WAIT ok 21-card-open: load done
    WAIT ok 22-rect sel:embed
    CHECK ok 23-plugins: plugin-containers: 20130:S (at most 1)
    CHECK ok 24-plugin: plugin-container 20130: alive (state S, cpu ticks 498 to 546)
    CHECK ok 25-audio: the movie's audio: open running audible
    WAIT ok 27-launch: load done
    WAIT ok 29-rect sel:embed
    WAIT ok 31-rect sel:embed
    WAIT ok 33-card-open: load done
    WAIT ok 34-rect sel:embed
    CHECK ok 35-plugins: plugin-containers: 20130:S (at most 1)
    CHECK ok 36-plugin: plugin-container 20130: alive (state S, cpu ticks 894 to 940)
    CHECK ok 37-audio: the movie's audio: open running audible
    WAIT ok 38-launch: load done
    WAIT ok 40-rect sel:embed
    WAIT ok 42-rect sel:embed
    WAIT ok 44-card-open: load done
    WAIT ok 45-rect sel:embed
    CHECK ok 46-plugins: plugin-containers: 20130:S (at most 1)
    CHECK ok 47-plugin: plugin-container 20130: alive (state S, cpu ticks 1313 to 1360)
    CHECK ok 48-audio: the movie's audio: open running audible
    WAIT ok 49-launch: load done
    WAIT ok 51-rect sel:embed
    WAIT ok 53-rect sel:embed
    WAIT ok 55-card-open: load done
    WAIT ok 56-rect sel:embed
    CHECK ok 57-plugins: plugin-containers: 20130:S (at most 1)
    CHECK ok 58-plugin: plugin-container 20130: alive (state S, cpu ticks 1748 to 1795)
    CHECK ok 59-audio: the movie's audio: open running audible
    WAIT ok 60-launch: load done
    WAIT ok 62-rect sel:embed
    WAIT ok 64-rect sel:embed
    WAIT ok 66-card-open: load done
    WAIT ok 67-rect sel:embed
    CHECK ok 68-plugins: plugin-containers: 20130:S (at most 1)
    CHECK ok 69-plugin: plugin-container 20130: alive (state S, cpu ticks 2197 to 2241)
    CHECK ok 70-audio: the movie's audio: open running audible
    WAIT ok 71-launch: load done
    WAIT ok 73-rect sel:embed
    WAIT ok 75-rect sel:embed
    WAIT ok 77-card-open: load done
    WAIT ok 78-rect sel:embed
    CHECK ok 79-plugins: plugin-containers: 20130:S (at most 1)
    CHECK ok 80-plugin: plugin-container 20130: alive (state S, cpu ticks 2675 to 2723)
    CHECK ok 81-audio: the movie's audio: open running audible
    WAIT ok 82-launch: load done
    WAIT ok 84-rect sel:embed
    WAIT ok 86-rect sel:embed
    WAIT ok 88-card-open: load done
    WAIT ok 89-rect sel:embed
    CHECK ok 90-plugins: plugin-containers: 20130:S (at most 1)
    CHECK ok 91-plugin: plugin-container 20130: alive (state S, cpu ticks 3174 to 3222)
    CHECK ok 92-audio: the movie's audio: open running audible
    WAIT ok 93-launch: load done
    WAIT ok 95-rect sel:embed
    WAIT ok 97-rect sel:embed
    WAIT ok 99-card-open: load done
    WAIT ok 100-rect sel:embed
    CHECK ok 101-plugins: plugin-containers: 20130:S (at most 1)
    CHECK ok 102-plugin: plugin-container 20130: alive (state S, cpu ticks 3717 to 3765)
    CHECK ok 103-audio: the movie's audio: open running audible
    WAIT ok 104-launch: load done
    WAIT ok 106-rect sel:embed
    WAIT ok 108-rect sel:embed
    WAIT ok 110-card-open: load done
    WAIT ok 111-rect sel:embed
    CHECK ok 112-plugins: plugin-containers: 20130:S (at most 1)
    CHECK ok 113-plugin: plugin-container 20130: alive (state S, cpu ticks 4299 to 4344)
    CHECK ok 114-audio: the movie's audio: open running audible
    WAIT ok 115-launch: load done
    WAIT ok 117-rect sel:embed
    WAIT ok 119-rect sel:embed
    WAIT ok 121-card-open: load done
    WAIT ok 122-rect sel:embed
    CHECK ok 123-plugins: plugin-containers: 20130:S (at most 1)
    CHECK ok 124-plugin: plugin-container 20130: alive (state S, cpu ticks 4918 to 4966)
    CHECK ok 125-audio: the movie's audio: open running audible
    WAIT ok 126-launch: load done
    WAIT ok 128-rect sel:embed
    WAIT ok 130-rect sel:embed
    WAIT ok 132-card-open: load done
    WAIT ok 133-rect sel:embed
    CHECK ok 134-plugins: plugin-containers: 20130:S (at most 1)
    CHECK ok 135-plugin: plugin-container 20130: alive (state S, cpu ticks 5541 to 5588)
    CHECK ok 136-audio: the movie's audio: open running audible
    WAIT ok 137-launch: load done
    WAIT ok 139-rect sel:embed
    WAIT ok 141-rect sel:embed
    WAIT ok 143-card-open: load done
    WAIT ok 144-rect sel:embed
    CHECK ok 145-plugins: plugin-containers: 20130:S (at most 1)
    CHECK ok 146-plugin: plugin-container 20130: alive (state S, cpu ticks 5918 to 5965)
    CHECK ok 147-audio: the movie's audio: open running audible
    WAIT ok 148-launch: load done
    WAIT ok 150-rect sel:embed
    WAIT ok 152-rect sel:embed
    WAIT ok 154-card-open: load done
    WAIT ok 155-rect sel:embed
    CHECK ok 156-plugins: plugin-containers: 20130:S (at most 1)
    CHECK ok 157-plugin: plugin-container 20130: alive (state R, cpu ticks 6118 to 6164)
    CHECK ok 158-audio: the movie's audio: open running audible
    CHECK FAIL 159-launch: no load done for about:blank
    WAIT ok 161-rect sel:embed
    WAIT ok 163-rect sel:embed
    WAIT ok 165-card-open: load done
    WAIT ok 166-rect sel:embed
    CHECK ok 167-plugins: plugin-containers: 28873:S (at most 1)
    CHECK ok 168-plugin: plugin-container 28873: alive (state S, cpu ticks 223 to 269)
    CHECK ok 169-audio: the movie's audio: open running audible
    WAIT ok 170-launch: load done
    WAIT ok 172-rect sel:embed
    WAIT ok 174-rect sel:embed
    WAIT ok 176-card-open: load done
    WAIT ok 177-rect sel:embed
    CHECK ok 178-plugins: plugin-containers: 28873:S (at most 1)
    CHECK ok 179-plugin: plugin-container 28873: alive (state S, cpu ticks 452 to 491)
    CHECK ok 180-audio: the movie's audio: open running audible
    WAIT ok 181-launch: load done
    WAIT ok 183-rect sel:embed
    WAIT ok 185-rect sel:embed
    WAIT ok 187-card-open: load done
    WAIT ok 188-rect sel:embed
    CHECK ok 189-plugins: plugin-containers: 28873:S (at most 1)
    CHECK ok 190-plugin: plugin-container 28873: alive (state S, cpu ticks 672 to 718)
    CHECK ok 191-audio: the movie's audio: open running audible
    WAIT ok 192-launch: load done
    WAIT ok 194-rect sel:embed
    WAIT ok 196-rect sel:embed
    WAIT ok 198-card-open: load done
    WAIT ok 199-rect sel:embed
    CHECK ok 200-plugins: plugin-containers: 28873:S (at most 1)
    CHECK ok 201-plugin: plugin-container 28873: alive (state S, cpu ticks 904 to 950)
    CHECK ok 202-audio: the movie's audio: open running audible
    WAIT ok 203-launch: load done
    WAIT ok 205-rect sel:embed
    WAIT ok 207-rect sel:embed
    WAIT ok 209-card-open: load done
    WAIT ok 210-rect sel:embed
    CHECK ok 211-plugins: plugin-containers: 28873:S (at most 1)
    CHECK ok 212-plugin: plugin-container 28873: alive (state S, cpu ticks 1183 to 1232)
    CHECK ok 213-audio: the movie's audio: open running audible
    WAIT ok 214-launch: load done
    WAIT ok 216-rect sel:embed
    WAIT ok 218-rect sel:embed
    WAIT ok 220-card-open: load done
    WAIT ok 221-rect sel:embed
    CHECK ok 222-plugins: plugin-containers: 28873:S (at most 1)
    CHECK ok 223-plugin: plugin-container 28873: alive (state S, cpu ticks 1457 to 1506)
    CHECK ok 224-audio: the movie's audio: open running audible
    WAIT ok 225-launch: load done
    WAIT ok 227-rect sel:embed
    WAIT ok 229-rect sel:embed
    WAIT ok 231-card-open: load done
    WAIT ok 232-rect sel:embed
    CHECK ok 233-plugins: plugin-containers: 28873:S (at most 1)
    CHECK ok 234-plugin: plugin-container 28873: alive (state S, cpu ticks 1770 to 1817)
    CHECK ok 235-audio: the movie's audio: open running audible
    CHECK FAIL 236-rss-within: the daemon is another process than at the mark
    CHECK ok 238-quiet: no line FATAL SIGNAL for 36 s
    CHECK ok 239-plugin: plugin-container none: gone (state ?, cpu ticks ? to ?)

