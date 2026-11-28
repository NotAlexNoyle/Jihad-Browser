# Finger suite report — 2026-11-27T18:45:55

Shells: enyo, mochi, mojo. Scripts: 3. 924 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-sync-app-piano | **fail** | 8 ok, 3 failed | CHECK FAIL 28-sound-onsets-min: 3 sounds begin (at least 5) / CHECK FAIL 31-av-sync-events-min: 3 of 6 events with a sound and a picture (at least 4) / CHECK FAIL 33-av-sync-late-max: the latest sound 730.8 ms after its picture, the median 714.6 (at most 125 late) | cavekit-flash.md R14 |
| enyo | flash-sync-video-h264 | **fail** | 6 ok, 4 failed | CHECK FAIL 20-sound-onsets-min: 0 sounds begin (at least 8) / CHECK FAIL 23-av-sync-events-min: 0 of 0 events with a sound and a picture (at least 8) / CHECK FAIL 24-av-sync-early-max: the earliest sound None ms against its picture without the sink's latency (None with it), the median None (at most  | cavekit-flash.md R14 |
| enyo | flash-sync-video-spark | **fail** | 6 ok, 4 failed | CHECK FAIL 20-sound-onsets-min: 0 sounds begin (at least 8) / CHECK FAIL 23-av-sync-events-min: 0 of 0 events with a sound and a picture (at least 8) / CHECK FAIL 24-av-sync-early-max: the earliest sound None ms against its picture without the sink's latency (None with it), the median None (at most  | cavekit-flash.md R14 |
| mochi | flash-sync-app-piano | **fail** | 7 ok, 4 failed | CHECK FAIL 28-sound-onsets-min: 3 sounds begin (at least 5) / CHECK FAIL 31-av-sync-events-min: 3 of 6 events with a sound and a picture (at least 4) / CHECK FAIL 33-av-sync-late-max: the latest sound 702.4 ms after its picture, the median 694.4 (at most 125 late) / CHECK FAIL 34-av-sync-picture-wai | cavekit-flash.md R14 |
| mochi | flash-sync-video-h264 | **fail** | 6 ok, 4 failed | CHECK FAIL 20-sound-onsets-min: 0 sounds begin (at least 8) / CHECK FAIL 23-av-sync-events-min: 0 of 0 events with a sound and a picture (at least 8) / CHECK FAIL 24-av-sync-early-max: the earliest sound None ms against its picture without the sink's latency (None with it), the median None (at most  | cavekit-flash.md R14 |
| mochi | flash-sync-video-spark | **fail** | 6 ok, 4 failed | CHECK FAIL 20-sound-onsets-min: 0 sounds begin (at least 8) / CHECK FAIL 23-av-sync-events-min: 0 of 0 events with a sound and a picture (at least 8) / CHECK FAIL 24-av-sync-early-max: the earliest sound None ms against its picture without the sink's latency (None with it), the median None (at most  | cavekit-flash.md R14 |
| mojo | flash-sync-app-piano | **fail** | 8 ok, 3 failed | CHECK FAIL 28-sound-onsets-min: 3 sounds begin (at least 5) / CHECK FAIL 31-av-sync-events-min: 3 of 6 events with a sound and a picture (at least 4) / CHECK FAIL 33-av-sync-late-max: the latest sound 674.3 ms after its picture, the median 666.7 (at most 125 late) | cavekit-flash.md R14 |
| mojo | flash-sync-video-h264 | **fail** | 6 ok, 4 failed | CHECK FAIL 20-sound-onsets-min: 0 sounds begin (at least 8) / CHECK FAIL 23-av-sync-events-min: 0 of 0 events with a sound and a picture (at least 8) / CHECK FAIL 24-av-sync-early-max: the earliest sound None ms against its picture without the sink's latency (None with it), the median None (at most  | cavekit-flash.md R14 |
| mojo | flash-sync-video-spark | **fail** | 6 ok, 4 failed | CHECK FAIL 20-sound-onsets-min: 0 sounds begin (at least 8) / CHECK FAIL 23-av-sync-events-min: 0 of 0 events with a sound and a picture (at least 8) / CHECK FAIL 24-av-sync-early-max: the earliest sound None ms against its picture without the sink's latency (None with it), the median None (at most  | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (161896/640508641) jihad (start) running, process 19788
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (161901/360995898) jihad-mochi (start) running, process 921
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (161906/332173527) jihad-mojo (start) running, process 14483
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

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 9 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 12-rect m
    WAIT ok 13-still m
    CHECK ok 26-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 35-plugin: plugin-container 7387: alive (state S, cpu ticks 296 to 305)
    SOUND sound: 18.0 s, peak 14363: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 3 | onsets at ms: 1795823198568 1795823202566 1795823206931 | tap at 1795823193998 ms: the first sound 4570 ms after it | tap at 1795823197824 ms: the first sound 744 ms after it | tap at 1795823201797 ms: the first sound 769 ms after it | tap at 1795823206127 ms: the first sound 804 ms after it | tap at 1795823210346 ms: no sound begins after it | tap at 1795823214682 ms: no sound begins after it
    CHECK FAIL 28-sound-onsets-min: 3 sounds begin (at least 5)
    CHECK ok 29-sound-dropouts: dropouts 0 in 18.019 s (at most 0)
    CHECK ok 30-sound-clicks: clicks 0 in 18.019 s (at most 0)
    AVSYNC av-sync: first sample at 1795823191708.2 ms by the reads' lowest (1795823191714.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 3 sounds, 162 reads, 152 flips | 3 of 6 events paired: the sound 714.6 ms after its picture at the median, from 684.7 to 730.8 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795823209018.7, 4.3), (1795823209507.6, 7.9), (1795823209646.8, 11.3), (1795823209694.9, 14.5), (1795823209726.1, 20.0)] | without the sink's latency: from 684.7 to 730.8 | taps whose picture was not timed: 0 moving (the picture changed by itself just before), 1 unread | a tap's first changed picture 54.6 ms after it at the median, 103.6 at most | {"tap": 1795823193998.0, "picture_wait": 103.6, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1795823197824.0, "picture_wait"
    CHECK FAIL 31-av-sync-events-min: 3 of 6 events with a sound and a picture (at least 4)
    CHECK ok 32-av-sync-early-max: the earliest sound 684.7 ms against its picture without the sink's latency (684.7 with it), the median 714.6 (at most 45 early)
    CHECK FAIL 33-av-sync-late-max: the latest sound 730.8 ms after its picture, the median 714.6 (at most 125 late)
    CHECK ok 34-av-sync-picture-wait-max: a tap's first changed picture 54.6 ms after it at the median, 103.6 at most (at most 250)

