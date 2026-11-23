# Finger suite report — 2026-11-22T13:06:22

Shells: enyo. Scripts: 1. 74 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-h264-480-loud | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 16286: alive (state S, cpu ticks 1613 to 1624) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-h264-480-loud — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-480.flv: connected at +2 s, load done at +8 s, 7 content frames at +8 s; th
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 254 (25.4/s), changes 189 (18.9/s), reads 256, distinct 190, spacing median 28 p90 73 max 206 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.67 dropped=46 fps=44.642857142857146]
    CHECK ok 12-number: venddropped = 46 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 16286: alive (state S, cpu ticks 1613 to 1624)

