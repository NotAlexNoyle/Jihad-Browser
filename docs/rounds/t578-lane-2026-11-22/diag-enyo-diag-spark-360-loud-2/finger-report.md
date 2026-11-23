# Finger suite report — 2026-11-23T03:14:04

Shells: enyo. Scripts: 1. 72 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-spark-360-loud | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 21828: alive (state S, cpu ticks 682 to 692) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-spark-360-loud — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-360.flv: connected at +2 s, load done at +9 s, 10 content frames at +9 s; 
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 204 (20.4/s), changes 202 (20.2/s), reads 208, distinct 201, spacing median 39 p90 70 max 348 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.853 dropped=44 fps=24.311183144246353]
    CHECK ok 12-number: venddropped = 44 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 21828: alive (state S, cpu ticks 682 to 692)

