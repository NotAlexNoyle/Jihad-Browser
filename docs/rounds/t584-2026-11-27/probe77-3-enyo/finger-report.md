# Finger suite report — 2026-12-05T20:05:44

Shells: enyo. Scripts: 1. 142 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | legs-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 46-av-sync-late-max: the latest sound 173.3 ms after its picture, the median 41.2 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (549038/797055574) jihad (start) running, process 9491
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (549044/178099275) jihad-mochi (start) running, process 2053
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (549048/479114683) jihad-mojo (start) running, process 20184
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

### enyo / legs-keys — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +3 s, load done at +10 s, 6 content frames at +10 s; the GPU path, frames of
    WAIT ok 17-rect m
    WAIT ok 18-still m
    CHECK ok 39-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 48-plugin: plugin-container 5708: alive (state S, cpu ticks 455 to 473)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796519182772 1796519185767 1796519188971 1796519192199 1796519195612 1796519198863 1796519201928 1796519205225 1796519208523 1796519211866 | tap at 1796519182236 ms: the first sound 536 ms after it | tap at 1796519185444 ms: the first sound 323 ms after it | tap at 1796519188664 ms: the first sound 307 ms after it | tap at 1796519191864 ms: the first sound 335 ms after it | tap at 1796519195310 ms: the first sound 302 ms after it | tap at 1796519198555 ms: the first sound 308 ms after it | tap at 1796519201613 ms: the first sound 315 ms after it | tap at 1796519204879 ms: the first sound 346 ms after it | tap at 1796519208189 ms: the first sound 334 ms after it | tap at 1796519211489 ms: the first sound 377 ms after it
    CHECK ok 41-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 42-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 43-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796519180554.2 ms by the reads' lowest (1796519180799.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 363 reads, 351 flips | 10 of 10 events paired: the sound 41.2 ms after its picture at the median, from 27.4 to 173.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796519183309.9, 6.7), (1796519185049.3, 10.8), (1796519236531.3, 17.1), (1796519236562.0, 24.5), (1796519236589.4, 28.6)] | without the sink's latency: from 27.4 to 173.3 | a tap's first changed picture 40.6 ms after it at the median, 117.5 at most | {"tap": 1796519182236.0, "picture_wait": 117.5, "sound_wait": 290.8, "offset": 173.3, "offset_mixed": 173.3} | {"tap": 1796519185444.0, "picture_wait": 48.5, "sound_wait": 89.0, "offset": 40.5, "offset_mixed": 40.5} | {"tap": 1796519188664.0, "p
    CHECK ok 44-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 45-av-sync-early-max: the earliest sound 27.4 ms against its picture without the sink's latency (27.4 with it), the median 41.2 (at most 45 early)
    CHECK FAIL 46-av-sync-late-max: the latest sound 173.3 ms after its picture, the median 41.2 (at most 125 late)
    CHECK ok 47-av-sync-picture-wait-max: a tap's first changed picture 40.6 ms after it at the median, 117.5 at most (at most 250)

