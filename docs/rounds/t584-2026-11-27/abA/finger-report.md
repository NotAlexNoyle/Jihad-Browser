# Finger suite report — 2026-11-27T20:40:05

Shells: enyo. Scripts: 3. 301 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-piano | **fail** | 8 ok, 3 failed | CHECK FAIL 28-sound-onsets-min: 2 sounds begin (at least 5) / CHECK FAIL 31-av-sync-events-min: 2 of 6 events with a sound and a picture (at least 4) / CHECK FAIL 33-av-sync-late-max: the latest sound 763.6 ms after its picture, the median 698.0 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-sync-video-h264 | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -239.9 ms against its picture without the sink's latency (-239.9 with it), the median -233.1 (at most 45 early) | cavekit-flash.md R14 |
| enyo | flash-sync-video-spark | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -193.2 ms against its picture without the sink's latency (-193.2 with it), the median -62.0 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (168121/518256322) jihad (start) running, process 1937
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (168126/592513803) jihad-mochi (start) running, process 921
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (168132/126300469) jihad-mojo (start) running, process 27184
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

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 12-rect m
    WAIT ok 13-still m
    CHECK ok 26-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 35-plugin: plugin-container 23358: alive (state S, cpu ticks 325 to 334)
    SOUND sound: 18.0 s, peak 14363: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 2 | onsets at ms: 1795830053798 1795830058725 | tap at 1795830048186 ms: the first sound 5612 ms after it | tap at 1795830053097 ms: the first sound 701 ms after it | tap at 1795830057897 ms: the first sound 828 ms after it | tap at 1795830063169 ms: no sound begins after it | tap at 1795830067941 ms: no sound begins after it | tap at 1795830072806 ms: no sound begins after it
    CHECK FAIL 28-sound-onsets-min: 2 sounds begin (at least 5)
    CHECK ok 29-sound-dropouts: dropouts 0 in 18.019 s (at most 0)
    CHECK ok 30-sound-clicks: clicks 0 in 18.019 s (at most 0)
    AVSYNC av-sync: first sample at 1795830044982.7 ms by the reads' lowest (1795830044994.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 2 sounds, 165 reads, 149 flips | 2 of 6 events paired: the sound 698.0 ms after its picture at the median, from 632.3 to 763.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795830062914.7, 6.1), (1795830062944.0, 12.3), (1795830062973.4, 16.1), (1795830063024.1, 22.7)] | without the sink's latency: from 632.3 to 763.6 | taps whose picture was not timed: 0 moving (the picture changed by itself just before), 2 unread | a tap's first changed picture 59.7 ms after it at the median, 93.5 at most | {"tap": 1795830048186.0, "picture_wait": 93.5, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1795830053097.0, "picture_wait": 57.4, "sound_wait": 689.
    CHECK FAIL 31-av-sync-events-min: 2 of 6 events with a sound and a picture (at least 4)
    CHECK ok 32-av-sync-early-max: the earliest sound 632.3 ms against its picture without the sink's latency (632.3 with it), the median 698.0 (at most 45 early)
    CHECK FAIL 33-av-sync-late-max: the latest sound 763.6 ms after its picture, the median 698.0 (at most 125 late)
    CHECK ok 34-av-sync-picture-wait-max: a tap's first changed picture 59.7 ms after it at the median, 93.5 at most (at most 250)

### enyo / flash-sync-video-h264 — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +8 s, 8 content frame
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 27695: alive (state S, cpu ticks 2468 to 2479)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1795830141279 1795830142658 1795830144945 1795830146575 1795830149282 1795830150783 1795830153158 1795830154866 1795830157445 1795830158947 1795830161366
    CHECK ok 22-sound-onsets-min: 11 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795830140316.5 ms by the reads' lowest (1795830140375.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 846 reads, 838 flips | 9 of 9 events paired: the sound -233.1 ms after its picture at the median, from -239.9 to -208.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795830148135.1, 3.7), (1795830168236.5, 9.6), (1795830168267.5, 12.6), (1795830168316.2, 19.7), (1795830168345.9, 26.1)] | without the sink's latency: from -239.9 to -208.4 | {"picture": 1795830145125.9, "sound": 1795830144887.1, "offset": -238.7, "offset_mixed": -238.7} | {"picture": 1795830146737.6, "sound": 1795830146517.2, "offset": -220.5, "offset_mixed": -220.5} | {"picture": 1795830149463.1, "sound": 1795830149223.8, "offset": -239.3, "offset_mixed": -239.3} | {"picture": 179583015
    CHECK ok 25-av-sync-events-min: 9 of 9 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -239.9 ms against its picture without the sink's latency (-239.9 with it), the median -233.1 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound -208.4 ms after its picture, the median -233.1 (at most 125 late)

### enyo / flash-sync-video-spark — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +8 s, 8 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 31556: alive (state S, cpu ticks 721 to 731)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1795830231298 1795830234127 1795830235506 1795830237794 1795830239423 1795830242130 1795830243631 1795830246006 1795830247715 1795830250293 1795830251795 1795830254215
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795830230603.6 ms by the reads' lowest (1795830230611.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 600 reads, 595 flips | 11 of 11 events paired: the sound -62.0 ms after its picture at the median, from -193.2 to -52.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795830258495.3, 4.5), (1795830258530.9, 16.9), (1795830258606.3, 22.6), (1795830258635.8, 28.9)] | without the sink's latency: from -193.2 to -52.1 | {"picture": 1795830234199.7, "sound": 1795830234120.0, "offset": -79.7, "offset_mixed": -79.7} | {"picture": 1795830235561.3, "sound": 1795830235499.3, "offset": -62.0, "offset_mixed": -62.0} | {"picture": 1795830237979.6, "sound": 1795830237786.3, "offset": -193.2, "offset_mixed": -193.2} | {"picture": 1795830239470.6, "sound": 179583023941
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -193.2 ms against its picture without the sink's latency (-193.2 with it), the median -62.0 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound -52.1 ms after its picture, the median -62.0 (at most 125 late)

