# Finger suite report — 2026-11-22T12:55:47

Shells: enyo. Scripts: 1. 72 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-spark-360-old | **pass** | 5 ok, 0 failed | CHECK ok 14-plugin: plugin-container 20397: alive (state S, cpu ticks 718 to 729) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-spark-360-old — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-360.flv: connected at +1 s, load done at +8 s, 13 content frames at +8 s; 
    WAIT ok 10-rect m
    CHECK ok 11-flash-rate: content 40,123-440,421: 10.0 s, flips 195 (19.5/s), changes 188 (18.8/s), reads 197, distinct 189, spacing median 46 p90 84 max 240 ms (wanted 0..40/s)
    WAIT ok 12-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=58 fps=24.615384615384617]
    CHECK ok 13-number: venddropped = 58 (wanted 0..480)
    CHECK ok 14-plugin: plugin-container 20397: alive (state S, cpu ticks 718 to 729)