### enyo / flash-sync-video-h264 — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +8 s, 6 content frame
    WAIT ok 15-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    WAIT ok 16-text video = [video t=29.817 dropped=12 fps=35.046728971962615]
    CHECK ok 18-quiet: no line FATAL SIGNAL for 21 s
    CHECK ok 26-plugin: plugin-container 11860: alive (state S, cpu ticks 2615 to 2626)
    SOUND sound: 20.0 s, peak 0: too quiet to read (a peak under 200 of 32768)
    CHECK FAIL 20-sound-onsets-min: 0 sounds begin (at least 8)
    CHECK ok 21-sound-dropouts: dropouts 0 in 20.016 s (at most 0)
    CHECK ok 22-sound-clicks: clicks 0 in 20.016 s (at most 0)
    AVSYNC av-sync: first sample at 1795823307338.3 ms by the reads' lowest (1795823307345.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 0 sounds, 126 reads, 114 flips | none of 0 events paired with a sound | the monitor's samples had gaps (time, ms late against the start): [(1795823327315.8, 6.7), (1795823327366.6, 12.7)]
    CHECK FAIL 23-av-sync-events-min: 0 of 0 events with a sound and a picture (at least 8)
    CHECK FAIL 24-av-sync-early-max: the earliest sound None ms against its picture without the sink's latency (None with it), the median None (at most 45 early)
    CHECK FAIL 25-av-sync-late-max: the latest sound None ms after its picture, the median None (at most 125 late)

