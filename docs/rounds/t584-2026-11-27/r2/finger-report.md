# Finger suite report — 2026-11-27T22:43:43

Shells: enyo, mochi, mojo. Scripts: 4. 1191 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys | **pass** | 11 ok, 0 failed | CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 42.3 ms after it at the median, 150.4 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 62.2 ms after it at the median, 129.5 at most (at most 250) | cavekit-flash.md R14 |
| enyo | flash-sync-video-h264 | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -316.5 ms against its picture without the sink's latency (-316.5 with it), the median -244.2 (at most 45 early) | cavekit-flash.md R14 |
| enyo | flash-sync-video-spark | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -68.1 ms against its picture without the sink's latency (-68.1 with it), the median -61.4 (at most 45 early) | cavekit-flash.md R14 |
| mochi | flash-sync-app-keys | **fail** | 10 ok, 1 failed | CHECK FAIL 45-av-sync-picture-wait-max: a tap's first changed picture 44.5 ms after it at the median, 316.6 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 9 ok, 2 failed | CHECK FAIL 34-av-sync-late-max: the latest sound 132.1 ms after its picture, the median 106.7 (at most 125 late) / CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 57.0 ms after it at the median, 363.8 at most (at most 250) | cavekit-flash.md R14 |
| mochi | flash-sync-video-h264 | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -275.2 ms against its picture without the sink's latency (-275.2 with it), the median -254.5 (at most 45 early) | cavekit-flash.md R14 |
| mochi | flash-sync-video-spark | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -175.5 ms against its picture without the sink's latency (-175.5 with it), the median -64.2 (at most 45 early) | cavekit-flash.md R14 |
| mojo | flash-sync-app-keys | **fail** | 8 ok, 3 failed | CHECK FAIL 43-av-sync-early-max: the earliest sound -149.3 ms against its picture without the sink's latency (-149.3 with it), the median 68.3 (at most 45 early) / CHECK FAIL 44-av-sync-late-max: the latest sound 278.2 ms after its picture, the median 68.3 (at most 125 late) / CHECK FAIL 45-av-sync- | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **pass** | 11 ok, 0 failed | CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 62.3 ms after it at the median, 149.5 at most (at most 250) | cavekit-flash.md R14 |
| mojo | flash-sync-video-h264 | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -267.3 ms against its picture without the sink's latency (-267.3 with it), the median -237.4 (at most 45 early) | cavekit-flash.md R14 |
| mojo | flash-sync-video-spark | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -230.1 ms against its picture without the sink's latency (-230.1 with it), the median -60.2 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (176428/652073529) jihad (start) running, process 24955
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (176434/136371898) jihad-mochi (start) running, process 9989
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (176439/161000490) jihad-mojo (start) running, process 26904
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
DEVICE ok overall: 2% of /tmp used
```

## Every test's lines

### enyo / flash-sync-app-keys — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +10 s, 8 content frames at +10 s; the GPU path, frames of
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 9560: alive (state S, cpu ticks 360 to 371)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1795837470763 1795837475801 1795837480817 1795837486088 1795837491521 1795837496537 1795837501761 1795837507055 1795837512373 1795837517737 | tap at 1795837470266 ms: the first sound 497 ms after it | tap at 1795837475459 ms: the first sound 342 ms after it | tap at 1795837480464 ms: the first sound 353 ms after it | tap at 1795837485760 ms: the first sound 328 ms after it | tap at 1795837491222 ms: the first sound 299 ms after it | tap at 1795837496174 ms: the first sound 363 ms after it | tap at 1795837501401 ms: the first sound 360 ms after it | tap at 1795837506697 ms: the first sound 358 ms after it | tap at 1795837512019 ms: the first sound 354 ms after it | tap at 1795837517375 ms: the first sound 362 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1795837466716.9 ms by the reads' lowest (1795837466954.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 362 reads, 349 flips | 10 of 10 events paired: the sound 77.8 ms after its picture at the median, from 18.9 to 109.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795837466977.3, 81.6), (1795837468025.5, 31.7), (1795837468075.8, 9.7), (1795837473166.9, 3.1), (1795837480731.5, 6.8), (1795837483726.8, 3.6), (1795837500706.1, 7.1), (1795837522746.1, 22.7)] | without the sink's latency: from 18.9 to 109.1 | a tap's first changed picture 42.3 ms after it at the median, 150.4 at most | {"tap": 1795837470266.0, "picture_wait": 150.4, "sound_wait": 259.4, "offset": 109.1, "offset_mixed": 109.1} | {"tap": 1795837475459.0, "picture_wait": 39.2, "sound_wait": 10
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 18.9 ms against its picture without the sink's latency (18.9 with it), the median 77.8 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 109.1 ms after its picture, the median 77.8 (at most 125 late)
    CHECK ok 45-av-sync-picture-wait-max: a tap's first changed picture 42.3 ms after it at the median, 150.4 at most (at most 250)

### enyo / flash-sync-app-piano — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 14348: alive (state S, cpu ticks 342 to 352)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1795837587295 1795837590783 1795837594497 1795837597982 1795837601788 | tap at 1795837583532 ms: the first sound 3763 ms after it | tap at 1795837587167 ms: the first sound 128 ms after it | tap at 1795837590619 ms: the first sound 164 ms after it | tap at 1795837594296 ms: the first sound 201 ms after it | tap at 1795837597826 ms: the first sound 156 ms after it | tap at 1795837601595 ms: the first sound 193 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1795837581895.9 ms by the reads' lowest (1795837581916.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 281 reads, 261 flips | 4 of 6 events paired: the sound 90.4 ms after its picture at the median, from 48.2 to 122.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795837591547.2, 3.7), (1795837616851.0, 9.1), (1795837616909.8, 16.6)] | without the sink's latency: from 48.2 to 122.0 | taps whose picture was not timed: 1 moving (the picture changed by itself just before), 0 unread | a tap's first changed picture 62.2 ms after it at the median, 129.5 at most | {"tap": 1795837583532.0, "picture_wait": 129.5, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1795837587167.0, "picture_wait": 61.2, "sound_wait": 109.4, "offset": 48.2, "offset_
    CHECK ok 32-av-sync-events-min: 4 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 48.2 ms against its picture without the sink's latency (48.2 with it), the median 90.4 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 122.0 ms after its picture, the median 90.4 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 62.2 ms after it at the median, 129.5 at most (at most 250)

### enyo / flash-sync-video-h264 — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +8 s, 7 content frame
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 18795: alive (state S, cpu ticks 2470 to 2482)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1795837678584 1795837679963 1795837682793 1795837684172 1795837686459 1795837688088 1795837690795 1795837692297 1795837694672 1795837696380 1795837698959 1795837700461 1795837702880
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795837677254.1 ms by the reads' lowest (1795837677255.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 998 reads, 995 flips | 12 of 12 events paired: the sound -244.2 ms after its picture at the median, from -316.5 to -213.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795837677807.5, 3.6), (1795837678130.1, 7.6), (1795837679592.6, 11.1), (1795837684979.4, 15.0), (1795837687060.7, 11.5), (1795837692356.9, 14.6), (1795837692608.3, 10.3), (1795837695434.0, 15.1)] | without the sink's latency: from -316.5 to -213.5 | {"picture": 1795837680237.5, "sound": 1795837679973.5, "offset": -264.0, "offset_mixed": -264.0} | {"picture": 1795837683067.6, "sound": 1795837682802.7, "offset": -264.9, "offset_mixed": -264.9} | {"picture": 1795837684429.5, "sound": 17958
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -316.5 ms against its picture without the sink's latency (-316.5 with it), the median -244.2 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound -213.5 ms after its picture, the median -244.2 (at most 125 late)

### enyo / flash-sync-video-spark — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +9 s, 13 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 22537: alive (state S, cpu ticks 760 to 772)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1795837761735 1795837763115 1795837765944 1795837767323 1795837769611 1795837771240 1795837773947 1795837775448 1795837777823 1795837779532 1795837782110 1795837783612 1795837786032
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795837760993.5 ms by the reads' lowest (1795837761021.7 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 664 reads, 661 flips | 12 of 12 events paired: the sound -61.4 ms after its picture at the median, from -68.1 to -30.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795837761429.8, 4.5), (1795837777745.1, 8.0), (1795837788034.9, 11.1), (1795837788857.7, 18.6)] | without the sink's latency: from -68.1 to -30.5 | {"picture": 1795837763122.5, "sound": 1795837763091.9, "offset": -30.5, "offset_mixed": -30.5} | {"picture": 1795837765990.5, "sound": 1795837765922.3, "offset": -68.1, "offset_mixed": -68.1} | {"picture": 1795837767361.3, "sound": 1795837767302.2, "offset": -59.1, "offset_mixed": -59.1} | {"picture": 1795837769649.1, "sound": 1795837769589.6, 
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -68.1 ms against its picture without the sink's latency (-68.1 with it), the median -61.4 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound -30.5 ms after its picture, the median -61.4 (at most 125 late)

### mochi / flash-sync-app-keys — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 26389: alive (state S, cpu ticks 326 to 338)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1795837851430 1795837854983 1795837858744 1795837862553 1795837866291 1795837869913 1795837873977 1795837877831 1795837881941 1795837885912 | tap at 1795837850815 ms: the first sound 615 ms after it | tap at 1795837854651 ms: the first sound 332 ms after it | tap at 1795837858394 ms: the first sound 350 ms after it | tap at 1795837862215 ms: the first sound 338 ms after it | tap at 1795837865959 ms: the first sound 332 ms after it | tap at 1795837869532 ms: the first sound 381 ms after it | tap at 1795837873657 ms: the first sound 320 ms after it | tap at 1795837877475 ms: the first sound 356 ms after it | tap at 1795837881596 ms: the first sound 345 ms after it | tap at 1795837885565 ms: the first sound 347 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1795837848906.1 ms by the reads' lowest (1795837849147.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 350 reads, 317 flips | 10 of 10 events paired: the sound 62.7 ms after its picture at the median, from 35.8 to 104.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795837851498.0, 5.1), (1795837855629.7, 8.9), (1795837891599.6, 12.1), (1795837894110.8, 9.1), (1795837904718.8, 15.1), (1795837904940.7, 28.1)] | without the sink's latency: from 35.8 to 104.9 | a tap's first changed picture 44.5 ms after it at the median, 316.6 at most | {"tap": 1795837850815.0, "picture_wait": 316.6, "sound_wait": 375.9, "offset": 59.3, "offset_mixed": 59.3} | {"tap": 1795837854651.0, "picture_wait": 41.2, "sound_wait": 98.6, "offset": 57.4, "offset_mixed": 57.4} | {"tap"
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK ok 43-av-sync-early-max: the earliest sound 35.8 ms against its picture without the sink's latency (35.8 with it), the median 62.7 (at most 45 early)
    CHECK ok 44-av-sync-late-max: the latest sound 104.9 ms after its picture, the median 62.7 (at most 125 late)
    CHECK FAIL 45-av-sync-picture-wait-max: a tap's first changed picture 44.5 ms after it at the median, 316.6 at most (at most 250)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 31446: alive (state S, cpu ticks 346 to 357)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1795837973028 1795837977119 1795837981159 1795837984946 1795837989077 | tap at 1795837968415 ms: the first sound 4613 ms after it | tap at 1795837972832 ms: the first sound 196 ms after it | tap at 1795837976960 ms: the first sound 159 ms after it | tap at 1795837980951 ms: the first sound 208 ms after it | tap at 1795837984762 ms: the first sound 184 ms after it | tap at 1795837988924 ms: the first sound 153 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1795837966492.1 ms by the reads' lowest (1795837966515.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 261 reads, 243 flips | 5 of 6 events paired: the sound 106.7 ms after its picture at the median, from 74.9 to 132.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795837971978.6, 4.7), (1795838000821.2, 7.8), (1795838001481.2, 14.6), (1795838001531.7, 23.9)] | without the sink's latency: from 74.9 to 132.1 | a tap's first changed picture 57.0 ms after it at the median, 363.8 at most | {"tap": 1795837968415.0, "picture_wait": 363.8, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1795837972832.0, "picture_wait": 69.0, "sound_wait": 176.1, "offset": 107.1, "offset_mixed": 107.1} | {"tap": 1795837976960.0, "picture_wait": 51.8, "sound_w
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 74.9 ms against its picture without the sink's latency (74.9 with it), the median 106.7 (at most 45 early)
    CHECK FAIL 34-av-sync-late-max: the latest sound 132.1 ms after its picture, the median 106.7 (at most 125 late)
    CHECK FAIL 35-av-sync-picture-wait-max: a tap's first changed picture 57.0 ms after it at the median, 363.8 at most (at most 250)

### mochi / flash-sync-video-h264 — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 11 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 3629: alive (state S, cpu ticks 2317 to 2329)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1795838059214 1795838062043 1795838063422 1795838065710 1795838067339 1795838070046 1795838071547 1795838073922 1795838075631 1795838078209 1795838079712 1795838082131
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795838057937.6 ms by the reads' lowest (1795838057975.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 924 reads, 916 flips | 10 of 10 events paired: the sound -254.5 ms after its picture at the median, from -275.2 to -220.7 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795838061216.6, 3.7), (1795838066183.9, 6.8), (1795838085955.3, 14.4)] | without the sink's latency: from -275.2 to -220.7 | {"picture": 1795838062261.1, "sound": 1795838062009.5, "offset": -251.5, "offset_mixed": -251.5} | {"picture": 1795838063656.1, "sound": 1795838063388.7, "offset": -267.4, "offset_mixed": -267.4} | {"picture": 1795838065923.2, "sound": 1795838065676.2, "offset": -247.0, "offset_mixed": -247.0} | {"picture": 1795838067576.1, "sound": 1795838067305.5, "offset": -270
    CHECK ok 25-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -275.2 ms against its picture without the sink's latency (-275.2 with it), the median -254.5 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound -220.7 ms after its picture, the median -254.5 (at most 125 late)

### mochi / flash-sync-video-spark — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +7 s, 6 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 7444: alive (state S, cpu ticks 765 to 777)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1795838145328 1795838146708 1795838149537 1795838150916 1795838153204 1795838154833 1795838157540 1795838159041 1795838161416 1795838163125 1795838165703 1795838167206 1795838169625
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795838144203.3 ms by the reads' lowest (1795838144206.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 658 reads, 654 flips | 12 of 12 events paired: the sound -64.2 ms after its picture at the median, from -175.5 to -37.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795838144451.1, 6.6), (1795838146895.4, 9.7), (1795838156258.9, 13.4), (1795838156529.2, 9.4), (1795838172197.2, 13.8), (1795838172257.7, 51.1)] | without the sink's latency: from -175.5 to -37.9 | {"picture": 1795838146752.6, "sound": 1795838146714.7, "offset": -37.9, "offset_mixed": -37.9} | {"picture": 1795838149617.2, "sound": 1795838149544.2, "offset": -73.0, "offset_mixed": -73.0} | {"picture": 1795838151098.9, "sound": 1795838150923.5, "offset": -175.5, "offset_mixed": -175.5} | {"
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -175.5 ms against its picture without the sink's latency (-175.5 with it), the median -64.2 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound -37.9 ms after its picture, the median -64.2 (at most 125 late)

### mojo / flash-sync-app-keys — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 4 content frames at +9 s; the GPU path, frames off 
    WAIT ok 15-rect m
    WAIT ok 16-still m
    CHECK ok 37-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 46-plugin: plugin-container 11429: alive (state S, cpu ticks 336 to 346)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1795838243110 1795838246941 1795838251027 1795838255137 1795838259665 1795838264054 1795838268582 1795838272947 1795838277591 1795838281817 | tap at 1795838242449 ms: the first sound 661 ms after it | tap at 1795838246570 ms: the first sound 371 ms after it | tap at 1795838250693 ms: the first sound 334 ms after it | tap at 1795838254800 ms: the first sound 337 ms after it | tap at 1795838259288 ms: the first sound 377 ms after it | tap at 1795838263713 ms: the first sound 341 ms after it | tap at 1795838268261 ms: the first sound 321 ms after it | tap at 1795838272584 ms: the first sound 363 ms after it | tap at 1795838277203 ms: the first sound 388 ms after it | tap at 1795838281442 ms: the first sound 375 ms after it
    CHECK ok 39-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 40-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 41-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1795838239639.7 ms by the reads' lowest (1795838239874.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 362 reads, 334 flips | 10 of 10 events paired: the sound 68.3 ms after its picture at the median, from -149.3 to 278.2 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795838239897.3, 81.2), (1795838240237.6, 29.7), (1795838240288.3, 18.3), (1795838240509.4, 6.1), (1795838295450.3, 11.4), (1795838295669.3, 23.1)] | without the sink's latency: from -149.3 to 278.2 | a tap's first changed picture 47.0 ms after it at the median, 297.5 at most | {"tap": 1795838242449.0, "picture_wait": 148.0, "sound_wait": 426.2, "offset": 278.2, "offset_mixed": 278.2} | {"tap": 1795838246570.0, "picture_wait": 44.2, "sound_wait": 140.9, "offset": 96.7, "offset_mixed": 96.7}
    CHECK ok 42-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 43-av-sync-early-max: the earliest sound -149.3 ms against its picture without the sink's latency (-149.3 with it), the median 68.3 (at most 45 early)
    CHECK FAIL 44-av-sync-late-max: the latest sound 278.2 ms after its picture, the median 68.3 (at most 125 late)
    CHECK FAIL 45-av-sync-picture-wait-max: a tap's first changed picture 47.0 ms after it at the median, 297.5 at most (at most 250)

### mojo / flash-sync-app-piano — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 13-rect m
    WAIT ok 14-still m
    CHECK ok 27-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 36-plugin: plugin-container 16342: alive (state S, cpu ticks 353 to 364)
    SOUND sound: 35.0 s, peak 14659: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 5 | onsets at ms: 1795838369137 1795838373623 1795838378220 1795838382773 1795838387136 | tap at 1795838364286 ms: the first sound 4851 ms after it | tap at 1795838368953 ms: the first sound 184 ms after it | tap at 1795838373432 ms: the first sound 191 ms after it | tap at 1795838378031 ms: the first sound 189 ms after it | tap at 1795838382621 ms: the first sound 152 ms after it | tap at 1795838386970 ms: the first sound 166 ms after it
    CHECK ok 29-sound-onsets-min: 5 sounds begin (at least 5)
    CHECK ok 30-sound-dropouts: dropouts 0 in 35.016 s (at most 0)
    CHECK ok 31-sound-clicks: clicks 0 in 35.016 s (at most 0)
    AVSYNC av-sync: first sample at 1795838361533.5 ms by the reads' lowest (1795838361556.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 5 sounds, 264 reads, 243 flips | 5 of 6 events paired: the sound 105.1 ms after its picture at the median, from 61.5 to 114.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795838365303.1, 3.5), (1795838396381.9, 11.6), (1795838396519.9, 16.8), (1795838396570.5, 21.3)] | without the sink's latency: from 61.5 to 114.8 | a tap's first changed picture 62.3 ms after it at the median, 149.5 at most | {"tap": 1795838364286.0, "picture_wait": 149.5, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1795838368953.0, "picture_wait": 59.4, "sound_wait": 164.6, "offset": 105.1, "offset_mixed": 105.1} | {"tap": 1795838373432.0, "picture_wait": 62.4, "sound_
    CHECK ok 32-av-sync-events-min: 5 of 6 events with a sound and a picture (at least 4)
    CHECK ok 33-av-sync-early-max: the earliest sound 61.5 ms against its picture without the sink's latency (61.5 with it), the median 105.1 (at most 45 early)
    CHECK ok 34-av-sync-late-max: the latest sound 114.8 ms after its picture, the median 105.1 (at most 125 late)
    CHECK ok 35-av-sync-picture-wait-max: a tap's first changed picture 62.3 ms after it at the median, 149.5 at most (at most 250)

### mojo / flash-sync-video-h264 — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +7 s, 8 content frame
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 20523: alive (state S, cpu ticks 2455 to 2466)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1795838451956 1795838454785 1795838456164 1795838458452 1795838460081 1795838462788 1795838464289 1795838466664 1795838468373 1795838470951 1795838472453 1795838474873
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795838450721.0 ms by the reads' lowest (1795838450744.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 898 reads, 891 flips | 10 of 10 events paired: the sound -237.4 ms after its picture at the median, from -267.3 to -205.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795838454659.1, 3.5), (1795838478711.0, 10.0)] | without the sink's latency: from -267.3 to -205.8 | {"picture": 1795838455015.1, "sound": 1795838454765.4, "offset": -249.7, "offset_mixed": -249.7} | {"picture": 1795838456379.6, "sound": 1795838456144.6, "offset": -234.9, "offset_mixed": -234.9} | {"picture": 1795838458691.0, "sound": 1795838458431.1, "offset": -259.9, "offset_mixed": -259.9} | {"picture": 1795838460268.7, "sound": 1795838460060.3, "offset": -208.4, "offset_mixed": -208
    CHECK ok 25-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -267.3 ms against its picture without the sink's latency (-267.3 with it), the median -237.4 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound -205.8 ms after its picture, the median -237.4 (at most 125 late)

### mojo / flash-sync-video-spark — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +7 s, 7 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 24205: alive (state S, cpu ticks 742 to 753)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1795838538848 1795838541678 1795838543057 1795838545344 1795838546973 1795838549681 1795838551182 1795838553557 1795838555265 1795838557844 1795838559346 1795838561765
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795838537528.9 ms by the reads' lowest (1795838537555.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 598 reads, 590 flips | 10 of 10 events paired: the sound -60.2 ms after its picture at the median, from -230.1 to -54.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795838541760.8, 4.3), (1795838565560.4, 28.2)] | without the sink's latency: from -230.1 to -54.3 | {"picture": 1795838541762.3, "sound": 1795838541652.4, "offset": -109.8, "offset_mixed": -109.8} | {"picture": 1795838543094.6, "sound": 1795838543034.5, "offset": -60.1, "offset_mixed": -60.1} | {"picture": 1795838545379.5, "sound": 1795838545321.4, "offset": -58.1, "offset_mixed": -58.1} | {"picture": 1795838547180.4, "sound": 1795838546950.3, "offset": -230.1, "offset_mixed": -230.1}
    CHECK ok 25-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -230.1 ms against its picture without the sink's latency (-230.1 with it), the median -60.2 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound -54.3 ms after its picture, the median -60.2 (at most 125 late)

