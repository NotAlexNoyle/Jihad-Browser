# Finger suite report — 2026-11-28T00:14:41

Shells: enyo, mochi, mojo. Scripts: 5. 2265 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| enyo | flash-input-tap | **pass** | 12 ok, 0 failed | CHECK ok 23-number: n-up = 1 (wanted 1..1) | cavekit-flash.md R5 |
| enyo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 7332: alive (state S, cpu ticks 2590 to 2707); frames: kept/enyo-flash-two-cards-second_.jpg, kept/enyo-flash-two-cards-cardview_-screen.jpg, kept/enyo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| enyo | flash-two-shells | **fail** | 13 ok, 6 failed | the other shell (mochi) up: mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen; frames: kept/enyo-flash-two-shells-15-flash-rate_.jpg, kept/enyo-flash-two-shells-17-wait-text_.jpg, kept/enyo-flash-two-shells-23-wait-line_.jpg, kept/enyo-flash-two-shells-cardview_-screen.jpg, kept/enyo-flash-two-shells-other_-screen.jpg, kept/enyo-flash-two-shells-46-wait-changed_.jpg, kept/enyo-flash-two-shells-47-flash-rate_.jpg, kept/enyo-flash-two-shells-49-wait-text_.jpg | cavekit-flash.md R10 |
| enyo | keyboard-arbitration | **pass** | 9 ok, 0 failed | kernel keyboard: up | cavekit-input-bridging.md R7 |
| mochi | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| mochi | flash-input-tap | **pass** | 12 ok, 0 failed | CHECK ok 23-number: n-up = 1 (wanted 1..1) | cavekit-flash.md R5 |
| mochi | flash-two-cards | **fail** | 18 ok, 3 failed | CHECK FAIL 35-flash-rate: content 40,119-440,417: 3.0 s, flips 14 (4.7/s), changes 13 (4.3/s), reads 24, distinct 14, spacing median 73 p90 360 max 559 ms (wanted 5..100/s) / CHECK FAIL 47-wait-changed: the region m did not change within the bound / CHECK FAIL 48-flash-rate: content 40,119-440,417: ; frames: kept/mochi-flash-two-cards-second_.jpg, kept/mochi-flash-two-cards-cardview_-screen.jpg, kept/mochi-flash-two-cards-35-flash-rate_.jpg, kept/mochi-flash-two-cards-first_.jpg, kept/mochi-flash-two-cards-47-wait-changed_.jpg, kept/mochi-flash-two-cards-48-flash-rate_.jpg | cavekit-flash.md R10 |
| mochi | flash-two-shells | **fail** | 17 ok, 2 failed | the other shell (mojo) up: mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-; frames: kept/mochi-flash-two-shells-cardview_-screen.jpg, kept/mochi-flash-two-shells-other_-screen.jpg, kept/mochi-flash-two-shells-33-flash-rate_.jpg, kept/mochi-flash-two-shells-47-flash-rate_.jpg | cavekit-flash.md R10 |
| mochi | keyboard-arbitration | **pass** | 9 ok, 0 failed | kernel keyboard: up | cavekit-input-bridging.md R7 |
| mojo | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| mojo | flash-input-tap | **pass** | 12 ok, 0 failed | CHECK ok 23-number: n-up = 1 (wanted 1..1) | cavekit-flash.md R5 |
| mojo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 1167: alive (state S, cpu ticks 3310 to 3428); frames: kept/mojo-flash-two-cards-second_.jpg, kept/mojo-flash-two-cards-cardview_-screen.jpg, kept/mojo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mojo | flash-two-shells | **fail** | 17 ok, 2 failed | the other shell (enyo) up: enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-; frames: kept/mojo-flash-two-shells-cardview_-screen.jpg, kept/mojo-flash-two-shells-other_-screen.jpg, kept/mojo-flash-two-shells-33-flash-rate_.jpg, kept/mojo-flash-two-shells-35-wait-text_.jpg | cavekit-flash.md R10 |
| mojo | keyboard-arbitration | **pass** | 9 ok, 0 failed | kernel keyboard: up | cavekit-input-bridging.md R7 |

## The device at the end

```
DEVICE ok job-enyo: (182951/764778044) jihad (start) running, process 14403
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (182960/212648116) jihad-mochi (start) running, process 23566
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (182968/483211522) jihad-mojo (start) running, process 19410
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
DEVICE ok overall: 1% of /tmp used
```

