# Finger suite report — 2026-11-22T12:53:08

Shells: enyo. Scripts: 1. 77 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-h264-360-quiet | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 13824: alive (state S, cpu ticks 1678 to 1688) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-h264-360-quiet — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +2 s, load done at +8 s, 9 content frames at 
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 413 (41.3/s), changes 226 (22.6/s), reads 414, distinct 227, spacing median 22 p90 36 max 124 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=0 fps=47.92332268370607]
    CHECK ok 12-number: venddropped = 0 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 13824: alive (state S, cpu ticks 1678 to 1688)

