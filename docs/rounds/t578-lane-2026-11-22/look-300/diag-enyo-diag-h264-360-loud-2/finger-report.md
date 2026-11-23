# Finger suite report — 2026-11-22T22:40:07

Shells: enyo. Scripts: 1. 75 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-h264-360-loud | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 2675: alive (state S, cpu ticks 1368 to 1379) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-h264-360-loud — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +2 s, load done at +8 s, 9 content frames at +8 s; th
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 229 (22.9/s), changes 175 (17.5/s), reads 232, distinct 174, spacing median 27 p90 89 max 312 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.487 dropped=60 fps=76.14213197969544]
    CHECK ok 12-number: venddropped = 60 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 2675: alive (state S, cpu ticks 1368 to 1379)

