# Finger suite report — 2026-11-28T11:45:18

Shells: enyo. Scripts: 1. 104 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-video-spark-long | **fail** | 9 ok, 1 failed | CHECK FAIL 29-av-sync-early-max: the earliest sound -229.0 ms against its picture without the sink's latency (-229.0 with it), the median -3.5 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (14652/610457461) jihad (start) running, process 4771
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (14657/558989903) jihad-mochi (start) running, process 24712
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (14662/257561755) jihad-mojo (start) running, process 2045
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
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### enyo / flash-sync-video-spark-long — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +8 s, 3 content fram
    WAIT ok 20-rect m
    CHECK ok 22-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 24-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 31-plugin: plugin-container 2027: alive (state S, cpu ticks 750 to 762)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 13 | onsets at ms: 1795884352629 1795884354009 1795884356838 1795884358217 1795884360505 1795884362134 1795884364841 1795884366342 1795884368717 1795884370426 1795884373004 1795884374506 1795884376926
    CHECK ok 25-sound-onsets-min: 13 sounds begin (at least 8)
    CHECK ok 26-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 27-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795884352555.9 ms by the reads' lowest (1795884352572.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 13 sounds, 636 reads, 629 flips | 12 of 12 events paired: the sound -3.5 ms after its picture at the median, from -229.0 to 6.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795884352702.5, 3.2), (1795884363206.8, 6.7), (1795884380453.3, 10.3), (1795884380481.3, 13.4), (1795884380532.3, 19.6), (1795884380569.4, 32.2)] | without the sink's latency: from -229.0 to 6.5 | {"picture": 1795884354225.2, "sound": 1795884353996.2, "offset": -229.0, "offset_mixed": -229.0} | {"picture": 1795884356952.1, "sound": 1795884356825.9, "offset": -126.2, "offset_mixed": -126.2} | {"picture": 1795884358214.0, "sound": 1795884358205.6, "offset": -8.4, "offset_mixed": -8.4} | {"pict
    CHECK ok 28-av-sync-events-min: 12 of 12 events with a sound and a picture (at least 8)
    CHECK FAIL 29-av-sync-early-max: the earliest sound -229.0 ms against its picture without the sink's latency (-229.0 with it), the median -3.5 (at most 45 early)
    CHECK ok 30-av-sync-late-max: the latest sound 6.5 ms after its picture, the median -3.5 (at most 125 late)

