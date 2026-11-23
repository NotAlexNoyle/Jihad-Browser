# Finger suite report — 2026-11-23T03:02:13

Shells: enyo. Scripts: 1. 80 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-h264-360-loud | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 22096: alive (state S, cpu ticks 1518 to 1528) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-h264-360-loud — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +1 s, load done at +8 s, 9 content frames at +8 s; th
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 246 (24.6/s), changes 175 (17.5/s), reads 247, distinct 175, spacing median 27 p90 86 max 188 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=31 fps=36.407766990291265]
    CHECK ok 12-number: venddropped = 31 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 22096: alive (state S, cpu ticks 1518 to 1528)

