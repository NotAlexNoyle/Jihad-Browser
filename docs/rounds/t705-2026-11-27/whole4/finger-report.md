# Finger suite report — 2026-11-28T17:17:27

Shells: enyo, mochi, mojo. Scripts: 1. 859 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-title-samorost-intro | **fail** | 9 ok, 2 failed | CHECK FAIL reacted: pictures the control never showed in 1 of 12 windows under input / CHECK FAIL rate: content 22.0/s; the bar 22.5 (nine tenths of the lower of 25 authored and nothing measured); frames: kept/enyo-flash-title-samorost-intro-first.jpg, kept/enyo-flash-title-samorost-intro-play.jpg | cavekit-flash.md R6 |
| mochi | flash-title-samorost-intro | **fail** | 9 ok, 2 failed | CHECK FAIL reacted: pictures the control never showed in 1 of 12 windows under input / CHECK FAIL rate: content 21.8/s; the bar 22.5 (nine tenths of the lower of 25 authored and nothing measured); frames: kept/mochi-flash-title-samorost-intro-first.jpg, kept/mochi-flash-title-samorost-intro-play.jpg | cavekit-flash.md R6 |
| mojo | flash-title-samorost-intro | **fail** | 9 ok, 2 failed | CHECK FAIL reacted: pictures the control never showed in 1 of 12 windows under input / CHECK FAIL rate: content 21.2/s; the bar 22.5 (nine tenths of the lower of 25 authored and nothing measured); frames: kept/mojo-flash-title-samorost-intro-first.jpg, kept/mojo-flash-title-samorost-intro-play.jpg | cavekit-flash.md R6 |

## The device at the end

```
DEVICE ok job-enyo: (35337/289669304) jihad (start) running, process 12453
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (35340/944834341) jihad-mochi (start) running, process 12390
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (35345/553200562) jihad-mojo (start) running, process 22664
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

### enyo / flash-title-samorost-intro — fail

    CHECK ok first-screen: the first screen 0.1 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 1 of 12 windows under input
    CHECK FAIL rate: content 22.0/s; the bar 22.5 (nine tenths of the lower of 25 authored and nothing measured)
    CHECK ok spacing: shown frames' p90 60 ms (at most 80, twice the authored period)
    CHECK ok baseline: content 22.0/s against the stored middle of 3 minutes, 19.2 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 60 ms against the stored middle 70 (over twice it and 20 ms, 160, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mochi / flash-title-samorost-intro — fail

    CHECK ok first-screen: the first screen 0.0 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 1 of 12 windows under input
    CHECK FAIL rate: content 21.8/s; the bar 22.5 (nine tenths of the lower of 25 authored and nothing measured)
    CHECK ok spacing: shown frames' p90 63 ms (at most 80, twice the authored period)
    CHECK ok baseline: content 21.8/s against the stored middle of 3 minutes, 19.2 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 63 ms against the stored middle 70 (over twice it and 20 ms, 160, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

### mojo / flash-title-samorost-intro — fail

    CHECK ok first-screen: the first screen 0.3 off its reference (under 8)
    CHECK FAIL reacted: pictures the control never showed in 1 of 12 windows under input
    CHECK FAIL rate: content 21.2/s; the bar 22.5 (nine tenths of the lower of 25 authored and nothing measured)
    CHECK ok spacing: shown frames' p90 64 ms (at most 80, twice the authored period)
    CHECK ok baseline: content 21.2/s against the stored middle of 3 minutes, 19.2 (a fall of more than a tenth fails)
    CHECK ok baseline-p90: shown frames' p90 64 ms against the stored middle 70 (over twice it and 20 ms, 160, fails)
    CHECK ok drawn: 4096 colours in the movie's rectangle at the end (8 or more)
    CHECK ok player: plugin-container the same process throughout
    CHECK ok card: the card open at the end
    CHECK ok faults: 0 faults in the daemon's log
    CHECK ok orphan: no player outlived its card

