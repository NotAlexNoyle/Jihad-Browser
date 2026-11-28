# Finger suite report — 2026-11-28T13:13:04

Shells: enyo, mojo. Scripts: 1. 210 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-two-shells-flush-off | **fail** | 8 ok, 0 failed | the session did not reach its end (rc 255) | cavekit-flash.md R10 |
| mojo | flash-two-shells-flush-off | **fail** | 0 ok, 0 failed | the daemon did not start: novacom: unexpected EOF from server | cavekit-flash.md R10 |

## The device at the end

```
bad or error response from other side: 'device not responding'
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### enyo / flash-two-shells-flush-off — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +13 s, 10 content frames at 
    WAIT ok 15-rect sel:embed
    CHECK ok 16-flash-rate: content 40,123-440,421: 3.0 s, flips 39 (13.0/s), changes 35 (11.7/s), reads 43, distinct 36, spacing median 46 p90 150 max 755 ms (wanted 5..100/s)
    WAIT ok 18-text down = [down 101 100]
    CHECK ok 19-plugins: plugin-containers: 18918:S (at most 1)
    CHECK ok 21-plugins: plugin-containers: 17552:S (at most 1)
    WAIT ok 24-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 31-rect sel:embed
    WAIT ok 32-changed m

### mojo / flash-two-shells-flush-off — fail

    pref for this run: jihad.memory.flushBehind = false
mojo daemon started by hand (pid 23255)
mojo daemon serving YAP at +8 s

novacomd socket was closed prematurely
novacom: unexpected EOF from server
    the daemon did not start: novacom: unexpected EOF from server

