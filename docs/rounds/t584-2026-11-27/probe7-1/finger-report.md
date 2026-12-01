# Finger suite report — 2026-11-30T14:36:17

Shells: enyo. Scripts: 3. 270 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | keys-first-trace | **pass** | 6 ok, 0 failed | CHECK ok 20-sound-onsets-min: 2 sounds begin (at least 2) | cavekit-flash.md R14 |
| enyo | piano-blank-first | **pass** | 7 ok, 0 failed | CHECK ok 22-sound-onsets-min: 2 sounds begin (at least 2) | cavekit-flash.md R14 |
| enyo | piano-first-trace | **fail** | 6 ok, 2 failed | CHECK FAIL 25-sound-onsets-min: 1 sounds begin (at least 3) / CHECK FAIL 26-av-sync-events-min: 1 of 3 events with a sound and a picture (at least 3) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (97407/633176247) jihad (start) running, process 12501
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (97412/784763504) jihad-mochi (start) running, process 24060
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (97418/139559503) jihad-mojo (start) running, process 28277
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

### enyo / keys-first-trace — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off 
    WAIT ok 9-rect m
    WAIT ok 10-still m
    CHECK ok 14-quiet: no line FATAL SIGNAL for 3 s
    CHECK ok 17-quiet: no line FATAL SIGNAL for 3 s
    CHECK ok 21-plugin: plugin-container 983: alive (state S, cpu ticks 174 to 188)
    SOUND sound: 12.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 2 | onsets at ms: 1796067424579 1796067430547 | tap at 1796067423837 ms: the first sound 742 ms after it | tap at 1796067430270 ms: the first sound 277 ms after it
    CHECK ok 20-sound-onsets-min: 2 sounds begin (at least 2)

### enyo / piano-blank-first — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 13 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 9-rect m
    WAIT ok 10-still m
    CHECK ok 13-quiet: no line FATAL SIGNAL for 3 s
    CHECK ok 16-quiet: no line FATAL SIGNAL for 3 s
    CHECK ok 19-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 23-plugin: plugin-container 5376: alive (state S, cpu ticks 279 to 294)
    SOUND sound: 16.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 2 | onsets at ms: 1796067505254 1796067511602 | tap at 1796067499077 ms: the first sound 6177 ms after it | tap at 1796067505072 ms: the first sound 182 ms after it | tap at 1796067511443 ms: the first sound 159 ms after it
    CHECK ok 22-sound-onsets-min: 2 sounds begin (at least 2)

### enyo / piano-first-trace — fail

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +10 s, 9 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 16-quiet: no line FATAL SIGNAL for 3 s
    CHECK ok 19-quiet: no line FATAL SIGNAL for 3 s
    CHECK ok 22-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 27-plugin: plugin-container 9481: alive (state S, cpu ticks 310 to 322)
    SOUND sound: 18.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 1 | onsets at ms: 1796067592161 | tap at 1796067584445 ms: the first sound 7716 ms after it | tap at 1796067591950 ms: the first sound 211 ms after it | tap at 1796067600203 ms: no sound begins after it
    CHECK FAIL 25-sound-onsets-min: 1 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796067580703.3 ms by the reads' lowest (1796067580725.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 1 sounds, 153 reads, 138 flips | 1 of 3 events paired: the sound 130.0 ms after its picture at the median, from 130.0 to 130.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796067598596.2, 7.1), (1796067598756.8, 34.8)] | without the sink's latency: from 130.0 to 130.0 | a tap's first changed picture 59.6 ms after it at the median, 159.1 at most | {"tap": 1796067584445.0, "picture_wait": 159.1, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796067591950.0, "picture_wait": 59.6, "sound_wait": 189.6, "offset": 130.0, "offset_mixed": 130.0} | {"tap": 1796067600203.0, "picture_wait": 54.8, "sound_wait": null, "offset": null, "offset_mixed": nul
    CHECK FAIL 26-av-sync-events-min: 1 of 3 events with a sound and a picture (at least 3)

