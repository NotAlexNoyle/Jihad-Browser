# Finger suite report — 2026-12-01T16:00:40

Shells: enyo, mochi, mojo. Scripts: 2. 683 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 51.4 ms after it at the median, 120.2 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 69.5 ms after it at the median, 135.0 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-keys | **fail** | 9 ok, 2 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -252.9 ms against its picture without the sink's latency (-252.9 with it), the median 35.6 (at most 45 early) / CHECK FAIL 45-av-sync-picture-wait-max: a tap's first changed picture 58.0 ms after it at the median, 363.3 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 72.9 ms after it at the median, 338.1 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 49.7 ms after it at the median, 148.4 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 67.7 ms after it at the median, 147.8 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (189282/42176375) jihad (start) running, process 2252
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (189286/431412523) jihad-mochi (start) running, process 11075
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (189290/815498596) jihad-mojo (start) running, process 19600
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 27399: alive (state S, cpu ticks 433 to 450)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796158881130 1796158886168 1796158890673 1796158895689 1796158900611 1796158905302 1796158910224 1796158915147 1796158920209 1796158925131 | tap at 1796158880806 ms: the first sound 324 ms after it | tap at 1796158885798 ms: the first sound 370 ms after it | tap at 1796158890340 ms: the first sound 333 ms after it | tap at 1796158895330 ms: the first sound 359 ms after it | tap at 1796158900308 ms: the first sound 303 ms after it | tap at 1796158904972 ms: the first sound 330 ms after it | tap at 1796158909830 ms: the first sound 394 ms after it | tap at 1796158914827 ms: the first sound 320 ms after it | tap at 1796158919840 ms: the first sound 369 ms after it | tap at 1796158924762 ms: the first sound 369 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796158877888.6 ms by the reads' lowest (1796158878123.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 372 reads, 348 flips | 10 of 10 events paired: the sound 53.0 ms after its picture at the median, from -31.0 to 105.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796158878146.3, 84.2), (1796158878387.7, 15.7), (1796158891894.9, 3.3), (1796158933694.5, 7.7), (1796158933884.6, 12.7), (1796158933914.1, 18.9)] | without the sink's latency: from -31.0 to 105.9 | a tap's first changed picture 51.4 ms after it at the median, 120.2 at most | {"tap": 1796158880806.0, "picture_wait": 120.2, "sound_wait": 89.2, "offset": -31.0, "offset_mixed": -31.0} | {"tap": 1796158885798.0, "picture_wait": 47.2, "sound_wait": 137.0, "offset": 89.8, "offset_mixed": 89.8} | {
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -31.0 ms against its picture without the sink's latency (-31.0 with it), the median 53.0 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 105.9 ms after its picture, the median 53.0 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 51.4 ms after it at the median, 120.2 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 31846: alive (state S, cpu ticks 426 to 447)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796159006752 1796159011864 1796159016879 1796159021595 1796159026561 | tap at 1796159001608 ms: the first sound 5144 ms after it | tap at 1796159006593 ms: the first sound 159 ms after it | tap at 1796159011691 ms: the first sound 173 ms after it | tap at 1796159016691 ms: the first sound 188 ms after it | tap at 1796159021413 ms: the first sound 182 ms after it | tap at 1796159026415 ms: the first sound 146 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796158998365.8 ms by the reads' lowest (1796158998391.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 273 reads, 261 flips | 5 of 6 events paired: the sound 81.1 ms after its picture at the median, from 44.1 to 99.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796159000863.5, 3.1), (1796159033295.7, 7.1), (1796159033324.6, 12.7), (1796159033353.3, 16.0), (1796159033405.9, 24.4)] | without the sink's latency: from 44.1 to 99.7 | a tap's first changed picture 69.5 ms after it at the median, 135.0 at most | {"tap": 1796159001608.0, "picture_wait": 135.0, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796159006593.0, "picture_wait": 63.9, "sound_wait": 134.0, "offset": 70.1, "offset_mixed": 70.1} | {"tap": 1796159011691.0, "picture_w
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 44.1 ms against its picture without the sink's latency (44.1 with it), the median 81.1 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 99.7 ms after its picture, the median 81.1 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 69.5 ms after it at the median, 135.0 at most (at most 250)

### mochi / flash-sync-app-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 3763: alive (state S, cpu ticks 440 to 461)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796159103889 1796159108835 1796159113687 1796159118424 1796159123208 1796159127898 1796159133053 1796159137790 1796159142643 1796159147473 | tap at 1796159103540 ms: the first sound 349 ms after it | tap at 1796159108475 ms: the first sound 360 ms after it | tap at 1796159113375 ms: the first sound 312 ms after it | tap at 1796159118099 ms: the first sound 325 ms after it | tap at 1796159122859 ms: the first sound 349 ms after it | tap at 1796159127573 ms: the first sound 325 ms after it | tap at 1796159132699 ms: the first sound 354 ms after it | tap at 1796159137483 ms: the first sound 307 ms after it | tap at 1796159142266 ms: the first sound 377 ms after it | tap at 1796159147110 ms: the first sound 363 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796159100090.8 ms by the reads' lowest (1796159100329.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 345 reads, 324 flips | 10 of 10 events paired: the sound 35.6 ms after its picture at the median, from -252.9 to 77.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796159100352.8, 83.5), (1796159101117.4, 8.7), (1796159113668.0, 3.8), (1796159156086.0, 11.9), (1796159156117.2, 19.9)] | without the sink's latency: from -252.9 to 77.9 | a tap's first changed picture 58.0 ms after it at the median, 363.3 at most | {"tap": 1796159103540.0, "picture_wait": 363.3, "sound_wait": 110.4, "offset": -252.9, "offset_mixed": -252.9} | {"tap": 1796159108475.0, "picture_wait": 97.7, "sound_wait": 123.5, "offset": 25.8, "offset_mixed": 25.8} | {"tap": 1796159113375.0
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -252.9 ms against its picture without the sink's latency (-252.9 with it), the median 35.6 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 77.9 ms after its picture, the median 35.6 (at most 125 late)
    CHECK FAIL 45-av-sync-picture-wait-max: a tap's first changed picture 58.0 ms after it at the median, 363.3 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 13 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 8314: alive (state S, cpu ticks 401 to 418)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796159227178 1796159231942 1796159237143 1796159242462 1796159247243 | tap at 1796159221895 ms: the first sound 5283 ms after it | tap at 1796159226990 ms: the first sound 188 ms after it | tap at 1796159231768 ms: the first sound 174 ms after it | tap at 1796159236932 ms: the first sound 211 ms after it | tap at 1796159242266 ms: the first sound 196 ms after it | tap at 1796159247090 ms: the first sound 153 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796159218751.4 ms by the reads' lowest (1796159218780.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 257 reads, 241 flips | 5 of 6 events paired: the sound 97.6 ms after its picture at the median, from 55.7 to 104.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796159224701.9, 4.4), (1796159253713.6, 16.1), (1796159253792.0, 24.9)] | without the sink's latency: from 55.7 to 104.9 | a tap's first changed picture 72.9 ms after it at the median, 338.1 at most | {"tap": 1796159221895.0, "picture_wait": 338.1, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796159226990.0, "picture_wait": 56.7, "sound_wait": 161.2, "offset": 104.5, "offset_mixed": 104.5} | {"tap": 1796159231768.0, "picture_wait": 76.8, "sound_wait": 147.2, "offset": 70
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 55.7 ms against its picture without the sink's latency (55.7 with it), the median 97.6 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 104.9 ms after its picture, the median 97.6 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 72.9 ms after it at the median, 338.1 at most (at most 250)

### mojo / flash-sync-app-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 12533: alive (state R, cpu ticks 433 to 454)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796159323340 1796159327961 1796159333023 1796159338201 1796159343031 1796159347884 1796159352737 1796159357961 1796159363511 1796159368364 | tap at 1796159322915 ms: the first sound 425 ms after it | tap at 1796159327613 ms: the first sound 348 ms after it | tap at 1796159332692 ms: the first sound 331 ms after it | tap at 1796159337847 ms: the first sound 354 ms after it | tap at 1796159342671 ms: the first sound 360 ms after it | tap at 1796159347544 ms: the first sound 340 ms after it | tap at 1796159352393 ms: the first sound 344 ms after it | tap at 1796159357613 ms: the first sound 348 ms after it | tap at 1796159363177 ms: the first sound 334 ms after it | tap at 1796159368051 ms: the first sound 313 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796159319853.0 ms by the reads' lowest (1796159320092.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 361 reads, 335 flips | 10 of 10 events paired: the sound 59.0 ms after its picture at the median, from 26.9 to 69.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796159320115.4, 81.9), (1796159320491.0, 23.1), (1796159320621.2, 17.2), (1796159320735.1, 5.6), (1796159375661.6, 10.9), (1796159375851.7, 15.4), (1796159375881.6, 22.1)] | without the sink's latency: from 26.9 to 69.9 | a tap's first changed picture 49.7 ms after it at the median, 148.4 at most | {"tap": 1796159322915.0, "picture_wait": 148.4, "sound_wait": 186.3, "offset": 37.9, "offset_mixed": 37.9} | {"tap": 1796159327613.0, "picture_wait": 45.8, "sound_wait": 111.4, "offset": 65.7, "off
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 26.9 ms against its picture without the sink's latency (26.9 with it), the median 59.0 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 69.9 ms after its picture, the median 59.0 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 49.7 ms after it at the median, 148.4 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 16927: alive (state S, cpu ticks 403 to 421)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796159452524 1796159457474 1796159462628 1796159467761 1796159472682 | tap at 1796159447563 ms: the first sound 4961 ms after it | tap at 1796159452367 ms: the first sound 157 ms after it | tap at 1796159457316 ms: the first sound 158 ms after it | tap at 1796159462434 ms: the first sound 194 ms after it | tap at 1796159467556 ms: the first sound 205 ms after it | tap at 1796159472511 ms: the first sound 171 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796159444497.5 ms by the reads' lowest (1796159444523.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 262 reads, 245 flips | 5 of 6 events paired: the sound 81.0 ms after its picture at the median, from 56.1 to 117.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796159449227.1, 3.2), (1796159479426.9, 6.6), (1796159479458.3, 14.7), (1796159479487.3, 18.8), (1796159479541.6, 28.5)] | without the sink's latency: from 56.1 to 117.0 | a tap's first changed picture 67.7 ms after it at the median, 147.8 at most | {"tap": 1796159447563.0, "picture_wait": 147.8, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796159452367.0, "picture_wait": 75.0, "sound_wait": 131.1, "offset": 56.1, "offset_mixed": 56.1} | {"tap": 1796159457316.0, "picture
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 56.1 ms against its picture without the sink's latency (56.1 with it), the median 81.0 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 117.0 ms after its picture, the median 81.0 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 67.7 ms after it at the median, 147.8 at most (at most 250)

