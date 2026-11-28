# Finger suite report — 2026-11-28T02:18:54

Shells: enyo, mojo. Scripts: 1. 681 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-two-shells | **fail** | 10 ok, 9 failed | the other shell (mochi) up: mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen; frames: kept/enyo-flash-two-shells-15-flash-rate_.jpg, kept/enyo-flash-two-shells-17-wait-text_.jpg, kept/enyo-flash-two-shells-cardview_-screen.jpg, kept/enyo-flash-two-shells-31-wait-changed_.jpg, kept/enyo-flash-two-shells-other_-screen.jpg, kept/enyo-flash-two-shells-33-flash-rate_.jpg, kept/enyo-flash-two-shells-35-wait-text_.jpg, kept/enyo-flash-two-shells-36-audio_.jpg, kept/enyo-flash-two-shells-39-wait-line_.jpg, kept/enyo-flash-two-shells-46-wait-changed_.jpg, kept/enyo-flash-two-shells-47-flash-rate_.jpg | cavekit-flash.md R10 |
| mojo | flash-two-shells | **fail** | 15 ok, 4 failed | the other shell (enyo) up: enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-; frames: kept/mojo-flash-two-shells-cardview_-screen.jpg, kept/mojo-flash-two-shells-other_-screen.jpg, kept/mojo-flash-two-shells-33-flash-rate_.jpg, kept/mojo-flash-two-shells-35-wait-text_.jpg, kept/mojo-flash-two-shells-46-wait-changed_.jpg, kept/mojo-flash-two-shells-47-flash-rate_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (188813/122160020) jihad (start) running, process 25912
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (188823/276874388) jihad-mochi (start) running, process 14802
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (188834/301023571) jihad-mojo (start) running, process 24214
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

### enyo / flash-two-shells — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +15 s, 6 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK FAIL 15-flash-rate: content 40,123-440,421: 3.0 s, flips 3 (1.0/s), changes 3 (1.0/s), reads 17, distinct 4, spacing median 2819 p90 2819 max 2819 ms (wanted 5..100/s)
    CHECK FAIL 17-wait-text: down never read down  within the bound
    CHECK ok 18-plugins: plugin-containers: 3926:S (at most 1)
    CHECK ok 20-plugins: plugin-containers: none (at most 1)
    WAIT ok 23-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 30-rect sel:embed
    CHECK FAIL 31-wait-changed: the region m did not change within the bound
    CHECK FAIL 33-flash-rate: content 40,119-440,417: 3.0 s, flips 0 (0.0/s), changes 0 (0.0/s), reads 15, distinct 1 (wanted 5..100/s)
    CHECK FAIL 35-wait-text: down never read down  within the bound
    CHECK FAIL 36-audio: the movie's audio: closed, wanted running
    CHECK ok 37-plugins: plugin-containers: none (at most 1)
    CHECK FAIL 39-wait-line: no line cpu boost release (every card within the bound
    WAIT ok 45-rect sel:embed
    CHECK FAIL 46-wait-changed: the region m did not change within the bound
    CHECK FAIL 47-flash-rate: content 40,123-440,421: 3.0 s, flips 0 (0.0/s), changes 0 (0.0/s), reads 15, distinct 1 (wanted 5..100/s)
    WAIT ok 49-text down = [down 201 150]
    CHECK ok 50-plugins: plugin-containers: 3926:S (at most 1)
    CHECK ok 52-plugins: plugin-containers: none (at most 1)

### mojo / flash-two-shells — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +4 s, load done at +12 s, 8 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,114-440,412: 3.0 s, flips 41 (13.7/s), changes 41 (13.7/s), reads 46, distinct 42, spacing median 39 p90 86 max 150 ms (wanted 5..100/s)
    WAIT ok 17-text down = [down 101 100]
    CHECK ok 18-plugins: plugin-containers: 17591:R (at most 1)
    CHECK ok 20-plugins: plugin-containers: 16116:S (at most 1)
    WAIT ok 23-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 30-rect sel:embed
    WAIT ok 31-changed m
    CHECK FAIL 33-flash-rate: content 40,123-440,421: 3.0 s, flips 0 (0.0/s), changes 0 (0.0/s), reads 15, distinct 1 (wanted 5..100/s)
    CHECK FAIL 35-wait-text: down never read down  within the bound
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 19457:S (at most 1)
    WAIT ok 39-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 45-rect sel:embed
    CHECK FAIL 46-wait-changed: the region m did not change within the bound
    CHECK FAIL 47-flash-rate: content 40,114-440,412: 3.0 s, flips 0 (0.0/s), changes 0 (0.0/s), reads 15, distinct 1 (wanted 5..100/s)
    WAIT ok 49-text down = [down 101 100]
    CHECK ok 50-plugins: plugin-containers: 22249:S (at most 1)
    CHECK ok 52-plugins: plugin-containers: 19457:S (at most 1)

