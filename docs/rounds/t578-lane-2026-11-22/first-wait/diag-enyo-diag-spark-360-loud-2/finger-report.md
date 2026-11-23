# Finger suite report — 2026-11-22T13:03:48

Shells: enyo. Scripts: 1. 73 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-spark-360-loud | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 9018: alive (state S, cpu ticks 690 to 702) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-spark-360-loud — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-360.flv: connected at +2 s, load done at +8 s, 7 content frames at +8 s; t
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 202 (20.2/s), changes 201 (20.1/s), reads 206, distinct 201, spacing median 40 p90 77 max 427 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=46 fps=19.51219512195122]
    CHECK ok 12-number: venddropped = 46 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 9018: alive (state S, cpu ticks 690 to 702)

