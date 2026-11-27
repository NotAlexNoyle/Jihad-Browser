# Finger suite report — 2026-11-27T12:23:40

Shells: enyo, mochi, mojo. Scripts: 2. 785 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-focus-field | **pass** | 12 ok, 0 failed | CHECK ok 33-plugin: plugin-container 31288: alive (state S, cpu ticks 1133 to 1210) | cavekit-flash.md R10 |
| enyo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 2947: alive (state R, cpu ticks 2782 to 2908); frames: kept/enyo-flash-two-cards-second_.jpg, kept/enyo-flash-two-cards-cardview_-screen.jpg, kept/enyo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mochi | flash-focus-field | **pass** | 12 ok, 0 failed | CHECK ok 33-plugin: plugin-container 7745: alive (state S, cpu ticks 1224 to 1304) | cavekit-flash.md R10 |
| mochi | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 11606: alive (state R, cpu ticks 2751 to 2883); frames: kept/mochi-flash-two-cards-second_.jpg, kept/mochi-flash-two-cards-cardview_-screen.jpg, kept/mochi-flash-two-cards-first_.jpg | cavekit-flash.md R10 |
| mojo | flash-focus-field | **pass** | 12 ok, 0 failed | CHECK ok 33-plugin: plugin-container 16416: alive (state R, cpu ticks 1263 to 1345) | cavekit-flash.md R10 |
| mojo | flash-two-cards | **pass** | 21 ok, 0 failed | CHECK ok 52-plugin: plugin-container 20245: alive (state S, cpu ticks 3039 to 3163); frames: kept/mojo-flash-two-cards-second_.jpg, kept/mojo-flash-two-cards-cardview_-screen.jpg, kept/mojo-flash-two-cards-first_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (138799/889570447) jihad (start) running, process 6376
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (138812/598574742) jihad-mochi (start) running, process 14889
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (138826/582048073) jihad-mojo (start) running, process 23621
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

### enyo / flash-focus-field — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=3&movie=avm2&clip=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s, 6 content f
    WAIT ok 17-rect sel:embed
    CHECK ok 18-flash-rate: content 40,123-440,421: 3.0 s, flips 66 (22.0/s), changes 65 (21.7/s), reads 68, distinct 65, spacing median 35 p90 85 max 273 ms (wanted 12..100/s)
    WAIT ok 20-text down = [down 101 100]
    CHECK ok 21-flash-rate: content 40,123-440,421: 3.0 s, flips 78 (26.0/s), changes 62 (20.7/s), reads 79, distinct 61, spacing median 31 p90 77 max 132 ms (wanted 12..100/s)
    CHECK ok 23-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 25-text pfv = [pf ab]
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 28-flash-rate: content 40,123-440,421: 5.0 s, flips 118 (23.6/s), changes 118 (23.6/s), reads 119, distinct 117, spacing median 39 p90 86 max 149 ms (wanted 12..100/s)
    CHECK ok 29-audio: the movie's audio: open running audible
    CHECK ok 31-number: n-down = 2 (wanted 2..2)
    CHECK ok 32-flash-rate: content 40,123-440,421: 3.0 s, flips 66 (22.0/s), changes 55 (18.3/s), reads 68, distinct 56, spacing median 33 p90 75 max 301 ms (wanted 12..100/s)
    CHECK ok 33-plugin: plugin-container 31288: alive (state S, cpu ticks 1133 to 1210)

### enyo / flash-two-cards — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s, 8 content frames at +8
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,123-440,421: 3.0 s, flips 66 (22.0/s), changes 65 (21.7/s), reads 68, distinct 66, spacing median 40 p90 73 max 207 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 2947:S (at most 1)
    CHECK ok 23-flash-rate: content 40,123-440,421: 3.0 s, flips 44 (14.7/s), changes 44 (14.7/s), reads 45, distinct 45, spacing median 53 p90 127 max 182 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,123-440,421: 3.0 s, flips 45 (15.0/s), changes 45 (15.0/s), reads 46, distinct 46, spacing median 55 p90 110 max 136 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 2947:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,123-440,421: 3.0 s, flips 45 (15.0/s), changes 45 (15.0/s), reads 46, distinct 46, spacing median 53 p90 110 max 172 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 2947:S (at most 1)
    CHECK ok 52-plugin: plugin-container 2947: alive (state R, cpu ticks 2782 to 2908)

### mochi / flash-focus-field — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=3&movie=avm2&clip=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 6 content 
    WAIT ok 17-rect sel:embed
    CHECK ok 18-flash-rate: content 40,119-440,417: 3.0 s, flips 62 (20.7/s), changes 61 (20.3/s), reads 63, distinct 62, spacing median 38 p90 89 max 187 ms (wanted 12..100/s)
    WAIT ok 20-text down = [down 101 100]
    CHECK ok 21-flash-rate: content 40,119-440,417: 3.0 s, flips 58 (19.3/s), changes 57 (19.0/s), reads 59, distinct 58, spacing median 43 p90 100 max 195 ms (wanted 12..100/s)
    CHECK ok 23-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 25-text pfv = [pf ab]
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 28-flash-rate: content 40,119-440,417: 5.0 s, flips 116 (23.2/s), changes 116 (23.2/s), reads 117, distinct 117, spacing median 37 p90 88 max 154 ms (wanted 12..100/s)
    CHECK ok 29-audio: the movie's audio: open running audible
    CHECK ok 31-number: n-down = 2 (wanted 2..2)
    CHECK ok 32-flash-rate: content 40,119-440,417: 3.0 s, flips 65 (21.7/s), changes 64 (21.3/s), reads 66, distinct 64, spacing median 33 p90 92 max 166 ms (wanted 12..100/s)
    CHECK ok 33-plugin: plugin-container 7745: alive (state S, cpu ticks 1224 to 1304)

