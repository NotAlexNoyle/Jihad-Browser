# Finger suite report — 2026-11-22T12:42:04

Shells: enyo. Scripts: 1. 77 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-spark-360-loud | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 21434: alive (state S, cpu ticks 689 to 701) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-spark-360-loud — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-360.flv: connected at +4 s, load done at +10 s, 8 content frames at +10 s;
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 205 (20.5/s), changes 205 (20.5/s), reads 207, distinct 206, spacing median 45 p90 75 max 237 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.775 dropped=56 fps=23.696682464454977]
    CHECK ok 12-number: venddropped = 56 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 21434: alive (state S, cpu ticks 689 to 701)

