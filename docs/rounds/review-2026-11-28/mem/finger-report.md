# Finger suite report — 2026-11-28T14:27:58

Shells: enyo, mojo. Scripts: 1. 1125 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-two-shells | **fail** | 0 ok, 0 failed | the session did not reach its end (rc 255) | cavekit-flash.md R10 |
| mojo | flash-two-shells | **fail** | 6 ok, 7 failed | the session did not reach its end (rc 255) | cavekit-flash.md R10 |

## The device at the end

```
bad or error response from other side: 'device not responding'
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### enyo / flash-two-shells — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +16 s, 11 content frames at 
    the session did not reach its end (rc 255)

### mojo / flash-two-shells — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +7 s, load done at +67 s, 0 content frames at +
    CHECK FAIL 14-wait-rect: no element sel:embed with a size within the bound
    CHECK FAIL 15-flash-rate:  (wanted 5..100/s)
    CHECK FAIL 16-flash-tap: the movie reported nothing after the tap
    CHECK FAIL 17-wait-text: down never read down  within the bound
    CHECK ok 18-plugins: plugin-containers: none (at most 1)
    CHECK ok 20-plugins: plugin-containers: 5359:S (at most 1)
    CHECK FAIL 23-wait-line: no line cpu boost release (every card within the bound
    WAIT ok 30-rect sel:embed
    CHECK FAIL 31-wait-changed: the region m did not change within the bound
    CHECK FAIL 33-flash-rate: content 40,123-440,421: 3.0 s, flips 0 (0.0/s), changes 0 (0.0/s), reads 15, distinct 1 (wanted 5..100/s)
    WAIT ok 35-text down = [down 201 150]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 5359:S (at most 1)

