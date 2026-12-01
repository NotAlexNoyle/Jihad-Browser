# Finger suite report — 2026-12-01T01:00:05

Shells: enyo. Scripts: 4. 358 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | piano-shim-all0 | **fail** | 4 ok, 2 failed | CHECK FAIL 21-sound-onsets-min: 1 sounds begin (at least 3) / CHECK FAIL 22-av-sync-events-min: 1 of 3 events with a sound and a picture (at least 3) | cavekit-flash.md R14 |
| enyo | piano-shim-cap0 | **fail** | 4 ok, 2 failed | CHECK FAIL 21-sound-onsets-min: 1 sounds begin (at least 3) / CHECK FAIL 22-av-sync-events-min: 1 of 3 events with a sound and a picture (at least 3) | cavekit-flash.md R14 |
| enyo | piano-shim-delay0 | **fail** | 4 ok, 2 failed | CHECK FAIL 21-sound-onsets-min: 2 sounds begin (at least 3) / CHECK FAIL 22-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3) | cavekit-flash.md R14 |
| enyo | piano-shim-preopen0 | **fail** | 4 ok, 2 failed | CHECK FAIL 21-sound-onsets-min: 1 sounds begin (at least 3) / CHECK FAIL 22-av-sync-events-min: 1 of 3 events with a sound and a picture (at least 3) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (134920/89274165) jihad (start) running, process 4115
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (134926/334082608) jihad-mochi (start) running, process 11762
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (134931/556611793) jihad-mojo (start) running, process 13103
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

### enyo / piano-shim-all0 — fail

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 10 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 23-plugin: plugin-container 21475: alive (state S, cpu ticks 252 to 262)
    SOUND sound: 14.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 1 | onsets at ms: 1796104853763 | tap at 1796104847655 ms: the first sound 6108 ms after it | tap at 1796104852982 ms: the first sound 781 ms after it | tap at 1796104858188 ms: no sound begins after it
    CHECK FAIL 21-sound-onsets-min: 1 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796104844482.0 ms by the reads' lowest (1796104844486.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 1 sounds, 128 reads, 120 flips | 1 of 3 events paired: the sound 721.9 ms after its picture at the median, from 721.9 to 721.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796104852620.2, 3.4), (1796104858468.5, 8.1), (1796104858498.3, 14.6)] | without the sink's latency: from 721.9 to 721.9 | a tap's first changed picture 57.4 ms after it at the median, 96.4 at most | {"tap": 1796104847655.0, "picture_wait": 96.4, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796104852982.0, "picture_wait": 57.4, "sound_wait": 779.3, "offset": 721.9, "offset_mixed": 721.9} | {"tap": 1796104858188.0, "picture_wait": 50.9, "sound_wait": null, "offset": nul
    CHECK FAIL 22-av-sync-events-min: 1 of 3 events with a sound and a picture (at least 3)

### enyo / piano-shim-cap0 — fail

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 23-plugin: plugin-container 25458: alive (state S, cpu ticks 283 to 296)
    SOUND sound: 14.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 1 | onsets at ms: 1796104936984 | tap at 1796104930741 ms: the first sound 6243 ms after it | tap at 1796104936177 ms: the first sound 807 ms after it | tap at 1796104941311 ms: no sound begins after it
    CHECK FAIL 21-sound-onsets-min: 1 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796104927416.1 ms by the reads' lowest (1796104927426.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 1 sounds, 132 reads, 122 flips | 1 of 3 events paired: the sound 741.1 ms after its picture at the median, from 741.1 to 741.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796104941378.9, 6.4), (1796104941443.3, 25.5)] | without the sink's latency: from 741.1 to 741.1 | a tap's first changed picture 56.2 ms after it at the median, 96.9 at most | {"tap": 1796104930741.0, "picture_wait": 96.9, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796104936177.0, "picture_wait": 56.2, "sound_wait": 797.3, "offset": 741.1, "offset_mixed": 741.1} | {"tap": 1796104941311.0, "picture_wait": 52.5, "sound_wait": null, "offset": null, "offset_mixed": null}
    CHECK FAIL 22-av-sync-events-min: 1 of 3 events with a sound and a picture (at least 3)

### enyo / piano-shim-delay0 — fail

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 23-plugin: plugin-container 29627: alive (state S, cpu ticks 248 to 260)
    SOUND sound: 14.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 2 | onsets at ms: 1796105023320 1796105028204 | tap at 1796105017753 ms: the first sound 5567 ms after it | tap at 1796105023158 ms: the first sound 162 ms after it | tap at 1796105028047 ms: the first sound 157 ms after it
    CHECK FAIL 21-sound-onsets-min: 2 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796105014492.3 ms by the reads' lowest (1796105014514.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 2 sounds, 127 reads, 120 flips | 2 of 3 events paired: the sound 82.5 ms after its picture at the median, from 78.7 to 86.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796105019837.8, 3.3)] | without the sink's latency: from 78.7 to 86.3 | a tap's first changed picture 62.3 ms after it at the median, 92.0 at most | {"tap": 1796105017753.0, "picture_wait": 92.0, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796105023158.0, "picture_wait": 62.3, "sound_wait": 141.0, "offset": 78.7, "offset_mixed": 78.7} | {"tap": 1796105028047.0, "picture_wait": 52.3, "sound_wait": 138.6, "offset": 86.3, "offset_mixed": 86.3}
    CHECK FAIL 22-av-sync-events-min: 2 of 3 events with a sound and a picture (at least 3)

### enyo / piano-shim-preopen0 — fail

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 13 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 11-rect m
    WAIT ok 12-still m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 23-plugin: plugin-container 1191: alive (state S, cpu ticks 281 to 294)
    SOUND sound: 14.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 1 | onsets at ms: 1796105106772 | tap at 1796105100960 ms: the first sound 5812 ms after it | tap at 1796105106583 ms: the first sound 189 ms after it | tap at 1796105111652 ms: no sound begins after it
    CHECK FAIL 21-sound-onsets-min: 1 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1796105097638.2 ms by the reads' lowest (1796105097653.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 1 sounds, 130 reads, 120 flips | 1 of 3 events paired: the sound 116.2 ms after its picture at the median, from 116.2 to 116.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796105107777.6, 4.0), (1796105111585.5, 15.3), (1796105111615.6, 19.4), (1796105111666.2, 26.3)] | without the sink's latency: from 116.2 to 116.2 | a tap's first changed picture 76.3 ms after it at the median, 135.4 at most | {"tap": 1796105100960.0, "picture_wait": 135.4, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796105106583.0, "picture_wait": 58.8, "sound_wait": 175.0, "offset": 116.2, "offset_mixed": 116.2} | {"tap": 1796105111652.0, "picture_wait": 76.3, "soun
    CHECK FAIL 22-av-sync-events-min: 1 of 3 events with a sound and a picture (at least 3)

