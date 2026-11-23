# Finger suite report — 2026-11-22T12:44:46

Shells: enyo. Scripts: 1. 74 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-h264-480-loud | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 28735: alive (state S, cpu ticks 1455 to 1465) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-h264-480-loud — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-480.flv: connected at +2 s, load done at +8 s, 10 content frames at +8 s; t
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 170 (17.0/s), changes 146 (14.6/s), reads 173, distinct 147, spacing median 46 p90 114 max 314 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.67 dropped=81 fps=43.604651162790695]
    CHECK ok 12-number: venddropped = 81 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 28735: alive (state S, cpu ticks 1455 to 1465)