## Every test's lines

### enyo / flash-background-card — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 10 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,123-440,421: 3.0 s, flips 60 (20.0/s), changes 60 (20.0/s), reads 63, distinct 61, spacing median 40 p90 70 max 229 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,123-440,421: 2.0 s, flips 48 (24.0/s), changes 48 (24.0/s), reads 49, distinct 49, spacing median 38 p90 69 max 105 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### enyo / flash-input-tap — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +2 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 8-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 10-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK ok 11-number: n-down = 1 (wanted 1..1)
    CHECK ok 12-number: n-up = 1 (wanted 1..1)
    CHECK ok 15-flash-at: the movie reported down 101,60 for stage 100,60 (within 3)
    CHECK ok 16-number: n-down = 2 (wanted 2..2)
    CHECK ok 17-number: n-up = 2 (wanted 2..2)
    WAIT ok 18-launch: load done
    WAIT ok 19-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 21-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK ok 22-number: n-down = 1 (wanted 1..1)
    CHECK ok 23-number: n-up = 1 (wanted 1..1)

### enyo / flash-two-cards — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s, 9 content frames at +8
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,123-440,421: 3.0 s, flips 57 (19.0/s), changes 56 (18.7/s), reads 59, distinct 56, spacing median 42 p90 103 max 221 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 7332:S (at most 1)
    CHECK ok 23-flash-rate: content 40,123-440,421: 3.0 s, flips 37 (12.3/s), changes 34 (11.3/s), reads 41, distinct 35, spacing median 54 p90 158 max 328 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,123-440,421: 3.0 s, flips 40 (13.3/s), changes 39 (13.0/s), reads 43, distinct 40, spacing median 46 p90 108 max 550 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 7332:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,123-440,421: 3.0 s, flips 49 (16.3/s), changes 48 (16.0/s), reads 50, distinct 49, spacing median 50 p90 97 max 156 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 7332:S (at most 1)
    CHECK ok 52-plugin: plugin-container 7332: alive (state S, cpu ticks 2590 to 2707)

### enyo / flash-two-shells — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +3 s, load done at +11 s, 7 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK FAIL 15-flash-rate: content 40,123-440,421: 3.0 s, flips 3 (1.0/s), changes 3 (1.0/s), reads 17, distinct 4, spacing median 669 p90 669 max 669 ms (wanted 5..100/s)
    CHECK FAIL 17-wait-text: down never read down  within the bound
    CHECK ok 18-plugins: plugin-containers: none (at most 1)
    CHECK ok 20-plugins: plugin-containers: 12285:S (at most 1)
    CHECK FAIL 23-wait-line: no line cpu boost release (every card within the bound
    WAIT ok 30-rect sel:embed
    WAIT ok 31-changed m
    CHECK ok 33-flash-rate: content 40,119-440,417: 3.0 s, flips 51 (17.0/s), changes 48 (16.0/s), reads 53, distinct 47, spacing median 39 p90 142 max 400 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 12285:S (at most 1)
    WAIT ok 39-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 45-rect sel:embed
    CHECK FAIL 46-wait-changed: the region m did not change within the bound
    CHECK FAIL 47-flash-rate: content 40,123-440,421: 3.0 s, flips 0 (0.0/s), changes 0 (0.0/s), reads 15, distinct 1 (wanted 5..100/s)
    CHECK FAIL 49-wait-text: down never read down  within the bound
    CHECK ok 50-plugins: plugin-containers: 18684:S (at most 1)
    CHECK ok 52-plugins: plugin-containers: 12285:S (at most 1)

### enyo / keyboard-arbitration — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +3 s, load done at +10 s, 9 content frames at +10 s; the GPU path, frames off the main thread (the express
    WAIT ok 12-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 14-number: n-down = 1 (wanted 1..1)
    WAIT ok 15-settled: the card's scroll 0 0
    WAIT ok 19-text keydown = [keydown 65 97]
    CHECK ok 20-region-equal: region 150,30-620,78: colours 165 hash e80d768f rows 48 uniform 0 light 55-58 blue none = the sample's hash
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 27-settled: the card's scroll 0 0
    CHECK ok 28-region-changed: region 150,30-620,78: colours 73 hash 45e9c7b3 rows 48 uniform 0 light none blue none against the sample's hash e80d768f
    CHECK ok 30-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)

