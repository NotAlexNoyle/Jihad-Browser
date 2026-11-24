# Finger suite report — 2026-11-24T08:31:45

Shells: enyo. Scripts: 1. 152 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-two-cards | **fail** | 22 ok, 1 failed | CHECK FAIL 18-flash-rate: content 40,123-440,421: 3.0 s, flips 41 (13.7/s), changes 14 (4.7/s), reads 48, distinct 13, spacing median 35 p90 83 max 165 ms (wanted 5..100/s); frames: kept/enyo-flash-two-cards-18-flash-rate_.jpg, kept/enyo-flash-two-cards-second_.jpg, kept/enyo-flash-two-cards-cardview_-screen.jpg, kept/enyo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (19178/966381176) jihad (start) running, process 24776
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (19184/805604583) jihad-mochi (start) running, process 19176
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (19189/348270952) jihad-mojo (start) running, process 20084
DEVICE ok daemons-mojo: one daemon
DEVICE ok hand-daemon-mojo: none
DEVICE ok hooks-mojo: none
DEVICE ok adapter-gates-mojo: none
DEVICE ok proxy-mojo: network.proxy.type unset
DEVICE ok history-mojo: browser.sessionhistory.max_entries the default
DEVICE ok cards-mojo: none
DEVICE ok audio-lib-mojo: the device's own
DEVICE ok look-mojo: {"returnValue":true,"theme":null}
DEVICE ok gate-files: none in /tmp
DEVICE ok device-scripts: none left in /tmp
DEVICE ok test-pads-enyo: none
DEVICE ok dialog-pipes-enyo: none
DEVICE ok test-pads-mochi: none
DEVICE ok dialog-pipes-mochi: none
DEVICE ok test-pads-mojo: none
DEVICE ok dialog-pipes-mojo: none
DEVICE ok tmp-dumps: none
DEVICE ok volume-subscribers: none without its daemon
DEVICE ok media-scratch: none
DEVICE ok overall: 2% of /tmp used
```

## Every test's lines

### enyo / flash-two-cards — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s, 12 content frames at +
    WAIT ok 13-rect sel:embed
    CHECK ok 14-flash-rate: content 40,123-440,421: 3.0 s, flips 70 (23.3/s), changes 70 (23.3/s), reads 71, distinct 70, spacing median 39 p90 66 max 163 ms (wanted 5..100/s)
    WAIT ok 15-card-second: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-plugins: plugin-containers: 21398:S (at most 1)
    CHECK FAIL 18-flash-rate: content 40,123-440,421: 3.0 s, flips 41 (13.7/s), changes 14 (4.7/s), reads 48, distinct 13, spacing median 35 p90 83 max 165 ms (wanted 5..100/s)
    WAIT ok 20-text down = [down 101 100]
    WAIT ok 23-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 28-rect sel:embed
    WAIT ok 29-changed m
    CHECK ok 30-flash-rate: content 40,123-440,421: 3.0 s, flips 46 (15.3/s), changes 44 (14.7/s), reads 47, distinct 45, spacing median 52 p90 99 max 140 ms (wanted 5..100/s)
    WAIT ok 32-text down = [down 101 100]
    CHECK ok 33-audio: the movie's audio: open running audible
    CHECK ok 34-plugins: plugin-containers: 21398:S (at most 1)
    WAIT ok 37-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 41-rect sel:embed
    WAIT ok 42-changed m
    CHECK ok 44-flash-rate: content 40,123-440,421: 3.0 s, flips 14 (4.7/s), changes 13 (4.3/s), reads 23, distinct 14, spacing median 216 p90 250 max 377 ms (wanted 1..100/s)
    CHECK ok 45-flash-rate: content 40,123-440,421: 3.0 s, flips 14 (4.7/s), changes 14 (4.7/s), reads 20, distinct 15, spacing median 194 p90 264 max 329 ms (wanted 1..100/s)
    CHECK ok 46-flash-rate: content 40,123-440,421: 3.0 s, flips 14 (4.7/s), changes 14 (4.7/s), reads 21, distinct 15, spacing median 182 p90 311 max 375 ms (wanted 1..100/s)
    WAIT ok 48-text down = [down 201 150]
    CHECK ok 49-plugins: plugin-containers: 21398:S (at most 1)
    CHECK ok 50-plugin: plugin-container 21398: alive (state S, cpu ticks 2300 to 2427)

