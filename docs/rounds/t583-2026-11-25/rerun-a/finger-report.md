# Finger suite report — 2026-11-27T14:11:46

Shells: enyo, mochi, mojo. Scripts: 5. 4446 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-title-achievement-unlocked | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| enyo | flash-title-gemcraft | **fail** | 8 ok, 3 failed | CHECK FAIL rate: content 13.0/s; the bar 27.0 (nine tenths of the lower of 30 authored and nothing measured) / CHECK FAIL spacing: shown frames' p90 85 ms (at most 67, twice the authored period) / CHECK FAIL baseline: content 13.0/s against the stored middle of 3 minutes, 19.8 (a fall of more than a; frames: kept/enyo-flash-title-gemcraft-first.jpg, kept/enyo-flash-title-gemcraft-play.jpg | cavekit-flash.md R6 |
| enyo | flash-title-papas-burgeria | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card; frames: kept/enyo-flash-title-papas-burgeria-first.jpg, kept/enyo-flash-title-papas-burgeria-play.jpg | cavekit-flash.md R6 |
| enyo | flash-title-paper-airplane | **known** | 10 ok, 1 failed | the open defect T-576: CHECK FAIL spacing: shown frames' p90 166 ms (at most 65, twice the authored period, or wi; frames: kept/enyo-flash-title-paper-airplane-first.jpg, kept/enyo-flash-title-paper-airplane-play.jpg | cavekit-flash.md R6 |
| enyo | flash-title-achievement-unlocked-hw | **pass** | 11 ok, 0 failed | kernel keyboard: up | cavekit-flash.md R6 |
| mochi | flash-title-achievement-unlocked | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mochi | flash-title-gemcraft | **fail** | 8 ok, 3 failed | CHECK FAIL rate: content 12.2/s; the bar 27.0 (nine tenths of the lower of 30 authored and nothing measured) / CHECK FAIL spacing: shown frames' p90 85 ms (at most 67, twice the authored period) / CHECK FAIL baseline: content 12.2/s against the stored middle of 3 minutes, 19.8 (a fall of more than a; frames: kept/mochi-flash-title-gemcraft-first.jpg, kept/mochi-flash-title-gemcraft-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-papas-burgeria | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card; frames: kept/mochi-flash-title-papas-burgeria-first.jpg, kept/mochi-flash-title-papas-burgeria-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-paper-airplane | **known** | 10 ok, 1 failed | the open defect T-576: CHECK FAIL spacing: shown frames' p90 154 ms (at most 65, twice the authored period, or wi; frames: kept/mochi-flash-title-paper-airplane-first.jpg, kept/mochi-flash-title-paper-airplane-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-achievement-unlocked-hw | **pass** | 11 ok, 0 failed | kernel keyboard: up | cavekit-flash.md R6 |
| mojo | flash-title-achievement-unlocked | **pass** | 7 ok, 0 failed | CHECK ok orphan: no player outlived its card | cavekit-flash.md R6 |
| mojo | flash-title-gemcraft | **fail** | 8 ok, 3 failed | CHECK FAIL rate: content 14.0/s; the bar 27.0 (nine tenths of the lower of 30 authored and nothing measured) / CHECK FAIL spacing: shown frames' p90 76 ms (at most 67, twice the authored period) / CHECK FAIL baseline: content 14.0/s against the stored middle of 3 minutes, 19.8 (a fall of more than a; frames: kept/mojo-flash-title-gemcraft-first.jpg, kept/mojo-flash-title-gemcraft-play.jpg | cavekit-flash.md R6 |
| mojo | flash-title-papas-burgeria | **pass** | 11 ok, 0 failed | CHECK ok orphan: no player outlived its card; frames: kept/mojo-flash-title-papas-burgeria-first.jpg, kept/mojo-flash-title-papas-burgeria-play.jpg | cavekit-flash.md R6 |
| mojo | flash-title-paper-airplane | **known** | 10 ok, 1 failed | the open defect T-576: CHECK FAIL spacing: shown frames' p90 169 ms (at most 65, twice the authored period, or wi; frames: kept/mojo-flash-title-paper-airplane-first.jpg, kept/mojo-flash-title-paper-airplane-play.jpg | cavekit-flash.md R6 |
| mojo | flash-title-achievement-unlocked-hw | **pass** | 11 ok, 0 failed | kernel keyboard: up | cavekit-flash.md R6 |

## The device at the end

```
DEVICE ok job-enyo: (148968/383854108) jihad (start) running, process 9215
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (148973/164138108) jihad-mochi (start) running, process 26447
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (148978/294006847) jihad-mojo (start) running, process 11527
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

### enyo / flash-title-achievement-unlocked — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 14.2/s, p90 117 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 770 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-gemcraft — fail

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK FAIL rate: content 13.0/s; the bar 27.0 (nine tenths of the lower of 30 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 85 ms (at most 67, twice the authored period)
    CHECK FAIL baseline: content 13.0/s against the stored middle of 3 minutes, 19.8 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 85 ms against the stored middle 71 (over twice it and 20 ms, 162, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-papas-burgeria — pass

    CHECK ok first-screen: the first screen 1.2 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 23.2/s; the bar 14.2 (nine tenths of the lower of 30 authored and the software path's 15.8)
    CHECK ok spacing: shown frames' p90 69 ms (at most 67, twice the authored period, or within a tenth of the software path's 87)
    CHECK ok baseline: content 23.2/s against the stored middle of 3 minutes, 23.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 69 ms against the stored middle 64 (over twice it and 20 ms, 148, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-paper-airplane — known

    CHECK ok first-screen: the first screen 0.3 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 10.0/s; the bar 5.9 (nine tenths of the lower of 31 authored and the stock's 6.6)
    CHECK FAIL spacing: shown frames' p90 166 ms (at most 65, twice the authored period, or within a tenth of the stock's 116)
    CHECK ok baseline: content 10.0/s against the stored middle of 5 minutes, 10.2 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 166 ms against the stored middle 157 (over twice it and 20 ms, 334, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### enyo / flash-title-achievement-unlocked-hw — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 17.4/s; the bar 12.6 (nine tenths of the lower of 30 authored and the software path's 14.0)
    CHECK ok spacing: shown frames' p90 83 ms (at most 67, twice the authored period, or within a tenth of the software path's 104)
    CHECK ok baseline: content 17.4/s against the stored middle of 3 minutes, 16.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 83 ms against the stored middle 88 (over twice it and 20 ms, 196, fails)
    CHECK ok drawn: 747 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-achievement-unlocked — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 13.6/s, p90 125 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 698 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-gemcraft — fail

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK FAIL rate: content 12.2/s; the bar 27.0 (nine tenths of the lower of 30 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 85 ms (at most 67, twice the authored period)
    CHECK FAIL baseline: content 12.2/s against the stored middle of 3 minutes, 19.8 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 85 ms against the stored middle 71 (over twice it and 20 ms, 162, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-papas-burgeria — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 22.4/s; the bar 14.2 (nine tenths of the lower of 30 authored and the software path's 15.8)
    CHECK ok spacing: shown frames' p90 69 ms (at most 67, twice the authored period, or within a tenth of the software path's 87)
    CHECK ok baseline: content 22.4/s against the stored middle of 3 minutes, 23.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 69 ms against the stored middle 64 (over twice it and 20 ms, 148, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-paper-airplane — known

    CHECK ok first-screen: the first screen 0.3 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 9.8/s; the bar 5.9 (nine tenths of the lower of 31 authored and the stock's 6.6)
    CHECK FAIL spacing: shown frames' p90 154 ms (at most 65, twice the authored period, or within a tenth of the stock's 116)
    CHECK ok baseline: content 9.8/s against the stored middle of 5 minutes, 10.2 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 154 ms against the stored middle 157 (over twice it and 20 ms, 334, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-achievement-unlocked-hw — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 17.6/s; the bar 12.6 (nine tenths of the lower of 30 authored and the software path's 14.0)
    CHECK ok spacing: shown frames' p90 84 ms (at most 67, twice the authored period, or within a tenth of the software path's 104)
    CHECK ok baseline: content 17.6/s against the stored middle of 3 minutes, 16.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 84 ms against the stored middle 88 (over twice it and 20 ms, 196, fails)
    CHECK ok drawn: 694 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-achievement-unlocked — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    NOTE rate: 13.4/s, p90 126 ms on the system keyboard (shown; judged on the hardware keyboard's minute)
    CHECK ok drawn: 859 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-gemcraft — fail

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK FAIL rate: content 14.0/s; the bar 27.0 (nine tenths of the lower of 30 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 76 ms (at most 67, twice the authored period)
    CHECK FAIL baseline: content 14.0/s against the stored middle of 3 minutes, 19.8 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 76 ms against the stored middle 71 (over twice it and 20 ms, 162, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-papas-burgeria — pass

    CHECK ok first-screen: the first screen 1.1 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 21.6/s; the bar 14.2 (nine tenths of the lower of 30 authored and the software path's 15.8)
    CHECK ok spacing: shown frames' p90 72 ms (at most 67, twice the authored period, or within a tenth of the software path's 87)
    CHECK ok baseline: content 21.6/s against the stored middle of 3 minutes, 23.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 72 ms against the stored middle 64 (over twice it and 20 ms, 148, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-paper-airplane — known

    CHECK ok first-screen: the first screen 0.3 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 9.8/s; the bar 5.9 (nine tenths of the lower of 31 authored and the stock's 6.6)
    CHECK FAIL spacing: shown frames' p90 169 ms (at most 65, twice the authored period, or within a tenth of the stock's 116)
    CHECK ok baseline: content 9.8/s against the stored middle of 5 minutes, 10.2 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 169 ms against the stored middle 157 (over twice it and 20 ms, 334, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-achievement-unlocked-hw — pass

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK ok rate: content 17.2/s; the bar 12.6 (nine tenths of the lower of 30 authored and the software path's 14.0)
    CHECK ok spacing: shown frames' p90 83 ms (at most 67, twice the authored period, or within a tenth of the software path's 104)
    CHECK ok baseline: content 17.2/s against the stored middle of 3 minutes, 16.6 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 83 ms against the stored middle 88 (over twice it and 20 ms, 196, fails)
    CHECK ok drawn: 757 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