### mochi / flash-background-card — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +10 s, 11 content frames at
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,119-440,417: 3.0 s, flips 60 (20.0/s), changes 60 (20.0/s), reads 61, distinct 61, spacing median 41 p90 91 max 178 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,119-440,417: 2.0 s, flips 40 (20.0/s), changes 40 (20.0/s), reads 42, distinct 41, spacing median 40 p90 59 max 378 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### mochi / flash-input-tap — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (
    WAIT ok 8-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 10-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK ok 11-number: n-down = 1 (wanted 1..1)
    CHECK ok 12-number: n-up = 1 (wanted 1..1)
    CHECK ok 15-flash-at: the movie reported down 101,60 for stage 100,60 (within 3)
    CHECK ok 16-number: n-down = 2 (wanted 2..2)
    CHECK ok 17-number: n-up = 2 (wanted 2..2)
    WAIT ok 18-launch: load done
    WAIT ok 19-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 21-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK ok 22-number: n-down = 1 (wanted 1..1)
    CHECK ok 23-number: n-up = 1 (wanted 1..1)

### mochi / flash-two-cards — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +7 s, 7 content frames at +
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,119-440,417: 3.0 s, flips 59 (19.7/s), changes 59 (19.7/s), reads 61, distinct 60, spacing median 38 p90 101 max 207 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 4988:S (at most 1)
    CHECK ok 23-flash-rate: content 40,119-440,417: 3.0 s, flips 41 (13.7/s), changes 37 (12.3/s), reads 44, distinct 38, spacing median 56 p90 173 max 227 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK FAIL 35-flash-rate: content 40,119-440,417: 3.0 s, flips 14 (4.7/s), changes 13 (4.3/s), reads 24, distinct 14, spacing median 73 p90 360 max 559 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 4988:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    CHECK FAIL 47-wait-changed: the region m did not change within the bound
    CHECK FAIL 48-flash-rate: content 40,119-440,417: 3.0 s, flips 0 (0.0/s), changes 0 (0.0/s), reads 15, distinct 1 (wanted 5..100/s)
    WAIT ok 50-text down = [down 101 100]
    CHECK ok 51-plugins: plugin-containers: 8340:S (at most 1)
    CHECK ok 52-plugin: plugin-container 8340: alive (state S, cpu ticks 147 to 238)

### mochi / flash-two-shells — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 9 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,119-440,417: 3.0 s, flips 51 (17.0/s), changes 50 (16.7/s), reads 53, distinct 51, spacing median 40 p90 163 max 210 ms (wanted 5..100/s)
    WAIT ok 17-text down = [down 101 100]
    CHECK ok 18-plugins: plugin-containers: 12895:S (at most 1)
    CHECK ok 20-plugins: plugin-containers: 11515:S (at most 1)
    WAIT ok 23-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 30-rect sel:embed
    WAIT ok 31-changed m
    CHECK FAIL 33-flash-rate: content 40,114-440,412: 3.0 s, flips 7 (2.3/s), changes 7 (2.3/s), reads 18, distinct 8, spacing median 133 p90 382 max 382 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 11515:R (at most 1)
    WAIT ok 39-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 45-rect sel:embed
    WAIT ok 46-changed m
    CHECK FAIL 47-flash-rate: content 40,119-440,417: 3.0 s, flips 2 (0.7/s), changes 2 (0.7/s), reads 17, distinct 3, spacing median 1049 p90 1049 max 1049 ms (wanted 5..100/s)
    WAIT ok 49-text down = [down 101 100]
    CHECK ok 50-plugins: plugin-containers: 14937:S (at most 1)
    CHECK ok 52-plugins: plugin-containers: 11515:S (at most 1)

### mochi / keyboard-arbitration — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +3 s, load done at +11 s, 11 content frames at +11 s; the GPU path, frames off the main thread (the expre
    WAIT ok 12-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 14-number: n-down = 1 (wanted 1..1)
    WAIT ok 15-settled: the card's scroll 0 0
    WAIT ok 19-text keydown = [keydown 65 97]
    CHECK ok 20-region-equal: region 150,30-620,78: colours 173 hash 60c76c31 rows 48 uniform 19 light 40-66 blue none = the sample's hash
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 27-settled: the card's scroll 0 0
    CHECK ok 28-region-changed: region 150,30-620,78: colours 66 hash 2f75eb14 rows 48 uniform 19 light 40-66 blue 39-67 against the sample's hash 60c76c31
    CHECK ok 30-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)

