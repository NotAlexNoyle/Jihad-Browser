# Finger suite report — 2026-11-25T00:22:14

Shells: enyo, mochi, mojo. Scripts: 3. 1005 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| enyo | flash-sound-background | **pass** | 7 ok, 0 failed | CHECK ok 20-sound: sound at the output sink: peak 31137 rms 21987 frames 45056 hz 440 env 31137,31134,31136,31133,31132,31124, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-flash.md R9 |
| enyo | flash-two-shells | **pass** | 19 ok, 0 failed | the other shell (mochi) up: mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen; frames: kept/enyo-flash-two-shells-cardview_-screen.jpg, kept/enyo-flash-two-shells-other_-screen.jpg | cavekit-flash.md R10 |
| mochi | flash-background-card | **fail** | 5 ok, 3 failed | CHECK FAIL 15-flash-rate: content 40,119-440,417: 3.0 s, flips 15 (5.0/s), changes 0 (0.0/s), reads 19, distinct 1, spacing median 184 p90 239 max 272 ms (wanted 5..100/s) / CHECK FAIL 21-wait-changed: the region m did not change within the bound / CHECK FAIL 22-flash-rate: content 40,119-440,417: 2; frames: kept/mochi-flash-background-card-15-flash-rate_.jpg, kept/mochi-flash-background-card-21-wait-changed_.jpg, kept/mochi-flash-background-card-22-flash-rate_.jpg | cavekit-flash.md R10 |
| mochi | flash-sound-background | **pass** | 7 ok, 0 failed | CHECK ok 20-sound: sound at the output sink: peak 31138 rms 21984 frames 45056 hz 440 env 31137,31138,31131,31137,31132,31121, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-flash.md R9 |
| mochi | flash-two-shells | **pass** | 19 ok, 0 failed | the other shell (mojo) up: mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-; frames: kept/mochi-flash-two-shells-cardview_-screen.jpg, kept/mochi-flash-two-shells-other_-screen.jpg | cavekit-flash.md R10 |
| mojo | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| mojo | flash-sound-background | **pass** | 7 ok, 0 failed | CHECK ok 20-sound: sound at the output sink: peak 31138 rms 21985 frames 45056 hz 440 env 31136,31134,31137,31138,31131,31130, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-flash.md R9 |
| mojo | flash-two-shells | **pass** | 19 ok, 0 failed | the other shell (enyo) up: enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-; frames: kept/mojo-flash-two-shells-cardview_-screen.jpg, kept/mojo-flash-two-shells-other_-screen.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (47699/378648689) jihad (start) running, process 11666
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (47710/952901280) jihad-mochi (start) running, process 26313
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (47719/134516537) jihad-mojo (start) running, process 9891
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

### enyo / flash-background-card — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +3 s, load done at +10 s, 12 content frames at 
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,123-440,421: 3.0 s, flips 46 (15.3/s), changes 45 (15.0/s), reads 51, distinct 46, spacing median 39 p90 78 max 163 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,123-440,421: 2.0 s, flips 46 (23.0/s), changes 46 (23.0/s), reads 47, distinct 47, spacing median 39 p90 53 max 192 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### enyo / flash-sound-background — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +9 s, 20 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect sel:embed
    CHECK ok 13-audio: the movie's audio: open running audible
    CHECK ok 14-sound: sound at the output sink: peak 31139 rms 21985 frames 45056 hz 440 env 31134,31135,31139,31130,31134,31126, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-sound: sound at the output sink: peak 31137 rms 21987 frames 45056 hz 440 env 31137,31134,31136,31133,31133,31125, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-sound: sound at the output sink: peak 31137 rms 21987 frames 45056 hz 440 env 31137,31134,31136,31133,31132,31124, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### enyo / flash-two-shells — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +10 s, 5 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,123-440,421: 3.0 s, flips 69 (23.0/s), changes 68 (22.7/s), reads 70, distinct 68, spacing median 41 p90 58 max 159 ms (wanted 5..100/s)
    WAIT ok 17-text down = [down 101 100]
    CHECK ok 18-plugins: plugin-containers: 7605:S (at most 1)
    CHECK ok 20-plugins: plugin-containers: 6190:S (at most 1)
    WAIT ok 23-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 30-rect sel:embed
    WAIT ok 31-changed m
    CHECK ok 33-flash-rate: content 40,119-440,417: 3.0 s, flips 40 (13.3/s), changes 40 (13.3/s), reads 43, distinct 41, spacing median 44 p90 164 max 269 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 6190:S (at most 1)
    WAIT ok 39-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 45-rect sel:embed
    WAIT ok 46-changed m
    CHECK ok 47-flash-rate: content 40,123-440,421: 3.0 s, flips 64 (21.3/s), changes 64 (21.3/s), reads 66, distinct 65, spacing median 39 p90 66 max 232 ms (wanted 5..100/s)
    WAIT ok 49-text down = [down 201 150]
    CHECK ok 50-plugins: plugin-containers: 7605:S (at most 1)
    CHECK ok 52-plugins: plugin-containers: 6190:S (at most 1)

