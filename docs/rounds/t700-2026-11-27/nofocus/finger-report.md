# Finger suite report — 2026-11-27T11:56:05

Shells: enyo, mochi, mojo. Scripts: 1. 413 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-two-cards-nofocus | **pass** | 21 ok, 0 failed | CHECK ok 53-plugin: plugin-container 25109: alive (state S, cpu ticks 1995 to 2125); frames: kept/enyo-flash-two-cards-nofocus-second_.jpg, kept/enyo-flash-two-cards-nofocus-cardview_-screen.jpg, kept/enyo-flash-two-cards-nofocus-first_.jpg | cavekit-flash.md R10 |
| mochi | flash-two-cards-nofocus | **pass** | 21 ok, 0 failed | CHECK ok 53-plugin: plugin-container 29838: alive (state S, cpu ticks 2088 to 2214); frames: kept/mochi-flash-two-cards-nofocus-second_.jpg, kept/mochi-flash-two-cards-nofocus-cardview_-screen.jpg, kept/mochi-flash-two-cards-nofocus-first_.jpg | cavekit-flash.md R10 |
| mojo | flash-two-cards-nofocus | **pass** | 21 ok, 0 failed | CHECK ok 53-plugin: plugin-container 2223: alive (state S, cpu ticks 2231 to 2355); frames: kept/mojo-flash-two-cards-nofocus-second_.jpg, kept/mojo-flash-two-cards-nofocus-cardview_-screen.jpg, kept/mojo-flash-two-cards-nofocus-first_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (136779/199025358) jihad (start) running, process 28318
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (136790/189469356) jihad-mochi (start) running, process 641
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (136801/955218242) jihad-mojo (start) running, process 5589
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

### enyo / flash-two-cards-nofocus — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 6 content frames at +9
    WAIT ok 19-rect sel:embed
    CHECK ok 20-flash-rate: content 40,123-440,421: 3.0 s, flips 61 (20.3/s), changes 59 (19.7/s), reads 63, distinct 60, spacing median 42 p90 89 max 211 ms (wanted 5..100/s)
    WAIT ok 21-card-second: load done
    WAIT ok 22-rect sel:embed
    CHECK ok 23-plugins: plugin-containers: 25109:S (at most 1)
    CHECK ok 24-flash-rate: content 40,123-440,421: 3.0 s, flips 35 (11.7/s), changes 34 (11.3/s), reads 36, distinct 35, spacing median 80 p90 154 max 175 ms (wanted 2..100/s)
    WAIT ok 26-text down = [down 101 100]
    WAIT ok 29-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 34-rect sel:embed
    WAIT ok 35-changed m
    CHECK ok 36-flash-rate: content 40,123-440,421: 3.0 s, flips 48 (16.0/s), changes 47 (15.7/s), reads 50, distinct 48, spacing median 46 p90 100 max 277 ms (wanted 5..100/s)
    WAIT ok 38-text down = [down 101 100]
    CHECK ok 39-audio: the movie's audio: open running audible
    CHECK ok 40-plugins: plugin-containers: 25109:S (at most 1)
    WAIT ok 43-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 47-rect sel:embed
    WAIT ok 48-changed m
    CHECK ok 49-flash-rate: content 40,123-440,421: 3.0 s, flips 47 (15.7/s), changes 46 (15.3/s), reads 48, distinct 47, spacing median 52 p90 103 max 190 ms (wanted 5..100/s)
    WAIT ok 51-text down = [down 201 150]
    CHECK ok 52-plugins: plugin-containers: 25109:S (at most 1)
    CHECK ok 53-plugin: plugin-container 25109: alive (state S, cpu ticks 1995 to 2125)

### mochi / flash-two-cards-nofocus — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +3 s, load done at +9 s, 3 content frames at +
    WAIT ok 19-rect sel:embed
    CHECK ok 20-flash-rate: content 40,119-440,417: 3.0 s, flips 61 (20.3/s), changes 61 (20.3/s), reads 62, distinct 61, spacing median 40 p90 92 max 146 ms (wanted 5..100/s)
    WAIT ok 21-card-second: load done
    WAIT ok 22-rect sel:embed
    CHECK ok 23-plugins: plugin-containers: 29838:S (at most 1)
    CHECK ok 24-flash-rate: content 40,119-440,417: 3.0 s, flips 42 (14.0/s), changes 41 (13.7/s), reads 44, distinct 42, spacing median 54 p90 117 max 211 ms (wanted 2..100/s)
    WAIT ok 26-text down = [down 101 100]
    WAIT ok 29-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 34-rect sel:embed
    WAIT ok 35-changed m
    CHECK ok 36-flash-rate: content 40,119-440,417: 3.0 s, flips 47 (15.7/s), changes 47 (15.7/s), reads 49, distinct 48, spacing median 49 p90 88 max 169 ms (wanted 5..100/s)
    WAIT ok 38-text down = [down 101 100]
    CHECK ok 39-audio: the movie's audio: open running audible
    CHECK ok 40-plugins: plugin-containers: 29838:S (at most 1)
    WAIT ok 43-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 47-rect sel:embed
    WAIT ok 48-changed m
    CHECK ok 49-flash-rate: content 40,119-440,417: 3.0 s, flips 49 (16.3/s), changes 49 (16.3/s), reads 50, distinct 50, spacing median 55 p90 87 max 162 ms (wanted 5..100/s)
    WAIT ok 51-text down = [down 201 150]
    CHECK ok 52-plugins: plugin-containers: 29838:S (at most 1)
    CHECK ok 53-plugin: plugin-container 29838: alive (state S, cpu ticks 2088 to 2214)

### mojo / flash-two-cards-nofocus — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 9 content frames at +9
    WAIT ok 19-rect sel:embed
    CHECK ok 20-flash-rate: content 40,114-440,412: 3.0 s, flips 61 (20.3/s), changes 61 (20.3/s), reads 63, distinct 62, spacing median 38 p90 88 max 281 ms (wanted 5..100/s)
    WAIT ok 21-card-second: load done
    WAIT ok 22-rect sel:embed
    CHECK ok 23-plugins: plugin-containers: 2223:R (at most 1)
    CHECK ok 24-flash-rate: content 40,114-440,412: 3.0 s, flips 30 (10.0/s), changes 27 (9.0/s), reads 32, distinct 28, spacing median 81 p90 162 max 219 ms (wanted 2..100/s)
    WAIT ok 26-text down = [down 101 100]
    WAIT ok 29-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 34-rect sel:embed
    WAIT ok 35-changed m
    CHECK ok 36-flash-rate: content 40,114-440,412: 3.0 s, flips 51 (17.0/s), changes 51 (17.0/s), reads 52, distinct 52, spacing median 50 p90 100 max 173 ms (wanted 5..100/s)
    WAIT ok 38-text down = [down 101 100]
    CHECK ok 39-audio: the movie's audio: open running audible
    CHECK ok 40-plugins: plugin-containers: 2223:S (at most 1)
    WAIT ok 43-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 47-rect sel:embed
    WAIT ok 48-changed m
    CHECK ok 49-flash-rate: content 40,114-440,412: 3.0 s, flips 48 (16.0/s), changes 48 (16.0/s), reads 49, distinct 49, spacing median 52 p90 99 max 127 ms (wanted 5..100/s)
    WAIT ok 51-text down = [down 201 150]
    CHECK ok 52-plugins: plugin-containers: 2223:S (at most 1)
    CHECK ok 53-plugin: plugin-container 2223: alive (state S, cpu ticks 2231 to 2355)

