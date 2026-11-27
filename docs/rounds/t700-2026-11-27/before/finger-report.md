# Finger suite report — 2026-11-27T10:57:49

Shells: enyo, mochi, mojo. Scripts: 1. 298 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-focus-field | **fail** | 10 ok, 2 failed | CHECK FAIL 18-flash-rate: content 40,123-440,421: 3.0 s, flips 29 (9.7/s), changes 26 (8.7/s), reads 36, distinct 27, spacing median 43 p90 153 max 1374 ms (wanted 12..100/s) / CHECK FAIL 28-flash-rate: content 40,123-440,421: 5.0 s, flips 33 (6.6/s), changes 33 (6.6/s), reads 37, distinct 33, spaci; frames: kept/enyo-flash-focus-field-18-flash-rate_.jpg, kept/enyo-flash-focus-field-28-flash-rate_.jpg | cavekit-flash.md R10 |
| mochi | flash-focus-field | **fail** | 11 ok, 1 failed | CHECK FAIL 28-flash-rate: content 40,119-440,417: 5.0 s, flips 34 (6.8/s), changes 34 (6.8/s), reads 40, distinct 33, spacing median 155 p90 242 max 283 ms (wanted 12..100/s); frames: kept/mochi-flash-focus-field-28-flash-rate_.jpg | cavekit-flash.md R10 |
| mojo | flash-focus-field | **fail** | 11 ok, 1 failed | CHECK FAIL 28-flash-rate: content 40,114-440,412: 5.0 s, flips 34 (6.8/s), changes 34 (6.8/s), reads 40, distinct 33, spacing median 171 p90 220 max 266 ms (wanted 12..100/s); frames: kept/mojo-flash-focus-field-28-flash-rate_.jpg | cavekit-flash.md R10 |

## The device at the end

```
DEVICE ok job-enyo: (133185/79244276) jihad (start) running, process 25691
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (133189/456747980) jihad-mochi (start) running, process 29617
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (133195/206707978) jihad-mojo (start) running, process 1132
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

### enyo / flash-focus-field — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=3&movie=avm2&clip=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +3 s, load done at +9 s, 12 content 
    WAIT ok 17-rect sel:embed
    CHECK FAIL 18-flash-rate: content 40,123-440,421: 3.0 s, flips 29 (9.7/s), changes 26 (8.7/s), reads 36, distinct 27, spacing median 43 p90 153 max 1374 ms (wanted 12..100/s)
    WAIT ok 20-text down = [down 101 100]
    CHECK ok 21-flash-rate: content 40,123-440,421: 3.0 s, flips 78 (26.0/s), changes 66 (22.0/s), reads 79, distinct 67, spacing median 29 p90 76 max 139 ms (wanted 12..100/s)
    CHECK ok 23-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 25-text pfv = [pf ab]
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK FAIL 28-flash-rate: content 40,123-440,421: 5.0 s, flips 33 (6.6/s), changes 33 (6.6/s), reads 37, distinct 33, spacing median 161 p90 200 max 285 ms (wanted 12..100/s)
    CHECK ok 29-audio: the movie's audio: open running audible
    CHECK ok 31-number: n-down = 2 (wanted 2..2)
    CHECK ok 32-flash-rate: content 40,123-440,421: 3.0 s, flips 69 (23.0/s), changes 56 (18.7/s), reads 70, distinct 56, spacing median 37 p90 95 max 167 ms (wanted 12..100/s)
    CHECK ok 33-plugin: plugin-container 23144: alive (state S, cpu ticks 843 to 929)

### mochi / flash-focus-field — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=3&movie=avm2&clip=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +2 s, load done at +8 s, 5 content 
    WAIT ok 17-rect sel:embed
    CHECK ok 18-flash-rate: content 40,119-440,417: 3.0 s, flips 69 (23.0/s), changes 68 (22.7/s), reads 70, distinct 69, spacing median 31 p90 89 max 149 ms (wanted 12..100/s)
    WAIT ok 20-text down = [down 101 100]
    CHECK ok 21-flash-rate: content 40,119-440,417: 3.0 s, flips 62 (20.7/s), changes 62 (20.7/s), reads 63, distinct 63, spacing median 31 p90 111 max 203 ms (wanted 12..100/s)
    CHECK ok 23-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 25-text pfv = [pf ab]
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK FAIL 28-flash-rate: content 40,119-440,417: 5.0 s, flips 34 (6.8/s), changes 34 (6.8/s), reads 40, distinct 33, spacing median 155 p90 242 max 283 ms (wanted 12..100/s)
    CHECK ok 29-audio: the movie's audio: open running audible
    CHECK ok 31-number: n-down = 2 (wanted 2..2)
    CHECK ok 32-flash-rate: content 40,119-440,417: 3.0 s, flips 65 (21.7/s), changes 65 (21.7/s), reads 66, distinct 65, spacing median 37 p90 108 max 159 ms (wanted 12..100/s)
    CHECK ok 33-plugin: plugin-container 27070: alive (state S, cpu ticks 912 to 988)

### mojo / flash-focus-field — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=3&movie=avm2&clip=1&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv: connected at +1 s, load done at +7 s, 5 content f
    WAIT ok 17-rect sel:embed
    CHECK ok 18-flash-rate: content 40,114-440,412: 3.0 s, flips 62 (20.7/s), changes 62 (20.7/s), reads 64, distinct 61, spacing median 31 p90 84 max 387 ms (wanted 12..100/s)
    WAIT ok 20-text down = [down 101 100]
    CHECK ok 21-flash-rate: content 40,114-440,412: 3.0 s, flips 58 (19.3/s), changes 57 (19.0/s), reads 59, distinct 58, spacing median 41 p90 99 max 148 ms (wanted 12..100/s)
    CHECK ok 23-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 25-text pfv = [pf ab]
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK FAIL 28-flash-rate: content 40,114-440,412: 5.0 s, flips 34 (6.8/s), changes 34 (6.8/s), reads 40, distinct 33, spacing median 171 p90 220 max 266 ms (wanted 12..100/s)
    CHECK ok 29-audio: the movie's audio: open running audible
    CHECK ok 31-number: n-down = 2 (wanted 2..2)
    CHECK ok 32-flash-rate: content 40,114-440,412: 3.0 s, flips 59 (19.7/s), changes 58 (19.3/s), reads 60, distinct 59, spacing median 42 p90 96 max 181 ms (wanted 12..100/s)
    CHECK ok 33-plugin: plugin-container 31009: alive (state S, cpu ticks 956 to 1038)

