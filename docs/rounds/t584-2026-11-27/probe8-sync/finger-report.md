# Finger suite report — 2026-11-30T15:52:02

Shells: enyo, mochi, mojo. Scripts: 2. 684 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 44-av-sync-late-max: the latest sound 159.6 ms after its picture, the median 73.0 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 65.5 ms after it at the median, 90.7 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-keys | **fail** | 9 ok, 2 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -129.7 ms against its picture without the sink's latency (-129.7 with it), the median 71.1 (at most 45 early) / CHECK FAIL 45-av-sync-picture-wait-max: a tap's first changed picture 47.5 ms after it at the median, 320.5 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 9 ok, 2 failed | CHECK FAIL 34-av-sync-late-max: the latest sound 129.1 ms after its picture, the median 94.5 (at most 125 late) / CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 59.5 ms after it at the median, 345.3 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 47.3 ms after it at the median, 168.1 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 57.2 ms after it at the median, 144.0 at most (at most 250) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (102367/374212174) jihad (start) running, process 23996
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (102371/569663136) jihad-mochi (start) running, process 1260
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (102376/359318838) jihad-mojo (start) running, process 10922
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

### enyo / flash-sync-app-keys — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 6 content frames at +9 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 15747: alive (state S, cpu ticks 402 to 414)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796071964724 1796071968648 1796071972526 1796071976612 1796071980885 1796071984972 1796071989198 1796071993122 1796071997766 1796072001574 | tap at 1796071964232 ms: the first sound 492 ms after it | tap at 1796071968302 ms: the first sound 346 ms after it | tap at 1796071972181 ms: the first sound 345 ms after it | tap at 1796071976239 ms: the first sound 373 ms after it | tap at 1796071980552 ms: the first sound 333 ms after it | tap at 1796071984624 ms: the first sound 348 ms after it | tap at 1796071988881 ms: the first sound 317 ms after it | tap at 1796071992820 ms: the first sound 302 ms after it | tap at 1796071997448 ms: the first sound 318 ms after it | tap at 1796072001222 ms: the first sound 352 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796071961689.0 ms by the reads' lowest (1796071961922.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 367 reads, 336 flips | 10 of 10 events paired: the sound 73.0 ms after its picture at the median, from 22.5 to 159.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796071961945.5, 33.4), (1796071961957.2, 22.7), (1796071961986.3, 14.4), (1796071962067.0, 7.3), (1796071966338.9, 3.4), (1796071975272.7, 7.2), (1796071978698.2, 4.0), (1796072016081.2, 8.4)] | without the sink's latency: from 22.5 to 159.6 | a tap's first changed picture 43.0 ms after it at the median, 99.1 at most | {"tap": 1796071964232.0, "picture_wait": 99.1, "sound_wait": 258.7, "offset": 159.6, "offset_mixed": 159.6} | {"tap": 1796071968302.0, "picture_wait": 39.4, "sound_wait": 116.
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 22.5 ms against its picture without the sink's latency (22.5 with it), the median 73.0 (at most 45 early)
    CHECK FAIL 44-av-sync-late-max: the latest sound 159.6 ms after its picture, the median 73.0 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 43.0 ms after it at the median, 99.1 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 20918: alive (state S, cpu ticks 409 to 420)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796072089664 1796072093592 1796072098073 1796072102440 1796072106548 | tap at 1796072084786 ms: the first sound 4878 ms after it | tap at 1796072089506 ms: the first sound 158 ms after it | tap at 1796072093440 ms: the first sound 152 ms after it | tap at 1796072097888 ms: the first sound 185 ms after it | tap at 1796072102215 ms: the first sound 225 ms after it | tap at 1796072106386 ms: the first sound 162 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796072082458.7 ms by the reads' lowest (1796072082482.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 281 reads, 255 flips | 4 of 6 events paired: the sound 79.9 ms after its picture at the median, from 70.5 to 90.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796072109006.1, 4.2), (1796072117447.4, 19.5)] | without the sink's latency: from 70.5 to 90.4 | taps whose picture was not timed: 1 moving (the picture changed by itself just before), 0 unread | a tap's first changed picture 65.5 ms after it at the median, 90.7 at most | {"tap": 1796072084786.0, "picture_wait": 90.7, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796072089506.0, "picture_wait": 65.5, "sound_wait": 136.3, "offset": 70.8, "offset_mixed": 70.8}
    CHECK ok 32-av-sync-events-min: 4 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 70.5 ms against its picture without the sink's latency (70.5 with it), the median 79.9 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 90.4 ms after its picture, the median 79.9 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 65.5 ms after it at the median, 90.7 at most (at most 250)

