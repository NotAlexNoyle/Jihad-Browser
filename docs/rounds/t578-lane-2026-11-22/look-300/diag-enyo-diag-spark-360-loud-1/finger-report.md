# Finger suite report — 2026-11-22T22:38:46

Shells: enyo. Scripts: 1. 77 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-spark-360-loud | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 31406: alive (state S, cpu ticks 664 to 675) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-spark-360-loud — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-360.flv: connected at +2 s, load done at +8 s, 9 content frames at +8 s; t
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 211 (21.1/s), changes 211 (21.1/s), reads 215, distinct 212, spacing median 38 p90 88 max 286 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.853 dropped=48 fps=24.242424242424242]
    CHECK ok 12-number: venddropped = 48 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 31406: alive (state S, cpu ticks 664 to 675)

