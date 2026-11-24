# Finger suite report — 2026-11-24T00:17:38

Shells: mojo. Scripts: 1. 290 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | blocking-cold | **fail** | 8 ok, 1 failed | CHECK FAIL 15-wait-line: no line blocker: compiled: EasyList within the bound; frames: kept/mojo-blocking-cold-15-wait-line_.jpg | cavekit-content-blocking.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (186071/903435511) jihad (start) running, process 6961
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (186076/152807510) jihad-mochi (start) running, process 7907
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (186082/156939804) jihad-mojo (start) running, process 19260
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

### mojo / blocking-cold — fail

    mojo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +1 s, load done at +5 s, 2 content frames at +35 s; the GPU path, frames off the main thread (the express lane) (the job's J
    CHECK FAIL 15-wait-line: no line blocker: compiled: EasyList within the bound
    WAIT ok 16-line: [jihad-bs] js-console (no source):0:0 blocker: after the compile: installed and the cache written in 11 steps over 5460 ms; the steps of 60 ms and more: hosts.txt 256, tp.txt 422, paths.kv 250, excrules.kv 106, site.kv 250, install 222
    WAIT ok 18-launch: load done
    WAIT ok 19-line: [jihad-bs] js-console (no source):0:0 blocker: blocked image by ad.doubleclick.net
    WAIT ok 20-line: [jihad-bs] js-console (no source):0:0 blocker: blocked script by static.ads-twitter.com
    WAIT ok 21-line: [jihad-bs] js-console (no source):0:0 blocker: blocked script by google-analytics.com$typed
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 blocker: blocked image by path facebook.com/tr?
    WAIT ok 23-rect sel:#own
    CHECK ok 24-text-has: sel:#own = [loaded http://192.168.1.245:8077/jihad-plain-ok.png — the page's own host (no host rule can refuse it) — expected: loaded or 404, never refused] holds [loaded]

