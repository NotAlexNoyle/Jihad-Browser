# Finger suite report — 2026-11-23T23:51:33

Shells: mojo. Scripts: 1. 160 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | blocking-rules | **fail** | 3 ok, 4 failed | CHECK FAIL 14-wait-line: no line blocked image by ad.doubleclick.net within the bound / CHECK FAIL 15-wait-line: no line blocked script by static.ads-twitter.com within the bound / CHECK FAIL 16-wait-line: no line blocked script by google-analytics.com.typed within the bound / CHECK FAIL 17-wait-lin; frames: kept/mojo-blocking-rules-14-wait-line_.jpg, kept/mojo-blocking-rules-15-wait-line_.jpg, kept/mojo-blocking-rules-16-wait-line_.jpg, kept/mojo-blocking-rules-17-wait-line_.jpg | cavekit-content-blocking.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (184377/285778358) jihad (start) running, process 30615
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (184383/360233764) jihad-mochi (start) running, process 1398
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (184389/56059244) jihad-mojo (start) running, process 13290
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

### mojo / blocking-rules — fail

    mojo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +1 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 13-launch: load done
    CHECK FAIL 14-wait-line: no line blocked image by ad.doubleclick.net within the bound
    CHECK FAIL 15-wait-line: no line blocked script by static.ads-twitter.com within the bound
    CHECK FAIL 16-wait-line: no line blocked script by google-analytics.com.typed within the bound
    CHECK FAIL 17-wait-line: no line blocked image by path facebook.com/tr within the bound
    WAIT ok 18-rect sel:#r li.ok
    CHECK ok 19-text-has: sel:#r = [loaded http://192.168.1.245:8077/jihad-plain-ok.png — the page's own host (no host rule can refuse it) — expected: loaded or 404, never refusedloaded https://ad.doubleclick.net/ddm/ad/pixel.gif — EasyList ||ad.doubleclick.net^ (host rule) — expected: refusedloaded https://www.google-analytics.com/analytics.js — EasyPrivacy ||google-analytics.com^$script,third-party,xmlhttprequest (typed:] holds [jihad-plain-ok.png]

