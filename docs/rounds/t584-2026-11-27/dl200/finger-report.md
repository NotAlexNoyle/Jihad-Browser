# Finger suite report — 2026-11-28T05:35:10

Shells: enyo. Scripts: 2. 198 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-video-h264 | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -123.7 ms against its picture without the sink's latency (-123.7 with it), the median -94.1 (at most 45 early) | cavekit-flash.md R14 |
| enyo | flash-sync-video-spark | **pass** | 10 ok, 0 failed | CHECK ok 27-av-sync-late-max: the latest sound 115.1 ms after its picture, the median 98.8 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (200123/739518421) jihad (start) running, process 9992
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (200128/264107458) jihad-mochi (start) running, process 17724
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (200132/925581086) jihad-mojo (start) running, process 30288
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
DEVICE FAIL tmp-dumps: /tmp/fl-restart.png 
DEVICE ok volume-subscribers: none without its daemon
DEVICE ok media-scratch: none
DEVICE FAIL overall: 47% of /tmp used
novacom: unexpected EOF from server
```

## Every test's lines

### enyo / flash-sync-video-h264 — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +3 s, load done at +10 s, 9 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 3444: alive (state S, cpu ticks 2519 to 2530)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1795862149885 1795862152714 1795862154094 1795862156381 1795862158010 1795862160717 1795862162219 1795862164593 1795862166302 1795862168881 1795862170383 1795862172802
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795862149502.3 ms by the reads' lowest (1795862149516.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 1001 reads, 997 flips | 11 of 11 events paired: the sound -94.1 ms after its picture at the median, from -123.7 to -68.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795862159514.4, 3.9), (1795862177399.4, 9.9), (1795862177477.2, 18.1), (1795862177509.1, 26.8), (1795862177535.8, 30.2)] | without the sink's latency: from -123.7 to -68.5 | {"picture": 1795862152804.4, "sound": 1795862152701.8, "offset": -102.5, "offset_mixed": -102.5} | {"picture": 1795862154175.3, "sound": 1795862154081.2, "offset": -94.1, "offset_mixed": -94.1} | {"picture": 1795862156492.9, "sound": 1795862156369.2, "offset": -123.7, "offset_mixed": -123.7} | {"picture": 17958621581
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -123.7 ms against its picture without the sink's latency (-123.7 with it), the median -94.1 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound -68.5 ms after its picture, the median -94.1 (at most 125 late)

### enyo / flash-sync-video-spark — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +8 s, 8 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 7218: alive (state S, cpu ticks 753 to 765)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1795862237709 1795862239088 1795862241918 1795862243297 1795862245584 1795862247214 1795862249921 1795862251422 1795862253797 1795862255505 1795862258084 1795862259586 1795862262005
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795862237285.4 ms by the reads' lowest (1795862237298.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 626 reads, 620 flips | 12 of 12 events paired: the sound 98.8 ms after its picture at the median, from 79.3 to 115.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795862237431.4, 4.6), (1795862240178.6, 8.0), (1795862259645.7, 11.2)] | without the sink's latency: from 79.3 to 115.1 | {"picture": 1795862238997.7, "sound": 1795862239083.2, "offset": 85.5, "offset_mixed": 85.5} | {"picture": 1795862241810.4, "sound": 1795862241912.8, "offset": 102.4, "offset_mixed": 102.4} | {"picture": 1795862243197.3, "sound": 1795862243292.6, "offset": 95.3, "offset_mixed": 95.3} | {"picture": 1795862245493.3, "sound": 1795862245580.1, "offset": 86.8, "offset_mixed": 
    CHECK ok 25-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK ok 26-av-sync-early-max: the earliest sound 79.3 ms against its picture without the sink's latency (79.3 with it), the median 98.8 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 115.1 ms after its picture, the median 98.8 (at most 125 late)

