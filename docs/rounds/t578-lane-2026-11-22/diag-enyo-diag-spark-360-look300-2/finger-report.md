# Finger suite report — 2026-11-23T03:15:19

Shells: enyo. Scripts: 1. 71 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-spark-360-look300 | **pass** | 5 ok, 0 failed | CHECK ok 14-plugin: plugin-container 25308: alive (state S, cpu ticks 695 to 706) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-spark-360-look300 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-360.flv: connected at +2 s, load done at +8 s, 6 content frames at +8 s; t
    WAIT ok 10-rect m
    CHECK ok 11-flash-rate: content 40,123-440,421: 10.0 s, flips 209 (20.9/s), changes 209 (20.9/s), reads 212, distinct 208, spacing median 39 p90 81 max 375 ms (wanted 0..40/s)
    WAIT ok 12-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=42 fps=21.551724137931036]
    CHECK ok 13-number: venddropped = 42 (wanted 0..480)
    CHECK ok 14-plugin: plugin-container 25308: alive (state S, cpu ticks 695 to 706)

