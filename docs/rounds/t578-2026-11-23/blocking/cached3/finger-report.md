# Finger suite report — 2026-11-24T00:05:43

Shells: enyo, mochi, mojo. Scripts: 1. 170 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | blocking-rules | **fail** | 6 ok, 1 failed | CHECK FAIL 19-text-has: sel:#r = [refused/failed https://ad.doubleclick.net/ddm/ad/pixel.gif — EasyList //ad.doubleclick.net^ (host rule) — expected: refusedrefused/failed https://static.ads-twitter.com/uwt.js — EasyList //static.ads-twitter.com^ (host rule) — expected: refusedrefused/failed https:/; frames: kept/enyo-blocking-rules-19-text-has_.jpg | cavekit-content-blocking.md R1 |
| mochi | blocking-rules | **fail** | 6 ok, 1 failed | CHECK FAIL 19-text-has: sel:#r = [refused/failed https://ad.doubleclick.net/ddm/ad/pixel.gif — EasyList //ad.doubleclick.net^ (host rule) — expected: refusedrefused/failed https://static.ads-twitter.com/uwt.js — EasyList //static.ads-twitter.com^ (host rule) — expected: refusedrefused/failed https:/; frames: kept/mochi-blocking-rules-19-text-has_.jpg | cavekit-content-blocking.md R1 |
| mojo | blocking-rules | **fail** | 6 ok, 1 failed | CHECK FAIL 19-text-has: sel:#r = [refused/failed https://ad.doubleclick.net/ddm/ad/pixel.gif — EasyList //ad.doubleclick.net^ (host rule) — expected: refusedrefused/failed https://static.ads-twitter.com/uwt.js — EasyList //static.ads-twitter.com^ (host rule) — expected: refusedrefused/failed https:/; frames: kept/mojo-blocking-rules-19-text-has_.jpg | cavekit-content-blocking.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (185238/587201302) jihad (start) running, process 15380
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (185242/563466486) jihad-mochi (start) running, process 18385
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (185246/921705448) jihad-mojo (start) running, process 21450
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

### enyo / blocking-rules — fail

    enyo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +2 s, load done at +7 s, 9 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 13-launch: load done
    WAIT ok 14-line: [jihad-bs] js-console (no source):0:0 blocker: blocked image by ad.doubleclick.net
    WAIT ok 15-line: [jihad-bs] js-console (no source):0:0 blocker: blocked script by static.ads-twitter.com
    WAIT ok 16-line: [jihad-bs] js-console (no source):0:0 blocker: blocked script by google-analytics.com$typed
    WAIT ok 17-line: [jihad-bs] js-console (no source):0:0 blocker: blocked image by path facebook.com/tr?
    WAIT ok 18-rect sel:#r li:nth-child(8)
    CHECK FAIL 19-text-has: sel:#r = [refused/failed https://ad.doubleclick.net/ddm/ad/pixel.gif — EasyList ||ad.doubleclick.net^ (host rule) — expected: refusedrefused/failed https://static.ads-twitter.com/uwt.js — EasyList ||static.ads-twitter.com^ (host rule) — expected: refusedrefused/failed https://www.google-analytics.com/analytics.js — EasyPrivacy ||google-analytics.com^$script,third-party,xmlhttprequest (typed: a scr] lacks [loaded http://192.168.1.245:8077/jihad-plain-ok.png]

### mochi / blocking-rules — fail

    mochi card on http://192.168.1.245:8077/jihad-card-events.html: connected at +2 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 13-launch: load done
    WAIT ok 14-line: [jihad-bs] js-console (no source):0:0 blocker: blocked image by ad.doubleclick.net
    WAIT ok 15-line: [jihad-bs] js-console (no source):0:0 blocker: blocked script by static.ads-twitter.com
    WAIT ok 16-line: [jihad-bs] js-console (no source):0:0 blocker: blocked script by google-analytics.com$typed
    WAIT ok 17-line: [jihad-bs] js-console (no source):0:0 blocker: blocked image by path facebook.com/tr?
    WAIT ok 18-rect sel:#r li:nth-child(8)
    CHECK FAIL 19-text-has: sel:#r = [refused/failed https://ad.doubleclick.net/ddm/ad/pixel.gif — EasyList ||ad.doubleclick.net^ (host rule) — expected: refusedrefused/failed https://static.ads-twitter.com/uwt.js — EasyList ||static.ads-twitter.com^ (host rule) — expected: refusedrefused/failed https://www.google-analytics.com/analytics.js — EasyPrivacy ||google-analytics.com^$script,third-party,xmlhttprequest (typed: a scr] lacks [loaded http://192.168.1.245:8077/jihad-plain-ok.png]

### mojo / blocking-rules — fail

    mojo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +1 s, load done at +6 s, 7 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 13-launch: load done
    WAIT ok 14-line: [jihad-bs] js-console (no source):0:0 blocker: blocked image by ad.doubleclick.net
    WAIT ok 15-line: [jihad-bs] js-console (no source):0:0 blocker: blocked script by static.ads-twitter.com
    WAIT ok 16-line: [jihad-bs] js-console (no source):0:0 blocker: blocked script by google-analytics.com$typed
    WAIT ok 17-line: [jihad-bs] js-console (no source):0:0 blocker: blocked image by path facebook.com/tr?
    WAIT ok 18-rect sel:#r li:nth-child(8)
    CHECK FAIL 19-text-has: sel:#r = [refused/failed https://ad.doubleclick.net/ddm/ad/pixel.gif — EasyList ||ad.doubleclick.net^ (host rule) — expected: refusedrefused/failed https://static.ads-twitter.com/uwt.js — EasyList ||static.ads-twitter.com^ (host rule) — expected: refusedrefused/failed https://www.google-analytics.com/analytics.js — EasyPrivacy ||google-analytics.com^$script,third-party,xmlhttprequest (typed: a scr] lacks [loaded http://192.168.1.245:8077/jihad-plain-ok.png]

