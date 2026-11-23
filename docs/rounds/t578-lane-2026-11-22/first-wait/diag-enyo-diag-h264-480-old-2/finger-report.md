# Finger suite report — 2026-11-22T13:07:38

Shells: enyo. Scripts: 1. 75 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-h264-480-old | **pass** | 5 ok, 0 failed | CHECK ok 14-plugin: plugin-container 19762: alive (state S, cpu ticks 1623 to 1635) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-h264-480-old — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-480.flv: connected at +4 s, load done at +10 s, 8 content frames at +10 s; 
    WAIT ok 10-rect m
    CHECK ok 11-flash-rate: content 40,123-440,421: 10.0 s, flips 173 (17.3/s), changes 136 (13.6/s), reads 176, distinct 137, spacing median 43 p90 128 max 239 ms (wanted 0..40/s)
    WAIT ok 12-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.487 dropped=56 fps=47.92332268370607]
    CHECK ok 13-number: venddropped = 56 (wanted 0..480)
    CHECK ok 14-plugin: plugin-container 19762: alive (state S, cpu ticks 1623 to 1635)

