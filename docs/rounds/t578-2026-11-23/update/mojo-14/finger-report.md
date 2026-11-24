# Finger suite report — 2026-11-24T00:28:37

Shells: mojo. Scripts: 1. 194 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | update-diag | **pass** | 6 ok, 0 failed | CHECK ok 23-plugin: plugin-container 8528: alive (state S, cpu ticks 3071 to 3145) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (186637/81689771) jihad (start) running, process 24226
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (186642/439265918) jihad-mochi (start) running, process 27293
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (186647/70587993) jihad-mojo (start) running, process 12654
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
DEVICE FAIL tmp-dumps: /tmp/fl-restart.png /tmp/readme-enyo-themed.png /tmp/readme-enyo.png /tmp/readme-mochi-themed.png /tmp/readme-mochi.png /tmp/readme-mojo-s0.png /tmp/readme-mojo-s1.png /tmp/readme-mojo-s2.png /tmp/readme-mojo-s3.png /tmp/readme-mojo-s4.png /tmp/readme-mojo-s5.png /tmp/readme-mojo-s6.png /tmp/readme-mojo-s7.png /tmp/readme-mojo-s8.png /tmp/readme-mojo-themed-foot.png /tmp/readme-mojo-themed.png /tmp/readme-mojo.png 
DEVICE ok volume-subscribers: none without its daemon
DEVICE ok media-scratch: none
DEVICE FAIL overall: 60% of /tmp used
novacom: unexpected EOF from server
```

## Every test's lines

### mojo / update-diag — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/mrandmrs-vp6.flv: connected at +1 s, load done at +7 s, 7 content frames at +7 s
    WAIT ok 14-text vmeta = [vmeta codec=4 w=320 h=176 d=151.125]
    WAIT ok 15-text video = [video t=2.403 dropped=5 fps=24.84472049689441]
    WAIT ok 16-line: [jihad-bs] js-console (no source):0:0 blocker: after the compile: installed and the cache written in 11 steps over 13442 ms; the steps of 60 ms and more: tp.txt 64, install 260
    CHECK ok 17-number: vreportgap = 1182 (wanted 0..100000)
    CHECK ok 18-number: vreportgapat = 82.468 (wanted 0..200)
    CHECK ok 23-plugin: plugin-container 8528: alive (state S, cpu ticks 3071 to 3145)

