# Finger suite report — 2026-11-28T09:11:06

Shells: enyo, mojo. Scripts: 1. 446 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-two-shells | **pass** | 19 ok, 0 failed | the other shell (mochi) up: mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen; frames: kept/enyo-flash-two-shells-cardview_-screen.jpg, kept/enyo-flash-two-shells-other_-screen.jpg | cavekit-flash.md R10 |
| mojo | flash-two-shells | **pass** | 19 ok, 0 failed | the other shell (enyo) up: enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-; frames: kept/mojo-flash-two-shells-cardview_-screen.jpg, kept/mojo-flash-two-shells-other_-screen.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (05715/208909859) jihad (start) running, process 11970
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (05730/955742744) jihad-mochi (start) running, process 1000
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (05744/972248371) jihad-mojo (start) running, process 9764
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
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### enyo / flash-two-shells — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +12 s, 11 content frames at 
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,123-440,421: 3.0 s, flips 60 (20.0/s), changes 59 (19.7/s), reads 62, distinct 59, spacing median 39 p90 89 max 221 ms (wanted 5..100/s)
    WAIT ok 17-text down = [down 101 100]
    CHECK ok 18-plugins: plugin-containers: 26305:S (at most 1)
    CHECK ok 20-plugins: plugin-containers: 24592:S (at most 1)
    WAIT ok 23-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 30-rect sel:embed
    WAIT ok 31-changed m
    CHECK ok 33-flash-rate: content 40,119-440,417: 3.0 s, flips 55 (18.3/s), changes 55 (18.3/s), reads 59, distinct 56, spacing median 36 p90 82 max 500 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 24592:S (at most 1)
    WAIT ok 39-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 45-rect sel:embed
    WAIT ok 46-changed m
    CHECK ok 47-flash-rate: content 40,123-440,421: 3.0 s, flips 59 (19.7/s), changes 59 (19.7/s), reads 62, distinct 60, spacing median 38 p90 61 max 320 ms (wanted 5..100/s)
    WAIT ok 49-text down = [down 201 150]
    CHECK ok 50-plugins: plugin-containers: 26305:R (at most 1)
    CHECK ok 52-plugins: plugin-containers: 24592:S (at most 1)

### mojo / flash-two-shells — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +13 s, 8 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,114-440,412: 3.0 s, flips 63 (21.0/s), changes 63 (21.0/s), reads 65, distinct 64, spacing median 39 p90 87 max 206 ms (wanted 5..100/s)
    WAIT ok 17-text down = [down 101 100]
    CHECK ok 18-plugins: plugin-containers: 4658:S (at most 1)
    CHECK ok 20-plugins: plugin-containers: 2847:S (at most 1)
    WAIT ok 23-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 30-rect sel:embed
    WAIT ok 31-changed m
    CHECK ok 33-flash-rate: content 40,123-440,421: 3.0 s, flips 63 (21.0/s), changes 63 (21.0/s), reads 65, distinct 64, spacing median 41 p90 63 max 249 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 2847:S (at most 1)
    WAIT ok 39-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 45-rect sel:embed
    WAIT ok 46-changed m
    CHECK ok 47-flash-rate: content 40,114-440,412: 3.0 s, flips 61 (20.3/s), changes 61 (20.3/s), reads 63, distinct 62, spacing median 40 p90 116 max 221 ms (wanted 5..100/s)
    WAIT ok 49-text down = [down 201 150]
    CHECK ok 50-plugins: plugin-containers: 4658:S (at most 1)
    CHECK ok 52-plugins: plugin-containers: 2847:S (at most 1)

