# Finger suite report — 2026-11-24T02:54:03

Shells: enyo, mochi, mojo. Scripts: 2. 611 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-video-real-getty | **pass** | 9 ok, 0 failed | CHECK ok 22-plugin: plugin-container 14215: alive (state S, cpu ticks 1140 to 1267) | cavekit-flash.md R8 |
| enyo | flash-video-slow | **pass** | 13 ok, 0 failed | CHECK ok 28-plugin: plugin-container 17693: alive (state S, cpu ticks 719 to 730) | cavekit-flash.md R8 |
| mochi | flash-video-real-getty | **pass** | 9 ok, 0 failed | CHECK ok 22-plugin: plugin-container 22189: alive (state S, cpu ticks 1113 to 1236) | cavekit-flash.md R8 |
| mochi | flash-video-slow | **pass** | 13 ok, 0 failed | CHECK ok 28-plugin: plugin-container 25726: alive (state S, cpu ticks 744 to 755) | cavekit-flash.md R8 |
| mojo | flash-video-real-getty | **pass** | 9 ok, 0 failed | CHECK ok 22-plugin: plugin-container 30216: alive (state S, cpu ticks 1135 to 1257) | cavekit-flash.md R8 |
| mojo | flash-video-slow | **pass** | 13 ok, 0 failed | CHECK ok 28-plugin: plugin-container 1268: alive (state S, cpu ticks 724 to 735) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (195776/529390668) jihad (start) running, process 20536
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (195782/733428889) jihad-mochi (start) running, process 28704
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (195789/869663850) jihad-mojo (start) running, process 4757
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
DEVICE FAIL tmp-dumps: /tmp/fl-restart.png /tmp/readme-enyo-themed.png /tmp/readme-enyo.png /tmp/readme-mochi-themed.png /tmp/readme-mochi.png /tmp/readme-mojo-s0.png /tmp/readme-mojo-s1.png /tmp/readme-mojo-s2.png /tmp/readme-mojo-s3.png /tmp/readme-mojo-s4.png /tmp/readme-mojo-s5.png /tmp/readme-mojo-s6.png /tmp/readme-mojo-s7.png /tmp/readme-mojo-s8.png /tmp/readme-mojo-themed-foot.png /tmp/readme-mojo-themed.png /tmp/readme-mojo.png 
DEVICE ok volume-subscribers: none without its daemon
DEVICE ok media-scratch: none
DEVICE FAIL overall: 60% of /tmp used
novacom: unexpected EOF from server
```

## Every test's lines

### enyo / flash-video-real-getty — pass

    enyo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +2 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 14-launch: load done
    WAIT ok 15-rect sel:embed
    WAIT ok 16-content sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 15843 rms 4044 frames 45056 hz 131 env 10296,15183,11473,15843,14544,940, the speaker amp on, the media volume 23
    CHECK ok 19-flash-rate: content 34,202-302,469: 5.0 s, flips 84 (16.8/s), changes 80 (16.0/s), reads 85, distinct 81, spacing median 50 p90 84 max 149 ms (wanted 5..40/s)
    CHECK ok 20-flash-drawn: drawn: region 34,202-302,469: colours 4096 hash 6a81cb81 rows 267 uniform 33 light 202-468 blue 435-435
    CHECK ok 21-flash-rate: content 34,202-302,469: 5.0 s, flips 94 (18.8/s), changes 93 (18.6/s), reads 95, distinct 94, spacing median 50 p90 62 max 113 ms (wanted 5..40/s)
    CHECK ok 22-plugin: plugin-container 14215: alive (state S, cpu ticks 1140 to 1267)

### enyo / flash-video-slow — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/slow/40000/500000/10/video/gen-spark-240.flv: connected at +2 s, load done at +8 s, 13
    WAIT ok 15-text vmeta = [vmeta codec=2 w=426 h=240 d=20.025]
    WAIT ok 16-text video = [video t=0.025 dropped=0 fps=0]
    CHECK ok 17-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 29b23d27 rows 298 uniform 0 light none blue 240-259
    WAIT ok 18-text vstatus = [vstatus NetStream.Buffer.Empty t=4.023]
    CHECK ok 19-plugin: plugin-container 17693: alive (state S, cpu ticks 202 to 217)
    WAIT ok 20-text vstatus = [vstatus NetStream.Buffer.Full t=4.023]
    WAIT ok 22-differs m
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=22 fps=20.27027027027027 316 ms before]
    CHECK ok 24-number: vmaxgap = 16658 (wanted 8000..30000)
    CHECK ok 25-number: vgapat = 4.023 (wanted 3..16)
    CHECK ok 26-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 27-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 53017963 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 17693: alive (state S, cpu ticks 719 to 730)

### mochi / flash-video-real-getty — pass

    mochi card on http://192.168.1.245:8077/jihad-card-events.html: connected at +3 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 14-launch: load done
    WAIT ok 15-rect sel:embed
    WAIT ok 16-content sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 24125 rms 5252 frames 45056 hz 272 env 0,314,11156,22182,24125,16102, the speaker amp on, the media volume 23
    CHECK ok 19-flash-rate: content 34,198-302,465: 5.0 s, flips 81 (16.2/s), changes 81 (16.2/s), reads 83, distinct 82, spacing median 53 p90 88 max 152 ms (wanted 5..40/s)
    CHECK ok 20-flash-drawn: drawn: region 34,198-302,465: colours 4096 hash 74776e3d rows 267 uniform 33 light 198-464 blue 431-431
    CHECK ok 21-flash-rate: content 34,198-302,465: 5.0 s, flips 92 (18.4/s), changes 89 (17.8/s), reads 93, distinct 90, spacing median 50 p90 71 max 99 ms (wanted 5..40/s)
    CHECK ok 22-plugin: plugin-container 22189: alive (state S, cpu ticks 1113 to 1236)

### mochi / flash-video-slow — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/slow/40000/500000/10/video/gen-spark-240.flv: connected at +1 s, load done at +8 s, 7
    WAIT ok 15-text vmeta = [vmeta codec=2 w=426 h=240 d=20.025]
    WAIT ok 16-text video = [video t=0.025 dropped=0 fps=0]
    CHECK ok 17-flash-drawn: drawn: region 40,119-440,417: colours 3906 hash 28d6e5f7 rows 298 uniform 0 light none blue 194-213
    WAIT ok 18-text vstatus = [vstatus NetStream.Buffer.Empty t=3.788]
    CHECK ok 19-plugin: plugin-container 25726: alive (state S, cpu ticks 210 to 227)
    WAIT ok 20-text vstatus = [vstatus NetStream.Buffer.Full t=3.84]
    WAIT ok 22-differs m
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.696 dropped=7 fps=24.539877300613497 1110 ms before]
    CHECK ok 24-number: vmaxgap = 16920 (wanted 8000..30000)
    CHECK ok 25-number: vgapat = 3.788 (wanted 3..16)
    CHECK ok 26-number: vendtime = 19.696 (wanted 17.5..20.5)
    CHECK ok 27-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash 53017963 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 25726: alive (state S, cpu ticks 744 to 755)

### mojo / flash-video-real-getty — pass

    mojo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +1 s, load done at +6 s, 3 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 14-launch: load done
    WAIT ok 15-rect sel:embed
    WAIT ok 16-content sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 24125 rms 5786 frames 45056 hz 183 env 24125,22936,21982,10296,15183,14040, the speaker amp on, the media volume 23
    CHECK ok 19-flash-rate: content 34,193-302,460: 5.0 s, flips 78 (15.6/s), changes 72 (14.4/s), reads 79, distinct 73, spacing median 54 p90 111 max 181 ms (wanted 5..40/s)
    CHECK ok 20-flash-drawn: drawn: region 34,193-302,460: colours 4096 hash b3a0bab9 rows 267 uniform 33 light 193-459 blue 426-426
    CHECK ok 21-flash-rate: content 34,193-302,460: 5.0 s, flips 93 (18.6/s), changes 92 (18.4/s), reads 94, distinct 93, spacing median 48 p90 78 max 111 ms (wanted 5..40/s)
    CHECK ok 22-plugin: plugin-container 30216: alive (state S, cpu ticks 1135 to 1257)

### mojo / flash-video-slow — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/slow/40000/500000/10/video/gen-spark-240.flv: connected at +1 s, load done at +8 s, 12
    WAIT ok 15-text vmeta = [vmeta codec=2 w=426 h=240 d=20.025]
    WAIT ok 16-text video = [video t=0.025 dropped=0 fps=0]
    CHECK ok 17-flash-drawn: drawn: region 40,114-440,412: colours 4004 hash 03060258 rows 298 uniform 0 light none blue 189-208
    WAIT ok 18-text vstatus = [vstatus NetStream.Buffer.Empty t=4.023]
    CHECK ok 19-plugin: plugin-container 1268: alive (state S, cpu ticks 211 to 226)
    WAIT ok 20-text vstatus = [vstatus NetStream.Buffer.Full t=4.023]
    WAIT ok 22-differs m
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=6 fps=23.84737678855326 788 ms before]
    CHECK ok 24-number: vmaxgap = 16624 (wanted 8000..30000)
    CHECK ok 25-number: vgapat = 4.023 (wanted 3..16)
    CHECK ok 26-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 27-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 53017963 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 1268: alive (state S, cpu ticks 724 to 735)