### enyo / flash-sync-video-spark — fail

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +8 s, 18 content fra
    WAIT ok 15-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    WAIT ok 16-text video = [video t=30.015 dropped=4 fps=24.615384615384617]
    CHECK ok 18-quiet: no line FATAL SIGNAL for 21 s
    CHECK ok 26-plugin: plugin-container 16386: alive (state S, cpu ticks 784 to 795)
    SOUND sound: 20.0 s, peak 0: too quiet to read (a peak under 200 of 32768)
    CHECK FAIL 20-sound-onsets-min: 0 sounds begin (at least 8)
    CHECK ok 21-sound-dropouts: dropouts 0 in 20.016 s (at most 0)
    CHECK ok 22-sound-clicks: clicks 0 in 20.016 s (at most 0)
    AVSYNC av-sync: first sample at 1795823411175.5 ms by the reads' lowest (1795823411182.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 0 sounds, 125 reads, 111 flips | none of 0 events paired with a sound | the monitor's samples had gaps (time, ms late against the start): [(1795823430525.2, 3.3), (1795823431175.8, 8.0), (1795823431206.4, 15.3)]
    CHECK FAIL 23-av-sync-events-min: 0 of 0 events with a sound and a picture (at least 8)
    CHECK FAIL 24-av-sync-early-max: the earliest sound None ms against its picture without the sink's latency (None with it), the median None (at most 45 early)
    CHECK FAIL 25-av-sync-late-max: the latest sound None ms after its picture, the median None (at most 125 late)

### mochi / flash-sync-app-piano — fail

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +3 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 12-rect m
    WAIT ok 13-still m
    CHECK ok 26-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 35-plugin: plugin-container 21206: alive (state S, cpu ticks 314 to 323)
    SOUND sound: 18.0 s, peak 14363: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 3 | onsets at ms: 1795823497344 1795823501342 1795823505893 | tap at 1795823492226 ms: the first sound 5118 ms after it | tap at 1795823496586 ms: the first sound 758 ms after it | tap at 1795823500584 ms: the first sound 758 ms after it | tap at 1795823505154 ms: the first sound 739 ms after it | tap at 1795823509881 ms: no sound begins after it | tap at 1795823514171 ms: no sound begins after it
    CHECK FAIL 28-sound-onsets-min: 3 sounds begin (at least 5)
    CHECK ok 29-sound-dropouts: dropouts 0 in 18.019 s (at most 0)
    CHECK ok 30-sound-clicks: clicks 0 in 18.019 s (at most 0)
    AVSYNC av-sync: first sample at 1795823489714.5 ms by the reads' lowest (1795823489723.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 3 sounds, 138 reads, 131 flips | 3 of 6 events paired: the sound 694.4 ms after its picture at the median, from 680.9 to 702.4 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795823506206.1, 3.7), (1795823507647.4, 7.1), (1795823507676.8, 13.3), (1795823507707.7, 16.8), (1795823507757.0, 23.8)] | without the sink's latency: from 680.9 to 702.4 | taps whose picture was not timed: 0 moving (the picture changed by itself just before), 1 unread | a tap's first changed picture 53.8 ms after it at the median, 307.6 at most | {"tap": 1795823492226.0, "picture_wait": 307.6, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1795823496586.0, "picture_wait"
    CHECK FAIL 31-av-sync-events-min: 3 of 6 events with a sound and a picture (at least 4)
    CHECK ok 32-av-sync-early-max: the earliest sound 680.9 ms against its picture without the sink's latency (680.9 with it), the median 694.4 (at most 45 early)
    CHECK FAIL 33-av-sync-late-max: the latest sound 702.4 ms after its picture, the median 694.4 (at most 125 late)
    CHECK FAIL 34-av-sync-picture-wait-max: a tap's first changed picture 53.8 ms after it at the median, 307.6 at most (at most 250)

