# Finger suite report — 2026-11-22T12:46:03

Shells: enyo. Scripts: 1. 74 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-h264-480-quiet | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 32127: alive (state S, cpu ticks 1696 to 1706) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-h264-480-quiet — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-h264-480.flv: connected at +2 s, load done at +9 s, 7 content frames at 
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 359 (35.9/s), changes 229 (22.9/s), reads 360, distinct 230, spacing median 25 p90 41 max 120 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=10 fps=37.03703703703704]
    CHECK ok 12-number: venddropped = 10 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 32127: alive (state S, cpu ticks 1696 to 1706)

