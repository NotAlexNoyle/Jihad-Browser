# Finger suite report — 2026-11-28T01:43:55

Shells: enyo, mojo. Scripts: 1. 692 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-two-shells | **fail** | 8 ok, 11 failed | the other shell (mochi) up: mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen; frames: kept/enyo-flash-two-shells-15-flash-rate_.jpg, kept/enyo-flash-two-shells-17-wait-text_.jpg, kept/enyo-flash-two-shells-23-wait-line_.jpg, kept/enyo-flash-two-shells-cardview_-screen.jpg, kept/enyo-flash-two-shells-31-wait-changed_.jpg, kept/enyo-flash-two-shells-other_-screen.jpg, kept/enyo-flash-two-shells-33-flash-rate_.jpg, kept/enyo-flash-two-shells-35-wait-text_.jpg, kept/enyo-flash-two-shells-36-audio_.jpg, kept/enyo-flash-two-shells-39-wait-line_.jpg, kept/enyo-flash-two-shells-46-wait-changed_.jpg, kept/enyo-flash-two-shells-47-flash-rate_.jpg, kept/enyo-flash-two-shells-49-wait-text_.jpg | cavekit-flash.md R10 |
| mojo | flash-two-shells | **fail** | 16 ok, 3 failed | the other shell (enyo) up: enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-; frames: kept/mojo-flash-two-shells-cardview_-screen.jpg, kept/mojo-flash-two-shells-other_-screen.jpg, kept/mojo-flash-two-shells-33-flash-rate_.jpg, kept/mojo-flash-two-shells-35-wait-text_.jpg, kept/mojo-flash-two-shells-36-audio_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (186735/900675977) jihad (start) running, process 6750
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (186743/794124272) jihad-mochi (start) running, process 29657
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (186751/184701307) jihad-mojo (start) running, process 4871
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
DEVICE ok overall: 3% of /tmp used
```

## Every test's lines

### enyo / flash-two-shells — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +19 s, 3 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK FAIL 15-flash-rate: content 40,123-440,421: 3.0 s, flips 2 (0.7/s), changes 1 (0.3/s), reads 16, distinct 2, spacing median 47 p90 47 max 47 ms (wanted 5..100/s)
    CHECK FAIL 17-wait-text: down never read down  within the bound
    CHECK ok 18-plugins: plugin-containers: none (at most 1)
    CHECK ok 20-plugins: plugin-containers: none (at most 1)
    CHECK FAIL 23-wait-line: no line cpu boost release (every card within the bound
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
    CHECK FAIL 49-wait-text: down never read down  within the bound
    CHECK ok 50-plugins: plugin-containers: 25285:S (at most 1)
    CHECK ok 52-plugins: plugin-containers: none (at most 1)

### mojo / flash-two-shells — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +3 s, load done at +12 s, 10 content frames at 
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,114-440,412: 3.0 s, flips 39 (13.0/s), changes 36 (12.0/s), reads 44, distinct 37, spacing median 42 p90 200 max 327 ms (wanted 5..100/s)
    WAIT ok 17-text down = [down 101 100]
    CHECK ok 18-plugins: plugin-containers: 32577:S (at most 1)
    CHECK ok 20-plugins: plugin-containers: 31027:S (at most 1)
    WAIT ok 23-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 30-rect sel:embed
    WAIT ok 31-changed m
    CHECK FAIL 33-flash-rate: content 40,123-440,421: 3.0 s, flips 0 (0.0/s), changes 0 (0.0/s), reads 15, distinct 1 (wanted 5..100/s)
    CHECK FAIL 35-wait-text: down never read down  within the bound
    CHECK FAIL 36-audio: the movie's audio: closed, wanted running
    CHECK ok 37-plugins: plugin-containers: 1599:S (at most 1)
    WAIT ok 39-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 45-rect sel:embed
    WAIT ok 46-changed m
    CHECK ok 47-flash-rate: content 40,114-440,412: 3.0 s, flips 54 (18.0/s), changes 54 (18.0/s), reads 57, distinct 55, spacing median 43 p90 88 max 287 ms (wanted 5..100/s)
    WAIT ok 49-text down = [down 201 150]
    CHECK ok 50-plugins: plugin-containers: 32577:S (at most 1)
    CHECK ok 52-plugins: plugin-containers: 1599:S (at most 1)

