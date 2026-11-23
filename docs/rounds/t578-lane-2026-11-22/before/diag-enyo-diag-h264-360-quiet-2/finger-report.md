# Finger suite report — 2026-11-22T12:40:52

Shells: enyo. Scripts: 1. 71 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-h264-360-quiet | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 18104: alive (state S, cpu ticks 1709 to 1720) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-h264-360-quiet — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +1 s, load done at +7 s, 6 content frames at 
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 413 (41.3/s), changes 221 (22.1/s), reads 414, distinct 222, spacing median 22 p90 35 max 124 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=0 fps=51.724137931034484]
    CHECK ok 12-number: venddropped = 0 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 18104: alive (state S, cpu ticks 1709 to 1720)

