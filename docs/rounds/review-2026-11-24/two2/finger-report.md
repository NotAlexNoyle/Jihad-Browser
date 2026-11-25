# Finger suite report — 2026-11-24T23:22:53

Shells: enyo. Scripts: 1. 148 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 50-plugin: plugin-container 8991: alive (state S, cpu ticks 2114 to 2235); frames: kept/enyo-flash-two-cards-second_.jpg, kept/enyo-flash-two-cards-cardview_-screen.jpg, kept/enyo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (43296/703919765) jihad (start) running, process 12422
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (43301/666926874) jihad-mochi (start) running, process 14195
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (43307/247961243) jihad-mojo (start) running, process 5652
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

### enyo / flash-two-cards — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s, 8 content frames at +8
    WAIT ok 16-rect sel:embed
    CHECK ok 17-flash-rate: content 40,123-440,421: 3.0 s, flips 61 (20.3/s), changes 61 (20.3/s), reads 63, distinct 62, spacing median 39 p90 91 max 297 ms (wanted 5..100/s)
    WAIT ok 18-card-second: load done
    WAIT ok 19-rect sel:embed
    CHECK ok 20-plugins: plugin-containers: 8991:S (at most 1)
    CHECK ok 21-flash-rate: content 40,123-440,421: 3.0 s, flips 32 (10.7/s), changes 28 (9.3/s), reads 35, distinct 29, spacing median 93 p90 167 max 208 ms (wanted 2..100/s)
    WAIT ok 23-text down = [down 101 100]
    WAIT ok 26-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 31-rect sel:embed
    WAIT ok 32-changed m
    CHECK ok 33-flash-rate: content 40,123-440,421: 3.0 s, flips 49 (16.3/s), changes 49 (16.3/s), reads 50, distinct 50, spacing median 55 p90 85 max 166 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 8991:S (at most 1)
    WAIT ok 40-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 44-rect sel:embed
    WAIT ok 45-changed m
    CHECK ok 46-flash-rate: content 40,123-440,421: 3.0 s, flips 16 (5.3/s), changes 14 (4.7/s), reads 21, distinct 15, spacing median 185 p90 233 max 279 ms (wanted 2..100/s)
    WAIT ok 48-text down = [down 201 150]
    CHECK ok 49-plugins: plugin-containers: 8991:S (at most 1)
    CHECK ok 50-plugin: plugin-container 8991: alive (state S, cpu ticks 2114 to 2235)