### mochi / flash-sync-app-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 25479: alive (state S, cpu ticks 381 to 392)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796072185074 1796072189300 1796072193433 1796072197636 1796072201815 1796072205832 1796072210268 1796072214586 1796072219021 1796072223178 | tap at 1796072184649 ms: the first sound 425 ms after it | tap at 1796072188952 ms: the first sound 348 ms after it | tap at 1796072193086 ms: the first sound 347 ms after it | tap at 1796072197271 ms: the first sound 365 ms after it | tap at 1796072201460 ms: the first sound 355 ms after it | tap at 1796072205436 ms: the first sound 396 ms after it | tap at 1796072209928 ms: the first sound 340 ms after it | tap at 1796072214230 ms: the first sound 356 ms after it | tap at 1796072218709 ms: the first sound 312 ms after it | tap at 1796072222817 ms: the first sound 361 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796072181918.0 ms by the reads' lowest (1796072182152.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 353 reads, 321 flips | 10 of 10 events paired: the sound 71.1 ms after its picture at the median, from -129.7 to 118.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796072182175.6, 80.6), (1796072182215.4, 14.1), (1796072182355.0, 7.5), (1796072182787.5, 3.6), (1796072201481.2, 7.0), (1796072216016.0, 3.4), (1796072230597.7, 7.3), (1796072237947.5, 23.0)] | without the sink's latency: from -129.7 to 118.6 | a tap's first changed picture 47.5 ms after it at the median, 320.5 at most | {"tap": 1796072184649.0, "picture_wait": 320.5, "sound_wait": 190.8, "offset": -129.7, "offset_mixed": -129.7} | {"tap": 1796072188952.0, "picture_wait": 44.7, "sound_wai
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -129.7 ms against its picture without the sink's latency (-129.7 with it), the median 71.1 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 118.6 ms after its picture, the median 71.1 (at most 125 late)
    CHECK FAIL 45-av-sync-picture-wait-max: a tap's first changed picture 47.5 ms after it at the median, 320.5 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 30643: alive (state S, cpu ticks 383 to 396)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796072317635 1796072322167 1796072326277 1796072330690 1796072335123 | tap at 1796072313141 ms: the first sound 4494 ms after it | tap at 1796072317439 ms: the first sound 196 ms after it | tap at 1796072322006 ms: the first sound 161 ms after it | tap at 1796072326142 ms: the first sound 135 ms after it | tap at 1796072330523 ms: the first sound 167 ms after it | tap at 1796072334910 ms: the first sound 213 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796072310562.6 ms by the reads' lowest (1796072310587.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 262 reads, 241 flips | 4 of 6 events paired: the sound 94.5 ms after its picture at the median, from 55.8 to 129.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796072326389.2, 3.4), (1796072345541.5, 9.6), (1796072345569.9, 14.8), (1796072345600.2, 21.9)] | without the sink's latency: from 55.8 to 129.1 | taps whose picture was not timed: 1 moving (the picture changed by itself just before), 0 unread | a tap's first changed picture 59.5 ms after it at the median, 345.3 at most | {"tap": 1796072313141.0, "picture_wait": 345.3, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796072317439.0, "picture_wait": 69.4, "sound_wait": 171.7,
    CHECK ok 32-av-sync-events-min: 4 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 55.8 ms against its picture without the sink's latency (55.8 with it), the median 94.5 (at most 45 early)
    CHECK FAIL 34-av-sync-late-max: the latest sound 129.1 ms after its picture, the median 94.5 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 59.5 ms after it at the median, 345.3 at most (at most 250)

### mojo / flash-sync-app-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 2814: alive (state S, cpu ticks 387 to 405)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1796072412382 1796072416910 1796072421135 1796072425547 1796072429588 1796072433953 1796072438318 1796072442591 1796072446863 1796072451275 | tap at 1796072412020 ms: the first sound 362 ms after it | tap at 1796072416590 ms: the first sound 320 ms after it | tap at 1796072420835 ms: the first sound 300 ms after it | tap at 1796072425204 ms: the first sound 343 ms after it | tap at 1796072429262 ms: the first sound 326 ms after it | tap at 1796072433592 ms: the first sound 361 ms after it | tap at 1796072437974 ms: the first sound 344 ms after it | tap at 1796072442219 ms: the first sound 372 ms after it | tap at 1796072446541 ms: the first sound 322 ms after it | tap at 1796072450955 ms: the first sound 320 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1796072409100.2 ms by the reads' lowest (1796072409335.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 357 reads, 333 flips | 10 of 10 events paired: the sound 47.0 ms after its picture at the median, from -41.3 to 83.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796072409358.6, 80.3), (1796072409617.2, 18.4), (1796072417558.7, 3.5), (1796072447331.1, 6.8), (1796072464911.9, 9.8), (1796072465130.2, 23.5)] | without the sink's latency: from -41.3 to 83.1 | a tap's first changed picture 47.3 ms after it at the median, 168.1 at most | {"tap": 1796072412020.0, "picture_wait": 168.1, "sound_wait": 126.8, "offset": -41.3, "offset_mixed": -41.3} | {"tap": 1796072416590.0, "picture_wait": 41.7, "sound_wait": 87.4, "offset": 45.7, "offset_mixed": 45.7} | {"ta
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound -41.3 ms against its picture without the sink's latency (-41.3 with it), the median 47.0 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 83.1 ms after its picture, the median 47.0 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 47.3 ms after it at the median, 168.1 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 7857: alive (state S, cpu ticks 367 to 380)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1796072533962 1796072538378 1796072543068 1796072547389 1796072551659 | tap at 1796072529330 ms: the first sound 4632 ms after it | tap at 1796072533802 ms: the first sound 160 ms after it | tap at 1796072538239 ms: the first sound 139 ms after it | tap at 1796072542881 ms: the first sound 187 ms after it | tap at 1796072547177 ms: the first sound 212 ms after it | tap at 1796072551490 ms: the first sound 169 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1796072526978.8 ms by the reads' lowest (1796072526995.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 266 reads, 244 flips | 5 of 6 events paired: the sound 103.7 ms after its picture at the median, from 72.3 to 120.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796072530261.0, 3.4), (1796072561827.4, 13.7), (1796072561991.0, 19.8), (1796072562017.6, 23.1)] | without the sink's latency: from 72.3 to 120.4 | a tap's first changed picture 57.2 ms after it at the median, 144.0 at most | {"tap": 1796072529330.0, "picture_wait": 144.0, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1796072533802.0, "picture_wait": 60.8, "sound_wait": 145.5, "offset": 84.7, "offset_mixed": 84.7} | {"tap": 1796072538239.0, "picture_wait": 53.7, "sound_wa
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 72.3 ms against its picture without the sink's latency (72.3 with it), the median 103.7 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 120.4 ms after its picture, the median 103.7 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 57.2 ms after it at the median, 144.0 at most (at most 250)

