# Finger suite report — 2026-11-28T01:04:04

Shells: enyo. Scripts: 1. 272 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-title-plants-vs-zombies | **limit** | 6 ok, 5 failed | limit: never draws (white) on the device's Flash 10.3, the same in the stock browser (2026-11-13; SWF 12); frames: kept/enyo-flash-title-plants-vs-zombies-first.jpg, kept/enyo-flash-title-plants-vs-zombies-play.jpg | cavekit-flash.md R6 |

## The device at the end

```
DEVICE FAIL job-enyo: (183927/93074892) jihad (stop) waiting
DEVICE ok daemons-enyo: one daemon
DEVICE FAIL hand-daemon-enyo: 1 with the inject channel
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (183934/875033853) jihad-mochi (start) running, process 10899
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE FAIL job-mojo: (183941/542194296) jihad-mojo (stop) waiting
DEVICE ok daemons-mojo: one daemon
DEVICE FAIL hand-daemon-mojo: 1 with the inject channel
DEVICE ok hooks-mojo: none
DEVICE ok adapter-gates-mojo: none
DEVICE ok proxy-mojo: network.proxy.type unset
DEVICE ok history-mojo: browser.sessionhistory.max_entries the default
DEVICE FAIL cards-mojo: 1 card(s) of net.riverstonerelay.jihad-browser-mojo still open
DEVICE ok audio-lib-mojo: the device's own
DEVICE ok look-mojo: {"returnValue":true,"theme":null}
DEVICE ok gate-files: none in /tmp
DEVICE FAIL device-scripts: /tmp/dev-sh.12264.s.sh 
DEVICE ok test-pads-enyo: none
DEVICE ok dialog-pipes-enyo: none
DEVICE ok test-pads-mochi: none
DEVICE ok dialog-pipes-mochi: none
DEVICE ok test-pads-mojo: none
DEVICE ok dialog-pipes-mojo: none
DEVICE ok tmp-dumps: none
DEVICE ok volume-subscribers: none without its daemon
DEVICE FAIL media-scratch: /media/internal/jihad-finger 
DEVICE FAIL overall: 3% of /tmp used
novacom: unexpected EOF from server
```

## Every test's lines

### enyo / flash-title-plants-vs-zombies — limit

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 0 of 12 windows under input
    CHECK FAIL rate: content 1.4/s; the bar 21.6 (nine tenths of the lower of 24 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 198 ms (at most 83, twice the authored period)
    CHECK FAIL baseline: content 1.4/s against the stored middle of 3 minutes, 1.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 198 ms against the stored middle 190 (over twice it and 20 ms, 400, fails)
    CHECK FAIL drawn: 3 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

