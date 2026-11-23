# Finger suite report — 2026-11-22T12:35:41

Shells: enyo. Scripts: 1. 77 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | diag-spark-360-quiet | **pass** | 5 ok, 0 failed | CHECK ok 13-plugin: plugin-container 4210: alive (state S, cpu ticks 687 to 697) | cavekit-flash.md R8 |

## The device at the end

```
(not checked)
```

## Every test's lines

### enyo / diag-spark-360-quiet — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&quiet=1&vars=video=http://192.168.1.245:8097/video/gen-spark-360.flv: connected at +2 s, load done at +8 s, 9 content frames at
    WAIT ok 9-rect m
    CHECK ok 10-flash-rate: content 40,123-440,421: 10.0 s, flips 235 (23.5/s), changes 235 (23.5/s), reads 236, distinct 236, spacing median 39 p90 56 max 133 ms (wanted 0..40/s)
    WAIT ok 11-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.487 dropped=7 fps=23.510971786833856]
    CHECK ok 12-number: venddropped = 7 (wanted 0..480)
    CHECK ok 13-plugin: plugin-container 4210: alive (state S, cpu ticks 687 to 697)

