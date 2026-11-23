# Finger suite report — 2026-11-23T03:04:55

Shells: enyo. Scripts: 1. 75 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-h264-360-nolook | **pass** | 5 ok, 0 failed | CHECK ok 14-plugin: plugin-container 29328: alive (state S, cpu ticks 1488 to 1499) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-h264-360-nolook — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +2 s, load done at +9 s, 10 content frames at +9 s; t
    WAIT ok 10-rect m
    CHECK ok 11-flash-rate: content 40,123-440,421: 10.0 s, flips 244 (24.4/s), changes 166 (16.6/s), reads 247, distinct 165, spacing median 29 p90 82 max 320 ms (wanted 0..40/s)
    WAIT ok 12-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.775 dropped=23 fps=67.56756756756756]
    CHECK ok 13-number: venddropped = 23 (wanted 0..480)
    CHECK ok 14-plugin: plugin-container 29328: alive (state S, cpu ticks 1488 to 1499)

