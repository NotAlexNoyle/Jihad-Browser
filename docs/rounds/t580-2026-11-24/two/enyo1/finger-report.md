# Finger suite report — 2026-11-24T08:26:12

Shells: enyo. Scripts: 1. 173 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-two-cards | **fail** | 20 ok, 1 failed | CHECK FAIL 43-flash-rate: content 40,123-440,421: 2.0 s, flips 9 (4.5/s), changes 8 (4.0/s), reads 14, distinct 9, spacing median 195 p90 324 max 324 ms (wanted 5..100/s); frames: kept/enyo-flash-two-cards-second_.jpg, kept/enyo-flash-two-cards-cardview_-screen.jpg, kept/enyo-flash-two-cards-first_.jpg, kept/enyo-flash-two-cards-43-flash-rate_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (18865/253264941) jihad (start) running, process 14509
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (18870/605175903) jihad-mochi (start) running, process 8558
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (18876/731735458) jihad-mojo (start) running, process 9478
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s, 6 content frames at +8
    WAIT ok 13-rect sel:embed
    CHECK ok 14-flash-rate: content 40,123-440,421: 3.0 s, flips 59 (19.7/s), changes 59 (19.7/s), reads 60, distinct 60, spacing median 46 p90 82 max 191 ms (wanted 5..100/s)
    WAIT ok 15-card-second: load done
    WAIT ok 16-rect sel:embed
    CHECK ok 17-plugins: plugin-containers: 11125:S (at most 1)
    CHECK ok 18-flash-rate: content 40,123-440,421: 3.0 s, flips 40 (13.3/s), changes 39 (13.0/s), reads 42, distinct 40, spacing median 58 p90 117 max 203 ms (wanted 5..100/s)
    WAIT ok 20-text down = [down 101 100]
    WAIT ok 23-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 28-rect sel:embed
    WAIT ok 29-changed m
    CHECK ok 30-flash-rate: content 40,123-440,421: 3.0 s, flips 48 (16.0/s), changes 47 (15.7/s), reads 49, distinct 48, spacing median 54 p90 95 max 137 ms (wanted 5..100/s)
    WAIT ok 32-text down = [down 101 100]
    CHECK ok 33-audio: the movie's audio: open running audible
    CHECK ok 34-plugins: plugin-containers: 11125:R (at most 1)
    WAIT ok 37-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 41-rect sel:embed
    WAIT ok 42-changed m
    CHECK FAIL 43-flash-rate: content 40,123-440,421: 2.0 s, flips 9 (4.5/s), changes 8 (4.0/s), reads 14, distinct 9, spacing median 195 p90 324 max 324 ms (wanted 5..100/s)
    WAIT ok 45-text down = [down 201 150]
    CHECK ok 46-plugins: plugin-containers: 11125:S (at most 1)
    CHECK ok 47-plugin: plugin-container 11125: alive (state S, cpu ticks 2949 to 3077)

