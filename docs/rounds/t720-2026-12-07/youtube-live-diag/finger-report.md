# Finger suite report — 2026-12-07T14:12:21

Shells: enyo. Scripts: 1. 355 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | youtube-live-diag | **pass** | 10 ok, 0 failed | WAIT ok 58-log: [jihad-bs] js-console (no source):0:0 compat: page [m.youtube.com] warning https://www.google.com/<5 bytes>/rKdFUqkFHCcjlWU3KdobMxF8qc7aG7DuLnCPgI6BERU.js:1:91 unreachable code after return statement; frames: kept/enyo-youtube-live-diag-youtube-live-diag_.jpg | cavekit-modern-web.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (41049/959025532) jihad (start) running, process 9856
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (41058/355329235) jihad-mochi (start) running, process 31791
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (41068/691374270) jihad-mojo (start) running, process 12991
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
DEVICE ok test-pads-enyo: none
DEVICE ok dialog-pipes-enyo: none
DEVICE ok test-pads-mochi: none
DEVICE ok dialog-pipes-mochi: none
DEVICE ok test-pads-mojo: none
DEVICE ok dialog-pipes-mojo: none
DEVICE ok tmp-dumps: none
DEVICE ok volume-subscribers: none without its daemon
DEVICE ok media-scratch: none
DEVICE ok overall: 3% of /tmp used
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### enyo / youtube-live-diag — pass

    enyo card on https://m.youtube.com/watch?v=rFZHOHl-L8A: connected at +2 s, load done at +21 s, 17 content frames at +21 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 25-log: [jihad-bs] js-console (no source):0:0 compat: page console on for m.youtube.com (a line at most 300 bytes, at most 50 console and 30 media lines a 10 s, an address cut to its host)
    WAIT ok 26-rect sel:video
    WAIT ok 32-log: [jihad-bs] js-console (no source):0:0 compat: page [m.youtube.com] media MediaSource 1 sourceopen: readyState open, duration 15.0, 2 SourceBuffer(s)
    CHECK ok 34-quiet: no line FATAL SIGNAL\|play() refused for 20 s
    CHECK ok 37-quiet: no line FATAL SIGNAL for 5 s
    CHECK ok 39-quiet: no line FATAL SIGNAL for 20 s
    CHECK ok 43-quiet: no line FATAL SIGNAL\|play() refused for 60 s
    CHECK ok 46-quiet: no line FATAL SIGNAL\|play() refused for 60 s
    CHECK ok 49-quiet: no line FATAL SIGNAL\|play() refused for 60 s
    WAIT ok 58-log: [jihad-bs] js-console (no source):0:0 compat: page [m.youtube.com] warning https://www.google.com/<5 bytes>/rKdFUqkFHCcjlWU3KdobMxF8qc7aG7DuLnCPgI6BERU.js:1:91 unreachable code after return statement

