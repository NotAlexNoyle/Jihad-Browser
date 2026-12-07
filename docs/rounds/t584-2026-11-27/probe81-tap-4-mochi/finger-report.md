# Finger suite report — 2026-12-06T02:09:50

Shells: mochi. Scripts: 1. 147 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | legs-keys-pretap | **pass** | 11 ok, 0 failed | CHECK ok 51-av-sync-picture-wait-max: a tap's first changed picture 46.3 ms after it at the median, 75.1 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (570889/583273859) jihad (start) running, process 16545
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (570895/468143931) jihad-mochi (start) running, process 18487
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (570900/381793708) jihad-mojo (start) running, process 11603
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

### mochi / legs-keys-pretap — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off
    WAIT ok 19-rect m
    WAIT ok 20-still m
    CHECK ok 43-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 52-plugin: plugin-container 15254: alive (state S, cpu ticks 443 to 461)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796541035821 1796541039118 1796541042392 1796541045712 1796541048801 1796541051866 1796541055140 1796541058669 1796541061943 1796541065310 | tap at 1796541035494 ms: the first sound 327 ms after it | tap at 1796541038781 ms: the first sound 337 ms after it | tap at 1796541042046 ms: the first sound 346 ms after it | tap at 1796541045395 ms: the first sound 317 ms after it | tap at 1796541048452 ms: the first sound 349 ms after it | tap at 1796541051514 ms: the first sound 352 ms after it | tap at 1796541054798 ms: the first sound 342 ms after it | tap at 1796541058340 ms: the first sound 329 ms after it | tap at 1796541061646 ms: the first sound 297 ms after it | tap at 1796541064945 ms: the first sound 365 ms after it
    CHECK ok 45-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 46-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 47-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796541033853.1 ms by the reads' lowest (1796541034093.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 362 reads, 316 flips | 10 of 10 events paired: the sound 58.6 ms after its picture at the median, from 11.7 to 94.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796541036118.8, 7.2), (1796541041398.8, 10.7), (1796541075633.5, 13.7), (1796541080199.4, 9.6), (1796541084929.4, 13.1), (1796541089831.8, 18.6), (1796541089859.8, 23.4), (1796541089889.9, 30.2)] | without the sink's latency: from 11.7 to 94.5 | a tap's first changed picture 46.3 ms after it at the median, 75.1 at most | {"tap": 1796541035494.0, "picture_wait": 75.1, "sound_wait": 86.8, "offset": 11.7, "offset_mixed": 11.7} | {"tap": 1796541038781.0, "picture_wait": 48.3, "sound_wait": 107.0,
    CHECK ok 48-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 49-av-sync-early-max: the earliest sound 11.7 ms against its picture without the sink's latency (11.7 with it), the median 58.6 (at most 45 early)
    CHECK ok 50-av-sync-late-max: the latest sound 94.5 ms after its picture, the median 58.6 (at most 125 late)
    CHECK ok 51-av-sync-picture-wait-max: a tap's first changed picture 46.3 ms after it at the median, 75.1 at most (at most 250)

