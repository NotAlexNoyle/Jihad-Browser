# Finger suite report — 2026-12-05T23:23:47

Shells: mochi. Scripts: 1. 143 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | h264-sync-mp4 | **fail** | 8 ok, 2 failed | CHECK FAIL 22-wait-text: vmeta never read codec=7 within the bound / CHECK FAIL 28-av-sync-late-max: the latest sound 153.2 ms after its picture, the median 125.8 (at most 125 late); frames: kept/mochi-h264-sync-mp4-22-wait-text_.jpg | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (560921/175174753) jihad (start) running, process 10365
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (560926/275887789) jihad-mochi (start) running, process 24188
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (560931/451353863) jihad-mojo (start) running, process 16323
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
DEVICE ok overall: 4% of /tmp used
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

### mochi / h264-sync-mp4 — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264-main.mp4: connected at +1 s, load done at +9 s, 9 content
    WAIT ok 18-rect m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 29 s
    CHECK FAIL 22-wait-text: vmeta never read codec=7 within the bound
    CHECK ok 29-plugin: plugin-container 20179: alive (state S, cpu ticks 2801 to 2820)
    SOUND sound: 28.0 s, peak 27247: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796531064295 1796531066003 1796531067378 1796531070212 1796531071587 1796531073878 1796531075503 1796531078212 1796531079712 1796531082087 1796531083795 1796531086378 1796531087878 1796531090295
    CHECK ok 23-sound-onsets-min: 14 sounds begin (at least 8)
    CHECK ok 24-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 25-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1796531063845.9 ms by the reads' lowest (1796531063862.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 1037 reads, 1032 flips | 13 of 13 events paired: the sound 125.8 ms after its picture at the median, from 100.7 to 153.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796531067869.3, 3.1), (1796531080110.2, 6.6), (1796531091648.5, 12.4), (1796531091873.7, 24.6)] | without the sink's latency: from 100.7 to 153.2 | {"picture": 1796531065860.6, "sound": 1796531065988.8, "offset": 128.2, "offset_mixed": 128.2} | {"picture": 1796531067230.7, "sound": 1796531067364.0, "offset": 133.3, "offset_mixed": 133.3} | {"picture": 1796531070075.2, "sound": 1796531070198.7, "offset": 123.5, "offset_mixed": 123.5} | {"picture": 1796531071450.2, "sound": 1796531071574.0
    CHECK ok 26-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 27-av-sync-early-max: the earliest sound 100.7 ms against its picture without the sink's latency (100.7 with it), the median 125.8 (at most 45 early)
    CHECK FAIL 28-av-sync-late-max: the latest sound 153.2 ms after its picture, the median 125.8 (at most 125 late)

