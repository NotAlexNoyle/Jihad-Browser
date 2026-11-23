# Finger suite report — 2026-11-22T12:39:34

Shells: enyo. Scripts: 1. 75 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-h264-360-loud | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 14939: alive (state S, cpu ticks 1336 to 1347) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-h264-360-loud — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +3 s, load done at +9 s, 11 content frames at +9 s; t
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 204 (20.4/s), changes 150 (15.0/s), reads 206, distinct 151, spacing median 35 p90 102 max 214 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.487 dropped=56 fps=64.93506493506493]
    CHECK ok 12-number: venddropped = 56 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 14939: alive (state S, cpu ticks 1336 to 1347)

