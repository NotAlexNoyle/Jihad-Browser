# Finger suite report — 2026-11-30T09:53:44

Shells: enyo. Scripts: 2. 182 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | keys-mp3-first | **fail** | 4 ok, 2 failed | CHECK FAIL 23-sound-onsets-min: 3 sounds begin (at least 4) / CHECK FAIL 24-av-sync-events-min: 3 of 4 events with a sound and a picture (at least 4) | cavekit-flash.md R14 |
| enyo | piano-same-twice | **fail** | 4 ok, 2 failed | CHECK FAIL 19-sound-onsets-min: 2 sounds begin (at least 3) / CHECK FAIL 20-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (80364/646979695) jihad (start) running, process 19681
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (80370/886141768) jihad-mochi (start) running, process 2378
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (80376/216496138) jihad-mojo (start) running, process 9063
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

### enyo / keys-mp3-first — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off 
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 21-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 25-plugin: plugin-container 13093: alive (state S, cpu ticks 230 to 243)
    SOUND sound: 16.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 3 | onsets at ms: 1796050467700 1796050471996 1796050476478 | tap at 1796050467125 ms: the first sound 575 ms after it | tap at 1796050471705 ms: the first sound 291 ms after it | tap at 1796050476162 ms: the first sound 316 ms after it | tap at 1796050480693 ms: no sound begins after it
    CHECK FAIL 23-sound-onsets-min: 3 sounds begin (at least 4)
    AVSYNC av-sync: first sample at 1796050464650.7 ms by the reads' lowest (1796050464837.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 3 sounds, 127 reads, 115 flips | 3 of 4 events paired: the sound 87.8 ms after its picture at the median, from 55.7 to 223.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796050470284.0, 3.3), (1796050480565.8, 9.4), (1796050480623.4, 17.3), (1796050480675.1, 25.9), (1796050480703.8, 31.3)] | without the sink's latency: from 55.7 to 223.8 | a tap's first changed picture 55.6 ms after it at the median, 165.4 at most | {"tap": 1796050467125.0, "picture_wait": 165.4, "sound_wait": 389.2, "offset": 223.8, "offset_mixed": 223.8} | {"tap": 1796050471705.0, "picture_wait": 51.9, "sound_wait": 107.6, "offset": 55.7, "offset_mixed": 55.7} | {"tap": 1796050476162.0, "pict
    CHECK FAIL 24-av-sync-events-min: 3 of 4 events with a sound and a picture (at least 4)

### enyo / piano-same-twice — fail

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 9-rect m
    WAIT ok 10-still m
    CHECK ok 17-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 21-plugin: plugin-container 17136: alive (state S, cpu ticks 259 to 273)
    SOUND sound: 14.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 2 | onsets at ms: 1796050554000 1796050558536 | tap at 1796050549110 ms: the first sound 4890 ms after it | tap at 1796050553803 ms: the first sound 197 ms after it | tap at 1796050558395 ms: the first sound 141 ms after it
    CHECK FAIL 19-sound-onsets-min: 2 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796050546636.1 ms by the reads' lowest (1796050546655.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 2 sounds, 128 reads, 119 flips | 2 of 3 events paired: the sound 96.7 ms after its picture at the median, from 72.2 to 121.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796050556915.0, 3.6), (1796050560236.4, 7.7), (1796050560557.4, 12.6), (1796050560585.1, 17.1), (1796050560617.0, 20.7), (1796050560667.8, 30.1)] | without the sink's latency: from 72.2 to 121.2 | a tap's first changed picture 58.4 ms after it at the median, 129.8 at most | {"tap": 1796050549110.0, "picture_wait": 129.8, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796050553803.0, "picture_wait": 58.4, "sound_wait": 179.6, "offset": 121.2, "offset_mixed": 121.2} | {"tap"
    CHECK FAIL 20-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3)

