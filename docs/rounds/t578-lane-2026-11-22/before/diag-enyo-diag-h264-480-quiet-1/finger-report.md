# Finger suite report — 2026-11-22T12:38:16

Shells: enyo. Scripts: 1. 75 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-h264-480-quiet | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 11661: alive (state S, cpu ticks 1768 to 1778) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-h264-480-quiet — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-h264-480.flv: connected at +2 s, load done at +8 s, 8 content frames at 
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 347 (34.7/s), changes 216 (21.6/s), reads 349, distinct 217, spacing median 25 p90 44 max 220 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=4 fps=25.16778523489933]
    CHECK ok 12-number: venddropped = 4 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 11661: alive (state S, cpu ticks 1768 to 1778)

