# Finger suite report — 2026-11-28T13:38:19

Shells: enyo. Scripts: 1. 159 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-keys-tl | **fail** | 10 ok, 1 failed | CHECK FAIL 47-av-sync-late-max: the latest sound 541.5 ms after its picture, the median 149.4 (at most 125 late) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (21474/378115990) jihad (start) running, process 32555
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE FAIL job-mochi: (21484/152939693) jihad-mochi (stop) waiting
DEVICE ok daemons-mochi: one daemon
DEVICE FAIL hand-daemon-mochi: 1 with the inject channel
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE FAIL cards-mochi: 1 card(s) of net.riverstonerelay.jihad-browser-mochi still open
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE FAIL job-mojo: (21495/84499393) jihad-mojo (stop) waiting
DEVICE ok daemons-mojo: one daemon
DEVICE FAIL hand-daemon-mojo: 1 with the inject channel
DEVICE ok hooks-mojo: none
DEVICE ok adapter-gates-mojo: none
DEVICE ok proxy-mojo: network.proxy.type unset
DEVICE ok history-mojo: browser.sessionhistory.max_entries the default
DEVICE FAIL cards-mojo: 1 card(s) of net.riverstonerelay.jihad-browser-mojo still open
DEVICE ok audio-lib-mojo: the device's own
DEVICE ok look-mojo: {"returnValue":true,"theme":null}
DEVICE ok gate-files: none in /tmp
DEVICE FAIL device-scripts: /tmp/dev-sh.8628.s.sh.wrap 
DEVICE ok test-pads-enyo: none
DEVICE ok dialog-pipes-enyo: none
DEVICE ok test-pads-mochi: none
DEVICE ok dialog-pipes-mochi: none
DEVICE ok test-pads-mojo: none
DEVICE ok dialog-pipes-mojo: none
DEVICE ok tmp-dumps: none
DEVICE ok volume-subscribers: none without its daemon
DEVICE ok media-scratch: none
DEVICE FAIL overall: 2% of /tmp used
novacom: unexpected EOF from server
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### enyo / flash-sync-app-keys-tl — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=1&quiet=1&swf=jihad-sync-keys.swf&w=600&h=300: connected at +3 s, load done at +13 s, 7 content frames at +13 s; the GPU path, frames of
    WAIT ok 18-rect m
    WAIT ok 19-still m
    CHECK ok 40-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 49-plugin: plugin-container 28495: alive (state S, cpu ticks 358 to 370)
    SOUND sound: 56.0 s, peak 20397: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 10 | onsets at ms: 1795891146071 1795891156574 1795891159848 1795891166930 1795891171621 1795891176450 1795891183784 1795891187592 1795891191911 1795891196299 | tap at 1795891145160 ms: the first sound 911 ms after it | tap at 1795891155174 ms: the first sound 1400 ms after it | tap at 1795891159520 ms: the first sound 328 ms after it | tap at 1795891166594 ms: the first sound 336 ms after it | tap at 1795891171296 ms: the first sound 325 ms after it | tap at 1795891176142 ms: the first sound 308 ms after it | tap at 1795891181533 ms: the first sound 2251 ms after it | tap at 1795891187266 ms: the first sound 326 ms after it | tap at 1795891191607 ms: the first sound 304 ms after it | tap at 1795891196006 ms: the first sound 293 ms after it
    CHECK ok 42-sound-onsets-min: 10 sounds begin (at least 8)
    CHECK ok 43-sound-dropouts: dropouts 0 in 56.007 s (at most 0)
    CHECK ok 44-sound-clicks: clicks 0 in 56.007 s (at most 0)
    AVSYNC av-sync: first sample at 1795891142636.2 ms by the reads' lowest (1795891142789.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 10 sounds, 369 reads, 245 flips | 8 of 10 events paired: the sound 149.4 ms after its picture at the median, from 61.4 to 541.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795891143803.8, 3.5), (1795891144433.6, 7.8), (1795891144624.8, 11.3), (1795891144813.3, 15.5), (1795891145004.1, 20.0), (1795891145336.6, 25.0), (1795891147314.7, 28.3), (1795891197332.9, 31.6)] | without the sink's latency: from 61.4 to 541.5 | a tap's first changed picture 56.5 ms after it at the median, 243.5 at most | {"tap": 1795891145160.0, "picture_wait": 243.5, "sound_wait": 784.9, "offset": 541.5, "offset_mixed": 541.5} | {"tap": 1795891155174.0, "picture_wait": null, "sound_wait":
    CHECK ok 45-av-sync-events-min: 8 of 10 events with a sound and a picture (at least 8)
    CHECK ok 46-av-sync-early-max: the earliest sound 61.4 ms against its picture without the sink's latency (61.4 with it), the median 149.4 (at most 45 early)
    CHECK FAIL 47-av-sync-late-max: the latest sound 541.5 ms after its picture, the median 149.4 (at most 125 late)
    CHECK ok 48-av-sync-picture-wait-max: a tap's first changed picture 56.5 ms after it at the median, 243.5 at most (at most 250)

