# Finger suite report — 2026-11-22T22:36:12

Shells: enyo. Scripts: 1. 73 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-h264-360-loud | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 24542: alive (state S, cpu ticks 1388 to 1399) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-h264-360-loud — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +2 s, load done at +9 s, 10 content frames at +9 s; t
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 210 (21.0/s), changes 156 (15.6/s), reads 216, distinct 156, spacing median 30 p90 90 max 250 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=19.983 after video t=19.853 dropped=37 fps=59.05511811023622]
    CHECK ok 12-number: venddropped = 37 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 24542: alive (state S, cpu ticks 1388 to 1399)

