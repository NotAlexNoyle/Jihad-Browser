# Finger suite report — 2026-11-25T19:21:44

First run 2026-11-25T19:05:05; runs marked (rerun) were run again by `--merge`, and the device-check below is the last run's.

Shells: enyo, mochi, mojo. Scripts: 3. 1682 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-title-achievement-unlocked | **fail** | 6 ok, 1 failed | CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input; frames: kept/enyo-flash-title-achievement-unlocked-first.jpg, kept/enyo-flash-title-achievement-unlocked-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-fancy-pants-1 (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-paper-airplane (rerun) | **fail** | 7 ok, 4 failed | CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input / CHECK FAIL rate: content 5.0/s; the bar 5.9 (nine tenths of the lower of 31 authored and the stock's 6.6) / CHECK FAIL spacing: shown frames' p90 177 ms (at most 65, twice the authored period, or within a tenth o; frames: kept/mochi-flash-title-paper-airplane-first.jpg, kept/mochi-flash-title-paper-airplane-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-super-mario-flash (rerun) | **fail** | 6 ok, 1 failed | CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input; frames: kept/mochi-flash-title-super-mario-flash-first.jpg, kept/mochi-flash-title-super-mario-flash-play.jpg | cavekit-flash.md R6 |
| mojo | flash-title-achievement-unlocked (rerun) | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-learn-to-fly-3 (rerun) | **fail** | 5 ok, 4 failed | CHECK FAIL reacted: pictures the control never showed in 0 of 1 windows under input / CHECK FAIL rate: content 0.0/s; the bar 54.0 (nine tenths of the lower of 60 authored and nothing measured) / CHECK FAIL spacing: shown frames' p90 1061 ms (at most 33, twice the authored period) / CHECK FAIL card:; frames: kept/mojo-flash-title-learn-to-fly-3-first.jpg, kept/mojo-flash-title-learn-to-fly-3-play.jpg | cavekit-flash.md R6 |
| mojo | flash-title-paper-airplane (rerun) | **fail** | 9 ok, 2 failed | CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input / CHECK FAIL spacing: shown frames' p90 146 ms (at most 65, twice the authored period, or within a tenth of the stock's 116); frames: kept/mojo-flash-title-paper-airplane-first.jpg, kept/mojo-flash-title-paper-airplane-play.jpg | cavekit-flash.md R6 |

## The device at the end

```
DEVICE ok job-enyo: (115768/917480540) jihad (start) running, process 7588
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (115773/397271799) jihad-mochi (start) running, process 8060
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (115777/322131353) jihad-mojo (start) running, process 6005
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

### enyo / flash-title-achievement-unlocked — fail

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input
    NOTE rate: 13.8/s, p90 126 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 777 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-fancy-pants-1 — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 17.4/s, p90 105 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 1037 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-paper-airplane — fail

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input
    CHECK FAIL rate: content 5.0/s; the bar 5.9 (nine tenths of the lower of 31 authored and the stock's 6.6)
    CHECK FAIL spacing: shown frames' p90 177 ms (at most 65, twice the authored period, or within a tenth of the stock's 116)
    CHECK FAIL baseline: content 5.0/s against this shell's stored 7.0 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 177 ms against this shell's stored 172 (more than twice it fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-super-mario-flash — fail

    CHECK ok first-screen: the first screen 3.4 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input
    NOTE rate: 12.8/s, p90 126 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 1476 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-achievement-unlocked — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 14.2/s, p90 112 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 880 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-learn-to-fly-3 — fail

    CHECK ok first-screen: the first screen 7.8 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 0 of 1 windows under input
    CHECK FAIL rate: content 0.0/s; the bar 54.0 (nine tenths of the lower of 60 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 1061 ms (at most 33, twice the authored period)
    NOTE baseline: no stored rate for mojo
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK FAIL card: the card closed
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card
    NOTE away: the card left the game for http://bit.ly/L2FMobile

### mojo / flash-title-paper-airplane — fail

    CHECK ok first-screen: the first screen 0.3 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 11 of 12 windows under input
    CHECK ok rate: content 9.6/s; the bar 5.9 (nine tenths of the lower of 31 authored and the stock's 6.6)
    CHECK FAIL spacing: shown frames' p90 146 ms (at most 65, twice the authored period, or within a tenth of the stock's 116)
    CHECK ok baseline: content 9.6/s against this shell's stored 10.2 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 146 ms against this shell's stored 145 (more than twice it fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

