# Finger suite report — 2026-11-24T00:11:15

Shells: mojo. Scripts: 1. 180 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | update-diag | **pass** | 6 ok, 0 failed | CHECK ok 23-plugin: plugin-container 31417: alive (state S, cpu ticks 2658 to 2731) | cavekit-flash.md R8 |

## The device at the end

```
DEVICE ok job-enyo: (185581/591891162) jihad (start) running, process 15380
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (185585/885070716) jihad-mochi (start) running, process 18385
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (185590/564112345) jihad-mojo (start) running, process 3129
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

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/mrandmrs-vp6.flv: connected at +1 s, load done at +7 s, 4 content frames at +7 s
    WAIT ok 14-text vmeta = [vmeta codec=4 w=320 h=176 d=151.125]
    WAIT ok 15-text video = [video t=11.493 dropped=6 fps=25.19685039370079]
    WAIT ok 16-line: [jihad-bs] js-console (no source):0:0 blocker: after the compile: installed and the cache written in 11 steps over 7210 ms; the steps of 60 ms and more: hosts.txt 252, tp.txt 272, exc.txt 148, paths.kv 256, excrules.kv 166, site.kv 250, install 228
    CHECK ok 17-number: vreportgap = 2152 (wanted 0..100000)
    CHECK ok 18-number: vreportgapat = 95.66 (wanted 0..200)
    CHECK ok 23-plugin: plugin-container 31417: alive (state S, cpu ticks 2658 to 2731)

