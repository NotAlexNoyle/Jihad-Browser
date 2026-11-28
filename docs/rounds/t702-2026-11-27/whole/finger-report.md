# Finger suite report — 2026-11-28T02:00:34

Shells: enyo, mochi, mojo. Scripts: 1. 706 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-title-bejeweled-2 | **fail** | 7 ok, 2 failed | CHECK FAIL reacted: pictures the control never showed in 8 of 12 windows under input / CHECK FAIL rate: content 22.2/s; the bar 28.8 (nine tenths of the lower of 32 authored and nothing measured); frames: kept/enyo-flash-title-bejeweled-2-first.jpg, kept/enyo-flash-title-bejeweled-2-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-bejeweled-2 | **fail** | 7 ok, 2 failed | CHECK FAIL reacted: pictures the control never showed in 8 of 12 windows under input / CHECK FAIL rate: content 20.0/s; the bar 28.8 (nine tenths of the lower of 32 authored and nothing measured); frames: kept/mochi-flash-title-bejeweled-2-first.jpg, kept/mochi-flash-title-bejeweled-2-play.jpg | cavekit-flash.md R6 |
| mojo | flash-title-bejeweled-2 | **fail** | 7 ok, 2 failed | CHECK FAIL reacted: pictures the control never showed in 9 of 12 windows under input / CHECK FAIL rate: content 22.4/s; the bar 28.8 (nine tenths of the lower of 32 authored and nothing measured); frames: kept/mojo-flash-title-bejeweled-2-first.jpg, kept/mojo-flash-title-bejeweled-2-play.jpg | cavekit-flash.md R6 |

## The device at the end

```
DEVICE ok job-enyo: (187759/789860074) jihad (start) running, process 6750
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (187763/677380222) jihad-mochi (start) running, process 29657
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (187767/642746741) jihad-mojo (start) running, process 4871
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
```

## Every test's lines

### enyo / flash-title-bejeweled-2 — fail

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 8 of 12 windows under input
    CHECK FAIL rate: content 22.2/s; the bar 28.8 (nine tenths of the lower of 32 authored and nothing measured)
    CHECK ok spacing: shown frames' p90 58 ms (at most 62, twice the authored period)
    NOTE baseline: no stored rate for the title
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-bejeweled-2 — fail

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 8 of 12 windows under input
    CHECK FAIL rate: content 20.0/s; the bar 28.8 (nine tenths of the lower of 32 authored and nothing measured)
    CHECK ok spacing: shown frames' p90 57 ms (at most 62, twice the authored period)
    NOTE baseline: no stored rate for the title
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-bejeweled-2 — fail

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 9 of 12 windows under input
    CHECK FAIL rate: content 22.4/s; the bar 28.8 (nine tenths of the lower of 32 authored and nothing measured)
    CHECK ok spacing: shown frames' p90 57 ms (at most 62, twice the authored period)
    NOTE baseline: no stored rate for the title
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

