# Finger suite report — 2026-11-22T12:50:35

Shells: enyo. Scripts: 1. 77 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-h264-360-loud | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 7116: alive (state S, cpu ticks 1437 to 1448) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-h264-360-loud — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +2 s, load done at +9 s, 8 content frames at +9 s; th
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 270 (27.0/s), changes 191 (19.1/s), reads 272, distinct 192, spacing median 26 p90 71 max 224 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=37 fps=62.76150627615063]
    CHECK ok 12-number: venddropped = 37 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 7116: alive (state S, cpu ticks 1437 to 1448)

