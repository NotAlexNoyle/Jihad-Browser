# Finger suite report — 2026-11-22T12:31:43

Shells: enyo. Scripts: 1. 76 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-h264-360-loud | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 26114: alive (state S, cpu ticks 1403 to 1413) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-h264-360-loud — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +2 s, load done at +9 s, 9 content frames at +9 s; th
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 189 (18.9/s), changes 148 (14.8/s), reads 192, distinct 149, spacing median 41 p90 122 max 244 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.304 dropped=44 fps=74.25742574257426]
    CHECK ok 12-number: venddropped = 44 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 26114: alive (state S, cpu ticks 1403 to 1413)

