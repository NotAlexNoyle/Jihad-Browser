# Finger suite report — 2026-11-22T22:41:25

Shells: enyo. Scripts: 1. 79 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-h264-360-quiet | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 6045: alive (state S, cpu ticks 1599 to 1610) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-h264-360-quiet — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +2 s, load done at +8 s, 7 content frames at 
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 431 (43.1/s), changes 230 (23.0/s), reads 432, distinct 231, spacing median 21 p90 33 max 100 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=1 fps=53.9568345323741]
    CHECK ok 12-number: venddropped = 1 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 6045: alive (state S, cpu ticks 1599 to 1610)

