# Finger suite report — 2026-11-22T22:42:46

Shells: enyo. Scripts: 1. 79 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-spark-360-loud | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 9550: alive (state S, cpu ticks 672 to 683) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-spark-360-loud — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-360.flv: connected at +2 s, load done at +9 s, 7 content frames at +9 s; t
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 206 (20.6/s), changes 206 (20.6/s), reads 208, distinct 207, spacing median 38 p90 89 max 206 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=58 fps=23.25581395348837]
    CHECK ok 12-number: venddropped = 58 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 9550: alive (state S, cpu ticks 672 to 683)

