# Finger suite report — 2026-11-28T00:57:03

Shells: enyo, mojo. Scripts: 1. 351 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-two-shells | **fail** | 15 ok, 4 failed | the other shell (mochi) up: mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen; frames: kept/enyo-flash-two-shells-15-flash-rate_.jpg, kept/enyo-flash-two-shells-cardview_-screen.jpg, kept/enyo-flash-two-shells-other_-screen.jpg, kept/enyo-flash-two-shells-33-flash-rate_.jpg, kept/enyo-flash-two-shells-35-wait-text_.jpg, kept/enyo-flash-two-shells-47-flash-rate_.jpg | cavekit-flash.md R10 |
| mojo | flash-two-shells | **fail** | 0 ok, 0 failed | the session did not reach its end (rc 255) | cavekit-flash.md R10 |

## The device at the end

```
unable to find device
```

## Every test's lines

### enyo / flash-two-shells — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +13 s, 4 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK FAIL 15-flash-rate: content 40,123-440,421: 3.0 s, flips 1 (0.3/s), changes 1 (0.3/s), reads 16, distinct 2 (wanted 5..100/s)
    WAIT ok 17-text down = [down 101 100]
    CHECK ok 18-plugins: plugin-containers: 3838:R (at most 1)
    CHECK ok 20-plugins: plugin-containers: 2387:S (at most 1)
    WAIT ok 23-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 30-rect sel:embed
    WAIT ok 31-changed m
    CHECK FAIL 33-flash-rate: content 40,119-440,417: 3.0 s, flips 1 (0.3/s), changes 1 (0.3/s), reads 16, distinct 2 (wanted 5..100/s)
    CHECK FAIL 35-wait-text: down never read down  within the bound
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 5816:S (at most 1)
    WAIT ok 39-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 45-rect sel:embed
    WAIT ok 46-changed m
    CHECK FAIL 47-flash-rate: content 40,123-440,421: 3.0 s, flips 17 (5.7/s), changes 8 (2.7/s), reads 24, distinct 2, spacing median 171 p90 306 max 370 ms (wanted 5..100/s)
    WAIT ok 49-text down = [down 201 150]
    CHECK ok 50-plugins: plugin-containers: 3838:S (at most 1)
    CHECK ok 52-plugins: plugin-containers: none (at most 1)

### mojo / flash-two-shells — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +3 s, load done at +12 s, 7 content frames at +
    the session did not reach its end (rc 255)

