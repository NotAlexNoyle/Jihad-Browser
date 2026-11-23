# Finger suite report — 2026-11-23T03:12:45

Shells: enyo. Scripts: 1. 77 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-h264-360-nolook | **pass** | 5 ok, 0 failed | CHECK ok 14-plugin: plugin-container 18311: alive (state S, cpu ticks 1468 to 1479) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-h264-360-nolook — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +2 s, load done at +9 s, 7 content frames at +9 s; th
    WAIT ok 10-rect m
    CHECK ok 11-flash-rate: content 40,123-440,421: 10.0 s, flips 244 (24.4/s), changes 178 (17.8/s), reads 246, distinct 176, spacing median 29 p90 83 max 290 ms (wanted 0..40/s)
    WAIT ok 12-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=33 fps=32.05128205128205]
    CHECK ok 13-number: venddropped = 33 (wanted 0..480)
    CHECK ok 14-plugin: plugin-container 18311: alive (state S, cpu ticks 1468 to 1479)

