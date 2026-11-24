# Finger suite report — 2026-11-24T08:45:32

Shells: enyo, mochi, mojo. Scripts: 1. 582 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-two-shells | **fail** | 10 ok, 3 failed | the other shell (mochi) up: mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen; frames: kept/enyo-flash-two-shells-cardview_-screen.jpg, kept/enyo-flash-two-shells-28-wait-changed_.jpg, kept/enyo-flash-two-shells-other_-screen.jpg, kept/enyo-flash-two-shells-30-flash-rate_.jpg, kept/enyo-flash-two-shells-32-wait-text_.jpg | cavekit-flash.md R10 |
| mochi | flash-two-shells | **fail** | 10 ok, 3 failed | the other shell (mojo) up: mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-; frames: kept/mochi-flash-two-shells-cardview_-screen.jpg, kept/mochi-flash-two-shells-28-wait-changed_.jpg, kept/mochi-flash-two-shells-other_-screen.jpg, kept/mochi-flash-two-shells-30-flash-rate_.jpg, kept/mochi-flash-two-shells-32-wait-text_.jpg | cavekit-flash.md R10 |
| mojo | flash-two-shells | **fail** | 10 ok, 3 failed | the other shell (enyo) up: enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-; frames: kept/mojo-flash-two-shells-cardview_-screen.jpg, kept/mojo-flash-two-shells-28-wait-changed_.jpg, kept/mojo-flash-two-shells-other_-screen.jpg, kept/mojo-flash-two-shells-30-flash-rate_.jpg, kept/mojo-flash-two-shells-32-wait-text_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (20426/888049083) jihad (start) running, process 7715
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (20437/291660488) jihad-mochi (start) running, process 29474
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (20444/648215152) jihad-mojo (start) running, process 5889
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 5 content frames at +9
    WAIT ok 13-rect sel:embed
    CHECK ok 14-flash-rate: content 40,123-440,421: 3.0 s, flips 37 (12.3/s), changes 36 (12.0/s), reads 40, distinct 37, spacing median 70 p90 172 max 285 ms (wanted 5..100/s)
    WAIT ok 16-text down = [down 101 100]
    CHECK ok 17-plugins: plugin-containers: 15880:S (at most 1)
    CHECK ok 19-plugins: plugin-containers: 14610:R (at most 1)
    WAIT ok 22-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 27-rect sel:embed
    CHECK FAIL 28-wait-changed: the region m did not change within the bound
    CHECK FAIL 30-flash-rate: content 40,119-440,417: 3.0 s, flips 0 (0.0/s), changes 0 (0.0/s), reads 15, distinct 1 (wanted 5..100/s)
    CHECK FAIL 32-wait-text: down never read down  within the bound
    CHECK ok 33-audio: the movie's audio: open running audible
    CHECK ok 34-plugins: plugin-containers: 14610:S (at most 1)
    CHECK ok 36-plugins: plugin-containers: 15880:S (at most 1)

### mochi / flash-two-shells — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 7 content frames at +
    WAIT ok 13-rect sel:embed
    CHECK ok 14-flash-rate: content 40,119-440,417: 3.0 s, flips 55 (18.3/s), changes 55 (18.3/s), reads 58, distinct 56, spacing median 39 p90 134 max 265 ms (wanted 5..100/s)
    WAIT ok 16-text down = [down 101 100]
    CHECK ok 17-plugins: plugin-containers: 24680:S (at most 1)
    CHECK ok 19-plugins: plugin-containers: 23372:S (at most 1)
    WAIT ok 22-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 27-rect sel:embed
    CHECK FAIL 28-wait-changed: the region m did not change within the bound
    CHECK FAIL 30-flash-rate: content 40,114-440,412: 3.0 s, flips 0 (0.0/s), changes 0 (0.0/s), reads 15, distinct 1 (wanted 5..100/s)
    CHECK FAIL 32-wait-text: down never read down  within the bound
    CHECK ok 33-audio: the movie's audio: open running audible
    CHECK ok 34-plugins: plugin-containers: 23372:S (at most 1)
    CHECK ok 36-plugins: plugin-containers: 24680:S (at most 1)

### mojo / flash-two-shells — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 6 content frames at +9
    WAIT ok 13-rect sel:embed
    CHECK ok 14-flash-rate: content 40,114-440,412: 3.0 s, flips 62 (20.7/s), changes 62 (20.7/s), reads 63, distinct 63, spacing median 39 p90 66 max 128 ms (wanted 5..100/s)
    WAIT ok 16-text down = [down 101 100]
    CHECK ok 17-plugins: plugin-containers: 1536:S (at most 1)
    CHECK ok 19-plugins: plugin-containers: 32743:S (at most 1)
    WAIT ok 22-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 27-rect sel:embed
    CHECK FAIL 28-wait-changed: the region m did not change within the bound
    CHECK FAIL 30-flash-rate: content 40,123-440,421: 3.0 s, flips 0 (0.0/s), changes 0 (0.0/s), reads 15, distinct 1 (wanted 5..100/s)
    CHECK FAIL 32-wait-text: down never read down  within the bound
    CHECK ok 33-audio: the movie's audio: open running audible
    CHECK ok 34-plugins: plugin-containers: 32743:S (at most 1)
    CHECK ok 36-plugins: plugin-containers: 1536:R (at most 1)

