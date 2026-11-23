# Finger suite report — 2026-11-22T22:37:28

Shells: enyo. Scripts: 1. 76 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-h264-360-quiet | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 28010: alive (state S, cpu ticks 1668 to 1679) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-h264-360-quiet — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +2 s, load done at +8 s, 4 content frames at 
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 411 (41.1/s), changes 226 (22.6/s), reads 412, distinct 227, spacing median 22 p90 37 max 116 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=3 fps=43.988269794721404]
    CHECK ok 12-number: venddropped = 3 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 28010: alive (state S, cpu ticks 1668 to 1679)

