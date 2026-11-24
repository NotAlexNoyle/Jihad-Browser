# Finger suite report — 2026-11-24T00:50:45

Shells: enyo. Scripts: 4. 404 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | look-camtasia | **fail** | 5 ok, 2 failed | CHECK FAIL 14-tap: the tap on sel:object object reached no clickAt / CHECK FAIL 19-audio: the movie's audio: closed, wanted running; frames: kept/enyo-look-camtasia-before_.jpg, kept/enyo-look-camtasia-14-tap_.jpg, kept/enyo-look-camtasia-tapped_.jpg, kept/enyo-look-camtasia-later_.jpg, kept/enyo-look-camtasia-19-audio_.jpg | cavekit-flash.md R8 |
| enyo | look-getty | **fail** | 6 ok, 1 failed | CHECK FAIL 14-tap: the tap on sel:embed reached no clickAt; frames: kept/enyo-look-getty-before_.jpg, kept/enyo-look-getty-14-tap_.jpg, kept/enyo-look-getty-tapped_.jpg, kept/enyo-look-getty-later_.jpg | cavekit-flash.md R8 |
| enyo | look-jw5 | **fail** | 5 ok, 2 failed | CHECK FAIL 14-tap: the tap on sel:embed reached no clickAt / CHECK FAIL 19-audio: the movie's audio: closed, wanted running; frames: kept/enyo-look-jw5-before_.jpg, kept/enyo-look-jw5-14-tap_.jpg, kept/enyo-look-jw5-tapped_.jpg, kept/enyo-look-jw5-later_.jpg, kept/enyo-look-jw5-19-audio_.jpg | cavekit-flash.md R8 |
| enyo | look-mediacollege | **fail** | 6 ok, 1 failed | CHECK FAIL 14-tap: the tap on sel:embed reached no clickAt; frames: kept/enyo-look-mediacollege-before_.jpg, kept/enyo-look-mediacollege-14-tap_.jpg, kept/enyo-look-mediacollege-tapped_.jpg, kept/enyo-look-mediacollege-later_.jpg | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (188173/704257030) jihad (start) running, process 12815
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (188179/388892436) jihad-mochi (start) running, process 9675
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (188184/79325175) jihad-mojo (start) running, process 26616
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
DEVICE FAIL overall: 59% of /tmp used
novacom: unexpected EOF from server
```

## Every test's lines

### enyo / look-camtasia — fail

    enyo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +1 s, load done at +6 s, 7 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 9-launch: load done
    WAIT ok 10-rect sel:object object
    CHECK ok 13-flash-rate: content 201,248-756,597: 3.0 s, flips 14 (4.7/s), changes 0 (0.0/s), reads 27, distinct 1, spacing median 209 p90 227 max 266 ms (wanted 0..60/s)
    CHECK FAIL 14-tap: the tap on sel:object object reached no clickAt
    CHECK ok 17-flash-rate: content 201,248-756,597: 3.0 s, flips 14 (4.7/s), changes 0 (0.0/s), reads 25, distinct 1, spacing median 208 p90 224 max 232 ms (wanted 0..60/s)
    CHECK FAIL 19-audio: the movie's audio: closed, wanted running
    CHECK ok 20-plugin: plugin-container 30222: alive (state S, cpu ticks 309 to 319)

### enyo / look-getty — fail

    enyo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +2 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 9-launch: load done
    WAIT ok 10-rect sel:embed
    CHECK ok 13-flash-rate: content 34,202-302,469: 3.0 s, flips 44 (14.7/s), changes 41 (13.7/s), reads 45, distinct 42, spacing median 53 p90 125 max 155 ms (wanted 0..60/s)
    CHECK FAIL 14-tap: the tap on sel:embed reached no clickAt
    CHECK ok 17-flash-rate: content 34,202-302,469: 3.0 s, flips 54 (18.0/s), changes 54 (18.0/s), reads 55, distinct 55, spacing median 52 p90 65 max 126 ms (wanted 0..60/s)
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-plugin: plugin-container 1955: alive (state R, cpu ticks 1711 to 1838)

### enyo / look-jw5 — fail

    enyo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +2 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 9-launch: load done
    WAIT ok 10-rect sel:embed
    CHECK ok 13-flash-rate: content 22,537-338,783: 3.0 s, flips 15 (5.0/s), changes 0 (0.0/s), reads 20, distinct 1, spacing median 185 p90 220 max 227 ms (wanted 0..60/s)
    CHECK FAIL 14-tap: the tap on sel:embed reached no clickAt
    CHECK ok 17-flash-rate: content 22,537-338,783: 3.0 s, flips 16 (5.3/s), changes 0 (0.0/s), reads 23, distinct 1, spacing median 192 p90 223 max 246 ms (wanted 0..60/s)
    CHECK FAIL 19-audio: the movie's audio: closed, wanted running
    CHECK ok 20-plugin: plugin-container 5801: alive (state S, cpu ticks 510 to 526)

### enyo / look-mediacollege — fail

    enyo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +2 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 9-launch: load done
    WAIT ok 10-rect sel:embed
    CHECK ok 13-flash-rate: content 538,223-738,421: 3.0 s, flips 17 (5.7/s), changes 0 (0.0/s), reads 18, distinct 1, spacing median 180 p90 193 max 198 ms (wanted 0..60/s)
    CHECK FAIL 14-tap: the tap on sel:embed reached no clickAt
    CHECK ok 17-flash-rate: content 538,223-738,421: 3.0 s, flips 17 (5.7/s), changes 0 (0.0/s), reads 19, distinct 1, spacing median 182 p90 202 max 217 ms (wanted 0..60/s)
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-plugin: plugin-container 10054: alive (state S, cpu ticks 253 to 264)

