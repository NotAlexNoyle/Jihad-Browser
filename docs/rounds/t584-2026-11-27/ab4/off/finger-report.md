# Finger suite report — 2026-11-28T01:36:13

Shells: enyo, mojo. Scripts: 1. 400 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-two-shells | **fail** | 0 ok, 0 failed | the session did not reach its end (rc 255) | cavekit-flash.md R10 |
| mojo | flash-two-shells | **fail** | 6 ok, 6 failed | the session did not reach its end (rc 255) | cavekit-flash.md R10 |

## The device at the end

```
unable to find device
```

## Every test's lines

### enyo / flash-two-shells — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +3 s, load done at +14 s, 5 content frames at +
    the session did not reach its end (rc 255)

### mojo / flash-two-shells — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +3 s, load done at +13 s, 4 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK FAIL 15-flash-rate: content 40,114-440,412: 3.0 s, flips 1 (0.3/s), changes 1 (0.3/s), reads 16, distinct 2 (wanted 5..100/s)
    CHECK FAIL 17-wait-text: down never read down  within the bound
    CHECK ok 18-plugins: plugin-containers: none (at most 1)
    CHECK ok 20-plugins: plugin-containers: none (at most 1)
    CHECK FAIL 23-wait-line: no line cpu boost release (every card within the bound
    WAIT ok 30-rect sel:embed
    CHECK FAIL 31-wait-changed: the region m did not change within the bound
    CHECK FAIL 33-flash-rate: content 40,123-440,421: 3.0 s, flips 0 (0.0/s), changes 0 (0.0/s), reads 15, distinct 1 (wanted 5..100/s)
    CHECK FAIL 35-wait-text: down never read down  within the bound
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 8667:R (at most 1)