### mochi / flash-sync-video-h264 — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +7 s, 8 content fram
    WAIT ok 15-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    WAIT ok 16-text video = [video t=29.989 dropped=2 fps=42.73504273504273]
    CHECK ok 18-quiet: no line FATAL SIGNAL for 21 s
    CHECK ok 26-plugin: plugin-container 25442: alive (state S, cpu ticks 2636 to 2647)
    SOUND sound: 20.0 s, peak 0: too quiet to read (a peak under 200 of 32768)
    CHECK FAIL 20-sound-onsets-min: 0 sounds begin (at least 8)
    CHECK ok 21-sound-dropouts: dropouts 0 in 20.016 s (at most 0)
    CHECK ok 22-sound-clicks: clicks 0 in 20.016 s (at most 0)
    AVSYNC av-sync: first sample at 1795823604018.1 ms by the reads' lowest (1795823604023.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 0 sounds, 122 reads, 112 flips | none of 0 events paired with a sound | the monitor's samples had gaps (time, ms late against the start): [(1795823624021.0, 10.6)]
    CHECK FAIL 23-av-sync-events-min: 0 of 0 events with a sound and a picture (at least 8)
    CHECK FAIL 24-av-sync-early-max: the earliest sound None ms against its picture without the sink's latency (None with it), the median None (at most 45 early)
    CHECK FAIL 25-av-sync-late-max: the latest sound None ms after its picture, the median None (at most 125 late)

### mochi / flash-sync-video-spark — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +8 s, 11 content fr
    WAIT ok 15-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    WAIT ok 16-text video = [video t=30.015 dropped=2 fps=24.65331278890601]
    CHECK ok 18-quiet: no line FATAL SIGNAL for 21 s
    CHECK ok 26-plugin: plugin-container 29978: alive (state S, cpu ticks 791 to 800)
    SOUND sound: 20.0 s, peak 0: too quiet to read (a peak under 200 of 32768)
    CHECK FAIL 20-sound-onsets-min: 0 sounds begin (at least 8)
    CHECK ok 21-sound-dropouts: dropouts 0 in 20.016 s (at most 0)
    CHECK ok 22-sound-clicks: clicks 0 in 20.016 s (at most 0)
    AVSYNC av-sync: first sample at 1795823714360.8 ms by the reads' lowest (1795823714363.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 0 sounds, 123 reads, 112 flips | none of 0 events paired with a sound | the monitor's samples had gaps (time, ms late against the start): [(1795823734196.4, 5.8), (1795823734226.7, 9.4)]
    CHECK FAIL 23-av-sync-events-min: 0 of 0 events with a sound and a picture (at least 8)
    CHECK FAIL 24-av-sync-early-max: the earliest sound None ms against its picture without the sink's latency (None with it), the median None (at most 45 early)
    CHECK FAIL 25-av-sync-late-max: the latest sound None ms after its picture, the median None (at most 125 late)

### mojo / flash-sync-app-piano — fail

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 12-rect m
    WAIT ok 13-still m
    CHECK ok 26-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 35-plugin: plugin-container 2465: alive (state S, cpu ticks 308 to 318)
    SOUND sound: 18.0 s, peak 14363: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 3 | onsets at ms: 1795823800825 1795823805380 1795823810395 | tap at 1795823795352 ms: the first sound 5473 ms after it | tap at 1795823800086 ms: the first sound 739 ms after it | tap at 1795823804653 ms: the first sound 727 ms after it | tap at 1795823809672 ms: the first sound 723 ms after it | tap at 1795823814197 ms: no sound begins after it | tap at 1795823818768 ms: no sound begins after it
    CHECK FAIL 28-sound-onsets-min: 3 sounds begin (at least 5)
    CHECK ok 29-sound-dropouts: dropouts 0 in 18.019 s (at most 0)
    CHECK ok 30-sound-clicks: clicks 0 in 18.019 s (at most 0)
    AVSYNC av-sync: first sample at 1795823792563.9 ms by the reads' lowest (1795823792574.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 3 sounds, 145 reads, 133 flips | 3 of 6 events paired: the sound 666.7 ms after its picture at the median, from 660.9 to 674.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1795823810335.9, 3.5), (1795823810496.8, 7.1), (1795823810526.1, 13.2), (1795823810555.6, 17.1), (1795823810606.2, 23.6)] | without the sink's latency: from 660.9 to 674.3 | taps whose picture was not timed: 0 moving (the picture changed by itself just before), 2 unread | a tap's first changed picture 55.2 ms after it at the median, 122.3 at most | {"tap": 1795823795352.0, "picture_wait": 122.3, "sound_wait": null, "offset": null, "offset_mixed": null} | {"tap": 1795823800086.0, "picture_wait"
    CHECK FAIL 31-av-sync-events-min: 3 of 6 events with a sound and a picture (at least 4)
    CHECK ok 32-av-sync-early-max: the earliest sound 660.9 ms against its picture without the sink's latency (660.9 with it), the median 666.7 (at most 45 early)
    CHECK FAIL 33-av-sync-late-max: the latest sound 674.3 ms after its picture, the median 666.7 (at most 125 late)
    CHECK ok 34-av-sync-picture-wait-max: a tap's first changed picture 55.2 ms after it at the median, 122.3 at most (at most 250)