### mochi / flash-background-card — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 13 content frames at 
    WAIT ok 14-rect sel:embed
    CHECK FAIL 15-flash-rate: content 40,119-440,417: 3.0 s, flips 15 (5.0/s), changes 0 (0.0/s), reads 19, distinct 1, spacing median 184 p90 239 max 272 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    CHECK FAIL 21-wait-changed: the region m did not change within the bound
    CHECK FAIL 22-flash-rate: content 40,119-440,417: 2.0 s, flips 13 (6.5/s), changes 0 (0.0/s), reads 15, distinct 1, spacing median 174 p90 190 max 244 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### mochi / flash-sound-background — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect sel:embed
    CHECK ok 13-audio: the movie's audio: open running audible
    CHECK ok 14-sound: sound at the output sink: peak 31139 rms 21983 frames 45056 hz 440 env 31138,31134,31135,31139,31130,31128, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-sound: sound at the output sink: peak 31136 rms 21986 frames 45056 hz 440 env 31136,31133,31133,31136,31134,31136, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-sound: sound at the output sink: peak 31138 rms 21984 frames 45056 hz 440 env 31137,31138,31131,31137,31132,31121, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mochi / flash-two-shells — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 4 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,119-440,417: 3.0 s, flips 66 (22.0/s), changes 66 (22.0/s), reads 67, distinct 67, spacing median 39 p90 82 max 167 ms (wanted 5..100/s)
    WAIT ok 17-text down = [down 101 100]
    CHECK ok 18-plugins: plugin-containers: 22793:S (at most 1)
    CHECK ok 20-plugins: plugin-containers: 21380:S (at most 1)
    WAIT ok 23-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 30-rect sel:embed
    WAIT ok 31-changed m
    CHECK ok 33-flash-rate: content 40,114-440,412: 3.0 s, flips 58 (19.3/s), changes 58 (19.3/s), reads 60, distinct 58, spacing median 34 p90 110 max 221 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 21380:S (at most 1)
    WAIT ok 39-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 45-rect sel:embed
    WAIT ok 46-changed m
    CHECK ok 47-flash-rate: content 40,119-440,417: 3.0 s, flips 57 (19.0/s), changes 56 (18.7/s), reads 60, distinct 57, spacing median 40 p90 81 max 300 ms (wanted 5..100/s)
    WAIT ok 49-text down = [down 201 150]
    CHECK ok 50-plugins: plugin-containers: 22793:S (at most 1)
    CHECK ok 52-plugins: plugin-containers: 21380:S (at most 1)

### mojo / flash-background-card — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +3 s, load done at +10 s, 6 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,114-440,412: 3.0 s, flips 66 (22.0/s), changes 66 (22.0/s), reads 68, distinct 67, spacing median 41 p90 64 max 249 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,114-440,412: 2.0 s, flips 47 (23.5/s), changes 47 (23.5/s), reads 48, distinct 48, spacing median 38 p90 59 max 166 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### mojo / flash-sound-background — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +7 s, 9 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 12-rect sel:embed
    CHECK ok 13-audio: the movie's audio: open running audible
    CHECK ok 14-sound: sound at the output sink: peak 31139 rms 21984 frames 45056 hz 440 env 31134,31135,31139,31130,31134,31125, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 17-sound: sound at the output sink: peak 31136 rms 21986 frames 45056 hz 440 env 31136,31133,31133,31136,31134,31136, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 19-audio: the movie's audio: open running audible
    CHECK ok 20-sound: sound at the output sink: peak 31138 rms 21985 frames 45056 hz 440 env 31136,31134,31137,31138,31131,31130, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mojo / flash-two-shells — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 6 content frames at +9
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,114-440,412: 3.0 s, flips 65 (21.7/s), changes 65 (21.7/s), reads 67, distinct 66, spacing median 40 p90 64 max 209 ms (wanted 5..100/s)
    WAIT ok 17-text down = [down 101 100]
    CHECK ok 18-plugins: plugin-containers: 5790:S (at most 1)
    CHECK ok 20-plugins: plugin-containers: 4414:S (at most 1)
    WAIT ok 23-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 30-rect sel:embed
    WAIT ok 31-changed m
    CHECK ok 33-flash-rate: content 40,123-440,421: 3.0 s, flips 64 (21.3/s), changes 64 (21.3/s), reads 66, distinct 65, spacing median 39 p90 60 max 207 ms (wanted 5..100/s)
    WAIT ok 35-text down = [down 101 100]
    CHECK ok 36-audio: the movie's audio: open running audible
    CHECK ok 37-plugins: plugin-containers: 4414:S (at most 1)
    WAIT ok 39-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 45-rect sel:embed
    WAIT ok 46-changed m
    CHECK ok 47-flash-rate: content 40,114-440,412: 3.0 s, flips 61 (20.3/s), changes 61 (20.3/s), reads 63, distinct 62, spacing median 39 p90 93 max 156 ms (wanted 5..100/s)
    WAIT ok 49-text down = [down 201 150]
    CHECK ok 50-plugins: plugin-containers: 5790:S (at most 1)
    CHECK ok 52-plugins: plugin-containers: 4414:S (at most 1)

