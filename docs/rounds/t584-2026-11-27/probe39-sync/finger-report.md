# Finger suite report — 2026-12-01T18:25:41

Shells: enyo, mochi, mojo. Scripts: 2. 705 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 48.8 ms after it at the median, 121.2 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 64.0 ms after it at the median, 145.4 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-keys | **fail** | 9 ok, 2 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -155.3 ms against its picture without the sink's latency (-155.3 with it), the median 56.5 (at most 45 early) / CHECK FAIL 45-av-sync-picture-wait-max: a tap's first changed picture 48.6 ms after it at the median, 271.6 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 65.2 ms after it at the median, 375.3 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -69.3 ms against its picture without the sink's latency (-69.3 with it), the median 48.5 (at most 45 early) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 68.8 ms after it at the median, 164.5 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (198004/130701353) jihad (start) running, process 31945
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (198008/326695870) jihad-mochi (start) running, process 8556
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (198013/467279128) jihad-mojo (start) running, process 17322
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

### enyo / flash-sync-app-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 24472: alive (state S, cpu ticks 456 to 470)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796167586060 1796167590008 1796167593816 1796167597601 1796167601409 1796167605287 1796167608932 1796167612810 1796167616711 1796167620612 | tap at 1796167585705 ms: the first sound 355 ms after it | tap at 1796167589625 ms: the first sound 383 ms after it | tap at 1796167593441 ms: the first sound 375 ms after it | tap at 1796167597293 ms: the first sound 308 ms after it | tap at 1796167601087 ms: the first sound 322 ms after it | tap at 1796167604965 ms: the first sound 322 ms after it | tap at 1796167608587 ms: the first sound 345 ms after it | tap at 1796167612461 ms: the first sound 349 ms after it | tap at 1796167616355 ms: the first sound 356 ms after it | tap at 1796167620251 ms: the first sound 361 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796167583735.3 ms by the reads' lowest (1796167583979.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 373 reads, 334 flips | 10 of 10 events paired: the sound 63.1 ms after its picture at the median, from -9.5 to 98.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796167586489.3, 5.5), (1796167589050.6, 10.3), (1796167637698.7, 14.3), (1796167639739.1, 20.6), (1796167639769.7, 27.9)] | without the sink's latency: from -9.5 to 98.9 | a tap's first changed picture 48.8 ms after it at the median, 121.2 at most | {"tap": 1796167585705.0, "picture_wait": 121.2, "sound_wait": 111.7, "offset": -9.5, "offset_mixed": -9.5} | {"tap": 1796167589625.0, "picture_wait": 48.8, "sound_wait": 147.7, "offset": 98.9, "offset_mixed": 98.9} | {"tap": 1796167593441.0, "pict
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -9.5 ms against its picture without the sink's latency (-9.5 with it), the median 63.1 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 98.9 ms after its picture, the median 63.1 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 48.8 ms after it at the median, 121.2 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +10 s, 11 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 29244: alive (state S, cpu ticks 409 to 430)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796167717096 1796167721071 1796167724740 1796167728433 1796167732518 | tap at 1796167712933 ms: the first sound 4163 ms after it | tap at 1796167716913 ms: the first sound 183 ms after it | tap at 1796167720910 ms: the first sound 161 ms after it | tap at 1796167724548 ms: the first sound 192 ms after it | tap at 1796167728273 ms: the first sound 160 ms after it | tap at 1796167732321 ms: the first sound 197 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796167710906.4 ms by the reads' lowest (1796167710933.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 259 reads, 249 flips | 5 of 6 events paired: the sound 85.7 ms after its picture at the median, from 68.9 to 114.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796167716069.3, 3.1), (1796167745838.8, 9.6), (1796167745873.5, 19.2), (1796167745948.7, 26.6)] | without the sink's latency: from 68.9 to 114.8 | a tap's first changed picture 64.0 ms after it at the median, 145.4 at most | {"tap": 1796167712933.0, "picture_wait": 145.4, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796167716913.0, "picture_wait": 73.3, "sound_wait": 158.9, "offset": 85.7, "offset_mixed": 85.7} | {"tap": 1796167720910.0, "picture_wait": 62.4, "sound_wait
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 68.9 ms against its picture without the sink's latency (68.9 with it), the median 85.7 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 114.8 ms after its picture, the median 85.7 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 64.0 ms after it at the median, 145.4 at most (at most 250)

### mochi / flash-sync-app-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +14 s, 9 content frames at +14 s; the GPU path, frames o
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 1037: alive (state S, cpu ticks 424 to 441)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796167822019 1796167825711 1796167829380 1796167833397 1796167837112 1796167841083 1796167844775 1796167848815 1796167852646 1796167856756 | tap at 1796167821666 ms: the first sound 353 ms after it | tap at 1796167825370 ms: the first sound 341 ms after it | tap at 1796167829045 ms: the first sound 335 ms after it | tap at 1796167833063 ms: the first sound 334 ms after it | tap at 1796167836767 ms: the first sound 345 ms after it | tap at 1796167840730 ms: the first sound 353 ms after it | tap at 1796167844444 ms: the first sound 331 ms after it | tap at 1796167848468 ms: the first sound 347 ms after it | tap at 1796167852345 ms: the first sound 301 ms after it | tap at 1796167856409 ms: the first sound 347 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796167819420.1 ms by the reads' lowest (1796167819657.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 362 reads, 323 flips | 10 of 10 events paired: the sound 56.5 ms after its picture at the median, from -155.3 to 71.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796167822172.8, 3.2), (1796167824071.6, 6.4), (1796167873814.8, 9.8), (1796167875420.9, 17.5), (1796167875451.3, 24.7)] | without the sink's latency: from -155.3 to 71.7 | a tap's first changed picture 48.6 ms after it at the median, 271.6 at most | {"tap": 1796167821666.0, "picture_wait": 271.6, "sound_wait": 116.4, "offset": -155.3, "offset_mixed": -155.3} | {"tap": 1796167825370.0, "picture_wait": 46.1, "sound_wait": 111.0, "offset": 64.9, "offset_mixed": 64.9} | {"tap": 1796167829045.0,
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -155.3 ms against its picture without the sink's latency (-155.3 with it), the median 56.5 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 71.7 ms after its picture, the median 56.5 (at most 125 late)
    CHECK FAIL 45-av-sync-picture-wait-max: a tap's first changed picture 48.6 ms after it at the median, 271.6 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +9 s, 5 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 5796: alive (state S, cpu ticks 402 to 420)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796167948069 1796167952043 1796167955851 1796167959986 1796167963908 | tap at 1796167944061 ms: the first sound 4008 ms after it | tap at 1796167947912 ms: the first sound 157 ms after it | tap at 1796167951917 ms: the first sound 126 ms after it | tap at 1796167955680 ms: the first sound 171 ms after it | tap at 1796167959813 ms: the first sound 173 ms after it | tap at 1796167963721 ms: the first sound 187 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796167941929.2 ms by the reads' lowest (1796167941956.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 256 reads, 236 flips | 5 of 6 events paired: the sound 69.5 ms after its picture at the median, from 45.1 to 88.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796167948400.5, 3.9), (1796167976861.1, 9.0), (1796167976889.5, 14.2), (1796167976919.4, 18.1), (1796167976971.5, 26.5)] | without the sink's latency: from 45.1 to 88.9 | a tap's first changed picture 65.2 ms after it at the median, 375.3 at most | {"tap": 1796167944061.0, "picture_wait": 375.3, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796167947912.0, "picture_wait": 65.0, "sound_wait": 131.1, "offset": 66.1, "offset_mixed": 66.1} | {"tap": 1796167951917.0, "picture_w
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 45.1 ms against its picture without the sink's latency (45.1 with it), the median 69.5 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 88.9 ms after its picture, the median 69.5 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 65.2 ms after it at the median, 375.3 at most (at most 250)

### mojo / flash-sync-app-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 10 content frames at +8 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 9950: alive (state S, cpu ticks 445 to 464)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796168041255 1796168045202 1796168049173 1796168053283 1796168057300 1796168061085 1796168064846 1796168068585 1796168072718 1796168076874 | tap at 1796168040911 ms: the first sound 344 ms after it | tap at 1796168044864 ms: the first sound 338 ms after it | tap at 1796168048842 ms: the first sound 331 ms after it | tap at 1796168052944 ms: the first sound 339 ms after it | tap at 1796168056973 ms: the first sound 327 ms after it | tap at 1796168060722 ms: the first sound 363 ms after it | tap at 1796168064492 ms: the first sound 354 ms after it | tap at 1796168068251 ms: the first sound 334 ms after it | tap at 1796168072397 ms: the first sound 321 ms after it | tap at 1796168076502 ms: the first sound 372 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796168038498.6 ms by the reads' lowest (1796168038738.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 353 reads, 338 flips | 10 of 10 events paired: the sound 48.5 ms after its picture at the median, from -69.3 to 81.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796168041253.3, 4.7), (1796168043811.1, 8.9), (1796168094500.3, 18.4), (1796168094531.1, 26.0)] | without the sink's latency: from -69.3 to 81.6 | a tap's first changed picture 55.6 ms after it at the median, 173.7 at most | {"tap": 1796168040911.0, "picture_wait": 173.7, "sound_wait": 104.4, "offset": -69.3, "offset_mixed": -69.3} | {"tap": 1796168044864.0, "picture_wait": 57.8, "sound_wait": 105.7, "offset": 47.9, "offset_mixed": 47.9} | {"tap": 1796168048842.0, "picture_wait": 48.2, "soun
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -69.3 ms against its picture without the sink's latency (-69.3 with it), the median 48.5 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 81.6 ms after its picture, the median 48.5 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 55.6 ms after it at the median, 173.7 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 14694: alive (state S, cpu ticks 402 to 423)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796168171511 1796168175602 1796168179525 1796168183312 1796168187466 | tap at 1796168167269 ms: the first sound 4242 ms after it | tap at 1796168171342 ms: the first sound 169 ms after it | tap at 1796168175432 ms: the first sound 170 ms after it | tap at 1796168179327 ms: the first sound 198 ms after it | tap at 1796168183160 ms: the first sound 152 ms after it | tap at 1796168187302 ms: the first sound 164 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796168165031.1 ms by the reads' lowest (1796168165057.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 263 reads, 245 flips | 5 of 6 events paired: the sound 67.1 ms after its picture at the median, from 60.7 to 117.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796168170191.4, 4.0), (1796168199963.6, 9.7), (1796168199990.9, 13.8), (1796168200024.8, 17.8), (1796168200071.2, 24.4)] | without the sink's latency: from 60.7 to 117.7 | a tap's first changed picture 68.8 ms after it at the median, 164.5 at most | {"tap": 1796168167269.0, "picture_wait": 164.5, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796168171342.0, "picture_wait": 61.4, "sound_wait": 145.1, "offset": 83.7, "offset_mixed": 83.7} | {"tap": 1796168175432.0, "picture
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 60.7 ms against its picture without the sink's latency (60.7 with it), the median 67.1 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 117.7 ms after its picture, the median 67.1 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 68.8 ms after it at the median, 164.5 at most (at most 250)