### mojo / flash-sync-video-h264 — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +1 s, load done at +7 s, 8 content frame
    WAIT ok 15-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    WAIT ok 16-text video = [video t=30.015 dropped=14 fps=36.94581280788177]
    CHECK ok 18-quiet: no line FATAL SIGNAL for 21 s
    CHECK ok 26-plugin: plugin-container 6808: alive (state S, cpu ticks 2562 to 2573)
    SOUND sound: 20.0 s, peak 0: too quiet to read (a peak under 200 of 32768)
    CHECK FAIL 20-sound-onsets-min: 0 sounds begin (at least 8)
    CHECK ok 21-sound-dropouts: dropouts 0 in 20.016 s (at most 0)
    CHECK ok 22-sound-clicks: clicks 0 in 20.016 s (at most 0)
    AVSYNC av-sync: first sample at 1795823907890.2 ms by the reads' lowest (1795823907898.3 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 0 sounds, 123 reads, 116 flips | none of 0 events paired with a sound | the monitor's samples had gaps (time, ms late against the start): [(1795823927541.5, 3.0), (1795823927892.7, 10.2), (1795823927922.4, 16.7)]
    CHECK FAIL 23-av-sync-events-min: 0 of 0 events with a sound and a picture (at least 8)
    CHECK FAIL 24-av-sync-early-max: the earliest sound None ms against its picture without the sink's latency (None with it), the median None (at most 45 early)
    CHECK FAIL 25-av-sync-late-max: the latest sound None ms after its picture, the median None (at most 125 late)

### mojo / flash-sync-video-spark — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +7 s, 5 content fram
    WAIT ok 15-text vmeta = [vmeta codec=2 w=426 h=240 d=30.025]
    WAIT ok 16-text video = [video t=30.015 dropped=3 fps=24.390243902439025]
    CHECK ok 18-quiet: no line FATAL SIGNAL for 21 s
    CHECK ok 26-plugin: plugin-container 11258: alive (state S, cpu ticks 791 to 801)
    SOUND sound: 20.0 s, peak 0: too quiet to read (a peak under 200 of 32768)
    CHECK FAIL 20-sound-onsets-min: 0 sounds begin (at least 8)
    CHECK ok 21-sound-dropouts: dropouts 0 in 20.016 s (at most 0)
    CHECK ok 22-sound-clicks: clicks 0 in 20.016 s (at most 0)
    AVSYNC av-sync: first sample at 1795824020335.5 ms by the reads' lowest (1795824020345.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 0 sounds, 124 reads, 115 flips | none of 0 events paired with a sound | the monitor's samples had gaps (time, ms late against the start): [(1795824039847.3, 3.2), (1795824040337.7, 9.8), (1795824040366.5, 15.4)]
    CHECK FAIL 23-av-sync-events-min: 0 of 0 events with a sound and a picture (at least 8)
    CHECK FAIL 24-av-sync-early-max: the earliest sound None ms against its picture without the sink's latency (None with it), the median None (at most 45 early)
    CHECK FAIL 25-av-sync-late-max: the latest sound None ms after its picture, the median None (at most 125 late)

