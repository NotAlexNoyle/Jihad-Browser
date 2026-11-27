# Finger suite report — 2026-11-27T11:05:32

Shells: enyo, mochi, mojo. Scripts: 1. 306 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-focus-field | **pass** | 12 ok, 0 failed | CHECK ok 33-plugin: plugin-container 8711: alive (state R, cpu ticks 1095 to 1176) | cavekit-flash.md R10 |
| mochi | flash-focus-field | **pass** | 12 ok, 0 failed | CHECK ok 33-plugin: plugin-container 12615: alive (state S, cpu ticks 1142 to 1221) | cavekit-flash.md R10 |
| mojo | flash-focus-field | **pass** | 12 ok, 0 failed | CHECK ok 33-plugin: plugin-container 16373: alive (state R, cpu ticks 1127 to 1211) | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (133653/196669223) jihad (start) running, process 11202
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (133659/4507888) jihad-mochi (start) running, process 15024
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (133665/566831145) jihad-mojo (start) running, process 18820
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=3&movie=avm2&clip=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 12 content 
    WAIT ok 17-rect sel:embed
    CHECK ok 18-flash-rate: content 40,123-440,421: 3.0 s, flips 59 (19.7/s), changes 58 (19.3/s), reads 60, distinct 59, spacing median 41 p90 106 max 142 ms (wanted 12..100/s)
    WAIT ok 20-text down = [down 101 100]
    CHECK ok 21-flash-rate: content 40,123-440,421: 3.0 s, flips 70 (23.3/s), changes 60 (20.0/s), reads 71, distinct 61, spacing median 35 p90 82 max 170 ms (wanted 12..100/s)
    CHECK ok 23-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 25-text pfv = [pf ab]
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 28-flash-rate: content 40,123-440,421: 5.0 s, flips 114 (22.8/s), changes 114 (22.8/s), reads 115, distinct 114, spacing median 34 p90 88 max 181 ms (wanted 12..100/s)
    CHECK ok 29-audio: the movie's audio: open running audible
    CHECK ok 31-number: n-down = 2 (wanted 2..2)
    CHECK ok 32-flash-rate: content 40,123-440,421: 3.0 s, flips 64 (21.3/s), changes 49 (16.3/s), reads 66, distinct 49, spacing median 27 p90 93 max 145 ms (wanted 12..100/s)
    CHECK ok 33-plugin: plugin-container 8711: alive (state R, cpu ticks 1095 to 1176)

### mochi / flash-focus-field — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=3&movie=avm2&clip=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +9 s, 9 content 
    WAIT ok 17-rect sel:embed
    CHECK ok 18-flash-rate: content 40,119-440,417: 3.0 s, flips 63 (21.0/s), changes 62 (20.7/s), reads 65, distinct 62, spacing median 42 p90 79 max 236 ms (wanted 12..100/s)
    WAIT ok 20-text down = [down 101 100]
    CHECK ok 21-flash-rate: content 40,119-440,417: 3.0 s, flips 71 (23.7/s), changes 71 (23.7/s), reads 72, distinct 71, spacing median 33 p90 79 max 131 ms (wanted 12..100/s)
    CHECK ok 23-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 25-text pfv = [pf ab]
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 28-flash-rate: content 40,119-440,417: 5.0 s, flips 108 (21.6/s), changes 106 (21.2/s), reads 109, distinct 106, spacing median 38 p90 88 max 161 ms (wanted 12..100/s)
    CHECK ok 29-audio: the movie's audio: open running audible
    CHECK ok 31-number: n-down = 2 (wanted 2..2)
    CHECK ok 32-flash-rate: content 40,119-440,417: 3.0 s, flips 64 (21.3/s), changes 61 (20.3/s), reads 65, distinct 62, spacing median 39 p90 97 max 137 ms (wanted 12..100/s)
    CHECK ok 33-plugin: plugin-container 12615: alive (state S, cpu ticks 1142 to 1221)

### mojo / flash-focus-field — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=3&movie=avm2&clip=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +8 s, 10 content 
    WAIT ok 17-rect sel:embed
    CHECK ok 18-flash-rate: content 40,114-440,412: 3.0 s, flips 67 (22.3/s), changes 67 (22.3/s), reads 68, distinct 68, spacing median 38 p90 92 max 133 ms (wanted 12..100/s)
    WAIT ok 20-text down = [down 101 100]
    CHECK ok 21-flash-rate: content 40,114-440,412: 3.0 s, flips 64 (21.3/s), changes 64 (21.3/s), reads 66, distinct 65, spacing median 39 p90 79 max 302 ms (wanted 12..100/s)
    CHECK ok 23-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 25-text pfv = [pf ab]
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 28-flash-rate: content 40,114-440,412: 5.0 s, flips 103 (20.6/s), changes 100 (20.0/s), reads 104, distinct 100, spacing median 43 p90 101 max 159 ms (wanted 12..100/s)
    CHECK ok 29-audio: the movie's audio: open running audible
    CHECK ok 31-number: n-down = 2 (wanted 2..2)
    CHECK ok 32-flash-rate: content 40,114-440,412: 3.0 s, flips 63 (21.0/s), changes 62 (20.7/s), reads 64, distinct 63, spacing median 45 p90 93 max 172 ms (wanted 12..100/s)
    CHECK ok 33-plugin: plugin-container 16373: alive (state R, cpu ticks 1127 to 1211)

