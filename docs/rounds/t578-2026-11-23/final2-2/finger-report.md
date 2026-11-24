# Finger suite report — 2026-11-24T03:04:16

Shells: enyo, mochi, mojo. Scripts: 2. 566 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-video-real-getty | **pass** | 9 ok, 0 failed | CHECK ok 22-plugin: plugin-container 8279: alive (state S, cpu ticks 1014 to 1139) | cavekit-flash.md R8 |
| enyo | flash-video-slow | **pass** | 13 ok, 0 failed | CHECK ok 28-plugin: plugin-container 11897: alive (state S, cpu ticks 722 to 733) | cavekit-flash.md R8 |
| mochi | flash-video-real-getty | **pass** | 9 ok, 0 failed | CHECK ok 22-plugin: plugin-container 16781: alive (state S, cpu ticks 959 to 1088) | cavekit-flash.md R8 |
| mochi | flash-video-slow | **pass** | 13 ok, 0 failed | CHECK ok 28-plugin: plugin-container 20253: alive (state S, cpu ticks 724 to 735) | cavekit-flash.md R8 |
| mojo | flash-video-real-getty | **pass** | 9 ok, 0 failed | CHECK ok 22-plugin: plugin-container 25179: alive (state S, cpu ticks 1033 to 1159) | cavekit-flash.md R8 |
| mojo | flash-video-slow | **pass** | 13 ok, 0 failed | CHECK ok 28-plugin: plugin-container 28764: alive (state S, cpu ticks 728 to 738) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (196348/329331149) jihad (start) running, process 15193
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (196352/416042409) jihad-mochi (start) running, process 23630
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (196357/382352778) jihad-mojo (start) running, process 32243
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

    enyo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +2 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 14-launch: load done
    WAIT ok 15-rect sel:embed
    WAIT ok 16-content sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 22936 rms 5236 frames 45056 hz 166 env 17120,22936,12757,15183,14280,11473, the speaker amp on, the media volume 23
    CHECK ok 19-flash-rate: content 34,202-302,469: 5.0 s, flips 83 (16.6/s), changes 80 (16.0/s), reads 85, distinct 81, spacing median 52 p90 78 max 327 ms (wanted 5..40/s)
    CHECK ok 20-flash-drawn: drawn: region 34,202-302,469: colours 4096 hash 86ec11a4 rows 267 uniform 33 light 202-468 blue 435-435
    CHECK ok 21-flash-rate: content 34,202-302,469: 5.0 s, flips 93 (18.6/s), changes 90 (18.0/s), reads 94, distinct 91, spacing median 51 p90 73 max 104 ms (wanted 5..40/s)
    CHECK ok 22-plugin: plugin-container 8279: alive (state S, cpu ticks 1014 to 1139)

### enyo / flash-video-slow — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/slow/40000/500000/10/video/gen-spark-240.flv: connected at +2 s, load done at +8 s, 5 
    WAIT ok 15-text vmeta = [vmeta codec=2 w=426 h=240 d=20.025]
    WAIT ok 16-text video = [video t=0.025 dropped=0 fps=0]
    CHECK ok 17-flash-drawn: drawn: region 40,123-440,421: colours 3906 hash 28d6e5f7 rows 298 uniform 0 light none blue 198-217
    WAIT ok 18-text vstatus = [vstatus NetStream.Buffer.Empty t=3.892]
    CHECK ok 19-plugin: plugin-container 11897: alive (state S, cpu ticks 219 to 235)
    WAIT ok 20-text vstatus = [vstatus NetStream.Buffer.Full t=3.892]
    WAIT ok 22-differs m
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=19.983 after video t=19.905 dropped=12 fps=20.053475935828878 652 ms before]
    CHECK ok 24-number: vmaxgap = 16718 (wanted 8000..30000)
    CHECK ok 25-number: vgapat = 3.892 (wanted 3..16)
    CHECK ok 26-number: vendtime = 19.905 (wanted 17.5..20.5)
    CHECK ok 27-flash-drawn: drawn: region 40,123-440,421: colours 4096 hash 53017963 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 11897: alive (state S, cpu ticks 722 to 733)

