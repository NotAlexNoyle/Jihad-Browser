# Finger suite report — 2026-11-28T09:37:09

Shells: enyo, mochi, mojo. Scripts: 4. 1223 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 44-av-sync-late-max: the latest sound 202.9 ms after its picture, the median 66.1 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 54.8 ms after it at the median, 98.4 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-video-h264 | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 64.5 ms after its picture, the median 30.9 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-sync-video-spark | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -267.2 ms against its picture without the sink's latency (-267.2 with it), the median 0.8 (at most 45 early) | cavekit-flash.md R14 |
| mochi | flash-sync-app-keys | **fail** | 9 ok, 2 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -138.7 ms against its picture without the sink's latency (-138.7 with it), the median 67.3 (at most 45 early) / CHECK FAIL 45-av-sync-picture-wait-max: a tap's first changed picture 44.5 ms after it at the median, 454.9 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 9 ok, 2 failed | CHECK FAIL 30-sound-dropouts: dropouts 1 in 35.016 s (at most 0) / CHECK FAIL 34-av-sync-late-max: the latest sound 137.3 ms after its picture, the median 107.5 (at most 125 late) | cavekit-flash.md R14 |
| mochi | flash-sync-video-h264 | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 83.3 ms after its picture, the median 36.2 (at most 125 late) | cavekit-flash.md R14 |
| mochi | flash-sync-video-spark | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -67.6 ms against its picture without the sink's latency (-67.6 with it), the median -4.8 (at most 45 early) | cavekit-flash.md R14 |
| mojo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 42.6 ms after it at the median, 215.6 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 59.9 ms after it at the median, 153.6 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-video-h264 | **fail** | 8 ok, 2 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -61.1 ms against its picture without the sink's latency (-61.1 with it), the median 43.3 (at most 45 early) / CHECK FAIL 27-av-sync-late-max: the latest sound 158.6 ms after its picture, the median 43.3 (at most 125 late) | cavekit-flash.md R14 |
| mojo | flash-sync-video-spark | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -166.9 ms against its picture without the sink's latency (-166.9 with it), the median -7.1 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (08083/476028214) jihad (start) running, process 17586
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (08088/643797991) jihad-mochi (start) running, process 2993
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (08093/240816064) jihad-mojo (start) running, process 20916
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
DEVICE ok device-scripts: none left in /tmp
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
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### enyo / flash-sync-app-keys — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +3 s, load done at +9 s, 12 content frames at +9 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 800: alive (state S, cpu ticks 373 to 384)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1795876673093 1795876678085 1795876682799 1795876687814 1795876692760 1795876697729 1795876702536 1795876707691 1795876712567 1795876717675 | tap at 1795876672526 ms: the first sound 567 ms after it | tap at 1795876677712 ms: the first sound 373 ms after it | tap at 1795876682446 ms: the first sound 353 ms after it | tap at 1795876687469 ms: the first sound 345 ms after it | tap at 1795876692433 ms: the first sound 327 ms after it | tap at 1795876697397 ms: the first sound 332 ms after it | tap at 1795876702133 ms: the first sound 403 ms after it | tap at 1795876707351 ms: the first sound 340 ms after it | tap at 1795876712252 ms: the first sound 315 ms after it | tap at 1795876717330 ms: the first sound 345 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1795876669416.1 ms by the reads' lowest (1795876669654.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 372 reads, 343 flips | 10 of 10 events paired: the sound 66.1 ms after its picture at the median, from 21.2 to 202.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795876669677.2, 78.9), (1795876670232.9, 37.2), (1795876670252.8, 29.0), (1795876670284.2, 3.1), (1795876725224.7, 8.5), (1795876725446.0, 23.4)] | without the sink's latency: from 21.2 to 202.9 | a tap's first changed picture 40.1 ms after it at the median, 126.0 at most | {"tap": 1795876672526.0, "picture_wait": 126.0, "sound_wait": 328.9, "offset": 202.9, "offset_mixed": 202.9} | {"tap": 1795876677712.0, "picture_wait": 39.1, "sound_wait": 137.0, "offset": 97.9, "offset_mixed": 97.9} | {"
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 21.2 ms against its picture without the sink's latency (21.2 with it), the median 66.1 (at most 45 early)
    CHECK FAIL 44-av-sync-late-max: the latest sound 202.9 ms after its picture, the median 66.1 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 40.1 ms after it at the median, 126.0 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 6191: alive (state S, cpu ticks 369 to 381)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1795876798735 1795876804312 1795876809304 1795876814437 1795876819752 | tap at 1795876793201 ms: the first sound 5534 ms after it | tap at 1795876798573 ms: the first sound 162 ms after it | tap at 1795876804134 ms: the first sound 178 ms after it | tap at 1795876809156 ms: the first sound 148 ms after it | tap at 1795876814277 ms: the first sound 160 ms after it | tap at 1795876819560 ms: the first sound 192 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1795876789846.3 ms by the reads' lowest (1795876789863.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 275 reads, 256 flips | 5 of 6 events paired: the sound 94.6 ms after its picture at the median, from 76.9 to 122.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795876800416.5, 3.2), (1795876824800.3, 8.0), (1795876824859.5, 20.8), (1795876824885.8, 23.8)] | without the sink's latency: from 76.9 to 122.7 | a tap's first changed picture 54.8 ms after it at the median, 98.4 at most | {"tap": 1795876793201.0, "picture_wait": 98.4, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1795876798573.0, "picture_wait": 60.7, "sound_wait": 145.2, "offset": 84.5, "offset_mixed": 84.5} | {"tap": 1795876804134.0, "picture_wait": 51.0, "sound_wait":
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 76.9 ms against its picture without the sink's latency (76.9 with it), the median 94.6 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 122.7 ms after its picture, the median 94.6 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 54.8 ms after it at the median, 98.4 at most (at most 250)

