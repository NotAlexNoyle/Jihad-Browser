# Finger suite report — 2026-11-23T03:07:27

Shells: enyo. Scripts: 1. 79 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-spark-360-look300 | **pass** | 5 ok, 0 failed | CHECK ok 14-plugin: plugin-container 4258: alive (state S, cpu ticks 684 to 694) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-spark-360-look300 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-360.flv: connected at +2 s, load done at +8 s, 10 content frames at +8 s; 
    WAIT ok 10-rect m
    CHECK ok 11-flash-rate: content 40,123-440,421: 10.0 s, flips 217 (21.7/s), changes 216 (21.6/s), reads 218, distinct 216, spacing median 40 p90 81 max 186 ms (wanted 0..40/s)
    WAIT ok 12-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.67 dropped=59 fps=24.615384615384617]
    CHECK ok 13-number: venddropped = 59 (wanted 0..480)
    CHECK ok 14-plugin: plugin-container 4258: alive (state S, cpu ticks 684 to 694)

