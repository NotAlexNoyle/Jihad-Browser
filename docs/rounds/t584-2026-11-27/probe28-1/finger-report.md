# Finger suite report — 2026-12-01T14:25:42

Shells: enyo, mochi, mojo. Scripts: 2. 1567 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 44-av-sync-late-max: the latest sound 152.8 ms after its picture, the median 48.8 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **fail** | 3 ok, 8 failed | CHECK FAIL 13-wait-rect: no element m with a size within the bound / CHECK FAIL 14-wait-still: the region m never held still / CHECK FAIL 36-plugin: plugin-container none: gone, wanted alive (state ?, cpu ticks ? to ?) / CHECK FAIL 29-sound-onsets-min: 0 sounds begin (at least 5) / CHECK FAIL 32-av-; frames: kept/enyo-flash-sync-app-piano-13-wait-rect_.jpg, kept/enyo-flash-sync-app-piano-14-wait-still_.jpg, kept/enyo-flash-sync-app-piano-36-plugin_.jpg | cavekit-flash.md R14 |
| mochi | flash-sync-app-keys | **fail** | 3 ok, 8 failed | CHECK FAIL 15-wait-rect: no element m with a size within the bound / CHECK FAIL 16-wait-still: the region m never held still / CHECK FAIL 46-plugin: plugin-container none: gone, wanted alive (state ?, cpu ticks ? to ?) / CHECK FAIL 39-sound-onsets-min: 0 sounds begin (at least 8) / CHECK FAIL 42-av-; frames: kept/mochi-flash-sync-app-keys-15-wait-rect_.jpg, kept/mochi-flash-sync-app-keys-16-wait-still_.jpg, kept/mochi-flash-sync-app-keys-46-plugin_.jpg | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 3 ok, 8 failed | CHECK FAIL 13-wait-rect: no element m with a size within the bound / CHECK FAIL 14-wait-still: the region m never held still / CHECK FAIL 36-plugin: plugin-container none: gone, wanted alive (state ?, cpu ticks ? to ?) / CHECK FAIL 29-sound-onsets-min: 0 sounds begin (at least 5) / CHECK FAIL 32-av-; frames: kept/mochi-flash-sync-app-piano-13-wait-rect_.jpg, kept/mochi-flash-sync-app-piano-14-wait-still_.jpg, kept/mochi-flash-sync-app-piano-36-plugin_.jpg | cavekit-flash.md R14 |
| mojo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 51.2 ms after it at the median, 174.0 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 65.5 ms after it at the median, 133.4 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (184466/993192716) jihad (start) running, process 22208
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (184472/283362493) jihad-mochi (start) running, process 18113
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (184476/774029454) jihad-mojo (start) running, process 26768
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

### enyo / flash-sync-app-keys — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +11 s, 13 content frames at +11 s; the GPU path, frames o
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 2972: alive (state S, cpu ticks 449 to 466)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796153188783 1796153193683 1796153198304 1796153202739 1796153207406 1796153212328 1796153217112 1796153221686 1796153226702 1796153231299 | tap at 1796153188280 ms: the first sound 503 ms after it | tap at 1796153193367 ms: the first sound 316 ms after it | tap at 1796153197927 ms: the first sound 377 ms after it | tap at 1796153202408 ms: the first sound 331 ms after it | tap at 1796153207106 ms: the first sound 300 ms after it | tap at 1796153211949 ms: the first sound 379 ms after it | tap at 1796153216785 ms: the first sound 327 ms after it | tap at 1796153221360 ms: the first sound 326 ms after it | tap at 1796153226341 ms: the first sound 361 ms after it | tap at 1796153230985 ms: the first sound 314 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796153185398.2 ms by the reads' lowest (1796153185632.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 369 reads, 347 flips | 10 of 10 events paired: the sound 48.8 ms after its picture at the median, from 20.4 to 152.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796153185655.3, 88.6), (1796153186035.4, 23.5), (1796153186164.9, 17.4), (1796153186246.4, 4.3), (1796153240936.7, 9.4), (1796153241396.2, 14.7), (1796153241426.5, 21.8)] | without the sink's latency: from 20.4 to 152.8 | a tap's first changed picture 49.8 ms after it at the median, 116.8 at most | {"tap": 1796153188280.0, "picture_wait": 116.8, "sound_wait": 269.6, "offset": 152.8, "offset_mixed": 152.8} | {"tap": 1796153193367.0, "picture_wait": 49.9, "sound_wait": 85.2, "offset": 35.3, "o
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 20.4 ms against its picture without the sink's latency (20.4 with it), the median 48.8 (at most 45 early)
    CHECK FAIL 44-av-sync-late-max: the latest sound 152.8 ms after its picture, the median 48.8 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 49.8 ms after it at the median, 116.8 at most (at most 250)

### enyo / flash-sync-app-piano — fail

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 3 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    CHECK FAIL 13-wait-rect: no element m with a size within the bound
    CHECK FAIL 14-wait-still: the region m never held still
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK FAIL 36-plugin: plugin-container none: gone, wanted alive (state ?, cpu ticks ? to ?)
    SOUND sound: 35.0 s, peak 0: too quiet to read (a peak under 200 of 32768)
    CHECK FAIL 29-sound-onsets-min: 0 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    CHECK FAIL 32-av-sync-events-min: no pictures or no read times pulled (sound-record needs a REGION)
    CHECK FAIL 33-av-sync-early-max: no pictures or no read times pulled (sound-record needs a REGION)
    CHECK FAIL 34-av-sync-late-max: no pictures or no read times pulled (sound-record needs a REGION)
    CHECK FAIL 35-av-sync-picture-wait-max: no pictures or no read times pulled (sound-record needs a REGION)

