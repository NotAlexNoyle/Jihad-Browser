# Finger suite report — 2026-11-27T20:45:14

Shells: enyo. Scripts: 3. 295 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-piano | **fail** | 9 ok, 2 failed | CHECK FAIL 28-sound-onsets-min: 2 sounds begin (at least 5) / CHECK FAIL 31-av-sync-events-min: 2 of 6 events with a sound and a picture (at least 4) | cavekit-flash.md R14 |
| enyo | flash-sync-video-h264 | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -362.0 ms against its picture without the sink's latency (-362.0 with it), the median -239.5 (at most 45 early) | cavekit-flash.md R14 |
| enyo | flash-sync-video-spark | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -129.4 ms against its picture without the sink's latency (-129.4 with it), the median -66.3 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (168425/348619523) jihad (start) running, process 16215
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (168430/172636412) jihad-mochi (start) running, process 921
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (168435/388627669) jihad-mojo (start) running, process 27184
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

### enyo / flash-sync-app-piano — fail

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 12-rect m
    WAIT ok 13-still m
    CHECK ok 26-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 35-plugin: plugin-container 5314: alive (state S, cpu ticks 373 to 384)
    SOUND sound: 18.0 s, peak 14363: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 2 | onsets at ms: 1795830364092 1795830369483 | tap at 1795830358163 ms: the first sound 5929 ms after it | tap at 1795830363954 ms: the first sound 138 ms after it | tap at 1795830369332 ms: the first sound 151 ms after it | tap at 1795830374416 ms: no sound begins after it | tap at 1795830379910 ms: no sound begins after it | tap at 1795830385130 ms: no sound begins after it
    CHECK FAIL 28-sound-onsets-min: 2 sounds begin (at least 5)
    CHECK ok 29-sound-dropouts: dropouts 0 in 18.019 s (at most 0)
    CHECK ok 30-sound-clicks: clicks 0 in 18.019 s (at most 0)
    AVSYNC av-sync: first sample at 1795830354650.7 ms by the reads' lowest (1795830354679.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 2 sounds, 163 reads, 150 flips | 2 of 6 events paired: the sound 61.5 ms after its picture at the median, from 48.9 to 74.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795830357335.3, 3.0), (1795830372252.9, 6.0)] | without the sink's latency: from 48.9 to 74.1 | taps whose picture was not timed: 0 moving (the picture changed by itself just before), 2 unread | a tap's first changed picture 56.7 ms after it at the median, 120.0 at most | {"tap": 1795830358163.0, "picture_wait": 120.0, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1795830363954.0, "picture_wait": 60.2, "sound_wait": 109.2, "offset": 48.9, "offset_mixed": 48.9}
    CHECK FAIL 31-av-sync-events-min: 2 of 6 events with a sound and a picture (at least 4)
    CHECK ok 32-av-sync-early-max: the earliest sound 48.9 ms against its picture without the sink's latency (48.9 with it), the median 61.5 (at most 45 early)
    CHECK ok 33-av-sync-late-max: the latest sound 74.1 ms after its picture, the median 61.5 (at most 125 late)
    CHECK ok 34-av-sync-picture-wait-max: a tap's first changed picture 56.7 ms after it at the median, 120.0 at most (at most 250)

### enyo / flash-sync-video-h264 — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +8 s, 5 content frame
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 9756: alive (state S, cpu ticks 2383 to 2394)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1795830448158 1795830449537 1795830451825 1795830453454 1795830456161 1795830457662 1795830460037 1795830461746 1795830464324 1795830465826 1795830468246
    CHECK ok 22-sound-onsets-min: 11 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795830445640.1 ms by the reads' lowest (1795830445668.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 896 reads, 892 flips | 10 of 10 events paired: the sound -239.5 ms after its picture at the median, from -362.0 to -226.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795830446389.3, 3.9), (1795830473497.1, 13.5)] | without the sink's latency: from -362.0 to -226.0 | {"picture": 1795830449814.1, "sound": 1795830449511.3, "offset": -302.8, "offset_mixed": -302.8} | {"picture": 1795830452034.7, "sound": 1795830451798.2, "offset": -236.6, "offset_mixed": -236.6} | {"picture": 1795830453682.8, "sound": 1795830453427.4, "offset": -255.4, "offset_mixed": -255.4} | {"picture": 1795830456362.8, "sound": 1795830456134.5, "offset": -228.4, "offset_mixed": -228
    CHECK ok 25-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -362.0 ms against its picture without the sink's latency (-362.0 with it), the median -239.5 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound -226.0 ms after its picture, the median -239.5 (at most 125 late)

### enyo / flash-sync-video-spark — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +8 s, 10 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 13643: alive (state S, cpu ticks 716 to 728)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1795830539872 1795830541252 1795830544081 1795830545460 1795830547747 1795830549377 1795830552084 1795830553585 1795830555960 1795830557669 1795830560247 1795830561749 1795830564169
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795830539390.8 ms by the reads' lowest (1795830539414.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 640 reads, 635 flips | 12 of 12 events paired: the sound -66.3 ms after its picture at the median, from -129.4 to -36.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795830539486.9, 3.3), (1795830567088.1, 9.9), (1795830567409.6, 15.5)] | without the sink's latency: from -129.4 to -36.9 | {"picture": 1795830541267.5, "sound": 1795830541230.7, "offset": -36.9, "offset_mixed": -36.9} | {"picture": 1795830544134.1, "sound": 1795830544062.4, "offset": -71.8, "offset_mixed": -71.8} | {"picture": 1795830545501.1, "sound": 1795830545440.6, "offset": -60.5, "offset_mixed": -60.5} | {"picture": 1795830547793.5, "sound": 1795830547727.4, "offset": -66.1, "offse
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -129.4 ms against its picture without the sink's latency (-129.4 with it), the median -66.3 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound -36.9 ms after its picture, the median -66.3 (at most 125 late)

