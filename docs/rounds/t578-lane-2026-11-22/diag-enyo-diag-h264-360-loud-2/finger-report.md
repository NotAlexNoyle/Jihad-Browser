# Finger suite report — 2026-11-23T03:10:03

Shells: enyo. Scripts: 1. 75 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-h264-360-loud | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 11209: alive (state S, cpu ticks 1486 to 1497) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-h264-360-loud — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +2 s, load done at +9 s, 6 content frames at +9 s; th
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 277 (27.7/s), changes 186 (18.6/s), reads 279, distinct 187, spacing median 24 p90 76 max 239 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=28 fps=30.48780487804878]
    CHECK ok 12-number: venddropped = 28 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 11209: alive (state S, cpu ticks 1486 to 1497)

