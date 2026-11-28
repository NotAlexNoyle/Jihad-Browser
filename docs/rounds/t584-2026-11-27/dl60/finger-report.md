# Finger suite report — 2026-11-28T05:31:54

Shells: enyo. Scripts: 2. 194 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-video-h264 | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -248.9 ms against its picture without the sink's latency (-248.9 with it), the median -199.4 (at most 45 early) | cavekit-flash.md R14 |
| enyo | flash-sync-video-spark | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -50.8 ms against its picture without the sink's latency (-50.8 with it), the median -3.0 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (199921/91931795) jihad (start) running, process 32461
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (199927/76951348) jihad-mochi (start) running, process 17724
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (199932/914362014) jihad-mojo (start) running, process 30288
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +9 s, 8 content frame
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 24887: alive (state S, cpu ticks 2357 to 2370)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1795861949750 1795861951130 1795861953959 1795861955338 1795861957625 1795861959255 1795861961962 1795861963463 1795861965838 1795861967547 1795861970125 1795861971627 1795861974047
    CHECK ok 22-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795861949423.4 ms by the reads' lowest (1795861949428.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 837 reads, 829 flips | 11 of 11 events paired: the sound -199.4 ms after its picture at the median, from -248.9 to -171.1 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795861957871.5, 3.7)] | without the sink's latency: from -248.9 to -171.1 | {"picture": 1795861954204.1, "sound": 1795861953955.2, "offset": -248.9, "offset_mixed": -248.9} | {"picture": 1795861955581.8, "sound": 1795861955335.6, "offset": -246.2, "offset_mixed": -246.2} | {"picture": 1795861957822.4, "sound": 1795861957623.0, "offset": -199.4, "offset_mixed": -199.4} | {"picture": 1795861959446.2, "sound": 1795861959253.7, "offset": -192.6, "offset_mixed": -192.6}
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -248.9 ms against its picture without the sink's latency (-248.9 with it), the median -199.4 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound -171.1 ms after its picture, the median -199.4 (at most 125 late)

### enyo / flash-sync-video-spark — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +8 s, 13 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 29552: alive (state S, cpu ticks 773 to 785)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 12 | onsets at ms: 1795862036575 1795862039404 1795862040783 1795862043071 1795862044700 1795862047407 1795862048908 1795862051283 1795862052992 1795862055570 1795862057072 1795862059492
    CHECK ok 22-sound-onsets-min: 12 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795862035353.0 ms by the reads' lowest (1795862035363.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 12 sounds, 632 reads, 626 flips | 11 of 11 events paired: the sound -3.0 ms after its picture at the median, from -50.8 to 8.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795862043136.8, 4.1), (1795862063139.5, 7.7), (1795862063277.9, 10.9), (1795862063329.5, 19.7), (1795862063358.0, 25.0), (1795862063387.4, 31.1)] | without the sink's latency: from -50.8 to 8.6 | {"picture": 1795862039412.6, "sound": 1795862039395.7, "offset": -16.9, "offset_mixed": -16.9} | {"picture": 1795862040774.7, "sound": 1795862040774.9, "offset": 0.3, "offset_mixed": 0.3} | {"picture": 1795862043072.2, "sound": 1795862043062.5, "offset": -9.7, "offset_mixed": -9.7} | {"picture": 1795
    CHECK ok 25-av-sync-events-min: 11 of 11 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -50.8 ms against its picture without the sink's latency (-50.8 with it), the median -3.0 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound 8.6 ms after its picture, the median -3.0 (at most 125 late)

