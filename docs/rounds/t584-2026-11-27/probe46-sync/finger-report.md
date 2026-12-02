# Finger suite report — 2026-12-01T22:22:42

Shells: enyo, mochi, mojo. Scripts: 2. 708 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 49.3 ms after it at the median, 118.2 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 62.3 ms after it at the median, 89.7 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 49.9 ms after it at the median, 77.6 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 68.9 ms after it at the median, 451.3 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 49.7 ms after it at the median, 176.6 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 65.3 ms after it at the median, 199.2 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (212227/989634744) jihad (start) running, process 28670
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (212232/579749411) jihad-mochi (start) running, process 5370
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (212238/152498742) jihad-mojo (start) running, process 14273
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 20975: alive (state S, cpu ticks 445 to 462)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796181806313 1796181810818 1796181814997 1796181819084 1796181823287 1796181827629 1796181831832 1796181836058 1796181840261 1796181844789 | tap at 1796181805963 ms: the first sound 350 ms after it | tap at 1796181810463 ms: the first sound 355 ms after it | tap at 1796181814651 ms: the first sound 346 ms after it | tap at 1796181818778 ms: the first sound 306 ms after it | tap at 1796181822919 ms: the first sound 368 ms after it | tap at 1796181827317 ms: the first sound 312 ms after it | tap at 1796181831479 ms: the first sound 353 ms after it | tap at 1796181835733 ms: the first sound 325 ms after it | tap at 1796181839950 ms: the first sound 311 ms after it | tap at 1796181844442 ms: the first sound 347 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796181803534.1 ms by the reads' lowest (1796181803769.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 364 reads, 338 flips | 10 of 10 events paired: the sound 52.1 ms after its picture at the median, from -2.5 to 88.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796181809331.3, 4.2), (1796181826903.1, 8.4), (1796181830064.4, 5.3), (1796181859343.6, 10.2), (1796181859532.0, 14.6), (1796181859563.2, 22.6)] | without the sink's latency: from -2.5 to 88.3 | a tap's first changed picture 49.3 ms after it at the median, 118.2 at most | {"tap": 1796181805963.0, "picture_wait": 118.2, "sound_wait": 115.7, "offset": -2.5, "offset_mixed": -2.5} | {"tap": 1796181810463.0, "picture_wait": 54.4, "sound_wait": 124.1, "offset": 69.7, "offset_mixed": 69.7} | {"tap":
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -2.5 ms against its picture without the sink's latency (-2.5 with it), the median 52.1 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 88.3 ms after its picture, the median 52.1 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 49.3 ms after it at the median, 118.2 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 12 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 25984: alive (state S, cpu ticks 405 to 422)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796181937813 1796181942090 1796181946408 1796181950984 1796181955579 | tap at 1796181933174 ms: the first sound 4639 ms after it | tap at 1796181937672 ms: the first sound 141 ms after it | tap at 1796181941910 ms: the first sound 180 ms after it | tap at 1796181946245 ms: the first sound 163 ms after it | tap at 1796181950826 ms: the first sound 158 ms after it | tap at 1796181955406 ms: the first sound 173 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796181930443.7 ms by the reads' lowest (1796181930467.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 269 reads, 253 flips | 5 of 6 events paired: the sound 80.4 ms after its picture at the median, from 57.2 to 95.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796181936588.5, 3.6), (1796181965241.6, 11.2), (1796181965428.8, 15.9), (1796181965461.1, 23.2)] | without the sink's latency: from 57.2 to 95.4 | a tap's first changed picture 62.3 ms after it at the median, 89.7 at most | {"tap": 1796181933174.0, "picture_wait": 89.7, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796181937672.0, "picture_wait": 63.4, "sound_wait": 120.6, "offset": 57.2, "offset_mixed": 57.2} | {"tap": 1796181941910.0, "picture_wait": 65.1, "sound_wait": 
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 57.2 ms against its picture without the sink's latency (57.2 with it), the median 80.4 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 95.4 ms after its picture, the median 80.4 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 62.3 ms after it at the median, 89.7 at most (at most 250)

### mochi / flash-sync-app-keys — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +4 s, load done at +11 s, 10 content frames at +11 s; the GPU path, frames 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 30151: alive (state S, cpu ticks 455 to 471)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796182032343 1796182036963 1796182041561 1796182045880 1796182050431 1796182055145 1796182059742 1796182064386 1796182068728 1796182073349 | tap at 1796182031998 ms: the first sound 345 ms after it | tap at 1796182036639 ms: the first sound 324 ms after it | tap at 1796182041258 ms: the first sound 303 ms after it | tap at 1796182045546 ms: the first sound 334 ms after it | tap at 1796182050127 ms: the first sound 304 ms after it | tap at 1796182054764 ms: the first sound 381 ms after it | tap at 1796182059380 ms: the first sound 362 ms after it | tap at 1796182064014 ms: the first sound 372 ms after it | tap at 1796182068367 ms: the first sound 361 ms after it | tap at 1796182073022 ms: the first sound 327 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796182029065.2 ms by the reads' lowest (1796182029300.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 358 reads, 322 flips | 10 of 10 events paired: the sound 46.4 ms after its picture at the median, from 23.0 to 99.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796182029323.2, 78.6), (1796182029565.9, 22.9), (1796182029618.0, 15.2), (1796182029639.2, 6.9), (1796182039753.1, 3.1), (1796182084872.1, 6.3), (1796182085061.0, 12.5), (1796182085090.9, 19.1)] | without the sink's latency: from 23.0 to 99.7 | a tap's first changed picture 49.9 ms after it at the median, 77.6 at most | {"tap": 1796182031998.0, "picture_wait": 77.6, "sound_wait": 109.8, "offset": 32.2, "offset_mixed": 32.2} | {"tap": 1796182036639.0, "picture_wait": 50.6, "sound_wait": 90.1, 
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 23.0 ms against its picture without the sink's latency (23.0 with it), the median 46.4 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 99.7 ms after its picture, the median 46.4 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 49.9 ms after it at the median, 77.6 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 2673: alive (state S, cpu ticks 405 to 422)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796182163169 1796182167562 1796182172066 1796182176758 1796182181144 | tap at 1796182158426 ms: the first sound 4743 ms after it | tap at 1796182163001 ms: the first sound 168 ms after it | tap at 1796182167401 ms: the first sound 161 ms after it | tap at 1796182171899 ms: the first sound 167 ms after it | tap at 1796182176575 ms: the first sound 183 ms after it | tap at 1796182180969 ms: the first sound 175 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796182155862.8 ms by the reads' lowest (1796182155890.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 260 reads, 242 flips | 5 of 6 events paired: the sound 73.5 ms after its picture at the median, from 47.9 to 94.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796182168973.6, 3.4), (1796182190795.0, 9.3), (1796182190824.6, 14.9), (1796182190876.5, 21.2), (1796182190905.1, 26.6)] | without the sink's latency: from 47.9 to 94.7 | a tap's first changed picture 68.9 ms after it at the median, 451.3 at most | {"tap": 1796182158426.0, "picture_wait": 451.3, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796182163001.0, "picture_wait": 71.4, "sound_wait": 142.8, "offset": 71.4, "offset_mixed": 71.4} | {"tap": 1796182167401.0, "picture_w
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 47.9 ms against its picture without the sink's latency (47.9 with it), the median 73.5 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 94.7 ms after its picture, the median 73.5 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 68.9 ms after it at the median, 451.3 at most (at most 250)

### mojo / flash-sync-app-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 6860: alive (state S, cpu ticks 438 to 457)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796182264569 1796182269144 1796182273764 1796182278246 1796182282588 1796182286976 1796182291365 1796182296079 1796182300537 1796182305274 | tap at 1796182264198 ms: the first sound 371 ms after it | tap at 1796182268811 ms: the first sound 333 ms after it | tap at 1796182273426 ms: the first sound 338 ms after it | tap at 1796182277901 ms: the first sound 345 ms after it | tap at 1796182282267 ms: the first sound 321 ms after it | tap at 1796182286643 ms: the first sound 333 ms after it | tap at 1796182290981 ms: the first sound 384 ms after it | tap at 1796182295751 ms: the first sound 328 ms after it | tap at 1796182300227 ms: the first sound 310 ms after it | tap at 1796182304931 ms: the first sound 343 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796182261485.4 ms by the reads' lowest (1796182261717.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 361 reads, 335 flips | 10 of 10 events paired: the sound 57.0 ms after its picture at the median, from -37.2 to 100.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796182261740.8, 86.2), (1796182261813.0, 26.8), (1796182261849.7, 20.5), (1796182261862.9, 10.4), (1796182266135.9, 4.2), (1796182300204.7, 7.4), (1796182310056.1, 4.3), (1796182317295.5, 12.6)] | without the sink's latency: from -37.2 to 100.9 | a tap's first changed picture 49.7 ms after it at the median, 176.6 at most | {"tap": 1796182264198.0, "picture_wait": 176.6, "sound_wait": 139.5, "offset": -37.2, "offset_mixed": -37.2} | {"tap": 1796182268811.0, "picture_wait": 46.4, "sound_wait"
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -37.2 ms against its picture without the sink's latency (-37.2 with it), the median 57.0 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 100.9 ms after its picture, the median 57.0 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 49.7 ms after it at the median, 176.6 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 11636: alive (state S, cpu ticks 395 to 414)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796182393553 1796182398364 1796182402798 1796182407606 1796182412109 | tap at 1796182388721 ms: the first sound 4832 ms after it | tap at 1796182393375 ms: the first sound 178 ms after it | tap at 1796182398171 ms: the first sound 193 ms after it | tap at 1796182402624 ms: the first sound 174 ms after it | tap at 1796182407468 ms: the first sound 138 ms after it | tap at 1796182411963 ms: the first sound 146 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796182385863.9 ms by the reads' lowest (1796182385889.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 264 reads, 244 flips | 5 of 6 events paired: the sound 75.6 ms after its picture at the median, from 46.1 to 109.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796182414456.6, 3.4), (1796182420825.2, 15.2), (1796182420852.7, 19.5), (1796182420879.3, 22.9)] | without the sink's latency: from 46.1 to 109.1 | a tap's first changed picture 65.3 ms after it at the median, 199.2 at most | {"tap": 1796182388721.0, "picture_wait": 199.2, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796182393375.0, "picture_wait": 76.7, "sound_wait": 152.3, "offset": 75.6, "offset_mixed": 75.6} | {"tap": 1796182398171.0, "picture_wait": 59.2, "sound_wai
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 46.1 ms against its picture without the sink's latency (46.1 with it), the median 75.6 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 109.1 ms after its picture, the median 75.6 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 65.3 ms after it at the median, 199.2 at most (at most 250)