### mochi / flash-two-cards — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s, 11 content frames at 
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,119-440,417: 3.0 s, flips 56 (18.7/s), changes 56 (18.7/s), reads 58, distinct 57, spacing median 43 p90 90 max 229 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 11606:S (at most 1)
    CHECK ok 23-flash-rate: content 40,119-440,417: 3.0 s, flips 34 (11.3/s), changes 32 (10.7/s), reads 35, distinct 33, spacing median 81 p90 146 max 178 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,119-440,417: 3.0 s, flips 44 (14.7/s), changes 44 (14.7/s), reads 47, distinct 45, spacing median 48 p90 100 max 274 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 11606:S (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,119-440,417: 3.0 s, flips 42 (14.0/s), changes 41 (13.7/s), reads 43, distinct 42, spacing median 61 p90 114 max 165 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 11606:S (at most 1)
    CHECK ok 52-plugin: plugin-container 11606: alive (state R, cpu ticks 2751 to 2883)

### mojo / flash-focus-field — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=3&movie=avm2&clip=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 9 content f
    WAIT ok 17-rect sel:embed
    CHECK ok 18-flash-rate: content 40,114-440,412: 3.0 s, flips 57 (19.0/s), changes 56 (18.7/s), reads 58, distinct 57, spacing median 43 p90 116 max 125 ms (wanted 12..100/s)
    WAIT ok 20-text down = [down 101 100]
    CHECK ok 21-flash-rate: content 40,114-440,412: 3.0 s, flips 59 (19.7/s), changes 58 (19.3/s), reads 61, distinct 59, spacing median 43 p90 95 max 223 ms (wanted 12..100/s)
    CHECK ok 23-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 25-text pfv = [pf ab]
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 28-flash-rate: content 40,114-440,412: 5.0 s, flips 114 (22.8/s), changes 113 (22.6/s), reads 115, distinct 113, spacing median 34 p90 91 max 142 ms (wanted 12..100/s)
    CHECK ok 29-audio: the movie's audio: open running audible
    CHECK ok 31-number: n-down = 2 (wanted 2..2)
    CHECK ok 32-flash-rate: content 40,114-440,412: 3.0 s, flips 66 (22.0/s), changes 66 (22.0/s), reads 67, distinct 64, spacing median 40 p90 70 max 171 ms (wanted 12..100/s)
    CHECK ok 33-plugin: plugin-container 16416: alive (state R, cpu ticks 1263 to 1345)

### mojo / flash-two-cards — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +7 s, 7 content frames at +7
    WAIT ok 18-rect sel:embed
    CHECK ok 19-flash-rate: content 40,114-440,412: 3.0 s, flips 60 (20.0/s), changes 60 (20.0/s), reads 62, distinct 60, spacing median 40 p90 74 max 349 ms (wanted 5..100/s)
    WAIT ok 20-card-second: load done
    WAIT ok 21-rect sel:embed
    CHECK ok 22-plugins: plugin-containers: 20245:S (at most 1)
    CHECK ok 23-flash-rate: content 40,114-440,412: 3.0 s, flips 37 (12.3/s), changes 37 (12.3/s), reads 39, distinct 38, spacing median 69 p90 127 max 206 ms (wanted 2..100/s)
    WAIT ok 25-text down = [down 101 100]
    WAIT ok 28-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 33-rect sel:embed
    WAIT ok 34-changed m
    CHECK ok 35-flash-rate: content 40,114-440,412: 3.0 s, flips 49 (16.3/s), changes 44 (14.7/s), reads 50, distinct 45, spacing median 46 p90 104 max 189 ms (wanted 5..100/s)
    WAIT ok 37-text down = [down 101 100]
    CHECK ok 38-audio: the movie's audio: open running audible
    CHECK ok 39-plugins: plugin-containers: 20245:R (at most 1)
    WAIT ok 42-line: [jihad-npapi] cpu boost release (every card in the background): up_threshold=95 sampling_rate=200000
    WAIT ok 46-rect sel:embed
    WAIT ok 47-changed m
    CHECK ok 48-flash-rate: content 40,114-440,412: 3.0 s, flips 49 (16.3/s), changes 49 (16.3/s), reads 51, distinct 50, spacing median 47 p90 88 max 376 ms (wanted 5..100/s)
    WAIT ok 50-text down = [down 201 150]
    CHECK ok 51-plugins: plugin-containers: 20245:S (at most 1)
    CHECK ok 52-plugin: plugin-container 20245: alive (state S, cpu ticks 3039 to 3163)

