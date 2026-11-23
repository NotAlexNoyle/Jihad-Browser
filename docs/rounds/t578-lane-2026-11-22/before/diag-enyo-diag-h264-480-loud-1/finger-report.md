# Finger suite report — 2026-11-22T12:37:00

Shells: enyo. Scripts: 1. 74 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-h264-480-loud | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 7981: alive (state S, cpu ticks 1480 to 1492) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-h264-480-loud — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-480.flv: connected at +2 s, load done at +8 s, 9 content frames at +8 s; th
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 163 (16.3/s), changes 136 (13.6/s), reads 167, distinct 137, spacing median 48 p90 137 max 299 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.304 dropped=72 fps=41.43646408839779]
    CHECK ok 12-number: venddropped = 72 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 7981: alive (state S, cpu ticks 1480 to 1492)

