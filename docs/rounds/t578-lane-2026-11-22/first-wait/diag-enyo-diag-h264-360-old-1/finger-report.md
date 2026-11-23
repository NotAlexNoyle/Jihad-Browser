# Finger suite report — 2026-11-22T12:51:55

Shells: enyo. Scripts: 1. 70 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-h264-360-old | **pass** | 5 ok, 0 failed | CHECK ok 14-plugin: plugin-container 10498: alive (state S, cpu ticks 1354 to 1365) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-h264-360-old — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +2 s, load done at +9 s, 9 content frames at +9 s; th
    WAIT ok 10-rect m
    CHECK ok 11-flash-rate: content 40,123-440,421: 10.0 s, flips 197 (19.7/s), changes 145 (14.5/s), reads 200, distinct 146, spacing median 36 p90 107 max 276 ms (wanted 0..40/s)
    WAIT ok 12-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.67 dropped=54 fps=76.92307692307692]
    CHECK ok 13-number: venddropped = 54 (wanted 0..480)
    CHECK ok 14-plugin: plugin-container 10498: alive (state S, cpu ticks 1354 to 1365)

