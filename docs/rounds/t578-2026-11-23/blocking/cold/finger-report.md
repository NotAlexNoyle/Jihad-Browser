# Finger suite report — 2026-11-23T23:54:44

Shells: mojo. Scripts: 1. 139 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | blocking-cold | **fail** | 8 ok, 1 failed | CHECK FAIL 24-text-has: sel:#r = [refused/failed https://ad.doubleclick.net/ddm/ad/pixel.gif — EasyList //ad.doubleclick.net^ (host rule) — expected: refusedrefused/failed https://static.ads-twitter.com/uwt.js — EasyList //static.ads-twitter.com^ (host rule) — expected: refusedrefused/failed https:/; frames: kept/mojo-blocking-cold-24-text-has_.jpg | cavekit-content-blocking.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (184547/1349435) jihad (start) running, process 30615
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (184552/754618324) jihad-mochi (start) running, process 1398
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (184557/431844841) jihad-mojo (start) running, process 21391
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

    mojo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +1 s, load done at +5 s, 6 content frames at +5 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 15-line: [jihad-bs] js-console (no source):0:0 blocker: compiled: EasyList 202611240435, EasyPrivacy 202611240435 - hosts 87405, third-party 5376, typed 199, path 5712, exceptions 5+1084, generichide 158, selectors 13079 (less 0), site selectors 7947 (less 304, per document), bad selectors 229, skipped 13178, 46248 ms
    WAIT ok 16-line: [jihad-bs] js-console (no source):0:0 blocker: after the compile: the cache written and read back in 16 steps over 27464 ms; the steps of 60 ms and more: the old cache's meta.json and indexes away 66, paths.kv read back 64, meta.json 66
    WAIT ok 18-launch: load done
    WAIT ok 19-line: [jihad-bs] js-console (no source):0:0 blocker: blocked image by ad.doubleclick.net
    WAIT ok 20-line: [jihad-bs] js-console (no source):0:0 blocker: blocked script by static.ads-twitter.com
    WAIT ok 21-line: [jihad-bs] js-console (no source):0:0 blocker: blocked script by google-analytics.com$typed
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 blocker: blocked image by path facebook.com/tr?
    WAIT ok 23-rect sel:#r li:nth-child(8)
    CHECK FAIL 24-text-has: sel:#r = [refused/failed https://ad.doubleclick.net/ddm/ad/pixel.gif — EasyList ||ad.doubleclick.net^ (host rule) — expected: refusedrefused/failed https://static.ads-twitter.com/uwt.js — EasyList ||static.ads-twitter.com^ (host rule) — expected: refusedrefused/failed https://www.google-analytics.com/analytics.js — EasyPrivacy ||google-analytics.com^$script,third-party,xmlhttprequest (typed: a scr] lacks [loaded http://192.168.1.245:8077/jihad-plain-ok.png]

