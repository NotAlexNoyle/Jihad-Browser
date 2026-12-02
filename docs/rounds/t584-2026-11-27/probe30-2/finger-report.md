# Finger suite report — 2026-12-01T16:12:05

Shells: enyo, mochi, mojo. Scripts: 2. 687 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 46.5 ms after it at the median, 98.7 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 60.9 ms after it at the median, 94.1 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -82.5 ms against its picture without the sink's latency (-82.5 with it), the median 62.8 (at most 45 early) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 10 ok, 1 failed | CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 63.2 ms after it at the median, 291.2 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -60.3 ms against its picture without the sink's latency (-60.3 with it), the median 43.0 (at most 45 early) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 59.3 ms after it at the median, 136.8 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (189969/630492391) jihad (start) running, process 30586
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (189974/656351944) jihad-mochi (start) running, process 7087
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (189980/539625277) jihad-mojo (start) running, process 15629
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 23168: alive (state S, cpu ticks 407 to 426)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796159569927 1796159575082 1796159580376 1796159585252 1796159590476 1796159595654 1796159601042 1796159606057 1796159611282 1796159616297 | tap at 1796159569567 ms: the first sound 360 ms after it | tap at 1796159574771 ms: the first sound 311 ms after it | tap at 1796159580016 ms: the first sound 360 ms after it | tap at 1796159584930 ms: the first sound 322 ms after it | tap at 1796159590125 ms: the first sound 351 ms after it | tap at 1796159595343 ms: the first sound 311 ms after it | tap at 1796159600700 ms: the first sound 342 ms after it | tap at 1796159605711 ms: the first sound 346 ms after it | tap at 1796159610934 ms: the first sound 348 ms after it | tap at 1796159615919 ms: the first sound 378 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796159566275.8 ms by the reads' lowest (1796159566513.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 357 reads, 339 flips | 10 of 10 events paired: the sound 56.8 ms after its picture at the median, from 24.8 to 98.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796159566537.1, 82.9), (1796159567158.7, 24.6), (1796159567260.7, 21.4), (1796159577622.3, 3.9), (1796159622082.5, 9.1), (1796159622272.6, 13.5), (1796159622303.8, 21.5)] | without the sink's latency: from 24.8 to 98.8 | a tap's first changed picture 46.5 ms after it at the median, 98.7 at most | {"tap": 1796159569567.0, "picture_wait": 98.7, "sound_wait": 123.5, "offset": 24.8, "offset_mixed": 24.8} | {"tap": 1796159574771.0, "picture_wait": 47.6, "sound_wait": 75.8, "offset": 28.2, "offset_
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 24.8 ms against its picture without the sink's latency (24.8 with it), the median 56.8 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 98.8 ms after its picture, the median 56.8 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 46.5 ms after it at the median, 98.7 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +3 s, load done at +10 s, 9 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 27833: alive (state S, cpu ticks 417 to 433)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796159704847 1796159709913 1796159715299 1796159720479 1796159725585 | tap at 1796159699614 ms: the first sound 5233 ms after it | tap at 1796159704664 ms: the first sound 183 ms after it | tap at 1796159709753 ms: the first sound 160 ms after it | tap at 1796159715129 ms: the first sound 170 ms after it | tap at 1796159720289 ms: the first sound 190 ms after it | tap at 1796159725406 ms: the first sound 179 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796159696360.3 ms by the reads' lowest (1796159696383.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 277 reads, 263 flips | 5 of 6 events paired: the sound 92.7 ms after its picture at the median, from 74.5 to 112.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796159701845.6, 3.5), (1796159731156.5, 12.7), (1796159731349.8, 20.2), (1796159731377.3, 24.5), (1796159731405.1, 29.0)] | without the sink's latency: from 74.5 to 112.7 | a tap's first changed picture 60.9 ms after it at the median, 94.1 at most | {"tap": 1796159699614.0, "picture_wait": 94.1, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796159704664.0, "picture_wait": 58.4, "sound_wait": 160.1, "offset": 101.7, "offset_mixed": 101.7} | {"tap": 1796159709753.0, "pictur
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 74.5 ms against its picture without the sink's latency (74.5 with it), the median 92.7 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 112.7 ms after its picture, the median 92.7 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 60.9 ms after it at the median, 94.1 at most (at most 250)

### mochi / flash-sync-app-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 32054: alive (state S, cpu ticks 467 to 488)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796159800138 1796159805409 1796159808590 1796159811725 1796159815161 1796159818551 1796159821825 1796159825030 1796159828582 1796159831740 | tap at 1796159799779 ms: the first sound 359 ms after it | tap at 1796159805058 ms: the first sound 351 ms after it | tap at 1796159808202 ms: the first sound 388 ms after it | tap at 1796159811374 ms: the first sound 351 ms after it | tap at 1796159814821 ms: the first sound 340 ms after it | tap at 1796159818247 ms: the first sound 304 ms after it | tap at 1796159821489 ms: the first sound 336 ms after it | tap at 1796159824686 ms: the first sound 344 ms after it | tap at 1796159828215 ms: the first sound 367 ms after it | tap at 1796159831396 ms: the first sound 344 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796159796428.0 ms by the reads' lowest (1796159796660.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 347 reads, 327 flips | 10 of 10 events paired: the sound 62.8 ms after its picture at the median, from -82.5 to 96.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796159796683.5, 82.3), (1796159797356.2, 12.2), (1796159810003.4, 3.1), (1796159852235.3, 9.3), (1796159852424.7, 13.4), (1796159852456.0, 21.4)] | without the sink's latency: from -82.5 to 96.9 | a tap's first changed picture 51.9 ms after it at the median, 209.5 at most | {"tap": 1796159799779.0, "picture_wait": 209.5, "sound_wait": 127.0, "offset": -82.5, "offset_mixed": -82.5} | {"tap": 1796159805058.0, "picture_wait": 60.3, "sound_wait": 120.1, "offset": 59.9, "offset_mixed": 59.9} | {"
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -82.5 ms against its picture without the sink's latency (-82.5 with it), the median 62.8 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 96.9 ms after its picture, the median 62.8 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 51.9 ms after it at the median, 209.5 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 4414: alive (state S, cpu ticks 404 to 423)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796159921624 1796159924925 1796159928454 1796159931823 1796159935327 | tap at 1796159918250 ms: the first sound 3374 ms after it | tap at 1796159921502 ms: the first sound 122 ms after it | tap at 1796159924751 ms: the first sound 174 ms after it | tap at 1796159928301 ms: the first sound 153 ms after it | tap at 1796159931633 ms: the first sound 190 ms after it | tap at 1796159935124 ms: the first sound 203 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796159916555.6 ms by the reads' lowest (1796159916584.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 249 reads, 242 flips | 5 of 6 events paired: the sound 89.4 ms after its picture at the median, from 32.0 to 113.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796159917782.4, 3.0), (1796159951519.7, 14.7), (1796159951569.3, 21.3), (1796159951597.6, 26.4)] | without the sink's latency: from 32.0 to 113.9 | a tap's first changed picture 63.2 ms after it at the median, 291.2 at most | {"tap": 1796159918250.0, "picture_wait": 291.2, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796159921502.0, "picture_wait": 62.7, "sound_wait": 94.7, "offset": 32.0, "offset_mixed": 32.0} | {"tap": 1796159924751.0, "picture_wait": 59.6, "sound_wait
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 32.0 ms against its picture without the sink's latency (32.0 with it), the median 89.4 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 113.9 ms after its picture, the median 89.4 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 63.2 ms after it at the median, 291.2 at most (at most 250)

### mojo / flash-sync-app-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 8510: alive (state S, cpu ticks 448 to 468)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796160012400 1796160015906 1796160019389 1796160022571 1796160026007 1796160029281 1796160032764 1796160036108 1796160039289 1796160042609 | tap at 1796160012053 ms: the first sound 347 ms after it | tap at 1796160015586 ms: the first sound 320 ms after it | tap at 1796160019010 ms: the first sound 379 ms after it | tap at 1796160022260 ms: the first sound 311 ms after it | tap at 1796160025686 ms: the first sound 321 ms after it | tap at 1796160028927 ms: the first sound 354 ms after it | tap at 1796160032443 ms: the first sound 321 ms after it | tap at 1796160035730 ms: the first sound 378 ms after it | tap at 1796160038972 ms: the first sound 317 ms after it | tap at 1796160042278 ms: the first sound 331 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796160010239.9 ms by the reads' lowest (1796160010482.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 356 reads, 334 flips | 10 of 10 events paired: the sound 43.0 ms after its picture at the median, from -60.3 to 91.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796160012995.6, 7.0), (1796160016044.1, 10.4), (1796160024257.8, 14.0), (1796160036125.8, 10.2), (1796160059085.1, 13.7), (1796160062085.9, 10.2), (1796160064637.3, 13.7), (1796160066056.2, 16.9)] | without the sink's latency: from -60.3 to 91.9 | a tap's first changed picture 51.2 ms after it at the median, 165.4 at most | {"tap": 1796160012053.0, "picture_wait": 165.4, "sound_wait": 105.0, "offset": -60.3, "offset_mixed": -60.3} | {"tap": 1796160015586.0, "picture_wait": 50.1, "sound_wait"
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -60.3 ms against its picture without the sink's latency (-60.3 with it), the median 43.0 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 91.9 ms after its picture, the median 43.0 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 51.2 ms after it at the median, 165.4 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 13057: alive (state S, cpu ticks 414 to 433)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796160134329 1796160137584 1796160141252 1796160144551 1796160147962 | tap at 1796160130686 ms: the first sound 3643 ms after it | tap at 1796160134135 ms: the first sound 194 ms after it | tap at 1796160137414 ms: the first sound 170 ms after it | tap at 1796160141072 ms: the first sound 180 ms after it | tap at 1796160144376 ms: the first sound 175 ms after it | tap at 1796160147798 ms: the first sound 164 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796160128932.9 ms by the reads' lowest (1796160128960.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 256 reads, 241 flips | 5 of 6 events paired: the sound 91.9 ms after its picture at the median, from 85.2 to 107.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796160135022.6, 3.8), (1796160163864.2, 8.5), (1796160163894.6, 15.6), (1796160163974.2, 25.6)] | without the sink's latency: from 85.2 to 107.6 | a tap's first changed picture 59.3 ms after it at the median, 136.8 at most | {"tap": 1796160130686.0, "picture_wait": 136.8, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796160134135.0, "picture_wait": 61.4, "sound_wait": 169.0, "offset": 107.6, "offset_mixed": 107.6} | {"tap": 1796160137414.0, "picture_wait": 59.3, "sound_wa
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 85.2 ms against its picture without the sink's latency (85.2 with it), the median 91.9 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 107.6 ms after its picture, the median 91.9 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 59.3 ms after it at the median, 136.8 at most (at most 250)

