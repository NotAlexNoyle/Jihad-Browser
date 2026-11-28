# Finger suite report — 2026-11-28T17:35:54

Shells: enyo, mochi, mojo. Scripts: 1. 1261 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-title-duck-life-4 | **known** | 7 ok, 2 failed | the open defect T-576, T-576: CHECK FAIL rate: content 13.2/s; the bar 44.1 (nine tenths of the lower of 49 authored and / CHECK FAIL spacing: shown frames' p90 89 ms (at most 41, twice the authored period); frames: kept/enyo-flash-title-duck-life-4-first.jpg, kept/enyo-flash-title-duck-life-4-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-duck-life-4 | **known** | 7 ok, 2 failed | the open defect T-576, T-576: CHECK FAIL rate: content 12.8/s; the bar 44.1 (nine tenths of the lower of 49 authored and / CHECK FAIL spacing: shown frames' p90 84 ms (at most 41, twice the authored period); frames: kept/mochi-flash-title-duck-life-4-first.jpg, kept/mochi-flash-title-duck-life-4-play.jpg | cavekit-flash.md R6 |
| mojo | flash-title-duck-life-4 | **known** | 7 ok, 2 failed | the open defect T-576, T-576: CHECK FAIL rate: content 13.0/s; the bar 44.1 (nine tenths of the lower of 49 authored and / CHECK FAIL spacing: shown frames' p90 85 ms (at most 41, twice the authored period); frames: kept/mojo-flash-title-duck-life-4-first.jpg, kept/mojo-flash-title-duck-life-4-play.jpg | cavekit-flash.md R6 |

## The device at the end

```
DEVICE ok job-enyo: (36848/773921012) jihad (start) running, process 15899
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (36852/103265604) jihad-mochi (start) running, process 12390
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (36856/68188714) jihad-mojo (start) running, process 22664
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
DEVICE ok overall: 2% of /tmp used
grep: invalid option -- 'x'
BusyBox v1.17.3 () multi-call binary.

Usage: grep [-HhnlLoqvsriwFE] [-m N] [-A/B/C N] PATTERN/-e PATTERN.../-f FILE [FILE]...

Search for PATTERN in FILEs (or stdin)

Options:
	-H	Add 'filename:' prefix
	-h	Do not add 'filename:' prefix
	-n	Add 'line_no:' prefix
	-l	Show only names of files that match
	-L	Show only names of files that don't match
	-c	Show only count of matching lines
	-o	Show only the matching part of line
	-q	Quiet. Return 0 if PATTERN is found, 1 otherwise
	-v	Select non-matching lines
	-s	Suppress open and read errors
	-r	Recurse
	-i	Ignore case
	-w	Match whole words only
	-F	PATTERN is a literal (not regexp)
	-E	PATTERN is an extended regexp
	-m N	Match up to N times per file
	-A N	Print N lines of trailing context
	-B N	Print N lines of leading context
	-C N	Same as '-A N -B N'
	-e PTRN	Pattern to match
	-f FILE	Read pattern from file
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### enyo / flash-title-duck-life-4 — known

    CHECK ok first-screen: the first screen 5.0 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK FAIL rate: content 13.2/s; the bar 44.1 (nine tenths of the lower of 49 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 89 ms (at most 41, twice the authored period)
    NOTE baseline: no stored rate for the title
    CHECK ok drawn: 810 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-duck-life-4 — known

    CHECK ok first-screen: the first screen 5.2 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK FAIL rate: content 12.8/s; the bar 44.1 (nine tenths of the lower of 49 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 84 ms (at most 41, twice the authored period)
    NOTE baseline: no stored rate for the title
    CHECK ok drawn: 1560 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-duck-life-4 — known

    CHECK ok first-screen: the first screen 2.4 off its reference (under 8)
    CHECK ok reacted: pictures the control never showed in 12 of 12 windows under input
    CHECK FAIL rate: content 13.0/s; the bar 44.1 (nine tenths of the lower of 49 authored and nothing measured)
    CHECK FAIL spacing: shown frames' p90 85 ms (at most 41, twice the authored period)
    NOTE baseline: no stored rate for the title
    CHECK ok drawn: 809 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

