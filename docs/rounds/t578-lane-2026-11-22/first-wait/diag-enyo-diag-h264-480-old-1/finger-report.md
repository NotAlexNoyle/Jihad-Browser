# Finger suite report — 2026-11-22T12:58:28

Shells: enyo. Scripts: 1. 79 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-h264-480-old | **pass** | 5 ok, 0 failed | CHECK ok 14-plugin: plugin-container 27593: alive (state S, cpu ticks 1527 to 1539) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-h264-480-old — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-480.flv: connected at +4 s, load done at +10 s, 7 content frames at +10 s; 
    WAIT ok 10-rect m
    CHECK ok 11-flash-rate: content 40,123-440,421: 10.0 s, flips 195 (19.5/s), changes 159 (15.9/s), reads 199, distinct 160, spacing median 34 p90 107 max 275 ms (wanted 0..40/s)
    WAIT ok 12-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=69 fps=19.37984496124031]
    CHECK ok 13-number: venddropped = 69 (wanted 0..480)
    CHECK ok 14-plugin: plugin-container 27593: alive (state S, cpu ticks 1527 to 1539)

