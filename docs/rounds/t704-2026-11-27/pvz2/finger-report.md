# Finger suite report — 2026-11-28T09:58:15

Shells: enyo. Scripts: 1. 261 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-title-plants-vs-zombies | **limit** | 7 ok, 4 failed | limit: never draws (white) on the device's Flash 10.3, the same in the stock browser (2026-11-13; SWF 12); frames: kept/enyo-flash-title-plants-vs-zombies-first.jpg, kept/enyo-flash-title-plants-vs-zombies-play.jpg | cavekit-flash.md R6 |

## The device at the end

```
DEVICE ok job-enyo: (08389/100781192) jihad (start) running, process 17586
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (08392/959095710) jihad-mochi (start) running, process 2993
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (08397/162499265) jihad-mojo (start) running, process 20916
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
DEVICE ok overall: 3% of /tmp used
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### enyo / flash-title-plants-vs-zombies — limit

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input
    CHECK FAIL rate: content 1.6/s; the bar 21.6 (nine tenths of the lower of 24 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 187 ms (at most 83, twice the authored period)
    CHECK ok baseline: content 1.6/s against the stored middle of 3 minutes, 1.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 187 ms against the stored middle 190 (over twice it and 20 ms, 400, fails)
    CHECK FAIL drawn: 5 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

