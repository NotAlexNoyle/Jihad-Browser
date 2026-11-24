# Finger suite report — 2026-11-24T09:31:19

Shells: enyo, mochi, mojo. Scripts: 1. 553 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-two-cards | **fail** | 15 ok, 6 failed | CHECK FAIL 18-card-second: no second card loaded for http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv / CHECK FAIL 21-flash-rate: content 40,123-440,421: 3.0 s, flips 5 (1.7/s), changes 0 (0.0/s), reads 18, distinct 1, spac; frames: kept/enyo-flash-two-cards-18-card-second_.jpg, kept/enyo-flash-two-cards-21-flash-rate_.jpg, kept/enyo-flash-two-cards-23-wait-text_.jpg, kept/enyo-flash-two-cards-second_.jpg, kept/enyo-flash-two-cards-26-wait-line_.jpg, kept/enyo-flash-two-cards-cardview_-screen.jpg, kept/enyo-flash-two-cards-first_.jpg, kept/enyo-flash-two-cards-45-wait-changed_.jpg, kept/enyo-flash-two-cards-46-flash-rate_.jpg | cavekit-flash.md R10 |
| mochi | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 50-plugin: plugin-container 20247: alive (state S, cpu ticks 3116 to 3235); frames: kept/mochi-flash-two-cards-second_.jpg, kept/mochi-flash-two-cards-cardview_-screen.jpg, kept/mochi-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mojo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 50-plugin: plugin-container 24977: alive (state S, cpu ticks 2359 to 2475); frames: kept/mojo-flash-two-cards-second_.jpg, kept/mojo-flash-two-cards-cardview_-screen.jpg, kept/mojo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (23149/67364259) jihad (start) running, process 18820
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (23155/461879665) jihad-mochi (start) running, process 23587
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (23164/682798182) jihad-mojo (start) running, process 28680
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +7 s, 7 content frames at +7
    WAIT ok 16-rect sel:embed
    CHECK ok 17-flash-rate: content 40,123-440,421: 3.0 s, flips 67 (22.3/s), changes 66 (22.0/s), reads 68, distinct 67, spacing median 39 p90 73 max 152 ms (wanted 5..100/s)
    CHECK FAIL 18-card-second: no second card loaded for http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv
    WAIT ok 19-rect sel:embed
    CHECK ok 20-plugins: plugin-containers: 11374:S (at most 1)
    CHECK FAIL 21-flash-rate: content 40,123-440,421: 3.0 s, flips 5 (1.7/s), changes 0 (0.0/s), reads 18, distinct 1, spacing median 619 p90 651 max 651 ms (wanted 2..100/s)
    CHECK FAIL 23-wait-text: down never read down  within the bound
    CHECK FAIL 26-wait-line: no line cpu boost release (every card within the bound
    WAIT ok 31-rect sel:embed
    WAIT ok 32-changed m
    CHECK ok 33-flash-rate: content 40,123-440,421: 3.0 s, flips 63 (21.0/s), changes 62 (20.7/s), reads 65, distinct 63, spacing median 40 p90 80 max 205 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 11374:R (at most 1)
    WAIT ok 40-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 44-rect sel:embed
    CHECK FAIL 45-wait-changed: the region m did not change within the bound
    CHECK FAIL 46-flash-rate: content 40,123-440,421: 3.0 s, flips 0 (0.0/s), changes 0 (0.0/s), reads 15, distinct 1 (wanted 2..100/s)
    WAIT ok 48-text down = [down 101 100]
    CHECK ok 49-plugins: plugin-containers: 11374:S (at most 1)
    CHECK ok 50-plugin: plugin-container 11374: alive (state S, cpu ticks 2499 to 2510)

### mochi / flash-two-cards — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +3 s, load done at +9 s, 10 content frames at 
    WAIT ok 16-rect sel:embed
    CHECK ok 17-flash-rate: content 40,119-440,417: 3.0 s, flips 69 (23.0/s), changes 69 (23.0/s), reads 70, distinct 70, spacing median 39 p90 60 max 175 ms (wanted 5..100/s)
    WAIT ok 18-card-second: load done
    WAIT ok 19-rect sel:embed
    CHECK ok 20-plugins: plugin-containers: 20247:S (at most 1)
    CHECK ok 21-flash-rate: content 40,119-440,417: 3.0 s, flips 47 (15.7/s), changes 46 (15.3/s), reads 48, distinct 47, spacing median 50 p90 120 max 164 ms (wanted 2..100/s)
    WAIT ok 23-text down = [down 101 100]
    WAIT ok 26-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 31-rect sel:embed
    WAIT ok 32-changed m
    CHECK ok 33-flash-rate: content 40,119-440,417: 3.0 s, flips 44 (14.7/s), changes 43 (14.3/s), reads 45, distinct 44, spacing median 57 p90 109 max 200 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 20247:S (at most 1)
    WAIT ok 40-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 44-rect sel:embed
    WAIT ok 45-changed m
    CHECK ok 46-flash-rate: content 40,119-440,417: 3.0 s, flips 16 (5.3/s), changes 15 (5.0/s), reads 22, distinct 16, spacing median 185 p90 238 max 238 ms (wanted 2..100/s)
    WAIT ok 48-text down = [down 201 150]
    CHECK ok 49-plugins: plugin-containers: 20247:S (at most 1)
    CHECK ok 50-plugin: plugin-container 20247: alive (state S, cpu ticks 3116 to 3235)

### mojo / flash-two-cards — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 10 content frames at +
    WAIT ok 16-rect sel:embed
    CHECK ok 17-flash-rate: content 40,114-440,412: 3.0 s, flips 66 (22.0/s), changes 66 (22.0/s), reads 67, distinct 67, spacing median 40 p90 65 max 161 ms (wanted 5..100/s)
    WAIT ok 18-card-second: load done
    WAIT ok 19-rect sel:embed
    CHECK ok 20-plugins: plugin-containers: 24977:S (at most 1)
    CHECK ok 21-flash-rate: content 40,114-440,412: 3.0 s, flips 30 (10.0/s), changes 29 (9.7/s), reads 33, distinct 30, spacing median 85 p90 151 max 211 ms (wanted 2..100/s)
    WAIT ok 23-text down = [down 101 100]
    WAIT ok 26-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 31-rect sel:embed
    WAIT ok 32-changed m
    CHECK ok 33-flash-rate: content 40,114-440,412: 3.0 s, flips 42 (14.0/s), changes 40 (13.3/s), reads 44, distinct 41, spacing median 54 p90 118 max 225 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 24977:S (at most 1)
    WAIT ok 40-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 44-rect sel:embed
    WAIT ok 45-changed m
    CHECK ok 46-flash-rate: content 40,114-440,412: 3.0 s, flips 14 (4.7/s), changes 13 (4.3/s), reads 21, distinct 14, spacing median 191 p90 251 max 283 ms (wanted 2..100/s)
    WAIT ok 48-text down = [down 201 150]
    CHECK ok 49-plugins: plugin-containers: 24977:S (at most 1)
    CHECK ok 50-plugin: plugin-container 24977: alive (state S, cpu ticks 2359 to 2475)

