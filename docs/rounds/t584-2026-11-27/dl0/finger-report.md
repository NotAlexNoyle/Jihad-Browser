# Finger suite report — 2026-11-28T05:28:29

Shells: enyo. Scripts: 2. 203 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-video-h264 | **fail** | 8 ok, 2 failed | CHECK FAIL 25-av-sync-events-min: 7 of 8 events with a sound and a picture (at least 8) / CHECK FAIL 26-av-sync-early-max: the earliest sound -377.7 ms against its picture without the sink's latency (-377.7 with it), the median -267.2 (at most 45 early) | cavekit-flash.md R14 |
| enyo | flash-sync-video-spark | **fail** | 9 ok, 1 failed | CHECK FAIL 26-av-sync-early-max: the earliest sound -70.9 ms against its picture without the sink's latency (-70.9 with it), the median -64.4 (at most 45 early) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (199730/98325905) jihad (start) running, process 20979
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (199734/767351534) jihad-mochi (start) running, process 17724
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (199739/93687682) jihad-mojo (start) running, process 30288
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

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +3 s, load done at +10 s, 8 content fram
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 13112: alive (state S, cpu ticks 2324 to 2336)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1795861752170 1795861753549 1795861755837 1795861757466 1795861760173 1795861761674 1795861764049 1795861765758 1795861768336 1795861769839 1795861772258
    CHECK ok 22-sound-onsets-min: 11 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795861750949.4 ms by the reads' lowest (1795861750959.6 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 691 reads, 680 flips | 7 of 8 events paired: the sound -267.2 ms after its picture at the median, from -377.7 to -252.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795861756857.5, 3.3)] | without the sink's latency: from -377.7 to -252.5 | {"picture": 1795861756082.5, "sound": 1795861755830.0, "offset": -252.5, "offset_mixed": -252.5} | {"picture": 1795861757744.6, "sound": 1795861757458.3, "offset": -286.4, "offset_mixed": -286.4} | {"picture": 1795861760670.4, "sound": null, "offset": null, "offset_mixed": null} | {"picture": 1795861761934.9, "sound": 1795861761667.7, "offset": -267.2, "offset_mixed": -267.2}
    CHECK FAIL 25-av-sync-events-min: 7 of 8 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -377.7 ms against its picture without the sink's latency (-377.7 with it), the median -267.2 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound -252.5 ms after its picture, the median -267.2 (at most 125 late)

### enyo / flash-sync-video-spark — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +9 s, 15 content fra
    WAIT ok 17-rect m
    CHECK ok 19-quiet: no line FATAL SIGNAL for 29 s
    WAIT ok 21-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    CHECK ok 28-plugin: plugin-container 17869: alive (state S, cpu ticks 793 to 806)
    SOUND sound: 28.0 s, peak 26375: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 11 | onsets at ms: 1795861844103 1795861845482 1795861847769 1795861849399 1795861852106 1795861853607 1795861855982 1795861857690 1795861860269 1795861861771 1795861864190
    CHECK ok 22-sound-onsets-min: 11 sounds begin (at least 8)
    CHECK ok 23-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 24-sound-clicks: clicks 0 in 28.003 s (at most 0)
    AVSYNC av-sync: first sample at 1795861842284.0 ms by the reads' lowest (1795861842293.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 11 sounds, 579 reads, 574 flips | 10 of 10 events paired: the sound -64.4 ms after its picture at the median, from -70.9 to -57.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795861868576.1, 3.1), (1795861870205.9, 11.5), (1795861870235.5, 15.8), (1795861870286.4, 22.4), (1795861870315.5, 28.3)] | without the sink's latency: from -70.9 to -57.9 | {"picture": 1795861845544.6, "sound": 1795861845473.7, "offset": -70.9, "offset_mixed": -70.9} | {"picture": 1795861847829.1, "sound": 1795861847761.2, "offset": -67.9, "offset_mixed": -67.9} | {"picture": 1795861849455.7, "sound": 1795861849390.4, "offset": -65.3, "offset_mixed": -65.3} | {"picture": 1795861852163.9, 
    CHECK ok 25-av-sync-events-min: 10 of 10 events with a sound and a picture (at least 8)
    CHECK FAIL 26-av-sync-early-max: the earliest sound -70.9 ms against its picture without the sink's latency (-70.9 with it), the median -64.4 (at most 45 early)
    CHECK ok 27-av-sync-late-max: the latest sound -57.9 ms after its picture, the median -64.4 (at most 125 late)

