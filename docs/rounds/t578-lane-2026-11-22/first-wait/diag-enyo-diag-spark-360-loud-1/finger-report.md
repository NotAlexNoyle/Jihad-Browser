# Finger suite report — 2026-11-22T12:54:27

Shells: enyo. Scripts: 1. 77 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-spark-360-loud | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 17106: alive (state S, cpu ticks 669 to 680) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-spark-360-loud — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-360.flv: connected at +2 s, load done at +8 s, 7 content frames at +8 s; t
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 217 (21.7/s), changes 216 (21.6/s), reads 219, distinct 215, spacing median 39 p90 69 max 350 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=46 fps=18.561484918793504]
    CHECK ok 12-number: venddropped = 46 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 17106: alive (state S, cpu ticks 669 to 680)

