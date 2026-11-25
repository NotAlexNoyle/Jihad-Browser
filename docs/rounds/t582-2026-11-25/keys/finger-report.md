# Finger suite report — 2026-11-25T03:19:13

Shells: enyo. Scripts: 2. 638 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-title-bloxorz | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-bloxorz-hw | **pass** | 11 ok, 0 failed | kernel keyboard: up | cavekit-flash.md R6 |

## The device at the end

```
DEVICE ok job-enyo: (57969/650379738) jihad (start) running, process 24661
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (57974/501994550) jihad-mochi (start) running, process 32231
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (57979/158073809) jihad-mojo (start) running, process 7413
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
DEVICE ok overall: 1% of /tmp used
```

## Every test's lines

### enyo / flash-title-bloxorz — pass

    CHECK ok first-screen: the first screen 1.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 14.6/s, p90 157 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-bloxorz-hw — pass

    CHECK ok first-screen: the first screen 6.8 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 22.0/s; the bar 12.1 (nine tenths of the lower of 36 authored and the software path's 13.4)
    CHECK ok spacing: shown frames' p90 72 ms (at most 56, twice the authored period, or within a tenth of the software path's 134)
    CHECK ok baseline: content 22.0/s against this shell's stored 19.0 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 72 ms against this shell's stored 91 (more than twice it fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