### mochi / flash-video-real-getty — pass

    mochi card on http://192.168.1.245:8077/jihad-card-events.html: connected at +2 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 14-launch: load done
    WAIT ok 15-rect sel:embed
    WAIT ok 16-content sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 24125 rms 6658 frames 45056 hz 258 env 11156,22182,24125,22936,21982,4307, the speaker amp on, the media volume 23
    CHECK ok 19-flash-rate: content 32,199-302,467: 5.0 s, flips 79 (15.8/s), changes 78 (15.6/s), reads 81, distinct 79, spacing median 55 p90 82 max 153 ms (wanted 5..40/s)
    CHECK ok 20-flash-drawn: drawn: region 32,199-302,467: colours 4096 hash 74bbb532 rows 268 uniform 33 light 199-466 blue none
    CHECK ok 21-flash-rate: content 32,199-302,467: 5.0 s, flips 89 (17.8/s), changes 87 (17.4/s), reads 90, distinct 88, spacing median 51 p90 78 max 154 ms (wanted 5..40/s)
    CHECK ok 22-plugin: plugin-container 16781: alive (state S, cpu ticks 959 to 1088)

### mochi / flash-video-slow — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/slow/40000/500000/10/video/gen-spark-240.flv: connected at +2 s, load done at +8 s, 4
    WAIT ok 15-text vmeta = [vmeta codec=2 w=426 h=240 d=20.025]
    WAIT ok 16-text video = [video t=0.025 dropped=0 fps=0]
    CHECK ok 17-flash-drawn: drawn: region 40,119-440,417: colours 3906 hash 28d6e5f7 rows 298 uniform 0 light none blue 194-213
    WAIT ok 18-text vstatus = [vstatus NetStream.Buffer.Empty t=3.422]
    CHECK ok 19-plugin: plugin-container 20253: alive (state S, cpu ticks 200 to 217)
    WAIT ok 20-text vstatus = [vstatus NetStream.Buffer.Full t=3.422]
    WAIT ok 22-differs m
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=6 fps=24.077046548956663 822 ms before]
    CHECK ok 24-number: vmaxgap = 16256 (wanted 8000..30000)
    CHECK ok 25-number: vgapat = 3.422 (wanted 3..16)
    CHECK ok 26-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 27-flash-drawn: drawn: region 40,119-440,417: colours 4096 hash c2e9e7b1 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 20253: alive (state S, cpu ticks 724 to 735)

### mojo / flash-video-real-getty — pass

    mojo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +1 s, load done at +5 s, 3 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 14-launch: load done
    WAIT ok 15-rect sel:embed
    WAIT ok 16-content sel:embed
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 18-sound: sound at the output sink: peak 22936 rms 5034 frames 45056 hz 167 env 22936,21982,10296,15183,14040,1582, the speaker amp on, the media volume 23
    CHECK ok 19-flash-rate: content 34,193-302,460: 5.0 s, flips 86 (17.2/s), changes 83 (16.6/s), reads 88, distinct 84, spacing median 51 p90 74 max 128 ms (wanted 5..40/s)
    CHECK ok 20-flash-drawn: drawn: region 34,193-302,460: colours 4096 hash c7af84ca rows 267 uniform 33 light 193-459 blue 426-426
    CHECK ok 21-flash-rate: content 34,193-302,460: 5.0 s, flips 86 (17.2/s), changes 86 (17.2/s), reads 87, distinct 87, spacing median 53 p90 71 max 153 ms (wanted 5..40/s)
    CHECK ok 22-plugin: plugin-container 25179: alive (state S, cpu ticks 1033 to 1159)

### mojo / flash-video-slow — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/slow/40000/500000/10/video/gen-spark-240.flv: connected at +1 s, load done at +7 s, 10
    WAIT ok 15-text vmeta = [vmeta codec=2 w=426 h=240 d=20.025]
    WAIT ok 16-text video = [video t=0.025 dropped=0 fps=0]
    CHECK ok 17-flash-drawn: drawn: region 40,114-440,412: colours 4004 hash 03060258 rows 298 uniform 0 light none blue 189-208
    WAIT ok 18-text vstatus = [vstatus NetStream.Buffer.Empty t=4.023]
    CHECK ok 19-plugin: plugin-container 28764: alive (state S, cpu ticks 206 to 222)
    WAIT ok 20-text vstatus = [vstatus NetStream.Buffer.Full t=4.127]
    WAIT ok 22-differs m
    WAIT ok 23-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=2 fps=23.364485981308412 814 ms before]
    CHECK ok 24-number: vmaxgap = 16636 (wanted 8000..30000)
    CHECK ok 25-number: vgapat = 4.023 (wanted 3..16)
    CHECK ok 26-number: vendtime = 20.01 (wanted 17.5..20.5)
    CHECK ok 27-flash-drawn: drawn: region 40,114-440,412: colours 4096 hash 53017963 rows 298 uniform 0 light none blue none
    CHECK ok 28-plugin: plugin-container 28764: alive (state S, cpu ticks 728 to 738)

