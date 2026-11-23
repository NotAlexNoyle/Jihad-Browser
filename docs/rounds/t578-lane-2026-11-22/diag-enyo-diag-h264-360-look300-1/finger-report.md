# Finger suite report — 2026-11-23T03:03:35

Shells: enyo. Scripts: 1. 77 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-h264-360-look300 | **pass** | 5 ok, 0 failed | CHECK ok 14-plugin: plugin-container 25779: alive (state S, cpu ticks 1344 to 1355) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-h264-360-look300 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +2 s, load done at +8 s, 10 content frames at +8 s; t
    WAIT ok 10-rect m
    CHECK ok 11-flash-rate: content 40,123-440,421: 10.0 s, flips 224 (22.4/s), changes 162 (16.2/s), reads 226, distinct 162, spacing median 30 p90 89 max 211 ms (wanted 0..40/s)
    WAIT ok 12-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=49 fps=20.689655172413794]
    CHECK ok 13-number: venddropped = 49 (wanted 0..480)
    CHECK ok 14-plugin: plugin-container 25779: alive (state S, cpu ticks 1344 to 1355)

