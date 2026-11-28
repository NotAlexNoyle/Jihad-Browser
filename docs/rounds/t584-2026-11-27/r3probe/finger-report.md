# Finger suite report — 2026-11-28T05:24:00

Shells: enyo. Scripts: 1. 124 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | keys-idle | **fail** | 4 ok, 1 failed | CHECK FAIL 31-av-sync-events-min: 3 of 4 events with a sound and a picture (at least 4) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (199381/874677381) jihad (start) running, process 5694
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (199386/362352787) jihad-mochi (start) running, process 17724
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (199390/552014416) jihad-mojo (start) running, process 30288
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

### enyo / keys-idle — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +2 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off 
    WAIT ok 14-rect m
    WAIT ok 15-still m
    CHECK ok 26-quiet: no line FATAL SIGNAL for 4 s
    SOUND sound: 50.0 s, peak 19660: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 4 | onsets at ms: 1795861480195 1795861497114 1795861502083 1795861515783 | tap at 1795861479871 ms: the first sound 324 ms after it | tap at 1795861496842 ms: the first sound 272 ms after it | tap at 1795861501796 ms: the first sound 287 ms after it | tap at 1795861515515 ms: the first sound 268 ms after it
    CHECK ok 30-sound-onsets-min: 4 sounds begin (at least 4)
    AVSYNC av-sync: first sample at 1795861477694.9 ms by the reads' lowest (1795861477802.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 4 sounds, 329 reads, 288 flips | 3 of 4 events paired: the sound 146.3 ms after its picture at the median, from 141.8 to 164.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795861479330.9, 4.8), (1795861479517.7, 9.4), (1795861479707.5, 13.4), (1795861479905.1, 21.2), (1795861480419.1, 24.3), (1795861483138.3, 28.8), (1795861527168.3, 33.1), (1795861527657.6, 36.8)] | without the sink's latency: from 141.8 to 164.3 | a tap's first changed picture 47.0 ms after it at the median, 90.5 at most | {"tap": 1795861479871.0, "picture_wait": 90.5, "sound_wait": 236.8, "offset": 146.3, "offset_mixed": 146.3} | {"tap": 1795861496842.0, "picture_wait": null, "sound_wait": 1
    CHECK FAIL 31-av-sync-events-min: 3 of 4 events with a sound and a picture (at least 4)

