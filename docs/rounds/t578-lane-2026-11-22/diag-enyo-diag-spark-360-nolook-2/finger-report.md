# Finger suite report — 2026-11-23T03:16:34

Shells: enyo. Scripts: 1. 81 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-spark-360-nolook | **pass** | 5 ok, 0 failed | CHECK ok 14-plugin: plugin-container 28832: alive (state S, cpu ticks 673 to 683) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-spark-360-nolook — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-360.flv: connected at +2 s, load done at +8 s, 7 content frames at +8 s; t
    WAIT ok 10-rect m
    CHECK ok 11-flash-rate: content 40,123-440,421: 10.0 s, flips 206 (20.6/s), changes 203 (20.3/s), reads 210, distinct 203, spacing median 39 p90 74 max 372 ms (wanted 0..40/s)
    WAIT ok 12-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=57 fps=24.76780185758514]
    CHECK ok 13-number: venddropped = 57 (wanted 0..480)
    CHECK ok 14-plugin: plugin-container 28832: alive (state S, cpu ticks 673 to 683)

