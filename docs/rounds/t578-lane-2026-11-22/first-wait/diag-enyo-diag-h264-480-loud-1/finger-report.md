# Finger suite report — 2026-11-22T12:57:03

Shells: enyo. Scripts: 1. 82 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-h264-480-loud | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 23975: alive (state S, cpu ticks 1591 to 1602) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-h264-480-loud — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-480.flv: connected at +2 s, load done at +8 s, 8 content frames at +8 s; th
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 219 (21.9/s), changes 176 (17.6/s), reads 221, distinct 174, spacing median 32 p90 103 max 221 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=19.983 after video t=19.775 dropped=54 fps=45.45454545454545]
    CHECK ok 12-number: venddropped = 54 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 23975: alive (state S, cpu ticks 1591 to 1602)

