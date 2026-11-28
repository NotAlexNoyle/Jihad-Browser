# Finger suite report — 2026-11-28T11:13:41

Shells: enyo, mojo. Scripts: 1. 519 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-two-shells | **fail** | 15 ok, 5 failed | the other shell (mochi) up: mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen; frames: kept/enyo-flash-two-shells-cardview_-screen.jpg, kept/enyo-flash-two-shells-31-wait-changed_.jpg, kept/enyo-flash-two-shells-other_-screen.jpg, kept/enyo-flash-two-shells-33-flash-rate_.jpg, kept/enyo-flash-two-shells-36-audio_.jpg, kept/enyo-flash-two-shells-47-flash-rate_.jpg, kept/enyo-flash-two-shells-51-shell_.jpg | cavekit-flash.md R10 |
| mojo | flash-two-shells | **fail** | 15 ok, 4 failed | the other shell (enyo) up: enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-; frames: kept/mojo-flash-two-shells-cardview_-screen.jpg, kept/mojo-flash-two-shells-other_-screen.jpg, kept/mojo-flash-two-shells-33-flash-rate_.jpg, kept/mojo-flash-two-shells-35-wait-text_.jpg, kept/mojo-flash-two-shells-36-audio_.jpg, kept/mojo-flash-two-shells-39-wait-line_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (13143/796611531) jihad (start) running, process 4262
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (13157/192424417) jihad-mochi (start) running, process 24712
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (13171/144228265) jihad-mojo (start) running, process 2045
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
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### enyo / flash-two-shells — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +11 s, 9 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,123-440,421: 3.0 s, flips 60 (20.0/s), changes 60 (20.0/s), reads 62, distinct 61, spacing median 41 p90 80 max 281 ms (wanted 5..100/s)
    WAIT ok 17-text down = [down 101 100]
    CHECK ok 18-plugins: plugin-containers: 15793:S (at most 1)
    CHECK ok 20-plugins: plugin-containers: 14119:S (at most 1)
    WAIT ok 23-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 30-rect sel:embed
    CHECK FAIL 31-wait-changed: the region m did not change within the bound
    CHECK FAIL 33-flash-rate: content 40,119-440,417: 3.0 s, flips 17 (5.7/s), changes 0 (0.0/s), reads 20, distinct 1, spacing median 182 p90 235 max 239 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK FAIL 36-audio: the movie's audio: closed, wanted running
    CHECK ok 37-plugins: plugin-containers: 14119:S (at most 1)
    WAIT ok 39-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 45-rect sel:embed
    WAIT ok 46-changed m
    CHECK FAIL 47-flash-rate: content 40,123-440,421: 3.0 s, flips 16 (5.3/s), changes 7 (2.3/s), reads 22, distinct 2, spacing median 188 p90 233 max 275 ms (wanted 5..100/s)
    WAIT ok 49-text down = [down 201 150]
    CHECK ok 50-plugins: plugin-containers: 15793:S (at most 1)
    CHECK FAIL 51-shell: no daemon of the other shell to speak to
    CHECK ok 52-plugins: plugin-containers: none (at most 1)

### mojo / flash-two-shells — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +11 s, 5 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,114-440,412: 3.0 s, flips 56 (18.7/s), changes 56 (18.7/s), reads 59, distinct 57, spacing median 40 p90 105 max 218 ms (wanted 5..100/s)
    WAIT ok 17-text down = [down 101 100]
    CHECK ok 18-plugins: plugin-containers: 28272:S (at most 1)
    CHECK ok 20-plugins: plugin-containers: 26435:S (at most 1)
    WAIT ok 23-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 30-rect sel:embed
    WAIT ok 31-changed m
    CHECK FAIL 33-flash-rate: content 40,123-440,421: 3.0 s, flips 7 (2.3/s), changes 7 (2.3/s), reads 20, distinct 7, spacing median 226 p90 420 max 420 ms (wanted 5..100/s)
    CHECK FAIL 35-wait-text: down never read down  within the bound
    CHECK FAIL 36-audio: the movie's audio: closed, wanted running
    CHECK ok 37-plugins: plugin-containers: none (at most 1)
    CHECK FAIL 39-wait-line: no line cpu boost release (every card within the bound
    WAIT ok 45-rect sel:embed
    WAIT ok 46-changed m
    CHECK ok 47-flash-rate: content 40,114-440,412: 3.0 s, flips 65 (21.7/s), changes 64 (21.3/s), reads 66, distinct 65, spacing median 39 p90 75 max 179 ms (wanted 5..100/s)
    WAIT ok 49-text down = [down 201 150]
    CHECK ok 50-plugins: plugin-containers: 28272:S (at most 1)
    CHECK ok 52-plugins: plugin-containers: none (at most 1)