### mochi / flash-sync-app-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +8 s, 4 content frames at +9 s; the GPU path, frames off
    CHECK FAIL 15-wait-rect: no element m with a size within the bound
    CHECK FAIL 16-wait-still: the region m never held still
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK FAIL 46-plugin: plugin-container none: gone, wanted alive (state ?, cpu ticks ? to ?)
    SOUND sound: 56.0 s, peak 0: too quiet to read (a peak under 200 of 32768)
    CHECK FAIL 39-sound-onsets-min: 0 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    CHECK FAIL 42-av-sync-events-min: no pictures or no read times pulled (sound-record needs a REGION)
    CHECK FAIL 43-av-sync-early-max: no pictures or no read times pulled (sound-record needs a REGION)
    CHECK FAIL 44-av-sync-late-max: no pictures or no read times pulled (sound-record needs a REGION)
    CHECK FAIL 45-av-sync-picture-wait-max: no pictures or no read times pulled (sound-record needs a REGION)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 4 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    CHECK FAIL 13-wait-rect: no element m with a size within the bound
    CHECK FAIL 14-wait-still: the region m never held still
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK FAIL 36-plugin: plugin-container none: gone, wanted alive (state ?, cpu ticks ? to ?)
    SOUND sound: 35.0 s, peak 0: too quiet to read (a peak under 200 of 32768)
    CHECK FAIL 29-sound-onsets-min: 0 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    CHECK FAIL 32-av-sync-events-min: no pictures or no read times pulled (sound-record needs a REGION)
    CHECK FAIL 33-av-sync-early-max: no pictures or no read times pulled (sound-record needs a REGION)
    CHECK FAIL 34-av-sync-late-max: no pictures or no read times pulled (sound-record needs a REGION)
    CHECK FAIL 35-av-sync-picture-wait-max: no pictures or no read times pulled (sound-record needs a REGION)

### mojo / flash-sync-app-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +3 s, load done at +10 s, 10 content frames at +10 s; the GPU path, frames o
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 19534: alive (state S, cpu ticks 451 to 472)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796154514867 1796154519680 1796154524742 1796154529804 1796154534611 1796154539649 1796154544433 1796154549402 1796154554324 1796154559293 | tap at 1796154514459 ms: the first sound 408 ms after it | tap at 1796154519347 ms: the first sound 333 ms after it | tap at 1796154524402 ms: the first sound 340 ms after it | tap at 1796154529479 ms: the first sound 325 ms after it | tap at 1796154534226 ms: the first sound 385 ms after it | tap at 1796154539329 ms: the first sound 320 ms after it | tap at 1796154544116 ms: the first sound 317 ms after it | tap at 1796154549041 ms: the first sound 361 ms after it | tap at 1796154553985 ms: the first sound 339 ms after it | tap at 1796154558959 ms: the first sound 334 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796154511258.8 ms by the reads' lowest (1796154511490.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 360 reads, 332 flips | 10 of 10 events paired: the sound 45.1 ms after its picture at the median, from 2.9 to 106.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796154511514.0, 77.4), (1796154512154.2, 25.2), (1796154512184.5, 19.4), (1796154530386.1, 3.3), (1796154567070.0, 7.3), (1796154567256.3, 14.2), (1796154567284.9, 19.6)] | without the sink's latency: from 2.9 to 106.5 | a tap's first changed picture 51.2 ms after it at the median, 174.0 at most | {"tap": 1796154514459.0, "picture_wait": 174.0, "sound_wait": 176.9, "offset": 2.9, "offset_mixed": 2.9} | {"tap": 1796154519347.0, "picture_wait": 54.5, "sound_wait": 102.5, "offset": 47.9, "offset
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 2.9 ms against its picture without the sink's latency (2.9 with it), the median 45.1 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 106.5 ms after its picture, the median 45.1 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 51.2 ms after it at the median, 174.0 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 24072: alive (state S, cpu ticks 395 to 412)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796154639897 1796154645126 1796154650373 1796154655645 1796154660612 | tap at 1796154634924 ms: the first sound 4973 ms after it | tap at 1796154639690 ms: the first sound 207 ms after it | tap at 1796154644953 ms: the first sound 173 ms after it | tap at 1796154650214 ms: the first sound 159 ms after it | tap at 1796154655494 ms: the first sound 151 ms after it | tap at 1796154660456 ms: the first sound 156 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796154631773.7 ms by the reads' lowest (1796154631794.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 261 reads, 247 flips | 5 of 6 events paired: the sound 77.9 ms after its picture at the median, from 63.6 to 121.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796154644388.0, 3.4), (1796154666567.1, 9.9), (1796154666758.5, 15.6), (1796154666786.5, 20.4), (1796154666823.9, 34.6)] | without the sink's latency: from 63.6 to 121.1 | a tap's first changed picture 65.5 ms after it at the median, 133.4 at most | {"tap": 1796154634924.0, "picture_wait": 133.4, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796154639690.0, "picture_wait": 65.9, "sound_wait": 187.0, "offset": 121.1, "offset_mixed": 121.1} | {"tap": 1796154644953.0, "pictu
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 63.6 ms against its picture without the sink's latency (63.6 with it), the median 77.9 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 121.1 ms after its picture, the median 77.9 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 65.5 ms after it at the median, 133.4 at most (at most 250)

