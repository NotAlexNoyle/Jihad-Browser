# Finger suite report — 2026-11-22T12:34:22

Shells: enyo. Scripts: 1. 76 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-spark-360-loud | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 566: alive (state S, cpu ticks 725 to 736) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-spark-360-loud — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-360.flv: connected at +2 s, load done at +8 s, 8 content frames at +8 s; t
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 199 (19.9/s), changes 196 (19.6/s), reads 201, distinct 197, spacing median 44 p90 81 max 275 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=43 fps=24.03846153846154]
    CHECK ok 12-number: venddropped = 43 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 566: alive (state S, cpu ticks 725 to 736)