### enyo / flash-sync-video-h264 — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +3 s, load done at +10 s, 7 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 10975: alive (state S, cpu ticks 2526 to 2545)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1795876896261 1795876897640 1795876899927 1795876901557 1795876904264 1795876905765 1795876908140 1795876909848 1795876912427 1795876913929 1795876916348
    CHECK ok 22-sound-onsets-min: 11 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795876895237.5 ms by the reads' lowest (1795876895265.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 750 reads, 744 flips | 8 of 8 events paired: the sound 30.9 ms after its picture at the median, from -3.4 to 64.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795876898053.9, 3.1), (1795876910906.3, 7.8), (1795876911511.1, 4.5), (1795876914055.6, 7.5), (1795876917063.9, 4.0), (1795876923094.5, 11.1)] | without the sink's latency: from -3.4 to 64.5 | {"picture": 1795876901511.4, "sound": 1795876901532.0, "offset": 20.7, "offset_mixed": 20.7} | {"picture": 1795876904206.4, "sound": 1795876904239.1, "offset": 32.8, "offset_mixed": 32.8} | {"picture": 1795876905744.8, "sound": 1795876905741.4, "offset": -3.4, "offset_mixed": -3.4} | {"picture": 179587690
    CHECK ok 25-av-sync-events-min: 8 of 8 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -3.4 ms against its picture without the sink's latency (-3.4 with it), the median 30.9 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 64.5 ms after its picture, the median 30.9 (at most 125 late)

### enyo / flash-sync-video-spark — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +9 s, 9 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 14889: alive (state S, cpu ticks 779 to 792)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1795876993311 1795876996140 1795876997519 1795876999807 1795877001436 1795877004143 1795877005644 1795877008019 1795877009728 1795877012306 1795877013809 1795877016228
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795876993221.5 ms by the reads' lowest (1795876993242.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 586 reads, 576 flips | 11 of 11 events paired: the sound 0.8 ms after its picture at the median, from -267.2 to 7.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795877002376.4, 3.1), (1795877020777.6, 6.9), (1795877021270.1, 45.4)] | without the sink's latency: from -267.2 to 7.7 | {"picture": 1795876996214.5, "sound": 1795876996120.2, "offset": -94.3, "offset_mixed": -94.3} | {"picture": 1795876997494.4, "sound": 1795876997499.4, "offset": 5.0, "offset_mixed": 5.0} | {"picture": 1795876999784.3, "sound": 1795876999787.4, "offset": 3.0, "offset_mixed": 3.0} | {"picture": 1795877001414.6, "sound": 1795877001417.1, "offset": 2.4, "offset_mixed": 2.4}
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -267.2 ms against its picture without the sink's latency (-267.2 with it), the median 0.8 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 7.7 ms after its picture, the median 0.8 (at most 125 late)

### mochi / flash-sync-app-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +3 s, load done at +9 s, 5 content frames at +9 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 19131: alive (state S, cpu ticks 360 to 371)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1795877096985 1795877100376 1795877103742 1795877107225 1795877110732 1795877114424 1795877117976 1795877121250 1795877124733 1795877128216 | tap at 1795877096429 ms: the first sound 556 ms after it | tap at 1795877100000 ms: the first sound 376 ms after it | tap at 1795877103406 ms: the first sound 336 ms after it | tap at 1795877106871 ms: the first sound 354 ms after it | tap at 1795877110439 ms: the first sound 293 ms after it | tap at 1795877114058 ms: the first sound 366 ms after it | tap at 1795877117617 ms: the first sound 359 ms after it | tap at 1795877120926 ms: the first sound 324 ms after it | tap at 1795877124390 ms: the first sound 343 ms after it | tap at 1795877127888 ms: the first sound 328 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1795877094639.8 ms by the reads' lowest (1795877094880.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 348 reads, 324 flips | 10 of 10 events paired: the sound 67.3 ms after its picture at the median, from -138.7 to 100.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795877096906.7, 5.2), (1795877097716.7, 8.6), (1795877100445.2, 11.7), (1795877137337.2, 14.8), (1795877139895.6, 11.7), (1795877149035.6, 14.7), (1795877150457.5, 18.1), (1795877150676.5, 30.3)] | without the sink's latency: from -138.7 to 100.7 | a tap's first changed picture 44.5 ms after it at the median, 454.9 at most | {"tap": 1795877096429.0, "picture_wait": 454.9, "sound_wait": 316.2, "offset": -138.7, "offset_mixed": -138.7} | {"tap": 1795877100000.0, "picture_wait": 44.6, "sound_
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -138.7 ms against its picture without the sink's latency (-138.7 with it), the median 67.3 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 100.7 ms after its picture, the median 67.3 (at most 125 late)
    CHECK FAIL 45-av-sync-picture-wait-max: a tap's first changed picture 44.5 ms after it at the median, 454.9 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 24294: alive (state S, cpu ticks 356 to 367)
    SOUND sound: 35.0 s, peak 14659: dropouts 1, clicks 0; named, not counted: cuts 0, edges 0; onsets 6 | dropout at 1795877231323 ms, 255.8 ms long | onsets at ms: 1795877219091 1795877222648 1795877226409 1795877230172 1795877231579 1795877233630 | tap at 1795877215333 ms: the first sound 3758 ms after it | tap at 1795877218880 ms: the first sound 211 ms after it | tap at 1795877222475 ms: the first sound 173 ms after it | tap at 1795877226234 ms: the first sound 175 ms after it | tap at 1795877230027 ms: the first sound 145 ms after it | tap at 1795877233441 ms: the first sound 189 ms after it
    CHECK ok 29-sound-onsets-min: 6 sounds begin (at least 5)
    CHECK FAIL 30-sound-dropouts: dropouts 1 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1795877213519.4 ms by the reads' lowest (1795877213538.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 6 sounds, 259 reads, 238 flips | 4 of 6 events paired: the sound 107.5 ms after its picture at the median, from 71.6 to 137.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795877216171.6, 4.1), (1795877248340.2, 7.9), (1795877248501.1, 12.4), (1795877248530.9, 16.2)] | without the sink's latency: from 71.6 to 137.3 | taps whose picture was not timed: 2 moving (the picture changed by itself just before), 0 unread | a tap's first changed picture 56.9 ms after it at the median, 57.8 at most | {"tap": 1795877215333.0, "picture_wait": null, "sound_wait": null, "not_timed": "moving", "offset": null, "offset_mixed": null} | {"tap": 1795877218880.0, "picture_wait": 57.6
    CHECK ok 32-av-sync-events-min: 4 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 71.6 ms against its picture without the sink's latency (71.6 with it), the median 107.5 (at most 45 early)
    CHECK FAIL 34-av-sync-late-max: the latest sound 137.3 ms after its picture, the median 107.5 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 56.9 ms after it at the median, 57.8 at most (at most 250)

### mochi / flash-sync-video-h264 — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +8 s, 9 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 28874: alive (state S, cpu ticks 2439 to 2451)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1795877311929 1795877313308 1795877316138 1795877317517 1795877319804 1795877321433 1795877324141 1795877325642 1795877328017 1795877329725 1795877332304 1795877333806 1795877336225
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795877310233.1 ms by the reads' lowest (1795877310243.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 980 reads, 974 flips | 12 of 12 events paired: the sound 36.2 ms after its picture at the median, from -38.1 to 83.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795877310428.9, 9.4), (1795877313197.2, 14.6), (1795877337911.5, 23.4), (1795877337966.7, 28.0), (1795877338277.0, 40.7)] | without the sink's latency: from -38.1 to 83.3 | {"picture": 1795877313259.8, "sound": 1795877313310.9, "offset": 51.1, "offset_mixed": 51.1} | {"picture": 1795877316082.7, "sound": 1795877316140.1, "offset": 57.4, "offset_mixed": 57.4} | {"picture": 1795877317459.0, "sound": 1795877317520.9, "offset": 61.9, "offset_mixed": 61.9} | {"picture": 1795877319847.7, "sound": 
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound -38.1 ms against its picture without the sink's latency (-38.1 with it), the median 36.2 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 83.3 ms after its picture, the median 36.2 (at most 125 late)

### mochi / flash-sync-video-spark — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +8 s, 8 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 32688: alive (state S, cpu ticks 742 to 755)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1795877398442 1795877399822 1795877402651 1795877404030 1795877406318 1795877407947 1795877410654 1795877412155 1795877414530 1795877416239 1795877418817 1795877420320 1795877422739
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795877397373.2 ms by the reads' lowest (1795877397413.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 667 reads, 664 flips | 13 of 13 events paired: the sound -4.8 ms after its picture at the median, from -67.6 to 26.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795877397593.4, 9.3), (1795877398464.4, 12.4), (1795877403684.4, 17.4), (1795877409374.7, 14.0), (1795877425406.7, 30.2)] | without the sink's latency: from -67.6 to 26.9 | {"picture": 1795877398386.9, "sound": 1795877398413.3, "offset": 26.4, "offset_mixed": 26.4} | {"picture": 1795877399767.7, "sound": 1795877399794.6, "offset": 26.9, "offset_mixed": 26.9} | {"picture": 1795877402630.4, "sound": 1795877402625.5, "offset": -4.8, "offset_mixed": -4.8} | {"picture": 1795877404074.3, "sound": 
    CHECK ok 25-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -67.6 ms against its picture without the sink's latency (-67.6 with it), the median -4.8 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 26.9 ms after its picture, the median -4.8 (at most 125 late)

### mojo / flash-sync-app-keys — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +1 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 4362: alive (state S, cpu ticks 355 to 366)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1795877484707 1795877488469 1795877492462 1795877496595 1795877500636 1795877504560 1795877508507 1795877512385 1795877516309 1795877520558 | tap at 1795877484143 ms: the first sound 564 ms after it | tap at 1795877488126 ms: the first sound 343 ms after it | tap at 1795877492146 ms: the first sound 316 ms after it | tap at 1795877496261 ms: the first sound 334 ms after it | tap at 1795877500287 ms: the first sound 349 ms after it | tap at 1795877504224 ms: the first sound 336 ms after it | tap at 1795877508182 ms: the first sound 325 ms after it | tap at 1795877512056 ms: the first sound 329 ms after it | tap at 1795877515978 ms: the first sound 331 ms after it | tap at 1795877520232 ms: the first sound 326 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1795877481911.4 ms by the reads' lowest (1795877482150.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 361 reads, 336 flips | 10 of 10 events paired: the sound 58.9 ms after its picture at the median, from 42.4 to 109.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795877484663.5, 3.6), (1795877487222.8, 6.7), (1795877502625.2, 9.9), (1795877516692.5, 6.8), (1795877520144.2, 10.1), (1795877537454.2, 13.4), (1795877537945.1, 27.1)] | without the sink's latency: from 42.4 to 109.6 | a tap's first changed picture 42.6 ms after it at the median, 215.6 at most | {"tap": 1795877484143.0, "picture_wait": 215.6, "sound_wait": 325.2, "offset": 109.6, "offset_mixed": 109.6} | {"tap": 1795877488126.0, "picture_wait": 50.8, "sound_wait": 110.0, "offset": 59.2, "of
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 42.4 ms against its picture without the sink's latency (42.4 with it), the median 58.9 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 109.6 ms after its picture, the median 58.9 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 42.6 ms after it at the median, 215.6 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 9685: alive (state S, cpu ticks 352 to 364)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1795877608679 1795877612399 1795877616485 1795877620596 1795877624635 | tap at 1795877604177 ms: the first sound 4502 ms after it | tap at 1795877608533 ms: the first sound 146 ms after it | tap at 1795877612218 ms: the first sound 181 ms after it | tap at 1795877616310 ms: the first sound 175 ms after it | tap at 1795877620473 ms: the first sound 123 ms after it | tap at 1795877624463 ms: the first sound 172 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1795877601762.0 ms by the reads' lowest (1795877601781.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 265 reads, 250 flips | 5 of 6 events paired: the sound 99.2 ms after its picture at the median, from 42.8 to 104.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795877622945.8, 3.1), (1795877636715.2, 7.1), (1795877636777.1, 15.4)] | without the sink's latency: from 42.8 to 104.1 | a tap's first changed picture 59.9 ms after it at the median, 153.6 at most | {"tap": 1795877604177.0, "picture_wait": 153.6, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1795877608533.0, "picture_wait": 61.1, "sound_wait": 128.5, "offset": 67.3, "offset_mixed": 67.3} | {"tap": 1795877612218.0, "picture_wait": 58.7, "sound_wait": 162.8, "offset": 104.1
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 42.8 ms against its picture without the sink's latency (42.8 with it), the median 99.2 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 104.1 ms after its picture, the median 99.2 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 59.9 ms after it at the median, 153.6 at most (at most 250)

### mojo / flash-sync-video-h264 — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +7 s, 10 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 14229: alive (state S, cpu ticks 2567 to 2580)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1795877696836 1795877698216 1795877701045 1795877702424 1795877704711 1795877706341 1795877709048 1795877710549 1795877712924 1795877714633 1795877717211 1795877718713 1795877721133
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795877695767.3 ms by the reads' lowest (1795877695776.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 959 reads, 950 flips | 11 of 11 events paired: the sound 43.3 ms after its picture at the median, from -61.1 to 158.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795877696016.7, 5.5), (1795877696342.7, 8.8), (1795877698406.1, 12.2), (1795877710656.0, 15.4), (1795877713157.2, 11.2), (1795877716644.1, 16.0), (1795877717062.1, 13.0), (1795877722850.9, 16.7)] | without the sink's latency: from -61.1 to 158.6 | {"picture": 1795877700948.1, "sound": 1795877701044.9, "offset": 96.9, "offset_mixed": 96.9} | {"picture": 1795877702380.9, "sound": 1795877702424.2, "offset": 43.3, "offset_mixed": 43.3} | {"picture": 1795877704555.1, "sound": 1795877704713.7, "o
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -61.1 ms against its picture without the sink's latency (-61.1 with it), the median 43.3 (at most 45 early)
    CHECK FAIL 27-av-sync-late-max: the latest sound 158.6 ms after its picture, the median 43.3 (at most 125 late)

### mojo / flash-sync-video-spark — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +7 s, 5 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 18129: alive (state S, cpu ticks 765 to 777)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1795877782749 1795877784129 1795877786958 1795877788338 1795877790625 1795877792254 1795877794961 1795877796462 1795877798837 1795877800546 1795877803125 1795877804627 1795877807046
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795877782457.1 ms by the reads' lowest (1795877782482.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 628 reads, 623 flips | 11 of 11 events paired: the sound -7.1 ms after its picture at the median, from -166.9 to 6.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795877790041.2, 3.4), (1795877793857.3, 6.5), (1795877810342.0, 16.7), (1795877810502.2, 41.8)] | without the sink's latency: from -166.9 to 6.6 | {"picture": 1795877786947.4, "sound": 1795877786935.2, "offset": -12.2, "offset_mixed": -12.2} | {"picture": 1795877788309.0, "sound": 1795877788315.5, "offset": 6.6, "offset_mixed": 6.6} | {"picture": 1795877790608.8, "sound": 1795877790603.6, "offset": -5.3, "offset_mixed": -5.3} | {"picture": 1795877792399.7, "sound": 1795877792232.8, "offset":
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -166.9 ms against its picture without the sink's latency (-166.9 with it), the median -7.1 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 6.6 ms after its picture, the median -7.1 (at most 125 late)