### mojo / flash-background-card — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +10 s, 6 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,114-440,412: 3.0 s, flips 64 (21.3/s), changes 64 (21.3/s), reads 66, distinct 65, spacing median 39 p90 73 max 208 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,114-440,412: 2.0 s, flips 42 (21.0/s), changes 42 (21.0/s), reads 43, distinct 43, spacing median 39 p90 63 max 157 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### mojo / flash-input-tap — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +1 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 8-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 10-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK ok 11-number: n-down = 1 (wanted 1..1)
    CHECK ok 12-number: n-up = 1 (wanted 1..1)
    CHECK ok 15-flash-at: the movie reported down 101,60 for stage 100,60 (within 3)
    CHECK ok 16-number: n-down = 2 (wanted 2..2)
    CHECK ok 17-number: n-up = 2 (wanted 2..2)
    WAIT ok 18-launch: load done
    WAIT ok 19-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 21-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK ok 22-number: n-down = 1 (wanted 1..1)
    CHECK ok 23-number: n-up = 1 (wanted 1..1)

### mojo / flash-two-cards — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +7 s, 10 content frames at +
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,114-440,412: 3.0 s, flips 68 (22.7/s), changes 68 (22.7/s), reads 69, distinct 69, spacing median 38 p90 65 max 164 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 1167:S (at most 1)
    CHECK ok 23-flash-rate: content 40,114-440,412: 3.0 s, flips 41 (13.7/s), changes 38 (12.7/s), reads 43, distinct 39, spacing median 54 p90 123 max 319 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,114-440,412: 3.0 s, flips 52 (17.3/s), changes 52 (17.3/s), reads 53, distinct 53, spacing median 50 p90 90 max 125 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 1167:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,114-440,412: 3.0 s, flips 46 (15.3/s), changes 46 (15.3/s), reads 47, distinct 47, spacing median 52 p90 100 max 194 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 1167:S (at most 1)
    CHECK ok 52-plugin: plugin-container 1167: alive (state S, cpu ticks 3310 to 3428)

### mojo / flash-two-shells — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 6 content frames at +9
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,114-440,412: 3.0 s, flips 67 (22.3/s), changes 67 (22.3/s), reads 68, distinct 68, spacing median 40 p90 74 max 132 ms (wanted 5..100/s)
    WAIT ok 17-text down = [down 101 100]
    CHECK ok 18-plugins: plugin-containers: 7943:S (at most 1)
    CHECK ok 20-plugins: plugin-containers: 6653:S (at most 1)
    WAIT ok 23-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 30-rect sel:embed
    WAIT ok 31-changed m
    CHECK FAIL 33-flash-rate: content 40,123-440,421: 3.0 s, flips 0 (0.0/s), changes 0 (0.0/s), reads 15, distinct 1 (wanted 5..100/s)
    CHECK FAIL 35-wait-text: down never read down  within the bound
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 9406:S (at most 1)
    WAIT ok 39-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 45-rect sel:embed
    WAIT ok 46-changed m
    CHECK ok 47-flash-rate: content 40,114-440,412: 3.0 s, flips 29 (9.7/s), changes 27 (9.0/s), reads 33, distinct 28, spacing median 54 p90 173 max 194 ms (wanted 5..100/s)
    WAIT ok 49-text down = [down 201 150]
    CHECK ok 50-plugins: plugin-containers: 7943:S (at most 1)
    CHECK ok 52-plugins: plugin-containers: none (at most 1)

### mojo / keyboard-arbitration — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&over=1: connected at +3 s, load done at +10 s, 8 content frames at +10 s; the GPU path, frames off the main thread (the express
    WAIT ok 12-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 14-number: n-down = 1 (wanted 1..1)
    WAIT ok 15-settled: the card's scroll 0 0
    WAIT ok 19-text keydown = [keydown 65 97]
    CHECK ok 20-region-equal: region 150,30-620,78: colours 187 hash 372dedae rows 48 uniform 28 light 35-77 blue none = the sample's hash
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 27-settled: the card's scroll 0 0
    CHECK ok 28-region-changed: region 150,30-620,78: colours 4 hash fa603661 rows 48 uniform 47 light 35-77 blue none against the sample's hash 372dedae
    CHECK ok 30-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)

