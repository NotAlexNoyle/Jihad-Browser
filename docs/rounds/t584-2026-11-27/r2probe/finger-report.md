# Finger suite report — 2026-11-27T23:03:35

Shells: enyo. Scripts: 1. 107 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | piano-first | **fail** | 3 ok, 5 failed | CHECK FAIL 14-wait-line: no line flash audio: the plugin.s stream within the bound / CHECK FAIL 17-wait-line: no line flash audio: the plugin.s stream within the bound / CHECK FAIL 18-wait-line: no line jihad-alsa within the bound / CHECK FAIL 25-sound-onsets-min: 1 sounds begin (at least 3) / CHECK; frames: kept/enyo-piano-first-14-wait-line_.jpg, kept/enyo-piano-first-17-wait-line_.jpg, kept/enyo-piano-first-18-wait-line_.jpg | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (176542/303546544) jihad (start) running, process 930
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (176546/378370247) jihad-mochi (start) running, process 9989
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (176550/507942543) jihad-mojo (start) running, process 26904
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

### enyo / piano-first — fail

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 12-rect m
    WAIT ok 13-still m
    CHECK FAIL 14-wait-line: no line flash audio: the plugin.s stream within the bound
    CHECK FAIL 17-wait-line: no line flash audio: the plugin.s stream within the bound
    CHECK FAIL 18-wait-line: no line jihad-alsa within the bound
    CHECK ok 23-quiet: no line FATAL SIGNAL for 4 s
    SOUND sound: 20.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 1 | onsets at ms: 1795838680207 | tap at 1795838664385 ms: the first sound 15822 ms after it | tap at 1795838680003 ms: the first sound 204 ms after it | tap at 1795838685225 ms: no sound begins after it
    CHECK FAIL 25-sound-onsets-min: 1 sounds begin (at least 3)
    AVSYNC av-sync: first sample at 1795838661183.3 ms by the reads' lowest (1795838661201.5 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 1 sounds, 152 reads, 136 flips | 1 of 3 events paired: the sound 131.0 ms after its picture at the median, from 131.0 to 131.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795838661224.7, 3.3)] | without the sink's latency: from 131.0 to 131.0 | taps whose picture was not timed: 0 moving (the picture changed by itself just before), 1 unread | a tap's first changed picture 104.9 ms after it at the median, 151.2 at most | {"tap": 1795838664385.0, "picture_wait": 151.2, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1795838680003.0, "picture_wait": 58.7, "sound_wait": 189.6, "offset": 131.0, "offset_mixed": 131.0}
    CHECK FAIL 26-av-sync-events-min: 1 of 3 events with a sound and a picture (at least 3)

