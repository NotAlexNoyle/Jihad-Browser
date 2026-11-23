# Finger suite report — 2026-11-23T03:06:14

Shells: enyo. Scripts: 1. 71 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-spark-360-loud | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 426: alive (state S, cpu ticks 672 to 683) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-spark-360-loud — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-360.flv: connected at +2 s, load done at +8 s, 5 content frames at +8 s; t
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 221 (22.1/s), changes 220 (22.0/s), reads 222, distinct 219, spacing median 40 p90 74 max 198 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=19.983 after video t=19.853 dropped=56 fps=24.03846153846154]
    CHECK ok 12-number: venddropped = 56 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 426: alive (state S, cpu ticks 672 to 683)

