# Finger suite report — 2026-11-22T13:01:10

Shells: enyo. Scripts: 1. 77 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-h264-360-old | **pass** | 5 ok, 0 failed | CHECK ok 14-plugin: plugin-container 2132: alive (state S, cpu ticks 1319 to 1330) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-h264-360-old — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +1 s, load done at +7 s, 8 content frames at +7 s; th
    WAIT ok 10-rect m
    CHECK ok 11-flash-rate: content 40,123-440,421: 10.0 s, flips 198 (19.8/s), changes 154 (15.4/s), reads 200, distinct 155, spacing median 44 p90 102 max 233 ms (wanted 0..40/s)
    WAIT ok 12-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.67 dropped=59 fps=64.37768240343348]
    CHECK ok 13-number: venddropped = 59 (wanted 0..480)
    CHECK ok 14-plugin: plugin-container 2132: alive (state S, cpu ticks 1319 to 1330)

