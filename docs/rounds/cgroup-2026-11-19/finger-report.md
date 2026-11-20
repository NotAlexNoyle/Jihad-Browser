# Finger suite report — 2026-11-19T21:35:55

Shells: enyo, mochi, mojo. Scripts: 10. 13330 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| enyo | flash-hostile-plugins | **pass** | 4 ok, 0 failed | hostile plugins: up (enyo) | cavekit-flash.md R10 |
| enyo | flash-input-keys | **pass** | 13 ok, 0 failed | CHECK ok 31-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused) | cavekit-flash.md R5 |
| enyo | flash-input-tap | **pass** | 12 ok, 0 failed | CHECK ok 22-number: n-up = 1 (wanted 1..1) | cavekit-flash.md R5 |
| enyo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,0-440,282: 3.0 s, flips 40 (13.3/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 66 p90 149 max 304 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| enyo | flash-life-cycles-game | **fail** | 6 ok, 8 failed | the session did not reach its end (rc 124); frames: kept/enyo-flash-life-cycles-game-18-launch_.jpg, kept/enyo-flash-life-cycles-game-19-wait-rect_.jpg, kept/enyo-flash-life-cycles-game-22-launch_.jpg, kept/enyo-flash-life-cycles-game-24-wait-rect_.jpg, kept/enyo-flash-life-cycles-game-26-wait-rect_.jpg, kept/enyo-flash-life-cycles-game-28-launch_.jpg, kept/enyo-flash-life-cycles-game-29-wait-rect_.jpg, kept/enyo-flash-life-cycles-game-31-launch_.jpg | cavekit-flash.md R10 |
| enyo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 16-sound: sound at the output sink: peak 2956 rms 2056 frames 45056 hz 440 env 2956,2950,2955,2943,2938,2931, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| enyo | flash-switch | **pass** | 9 ok, 0 failed | WAIT ok 27-line: [jihad-npapi] cpu boost release: up_threshold=95 sampling_rate=200000; frames: kept/enyo-flash-switch-off_.jpg | cavekit-flash.md R10 |
| enyo | flash-video-h264-360 | **fail** | 13 ok, 1 failed | CHECK FAIL 24-number: vendtime = [] (wanted 17.5..20.5); frames: kept/enyo-flash-video-h264-360-24-number_.jpg | cavekit-flash.md R8 |
| enyo | memory-guard-task | **pass** | 9 ok, 0 failed | WAIT ok 23-launch: load done | cavekit-device-headroom.md R1 |
| mochi | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| mochi | flash-hostile-plugins | **pass** | 4 ok, 0 failed | hostile plugins: up (mochi) | cavekit-flash.md R10 |
| mochi | flash-input-keys | **pass** | 13 ok, 0 failed | CHECK ok 31-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused) | cavekit-flash.md R5 |
| mochi | flash-input-tap | **pass** | 12 ok, 0 failed | CHECK ok 22-number: n-up = 1 (wanted 1..1) | cavekit-flash.md R5 |
| mochi | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,0-440,278: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 66 p90 121 max 236 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mochi | flash-life-cycles-game | **fail** | 6 ok, 8 failed | the session did not reach its end (rc 124); frames: kept/mochi-flash-life-cycles-game-18-launch_.jpg, kept/mochi-flash-life-cycles-game-19-wait-rect_.jpg, kept/mochi-flash-life-cycles-game-22-launch_.jpg, kept/mochi-flash-life-cycles-game-24-wait-rect_.jpg, kept/mochi-flash-life-cycles-game-26-wait-rect_.jpg, kept/mochi-flash-life-cycles-game-28-launch_.jpg, kept/mochi-flash-life-cycles-game-29-wait-rect_.jpg, kept/mochi-flash-life-cycles-game-31-launch_.jpg | cavekit-flash.md R10 |
| mochi | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 16-sound: sound at the output sink: peak 2955 rms 2059 frames 45056 hz 440 env 2955,2948,2938,2951,2938,2952, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mochi | flash-switch | **pass** | 9 ok, 0 failed | WAIT ok 27-line: [jihad-npapi] cpu boost release: up_threshold=95 sampling_rate=200000; frames: kept/mochi-flash-switch-off_.jpg | cavekit-flash.md R10 |
| mochi | flash-video-h264-360 | **pass** | 14 ok, 0 failed | CHECK ok 27-plugin: plugin-container 28192: alive (state S, cpu ticks 1360 to 1372) | cavekit-flash.md R8 |
| mochi | memory-guard-task | **pass** | 9 ok, 0 failed | WAIT ok 23-launch: load done | cavekit-device-headroom.md R1 |
| mojo | flash-background-card | **pass** | 8 ok, 0 failed | WAIT ok 25-text down = [down 101 100] | cavekit-flash.md R10 |
| mojo | flash-hostile-plugins | **pass** | 4 ok, 0 failed | hostile plugins: up (mojo) | cavekit-flash.md R10 |
| mojo | flash-input-keys | **pass** | 13 ok, 0 failed | CHECK ok 31-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused) | cavekit-flash.md R5 |
| mojo | flash-input-tap | **pass** | 12 ok, 0 failed | CHECK ok 22-number: n-up = 1 (wanted 1..1) | cavekit-flash.md R5 |
| mojo | flash-lane | **pass** | 7 ok, 0 failed | CHECK ok 18-flash-rate: content 40,0-440,275: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 67 p90 102 max 159 ms (wanted 0..4/s) | cavekit-flash.md R3 |
| mojo | flash-life-cycles-game | **fail** | 6 ok, 8 failed | the session did not reach its end (rc 124); frames: kept/mojo-flash-life-cycles-game-18-launch_.jpg, kept/mojo-flash-life-cycles-game-19-wait-rect_.jpg, kept/mojo-flash-life-cycles-game-22-launch_.jpg, kept/mojo-flash-life-cycles-game-24-wait-rect_.jpg, kept/mojo-flash-life-cycles-game-26-wait-rect_.jpg, kept/mojo-flash-life-cycles-game-28-launch_.jpg, kept/mojo-flash-life-cycles-game-29-wait-rect_.jpg, kept/mojo-flash-life-cycles-game-31-launch_.jpg | cavekit-flash.md R10 |
| mojo | flash-sound | **pass** | 8 ok, 0 failed | CHECK ok 16-sound: sound at the output sink: peak 2956 rms 2057 frames 45056 hz 440 env 2956,2939,2950,2955,2943,2917, the speaker amp on, the media volume 23, the pitch wanted 440 Hz | cavekit-engine-update.md R8 |
| mojo | flash-switch | **pass** | 9 ok, 0 failed | WAIT ok 27-line: [jihad-npapi] cpu boost release: up_threshold=95 sampling_rate=200000; frames: kept/mojo-flash-switch-off_.jpg | cavekit-flash.md R10 |
| mojo | flash-video-h264-360 | **fail** | 13 ok, 1 failed | CHECK FAIL 20-flash-rate: content 40,114-440,412: 10.0 s, flips 156 (15.6/s), changes 123 (12.3/s), reads 159, distinct 124, spacing median 48 p90 115 max 233 ms (wanted 13.4..40/s); frames: kept/mojo-flash-video-h264-360-20-flash-rate_.jpg | cavekit-flash.md R8 |
| mojo | memory-guard-task | **pass** | 9 ok, 0 failed | WAIT ok 23-launch: load done | cavekit-device-headroom.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (58883/293137782) jihad (start) running, process 3550
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: 
DEVICE ok job-mochi: (58943/889784289) jihad-mochi (start) running, process 2361
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: 
DEVICE ok job-mojo: (58953/386469917) jihad-mojo (start) running, process 30493
DEVICE ok daemons-mojo: one daemon
DEVICE ok hand-daemon-mojo: none
DEVICE ok hooks-mojo: none
DEVICE ok adapter-gates-mojo: none
DEVICE ok proxy-mojo: network.proxy.type unset
DEVICE ok history-mojo: browser.sessionhistory.max_entries the default
DEVICE ok cards-mojo: none
DEVICE ok audio-lib-mojo: the device's own
DEVICE ok look-mojo: 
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
DEVICE ok overall: 47% of /tmp used
```

## Every test's lines

### enyo / flash-background-card — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s, 5 content frames at +8
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,123-440,421: 3.0 s, flips 57 (19.0/s), changes 57 (19.0/s), reads 59, distinct 58, spacing median 44 p90 78 max 292 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,123-440,421: 2.0 s, flips 40 (20.0/s), changes 40 (20.0/s), reads 42, distinct 41, spacing median 42 p90 79 max 241 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### enyo / flash-hostile-plugins — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +20 s, 5 content frames at +20 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 15-rect sel:embed
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 19-probe-has: the probe's answer holds [clean]
    CHECK ok 20-probe-has: the probe's answer holds [libflashplayer.so]

### enyo / flash-input-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +2 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 15-text keydown = [keydown 65 97]
    WAIT ok 17-text keydown = [keydown 49 49]
    WAIT ok 19-text keydown = [keydown 32 32]
    CHECK ok 20-card-scroll: the card's scroll y 0 (want 0 within 5); the engine's 0
    WAIT ok 22-text keydown = [keydown 38 0]
    WAIT ok 24-text keydown = [keydown 39 0]
    WAIT ok 26-text keydown = [keydown 40 0]
    WAIT ok 28-text keydown = [keydown 37 0]
    CHECK ok 29-card-scroll: the card's scroll y 0 (want 0 within 5); the engine's 0
    CHECK ok 31-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)

### enyo / flash-input-tap — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +2 s, load done at +9 s, 13 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK ok 10-number: n-down = 1 (wanted 1..1)
    CHECK ok 11-number: n-up = 1 (wanted 1..1)
    CHECK ok 14-flash-at: the movie reported down 101,60 for stage 100,60 (within 3)
    CHECK ok 15-number: n-down = 2 (wanted 2..2)
    CHECK ok 16-number: n-up = 2 (wanted 2..2)
    WAIT ok 17-launch: load done
    WAIT ok 18-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 20-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK ok 21-number: n-down = 1 (wanted 1..1)
    CHECK ok 22-number: n-up = 1 (wanted 1..1)

### enyo / flash-lane — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +2 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,123-440,421: 3.0 s, flips 42 (14.0/s), changes 41 (13.7/s), reads 43, distinct 42, spacing median 67 p90 96 max 150 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,123-440,421: 3.0 s, flips 39 (13.0/s), changes 0 (0.0/s), reads 41, distinct 1, spacing median 67 p90 143 max 307 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,123-440,421: 3.0 s, flips 43 (14.3/s), changes 40 (13.3/s), reads 44, distinct 41, spacing median 67 p90 83 max 198 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 140
    CHECK ok 16-flash-rate: content 40,0-440,282: 3.0 s, flips 45 (15.0/s), changes 27 (9.0/s), reads 46, distinct 28, spacing median 67 p90 89 max 157 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,0-440,282: 3.0 s, flips 40 (13.3/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 66 p90 149 max 304 ms (wanted 0..4/s)

### enyo / flash-life-cycles-game — fail

    enyo card on http://192.168.1.245:8097/title/bloxorz: connected at +2 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_
    WAIT ok 11-rect m
    WAIT ok 12-launch: load done
    WAIT ok 14-rect m
    WAIT ok 16-rect m
    CHECK FAIL 18-launch: no load done for http://192.168.1.245:8097/title/bloxorz
    CHECK FAIL 19-wait-rect: no element m with a size within the bound
    CHECK ok 20-plugins: plugin-containers: none (at most 1)
    CHECK FAIL 22-launch: no load done for about:blank
    CHECK FAIL 24-wait-rect: no element m with a size within the bound
    CHECK FAIL 26-wait-rect: no element m with a size within the bound
    CHECK FAIL 28-launch: no load done for http://192.168.1.245:8097/title/bloxorz
    CHECK FAIL 29-wait-rect: no element m with a size within the bound
    CHECK ok 30-plugins: plugin-containers: none (at most 1)
    CHECK FAIL 31-launch: no load done for about:blank

### enyo / flash-sound — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +8 s, 24 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 9-rect sel:embed
    CHECK ok 10-audio: the movie's audio: open running audible
    CHECK ok 11-sound: sound at the output sink: peak 31144 rms 21986 frames 45056 hz 440 env 31137,31144,31137,31135,31133,31128, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 12-launch: load done
    CHECK ok 13-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 14-launch: load done
    WAIT ok 15-text status = [playing]
    CHECK ok 16-sound: sound at the output sink: peak 2956 rms 2056 frames 45056 hz 440 env 2956,2950,2955,2943,2938,2931, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### enyo / flash-switch — pass

    enyo card on http://192.168.1.245:8097/title/bloxorz: connected at +2 s, load done at +6 s, 6 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_C
    CHECK ok 15-quiet: no line InstantiatePluginInstance rv=0x0 for 6 s
    WAIT ok 16-content m
    CHECK ok 19-probe-has: the probe's answer holds [noflash]
    WAIT ok 22-rect m
    WAIT ok 23-content m
    WAIT ok 24-changed m
    WAIT ok 25-content m
    WAIT ok 26-launch: load done
    WAIT ok 27-line: [jihad-npapi] cpu boost release: up_threshold=95 sampling_rate=200000

### enyo / flash-video-h264-360 — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +2 s, load done at +9 s, 8 content frames at +9 s; th
    WAIT ok 13-text vmeta = [vmeta codec=7 w=640 h=360 d=20.025]
    WAIT ok 14-text video = [video t=4.441 dropped=2 fps=49.3421052631579]
    CHECK ok 15-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 16-flash-drawn: drawn: region 40,123-440,421: colours 3870 hash d15f7354 rows 298 uniform 0 light none blue 123-420
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 19-sound: sound at the output sink: peak 3902 rms 2750 frames 45056 hz 440 env 3895,3902,3894,3898,3897,3893, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 20-flash-rate: content 40,123-440,421: 10.0 s, flips 202 (20.2/s), changes 151 (15.1/s), reads 205, distinct 152, spacing median 38 p90 90 max 306 ms (wanted 13.4..40/s)
    CHECK ok 21-flash-drawn: drawn: region 40,123-440,421: colours 3903 hash a820d9b9 rows 298 uniform 0 light none blue 123-420
    WAIT ok 22-text vend = [vend NetStream.Play.Stop t=20.01 after video t=20.01 dropped=56 fps=34.01360544217687]
    CHECK ok 23-audio-watched: the audio watched: 13 readings over 13 s, all running, the stream the plugin's
    CHECK FAIL 24-number: vendtime = [] (wanted 17.5..20.5)
    CHECK ok 25-number: venddropped = 56 (wanted 0..288)
    CHECK ok 26-flash-drawn: drawn: region 40,123-440,421: colours 3903 hash a820d9b9 rows 298 uniform 0 light none blue 123-420
    CHECK ok 27-plugin: plugin-container 28651: alive (state S, cpu ticks 1334 to 1345)

### enyo / memory-guard-task — pass

    enyo card on http://192.168.1.245:8077/jihad-colors.html: connected at +2 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_G
    WAIT ok 15-launch: load done
    WAIT ok 16-line: [jihad-bs] memory guard (thread): this daemon 472296 kB, its players 0 kB (budget 470184), 25728 kB free (floor 65536): stopping the running content script, the page to be stopped
    WAIT ok 17-line: [jihad-bs] memory guard: the running content script stopped
    WAIT ok 18-line: [jihad-bs] memory shed: a page stopped
    WAIT ok 19-url: about:stopped?url=http%3A%2F%2F192.168.1.245%3A8077%2Fjihad-memhog.html%3Fmb%3D750%26rate%3D12%26task%3D1
    WAIT ok 20-rect sel:#link
    CHECK ok 21-text-has: sel:#where = [http://192.168.1.245:8077/jihad-memhog.html?mb=750&rate=12&task=1] holds [jihad-memhog.html]
    CHECK ok 22-gpu-calm: no new GPU fault in the kernel's log (0 lines, 0 at the start)
    WAIT ok 23-launch: load done

### mochi / flash-background-card — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +3 s, load done at +10 s, 4 content frames at 
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,119-440,417: 3.0 s, flips 61 (20.3/s), changes 61 (20.3/s), reads 62, distinct 62, spacing median 42 p90 94 max 193 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,119-440,417: 2.0 s, flips 45 (22.5/s), changes 45 (22.5/s), reads 46, distinct 46, spacing median 43 p90 66 max 102 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### mochi / flash-hostile-plugins — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +19 s, 9 content frames at +19 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 15-rect sel:embed
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 19-probe-has: the probe's answer holds [clean]
    CHECK ok 20-probe-has: the probe's answer holds [libflashplayer.so]

### mochi / flash-input-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +1 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off the main thread (the express lane) 
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 15-text keydown = [keydown 65 97]
    WAIT ok 17-text keydown = [keydown 49 49]
    WAIT ok 19-text keydown = [keydown 32 32]
    CHECK ok 20-card-scroll: the card's scroll y 0 (want 0 within 5); the engine's 0
    WAIT ok 22-text keydown = [keydown 38 0]
    WAIT ok 24-text keydown = [keydown 39 0]
    WAIT ok 26-text keydown = [keydown 40 0]
    WAIT ok 28-text keydown = [keydown 37 0]
    CHECK ok 29-card-scroll: the card's scroll y 0 (want 0 within 5); the engine's 0
    CHECK ok 31-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)

### mochi / flash-input-tap — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK ok 10-number: n-down = 1 (wanted 1..1)
    CHECK ok 11-number: n-up = 1 (wanted 1..1)
    CHECK ok 14-flash-at: the movie reported down 101,60 for stage 100,60 (within 3)
    CHECK ok 15-number: n-down = 2 (wanted 2..2)
    CHECK ok 16-number: n-up = 2 (wanted 2..2)
    WAIT ok 17-launch: load done
    WAIT ok 18-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 20-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK ok 21-number: n-down = 1 (wanted 1..1)
    CHECK ok 22-number: n-up = 1 (wanted 1..1)

### mochi / flash-lane — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +8 s, 10 content frames at +8 s; the GPU path, frames off 
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,119-440,417: 3.0 s, flips 43 (14.3/s), changes 41 (13.7/s), reads 45, distinct 42, spacing median 67 p90 112 max 208 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,119-440,417: 3.0 s, flips 41 (13.7/s), changes 0 (0.0/s), reads 42, distinct 1, spacing median 67 p90 125 max 161 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,119-440,417: 3.0 s, flips 43 (14.3/s), changes 42 (14.0/s), reads 44, distinct 43, spacing median 68 p90 91 max 161 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 140
    CHECK ok 16-flash-rate: content 40,0-440,278: 3.0 s, flips 44 (14.7/s), changes 29 (9.7/s), reads 45, distinct 30, spacing median 66 p90 74 max 185 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,0-440,278: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 44, distinct 1, spacing median 66 p90 121 max 236 ms (wanted 0..4/s)

### mochi / flash-life-cycles-game — fail

    mochi card on http://192.168.1.245:8097/title/bloxorz: connected at +1 s, load done at +8 s, 26 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    WAIT ok 11-rect m
    WAIT ok 12-launch: load done
    WAIT ok 14-rect m
    WAIT ok 16-rect m
    CHECK FAIL 18-launch: no load done for http://192.168.1.245:8097/title/bloxorz
    CHECK FAIL 19-wait-rect: no element m with a size within the bound
    CHECK ok 20-plugins: plugin-containers: none (at most 1)
    CHECK FAIL 22-launch: no load done for about:blank
    CHECK FAIL 24-wait-rect: no element m with a size within the bound
    CHECK FAIL 26-wait-rect: no element m with a size within the bound
    CHECK FAIL 28-launch: no load done for http://192.168.1.245:8097/title/bloxorz
    CHECK FAIL 29-wait-rect: no element m with a size within the bound
    CHECK ok 30-plugins: plugin-containers: none (at most 1)
    CHECK FAIL 31-launch: no load done for about:blank

### mochi / flash-sound — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +3 s, load done at +9 s, 13 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 9-rect sel:embed
    CHECK ok 10-audio: the movie's audio: open running audible
    CHECK ok 11-sound: sound at the output sink: peak 31141 rms 21985 frames 45056 hz 440 env 31131,31133,31137,31141,31134,31133, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 12-launch: load done
    CHECK ok 13-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 14-launch: load done
    WAIT ok 15-text status = [playing]
    CHECK ok 16-sound: sound at the output sink: peak 2955 rms 2059 frames 45056 hz 440 env 2955,2948,2938,2951,2938,2952, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mochi / flash-switch — pass

    mochi card on http://192.168.1.245:8097/title/bloxorz: connected at +2 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_
    CHECK ok 15-quiet: no line InstantiatePluginInstance rv=0x0 for 6 s
    WAIT ok 16-content m
    CHECK ok 19-probe-has: the probe's answer holds [noflash]
    WAIT ok 22-rect m
    WAIT ok 23-content m
    WAIT ok 24-changed m
    WAIT ok 25-content m
    WAIT ok 26-launch: load done
    WAIT ok 27-line: [jihad-npapi] cpu boost release: up_threshold=95 sampling_rate=200000

### mochi / flash-video-h264-360 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +1 s, load done at +8 s, 6 content frames at +8 s; t
    WAIT ok 13-text vmeta = [vmeta codec=7 w=640 h=360 d=20.025]
    WAIT ok 14-text video = [video t=1.097 dropped=0 fps=61.47540983606557]
    CHECK ok 15-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 16-flash-drawn: drawn: region 40,119-440,417: colours 3421 hash 757f9245 rows 298 uniform 0 light none blue 119-416
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 19-sound: sound at the output sink: peak 3898 rms 2750 frames 45056 hz 440 env 3896,3896,3895,3898,3895,3893, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK ok 20-flash-rate: content 40,119-440,417: 10.0 s, flips 184 (18.4/s), changes 146 (14.6/s), reads 190, distinct 147, spacing median 39 p90 99 max 265 ms (wanted 13.4..40/s)
    CHECK ok 21-flash-drawn: drawn: region 40,119-440,417: colours 3852 hash e16d52a0 rows 298 uniform 0 light none blue 119-416
    WAIT ok 22-text vend = [vend NetStream.Play.Stop t=20.01 after video t=19.775 dropped=42 fps=59.28853754940712]
    CHECK ok 23-audio-watched: the audio watched: 14 readings over 14 s, all running, the stream the plugin's
    CHECK ok 24-number: vendtime = 19.775 (wanted 17.5..20.5)
    CHECK ok 25-number: venddropped = 42 (wanted 0..288)
    CHECK ok 26-flash-drawn: drawn: region 40,119-440,417: colours 3838 hash ce6bb7c2 rows 298 uniform 0 light none blue 119-416
    CHECK ok 27-plugin: plugin-container 28192: alive (state S, cpu ticks 1360 to 1372)

### mochi / memory-guard-task — pass

    mochi card on http://192.168.1.245:8077/jihad-colors.html: connected at +1 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 15-launch: load done
    WAIT ok 16-line: [jihad-bs] memory guard (thread): this daemon 487312 kB, its players 0 kB (budget 470184), 23940 kB free (floor 65536): stopping the running content script, the page to be stopped
    WAIT ok 17-line: [jihad-bs] memory guard: the running content script stopped
    WAIT ok 18-line: [jihad-bs] memory shed: a page stopped
    WAIT ok 19-url: about:stopped?url=http%3A%2F%2F192.168.1.245%3A8077%2Fjihad-memhog.html%3Fmb%3D750%26rate%3D12%26task%3D1
    WAIT ok 20-rect sel:#link
    CHECK ok 21-text-has: sel:#where = [http://192.168.1.245:8077/jihad-memhog.html?mb=750&rate=12&task=1] holds [jihad-memhog.html]
    CHECK ok 22-gpu-calm: no new GPU fault in the kernel's log (0 lines, 0 at the start)
    WAIT ok 23-launch: load done

### mojo / flash-background-card — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +10 s, 8 content frames at +
    WAIT ok 14-rect sel:embed
    CHECK ok 15-flash-rate: content 40,114-440,412: 3.0 s, flips 53 (17.7/s), changes 53 (17.7/s), reads 55, distinct 54, spacing median 45 p90 86 max 310 ms (wanted 5..100/s)
    WAIT ok 17-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    CHECK ok 19-quiet: no line painted shmid for 4 s
    WAIT ok 21-changed m
    CHECK ok 22-flash-rate: content 40,114-440,412: 2.0 s, flips 40 (20.0/s), changes 40 (20.0/s), reads 42, distinct 41, spacing median 45 p90 60 max 222 ms (wanted 5..100/s)
    WAIT ok 23-line: [jihad-npapi] cpu boost acquire (a card in front again): up_threshold 95->40 sampling_rate 200000->50000
    WAIT ok 25-text down = [down 101 100]

### mojo / flash-hostile-plugins — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +1 s, load done at +18 s, 16 content frames at +18 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 15-rect sel:embed
    CHECK ok 16-audio: the movie's audio: open running audible
    CHECK ok 19-probe-has: the probe's answer holds [clean]
    CHECK ok 20-probe-has: the probe's answer holds [libflashplayer.so]

### mojo / flash-input-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 15-text keydown = [keydown 65 97]
    WAIT ok 17-text keydown = [keydown 49 49]
    WAIT ok 19-text keydown = [keydown 32 32]
    CHECK ok 20-card-scroll: the card's scroll y 0 (want 0 within 5); the engine's 0
    WAIT ok 22-text keydown = [keydown 38 0]
    WAIT ok 24-text keydown = [keydown 39 0]
    WAIT ok 26-text keydown = [keydown 40 0]
    WAIT ok 28-text keydown = [keydown 37 0]
    CHECK ok 29-card-scroll: the card's scroll y 0 (want 0 within 5); the engine's 0
    CHECK ok 31-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)

### mojo / flash-input-tap — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2: connected at +1 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (t
    WAIT ok 7-text ready = [ready avm2 ver=WEB 10,3,185,65 stage=400x300 ei=true]
    CHECK ok 9-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK ok 10-number: n-down = 1 (wanted 1..1)
    CHECK ok 11-number: n-up = 1 (wanted 1..1)
    CHECK ok 14-flash-at: the movie reported down 101,60 for stage 100,60 (within 3)
    CHECK ok 15-number: n-down = 2 (wanted 2..2)
    CHECK ok 16-number: n-up = 2 (wanted 2..2)
    WAIT ok 17-launch: load done
    WAIT ok 18-text ready = [ready avm1 ver=WEB 10,3,185,65 stage=400x300]
    CHECK ok 20-flash-at: the movie reported down 201,150 for stage 200,150 (within 3)
    CHECK ok 21-number: n-down = 1 (wanted 1..1)
    CHECK ok 22-number: n-up = 1 (wanted 1..1)

### mojo / flash-lane — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=jihad-plant-rate15.swf&w=400&h=300&over=1: connected at +1 s, load done at +7 s, 15 content frames at +7 s; the GPU path, frames off t
    WAIT ok 7-rect toggle
    CHECK ok 9-flash-rate: content 40,114-440,412: 3.0 s, flips 44 (14.7/s), changes 41 (13.7/s), reads 45, distinct 42, spacing median 67 p90 82 max 150 ms (wanted 8..100/s)
    CHECK ok 11-flash-rate: content 40,114-440,412: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 67 p90 102 max 193 ms (wanted 0..4/s)
    CHECK ok 13-flash-rate: content 40,114-440,412: 3.0 s, flips 45 (15.0/s), changes 43 (14.3/s), reads 46, distinct 44, spacing median 67 p90 92 max 149 ms (wanted 8..100/s)
    WAIT ok 15-settled: the card's scroll 0 93
    CHECK ok 16-flash-rate: content 40,0-440,275: 3.0 s, flips 44 (14.7/s), changes 36 (12.0/s), reads 45, distinct 37, spacing median 67 p90 86 max 148 ms (wanted 8..100/s)
    CHECK ok 18-flash-rate: content 40,0-440,275: 3.0 s, flips 42 (14.0/s), changes 0 (0.0/s), reads 43, distinct 1, spacing median 67 p90 102 max 159 ms (wanted 0..4/s)

### mojo / flash-life-cycles-game — fail

    mojo card on http://192.168.1.245:8097/title/bloxorz: connected at +1 s, load done at +6 s, 10 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_
    WAIT ok 11-rect m
    WAIT ok 12-launch: load done
    WAIT ok 14-rect m
    WAIT ok 16-rect m
    CHECK FAIL 18-launch: no load done for http://192.168.1.245:8097/title/bloxorz
    CHECK FAIL 19-wait-rect: no element m with a size within the bound
    CHECK ok 20-plugins: plugin-containers: none (at most 1)
    CHECK FAIL 22-launch: no load done for about:blank
    CHECK FAIL 24-wait-rect: no element m with a size within the bound
    CHECK FAIL 26-wait-rect: no element m with a size within the bound
    CHECK FAIL 28-launch: no load done for http://192.168.1.245:8097/title/bloxorz
    CHECK FAIL 29-wait-rect: no element m with a size within the bound
    CHECK ok 30-plugins: plugin-containers: none (at most 1)
    CHECK FAIL 31-launch: no load done for about:blank

### mojo / flash-sound — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-tone.html: connected at +2 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 9-rect sel:embed
    CHECK ok 10-audio: the movie's audio: open running audible
    CHECK ok 11-sound: sound at the output sink: peak 31141 rms 21987 frames 45056 hz 440 env 31141,31134,31136,31138,31133,31128, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    WAIT ok 12-launch: load done
    CHECK ok 13-sound: no sound at the output sink: peak 0 rms 0 frames 45056 hz 0 env 0,0,0,0,0,0
    WAIT ok 14-launch: load done
    WAIT ok 15-text status = [playing]
    CHECK ok 16-sound: sound at the output sink: peak 2956 rms 2057 frames 45056 hz 440 env 2956,2939,2950,2955,2943,2917, the speaker amp on, the media volume 23, the pitch wanted 440 Hz

### mojo / flash-switch — pass

    mojo card on http://192.168.1.245:8097/title/bloxorz: connected at +1 s, load done at +6 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_C
    CHECK ok 15-quiet: no line InstantiatePluginInstance rv=0x0 for 6 s
    WAIT ok 16-content m
    CHECK ok 19-probe-has: the probe's answer holds [noflash]
    WAIT ok 22-rect m
    WAIT ok 23-content m
    WAIT ok 24-changed m
    WAIT ok 25-content m
    WAIT ok 26-launch: load done
    WAIT ok 27-line: [jihad-npapi] cpu boost release: up_threshold=95 sampling_rate=200000

### mojo / flash-video-h264-360 — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-h264-360.flv: connected at +1 s, load done at +7 s, 7 content frames at +7 s; th
    WAIT ok 13-text vmeta = [vmeta codec=7 w=640 h=360 d=20.025]
    WAIT ok 14-text video = [video t=2.403 dropped=2 fps=69.76744186046511]
    CHECK ok 15-decoder: the kernel's video decoder: no arena fault in the last two minutes
    CHECK ok 16-flash-drawn: drawn: region 40,114-440,412: colours 3174 hash f2ea9152 rows 298 uniform 0 light none blue 114-411
    CHECK ok 17-audio: the movie's audio: open running audible
    CHECK ok 19-sound: sound at the output sink: peak 3897 rms 2750 frames 45056 hz 440 env 3896,3896,3896,3897,3895,3893, the speaker amp on, the media volume 23, the pitch wanted 440 Hz
    CHECK FAIL 20-flash-rate: content 40,114-440,412: 10.0 s, flips 156 (15.6/s), changes 123 (12.3/s), reads 159, distinct 124, spacing median 48 p90 115 max 233 ms (wanted 13.4..40/s)
    CHECK ok 21-flash-drawn: drawn: region 40,114-440,412: colours 3385 hash 4463769e rows 298 uniform 0 light none blue 114-411
    WAIT ok 22-text vend = [vend NetStream.Play.Stop t=19.983 after video t=19.67 dropped=49 fps=67.26457399103138]
    CHECK ok 23-audio-watched: the audio watched: 13 readings over 14 s, all running, the stream the plugin's
    CHECK ok 24-number: vendtime = 19.67 (wanted 17.5..20.5)
    CHECK ok 25-number: venddropped = 49 (wanted 0..288)
    CHECK ok 26-flash-drawn: drawn: region 40,114-440,412: colours 3673 hash 65c3959e rows 298 uniform 0 light none blue 114-411
    CHECK ok 27-plugin: plugin-container 23811: alive (state S, cpu ticks 1237 to 1247)

### mojo / memory-guard-task — pass

    mojo card on http://192.168.1.245:8077/jihad-colors.html: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_G
    WAIT ok 15-launch: load done
    WAIT ok 16-line: [jihad-bs] memory guard (thread): this daemon 482220 kB, its players 0 kB (budget 470184), 27424 kB free (floor 65536): stopping the running content script, the page to be stopped
    WAIT ok 17-line: [jihad-bs] memory guard: the running content script stopped
    WAIT ok 18-line: [jihad-bs] memory shed: a page stopped
    WAIT ok 19-url: about:stopped?url=http%3A%2F%2F192.168.1.245%3A8077%2Fjihad-memhog.html%3Fmb%3D750%26rate%3D12%26task%3D1
    WAIT ok 20-rect sel:#link
    CHECK ok 21-text-has: sel:#where = [http://192.168.1.245:8077/jihad-memhog.html?mb=750&rate=12&task=1] holds [jihad-memhog.html]
    CHECK ok 22-gpu-calm: no new GPU fault in the kernel's log (0 lines, 0 at the start)
    WAIT ok 23-launch: load done

