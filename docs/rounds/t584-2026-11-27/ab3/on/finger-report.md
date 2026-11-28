# Finger suite report — 2026-11-28T01:09:02

Shells: enyo, mojo. Scripts: 1. 378 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-two-shells | **fail** | 7 ok, 2 failed | the session did not reach its end (rc 255) | cavekit-flash.md R10 |
| mojo | flash-two-shells | **fail** | 1 ok, 0 failed | the session did not reach its end (rc 255) | cavekit-flash.md R10 |

## The device at the end

```
unable to find device
```

## Every test's lines

### enyo / flash-two-shells — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +3 s, load done at +29 s, 4 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,123-440,421: 3.0 s, flips 47 (15.7/s), changes 47 (15.7/s), reads 52, distinct 48, spacing median 41 p90 105 max 428 ms (wanted 5..100/s)
    WAIT ok 17-text down = [down 101 100]
    CHECK ok 18-plugins: plugin-containers: 29390:S (at most 1)
    CHECK ok 20-plugins: plugin-containers: none (at most 1)
    WAIT ok 23-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 30-rect sel:embed
    CHECK FAIL 31-wait-changed: the region m did not change within the bound
    CHECK FAIL 33-flash-rate: content 40,119-440,417: 3.0 s, flips 0 (0.0/s), changes 0 (0.0/s), reads 15, distinct 1 (wanted 5..100/s)

### mojo / flash-two-shells — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +19 s, 5 content frames at +
    WAIT ok 14-rect sel:embed

