# Finger suite report — 2026-11-22T13:02:29

Shells: enyo. Scripts: 1. 76 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-h264-360-quiet | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 5610: alive (state S, cpu ticks 1615 to 1626) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-h264-360-quiet — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +2 s, load done at +9 s, 10 content frames at
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 432 (43.2/s), changes 232 (23.2/s), reads 433, distinct 233, spacing median 21 p90 35 max 98 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=5 fps=54.151624548736464]
    CHECK ok 12-number: venddropped = 5 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 5610: alive (state S, cpu ticks 1615 to 1626)

