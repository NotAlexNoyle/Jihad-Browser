# Finger suite report — 2026-11-24T08:37:53

Shells: enyo, mochi, mojo. Scripts: 1. 458 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 50-plugin: plugin-container 29329: alive (state S, cpu ticks 1910 to 2032); frames: kept/enyo-flash-two-cards-second_.jpg, kept/enyo-flash-two-cards-cardview_-screen.jpg, kept/enyo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mochi | flash-two-cards | **fail** | 20 ok, 1 failed | CHECK FAIL 18-card-second: no second card loaded for http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv; frames: kept/mochi-flash-two-cards-18-card-second_.jpg, kept/mochi-flash-two-cards-second_.jpg, kept/mochi-flash-two-cards-cardview_-screen.jpg, kept/mochi-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mojo | flash-two-cards | **fail** | 20 ok, 1 failed | CHECK FAIL 18-card-second: no second card loaded for http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv; frames: kept/mojo-flash-two-cards-18-card-second_.jpg, kept/mojo-flash-two-cards-second_.jpg, kept/mojo-flash-two-cards-cardview_-screen.jpg, kept/mojo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (19853/373214824) jihad (start) running, process 32541
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (19858/260472155) jihad-mochi (start) running, process 5743
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (19863/471952895) jihad-mojo (start) running, process 11537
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

### enyo / flash-two-cards — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s, 7 content frames at +8
    WAIT ok 16-rect sel:embed
    CHECK ok 17-flash-rate: content 40,123-440,421: 3.0 s, flips 57 (19.0/s), changes 57 (19.0/s), reads 58, distinct 58, spacing median 44 p90 96 max 167 ms (wanted 5..100/s)
    WAIT ok 18-card-second: load done
    WAIT ok 19-rect sel:embed
    CHECK ok 20-plugins: plugin-containers: 29329:S (at most 1)
    CHECK ok 21-flash-rate: content 40,123-440,421: 3.0 s, flips 53 (17.7/s), changes 11 (3.7/s), reads 60, distinct 11, spacing median 19 p90 87 max 160 ms (wanted 2..100/s)
    WAIT ok 23-text down = [down 101 100]
    WAIT ok 26-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 31-rect sel:embed
    WAIT ok 32-changed m
    CHECK ok 33-flash-rate: content 40,123-440,421: 3.0 s, flips 46 (15.3/s), changes 44 (14.7/s), reads 47, distinct 45, spacing median 59 p90 95 max 156 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 29329:R (at most 1)
    WAIT ok 40-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 44-rect sel:embed
    WAIT ok 45-changed m
    CHECK ok 46-flash-rate: content 40,123-440,421: 3.0 s, flips 19 (6.3/s), changes 15 (5.0/s), reads 24, distinct 16, spacing median 188 p90 253 max 293 ms (wanted 2..100/s)
    WAIT ok 48-text down = [down 201 150]
    CHECK ok 49-plugins: plugin-containers: 29329:S (at most 1)
    CHECK ok 50-plugin: plugin-container 29329: alive (state S, cpu ticks 1910 to 2032)

### mochi / flash-two-cards — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +3 s, load done at +10 s, 13 content frames at
    WAIT ok 16-rect sel:embed
    CHECK ok 17-flash-rate: content 40,119-440,417: 3.0 s, flips 63 (21.0/s), changes 63 (21.0/s), reads 64, distinct 64, spacing median 40 p90 86 max 171 ms (wanted 5..100/s)
    CHECK FAIL 18-card-second: no second card loaded for http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv
    WAIT ok 19-rect sel:embed
    CHECK ok 20-plugins: plugin-containers: 1441:S (at most 1)
    CHECK ok 21-flash-rate: content 40,119-440,417: 3.0 s, flips 66 (22.0/s), changes 66 (22.0/s), reads 67, distinct 67, spacing median 40 p90 68 max 156 ms (wanted 2..100/s)
    WAIT ok 23-text down = [down 101 100]
    WAIT ok 26-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 31-rect sel:embed
    WAIT ok 32-changed m
    CHECK ok 33-flash-rate: content 40,119-440,417: 3.0 s, flips 69 (23.0/s), changes 69 (23.0/s), reads 70, distinct 70, spacing median 39 p90 73 max 179 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 1441:S (at most 1)
    WAIT ok 40-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 44-rect sel:embed
    WAIT ok 45-changed m
    CHECK ok 46-flash-rate: content 40,119-440,417: 3.0 s, flips 61 (20.3/s), changes 61 (20.3/s), reads 62, distinct 60, spacing median 42 p90 80 max 173 ms (wanted 2..100/s)
    WAIT ok 48-text down = [down 201 150]
    CHECK ok 49-plugins: plugin-containers: 1441:S (at most 1)
    CHECK ok 50-plugin: plugin-container 1441: alive (state S, cpu ticks 2680 to 2749)

### mojo / flash-two-cards — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 6 content frames at +8
    WAIT ok 16-rect sel:embed
    CHECK ok 17-flash-rate: content 40,114-440,412: 3.0 s, flips 48 (16.0/s), changes 45 (15.0/s), reads 52, distinct 46, spacing median 36 p90 159 max 463 ms (wanted 5..100/s)
    CHECK FAIL 18-card-second: no second card loaded for http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv
    WAIT ok 19-rect sel:embed
    CHECK ok 20-plugins: plugin-containers: 7175:S (at most 1)
    CHECK ok 21-flash-rate: content 40,114-440,412: 3.0 s, flips 19 (6.3/s), changes 6 (2.0/s), reads 24, distinct 2, spacing median 184 p90 251 max 273 ms (wanted 2..100/s)
    WAIT ok 23-text down = [down 101 100]
    WAIT ok 26-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 31-rect sel:embed
    WAIT ok 32-changed m
    CHECK ok 33-flash-rate: content 40,114-440,412: 3.0 s, flips 61 (20.3/s), changes 61 (20.3/s), reads 63, distinct 61, spacing median 38 p90 102 max 218 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 7175:S (at most 1)
    WAIT ok 40-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 44-rect sel:embed
    WAIT ok 45-changed m
    CHECK ok 46-flash-rate: content 40,114-440,412: 3.0 s, flips 63 (21.0/s), changes 63 (21.0/s), reads 64, distinct 64, spacing median 39 p90 71 max 193 ms (wanted 2..100/s)
    WAIT ok 48-text down = [down 201 150]
    CHECK ok 49-plugins: plugin-containers: 7175:S (at most 1)
    CHECK ok 50-plugin: plugin-container 7175: alive (state S, cpu ticks 1549 to 1620)

