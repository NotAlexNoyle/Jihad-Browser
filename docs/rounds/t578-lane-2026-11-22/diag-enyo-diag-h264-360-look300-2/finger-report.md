# Finger suite report — 2026-11-23T03:11:21

Shells: enyo. Scripts: 1. 80 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-h264-360-look300 | **pass** | 5 ok, 0 failed | CHECK ok 14-plugin: plugin-container 14797: alive (state S, cpu ticks 1356 to 1367) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-h264-360-look300 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +2 s, load done at +9 s, 8 content frames at +9 s; th
    WAIT ok 10-rect m
    CHECK ok 11-flash-rate: content 40,123-440,421: 10.0 s, flips 158 (15.8/s), changes 122 (12.2/s), reads 166, distinct 122, spacing median 40 p90 115 max 1611 ms (wanted 0..40/s)
    WAIT ok 12-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=56 fps=53.9568345323741]
    CHECK ok 13-number: venddropped = 56 (wanted 0..480)
    CHECK ok 14-plugin: plugin-container 14797: alive (state S, cpu ticks 1356 to 1367)

