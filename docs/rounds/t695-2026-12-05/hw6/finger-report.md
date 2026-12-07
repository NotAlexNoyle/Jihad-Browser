# Finger suite report — 2026-12-06T07:19:59

First run 2026-12-06T07:04:00; runs marked (rerun) were run again by `--merge`, and the device-check below is the last run's.

Shells: enyo. Scripts: 1. 1056 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | gb-behind (rerun) | **pass** | 9 ok, 0 failed | WAIT ok 22-text info = [size=640x360 t=17.760 dur=30.02 rs=4 frames=525/70 first=1266ms painted=118 decoded=576 stall=954 ok EV waiting@0.00+220 resize@0.00+712 loadedmetadata@0.00+712 canplay@0.00+1112 playing@0.00+1114 pause@14.97+17566 seeking@14.97+17610 canplay@14.97+18028 seeked@14.97+18030 pl | cavekit-youtube-acceleration.md R1 |
| enyo | fb-error (rerun) | **fail** | 4 ok, 2 failed | CHECK FAIL 11-wait-text: info never read  t=6. within the bound / CHECK FAIL 12-wait-text: st never read playing within the bound; frames: kept/enyo-fb-error-11-wait-text_.jpg, kept/enyo-fb-error-12-wait-text_.jpg | cavekit-youtube-acceleration.md R1 |
| enyo | gb-pause (rerun) | **pass** | 10 ok, 0 failed | WAIT ok 21-text cap = [cap t=14.967 640x360 sum=87310618 grid=780b0439ad0453ff02ffff020000fda600fdcc4ccd50f9a5fe000059a60253ff02ffff022901fbc606c6ac60c901fffffe000059a60239ea2db1ab5b1f00fd9f07fbac53fe01ffffd62b033ac53550f630ffff020000fda40afaac53fe01ffffdf2f0159a60253ff02ffff020000fda500fdac53fd01ff | cavekit-youtube-acceleration.md R1 |
| enyo | two-videos (rerun) | **pass** | 5 ok, 0 failed | WAIT ok 13-text st = [A:playing B:playing] | cavekit-youtube-acceleration.md R1 |
| enyo | hw-play-360-main (rerun) | **pass** | 5 ok, 0 failed | WAIT ok 14-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=899/40 first=1952ms painted=687 decoded=900 stall=128 ok EV waiting@0.00+666 resize@0.00+1124 loadedmetadata@0.00+1124 canplay@0.00+1754 playing@0.00+1758 pause@30.02+32292 ended@30.02+32292] | cavekit-youtube-acceleration.md R1 |
| enyo | hw-sync-lead (rerun) | **pass** | 7 ok, 0 failed | CHECK ok 20-av-sync-late-max: the latest sound 24.6 ms after its picture, the median 9.5 (at most 100 late) | cavekit-youtube-acceleration.md R1 |
| enyo | sw-sync-lead (rerun) | **pass** | 6 ok, 0 failed | CHECK ok 19-av-sync-late-max: the latest sound 31.5 ms after its picture, the median 1.0 (at most 100 late) | cavekit-youtube-acceleration.md R1 |
| enyo | hw-sync (rerun) | **fail** | 6 ok, 1 failed | CHECK FAIL 18-av-sync-early-max: the earliest sound -156.6 ms against its picture without the sink's latency (-156.6 with it), the median -103.0 (at most 100 early) | cavekit-youtube-acceleration.md R1 |
| enyo | sw-sync (rerun) | **fail** | 5 ok, 1 failed | CHECK FAIL 17-av-sync-early-max: the earliest sound -176.8 ms against its picture without the sink's latency (-176.8 with it), the median -101.9 (at most 100 early) | cavekit-youtube-acceleration.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (589466/855123446) jihad (start) running, process 2415
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (589471/792363148) jihad-mochi (start) running, process 6804
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (589476/917561665) jihad-mojo (start) running, process 7894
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
DEVICE ok test-pads-enyo: none
DEVICE ok dialog-pipes-enyo: none
DEVICE ok test-pads-mochi: none
DEVICE ok dialog-pipes-mochi: none
DEVICE ok test-pads-mojo: none
DEVICE ok dialog-pipes-mojo: none
DEVICE ok tmp-dumps: none
DEVICE ok volume-subscribers: none without its daemon
DEVICE ok media-scratch: none
DEVICE ok overall: 3% of /tmp used
grep: invalid option -- 'x'
BusyBox v1.17.3 () multi-call binary.

Usage: grep [-HhnlLoqvsriwFE] [-m N] [-A/B/C N] PATTERN/-e PATTERN.../-f FILE [FILE]...

Search for PATTERN in FILEs (or stdin)

Options:
	-H	Add 'filename:' prefix
	-h	Do not add 'filename:' prefix
	-n	Add 'line_no:' prefix
	-l	Show only names of files that match
	-L	Show only names of files that don't match
	-c	Show only count of matching lines
	-o	Show only the matching part of line
	-q	Quiet. Return 0 if PATTERN is found, 1 otherwise
	-v	Select non-matching lines
	-s	Suppress open and read errors
	-r	Recurse
	-i	Ignore case
	-w	Match whole words only
	-F	PATTERN is a literal (not regexp)
	-E	PATTERN is an extended regexp
	-m N	Match up to N times per file
	-A N	Print N lines of trailing context
	-B N	Print N lines of leading context
	-C N	Same as '-A N -B N'
	-e PTRN	Pattern to match
	-f FILE	Read pattern from file
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### enyo / gb-behind — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +3 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the expre
    WAIT ok 9-text st = [playing]
    WAIT ok 10-log: [jihad-omx] open: executing, 434 ms in all
    WAIT ok 11-text info = [size=640x360 t=3.508 dur=30.02 rs=4 frames=106/43 first=1266ms painted=50 decoded=109 stall=122 ok EV waiting@0.00+220 resize@0.00+712 loadedmetadata@0.00+712 canplay@0.00+1112 playing@0.00+1114]
    WAIT ok 13-log: [jihad-omx] give back: the video plays in a page that is not shown
    WAIT ok 14-log: [jihad-omx] shutdown: closed and the hardware given back, 16 ms; 292 samples in, 283 pictures out
    WAIT ok 16-text st = [playing]
    WAIT ok 18-text cap = [cap t=14.428 640x360 sum=87472074 grid=790b043aad0453ff02ffff020000fda600fda95cf501fffffe000059a60153ff02ffff020000fda600fda460f202fefefe000059a60153ff02ffff020000fda600fda758fa01fffffe00005ba10653ff02ffff020000fda600fda956fa01fffffe0000619e0a5bf70affff020000fda500fdac53fd01fffff8004766991060f20fffff020000fd823ce07f80dd01fefffe000897681f93d30fffff020000fd8732e46874e51da5fdfe0000619d0a5cf50ae2ff020]
    WAIT ok 20-text cap = [cap t=14.967 640x360 sum=87310618 grid=780b0439ad0453ff02ffff020000fda600fdcc4ccd50f9a5fe000059a60253ff02ffff022901fbc606c6ac60c901fffffe000059a60239ea2db1ab5b1f00fd9f07fbac53fe01ffffd62b033ac53550f630ffff020000fda40afaac53fe01ffffdf2f0159a60253ff02ffff020000fda500fdac53fd01fffffe0000609f085af809ffff020000fd823ce0807fdd01fffffe0000609f085af809ffff020000fd8831e58a75e501fffffe000059a60153ff02ffff020]
    WAIT ok 22-text info = [size=640x360 t=17.760 dur=30.02 rs=4 frames=525/70 first=1266ms painted=118 decoded=576 stall=954 ok EV waiting@0.00+220 resize@0.00+712 loadedmetadata@0.00+712 canplay@0.00+1112 playing@0.00+1114 pause@14.97+17566 seeking@14.97+17610 canplay@14.97+18028 seeked@14.97+18030 playing@14.97+19352]

### enyo / fb-error — fail

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +2 s, load done at +8 s, 29 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 9-text st = [playing]
    WAIT ok 10-log: [jihad-omx] fallback: the hardware decoder was given up in mid-stream (the component reported error 0x80001009); the reader was told 29 ms after that, 72 ms after the hardware's last picture (or its open or flush); software goes on from the last picture returned
    CHECK FAIL 11-wait-text: info never read  t=6. within the bound
    CHECK FAIL 12-wait-text: st never read playing within the bound
    WAIT ok 13-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=898/114 first=1948ms painted=606 decoded=824 stall=68 ok EV waiting@0.00+446 resize@0.00+1292 loadedmetadata@0.00+1292 canplay@0.00+1872 playing@0.00+1890 pause@30.02+32294 ended@30.02+32294]
    CHECK ok 14-quiet: no line FATAL SIGNAL for 2 s

### enyo / gb-pause — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +2 s, load done at +8 s, 13 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 9-text st = [playing]
    WAIT ok 10-log: [jihad-omx] open: executing, 635 ms in all
    WAIT ok 11-text info = [size=640x360 t=3.703 dur=30.02 rs=4 frames=111/37 first=1916ms painted=48 decoded=115 stall=140 ok EV waiting@0.00+270 resize@0.00+1042 loadedmetadata@0.00+1042 canplay@0.00+1686 playing@0.00+1688]
    WAIT ok 13-text tm = [tm pause=4 ok]
    WAIT ok 14-log: [jihad-omx] give back: the video is paused
    WAIT ok 15-log: [jihad-omx] shutdown: closed and the hardware given back, 25 ms; 138 samples in, 132 pictures out
    WAIT ok 17-text tm = [tm play=828 ok]
    WAIT ok 18-text info = [size=640x360 t=8.216 dur=30.02 rs=4 frames=246/37 first=1916ms painted=154 decoded=262 stall=894 ok EV waiting@0.00+270 resize@0.00+1042 loadedmetadata@0.00+1042 canplay@0.00+1686 playing@0.00+1688 pause@4.22+6202 playing@4.26+10544]
    WAIT ok 19-text st = [playing]
    WAIT ok 21-text cap = [cap t=14.967 640x360 sum=87310618 grid=780b0439ad0453ff02ffff020000fda600fdcc4ccd50f9a5fe000059a60253ff02ffff022901fbc606c6ac60c901fffffe000059a60239ea2db1ab5b1f00fd9f07fbac53fe01ffffd62b033ac53550f630ffff020000fda40afaac53fe01ffffdf2f0159a60253ff02ffff020000fda500fdac53fd01fffffe0000609f085af809ffff020000fd823ce0807fdd01fffffe0000609f085af809ffff020000fd8831e58a75e501fffffe000059a60153ff02ffff020]

### enyo / two-videos — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo2.html: connected at +2 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 9-text st = [A:playing B:playing]
    WAIT ok 10-log: [jihad-omx] open: executing, 546 ms in all
    WAIT ok 11-log: [jihad-omx] not taken: the hardware decoder is held, software plays this video
    WAIT ok 12-text info = [A size=640x360 t=2.88 frames=121/102 B size=640x360 t=1.22 frames=37/0 both moving]
    WAIT ok 13-text st = [A:playing B:playing]

### enyo / hw-play-360-main — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +2 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 10-text st = [playing]
    WAIT ok 11-log: [jihad-omx] open: executing, 511 ms in all
    WAIT ok 12-text st = [ended]
    WAIT ok 13-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=899/40 first=1952ms painted=687 decoded=900 stall=128 ok EV waiting@0.00+666 resize@0.00+1124 loadedmetadata@0.00+1124 canplay@0.00+1754 playing@0.00+1758 pause@30.02+32292 ended@30.02+32292]
    WAIT ok 14-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=899/40 first=1952ms painted=687 decoded=900 stall=128 ok EV waiting@0.00+666 resize@0.00+1124 loadedmetadata@0.00+1124 canplay@0.00+1754 playing@0.00+1758 pause@30.02+32292 ended@30.02+32292]

### enyo / hw-sync-lead — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clipsync-h264-main.mp4&play=0&sound=1: connected at +3 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main th
    WAIT ok 11-text info = [size=426x240 t=0.000 dur=30.02 rs=4 frames=0/0 first=1094ms painted=1 decoded=4 stall=0 ok EV resize@0.00+506 loadedmetadata@0.00+506 canplay@0.00+968]
    WAIT ok 12-log: [jihad-omx] open: executing, 440 ms in all
    WAIT ok 15-text st = [ended]
    SOUND sound: 36.0 s, peak 19266: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796559288938 1796559290646 1796559292021 1796559294854 1796559296229 1796559298520 1796559300146 1796559302854 1796559304354 1796559306729 1796559308438 1796559311021 1796559312521 1796559314938
    CHECK ok 17-sound-onsets-min: 14 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796559286248.3 ms by the reads' lowest (1796559286551.1 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 671 reads, 637 flips | 13 of 13 events paired: the sound 9.5 ms after its picture at the median, from -55.6 to 24.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796559286574.3, 58.2), (1796559289063.1, 65.7), (1796559292113.4, 69.9), (1796559315408.3, 23.6), (1796559322023.2, 3.9), (1796559322303.0, 40.6)] | without the sink's latency: from -55.6 to 24.6 | {"picture": 1796559288684.8, "sound": 1796559288695.7, "offset": 11.0, "offset_mixed": 11.0} | {"picture": 1796559290414.6, "sound": 1796559290409.9, "offset": -4.6, "offset_mixed": -4.6} | {"picture": 1796559294631.6, "sound": 1796559294618.8, "offset": -12.7, "offset_mixed": -12.7} | {"picture": 
    CHECK ok 18-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 19-av-sync-early-max: the earliest sound -55.6 ms against its picture without the sink's latency (-55.6 with it), the median 9.5 (at most 100 early)
    CHECK ok 20-av-sync-late-max: the latest sound 24.6 ms after its picture, the median 9.5 (at most 100 late)

### enyo / sw-sync-lead — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clipsync-h264-main.mp4&play=0&sound=1: connected at +2 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main th
    WAIT ok 11-text info = [size=426x240 t=0.000 dur=30.02 rs=4 frames=0/0 first=766ms painted=1 decoded=11 stall=0 ok EV resize@0.00+636 loadedmetadata@0.00+636 canplay@0.00+708]
    WAIT ok 14-text st = [ended]
    SOUND sound: 36.0 s, peak 19266: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796559409234 1796559410942 1796559412317 1796559415151 1796559416526 1796559418817 1796559420442 1796559423151 1796559424651 1796559427026 1796559428734 1796559431317 1796559432817 1796559435234
    CHECK ok 16-sound-onsets-min: 14 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796559406548.0 ms by the reads' lowest (1796559406852.2 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 658 reads, 632 flips | 14 of 14 events paired: the sound 1.0 ms after its picture at the median, from -56.8 to 31.5 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796559406875.4, 59.5), (1796559409362.8, 65.9), (1796559411922.1, 69.3), (1796559431073.9, 72.4), (1796559435646.8, 6.7)] | without the sink's latency: from -56.8 to 31.5 | {"picture": 1796559409004.8, "sound": 1796559408991.3, "offset": -13.5, "offset_mixed": -13.5} | {"picture": 1796559410694.3, "sound": 1796559410706.0, "offset": 11.7, "offset_mixed": 11.7} | {"picture": 1796559412063.7, "sound": 1796559412082.3, "offset": 18.6, "offset_mixed": 18.6} | {"picture": 1796559414925.4, "sound":
    CHECK ok 17-av-sync-events-min: 14 of 14 events with a sound and a picture (at least 8)
    CHECK ok 18-av-sync-early-max: the earliest sound -56.8 ms against its picture without the sink's latency (-56.8 with it), the median 1.0 (at most 100 early)
    CHECK ok 19-av-sync-late-max: the latest sound 31.5 ms after its picture, the median 1.0 (at most 100 late)

### enyo / hw-sync — fail

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clipsync-h264-main.mp4&play=0&sound=1: connected at +2 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thr
    WAIT ok 10-text info = [size=426x240 t=0.000 dur=30.02 rs=4 frames=0/0 first=1204ms painted=1 decoded=4 stall=0 ok EV resize@0.00+492 loadedmetadata@0.00+492 canplay@0.00+1004]
    WAIT ok 11-log: [jihad-omx] open: executing, 437 ms in all
    WAIT ok 14-text st = [ended]
    SOUND sound: 36.0 s, peak 19266: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796559521556 1796559523263 1796559524639 1796559527472 1796559528847 1796559531138 1796559532764 1796559535472 1796559536972 1796559539347 1796559541056 1796559543639 1796559545139 1796559547556
    CHECK ok 16-sound-onsets-min: 14 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796559518992.2 ms by the reads' lowest (1796559519304.9 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 670 reads, 644 flips | 14 of 14 events paired: the sound -103.0 ms after its picture at the median, from -156.6 to -75.0 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796559519328.2, 67.6), (1796559521814.7, 76.4), (1796559527528.5, 79.6), (1796559547964.6, 4.2), (1796559550594.7, 9.4), (1796559554776.3, 16.2), (1796559554967.9, 19.2)] | without the sink's latency: from -156.6 to -75.0 | {"picture": 1796559521434.5, "sound": 1796559521310.5, "offset": -124.0, "offset_mixed": -124.0} | {"picture": 1796559523146.2, "sound": 1796559523028.4, "offset": -117.9, "offset_mixed": -117.9} | {"picture": 1796559524536.8, "sound": 1796559524403.6, "offset": -133.
    CHECK ok 17-av-sync-events-min: 14 of 14 events with a sound and a picture (at least 8)
    CHECK FAIL 18-av-sync-early-max: the earliest sound -156.6 ms against its picture without the sink's latency (-156.6 with it), the median -103.0 (at most 100 early)
    CHECK ok 19-av-sync-late-max: the latest sound -75.0 ms after its picture, the median -103.0 (at most 100 late)

### enyo / sw-sync — fail

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clipsync-h264-main.mp4&play=0&sound=1: connected at +2 s, load done at +7 s, 12 content frames at +7 s; the GPU path, frames off the main th
    WAIT ok 10-text info = [size=426x240 t=0.000 dur=30.02 rs=4 frames=0/0 first=854ms painted=1 decoded=11 stall=0 ok EV resize@0.00+690 loadedmetadata@0.00+690 canplay@0.00+744]
    WAIT ok 13-text st = [ended]
    SOUND sound: 36.0 s, peak 19266: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796559638174 1796559639882 1796559641257 1796559644091 1796559645466 1796559647757 1796559649382 1796559652091 1796559653591 1796559655966 1796559657674 1796559660257 1796559661757 1796559664174
    CHECK ok 15-sound-onsets-min: 14 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796559635541.9 ms by the reads' lowest (1796559635842.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 670 reads, 644 flips | 14 of 14 events paired: the sound -101.9 ms after its picture at the median, from -176.8 to -83.9 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796559635865.3, 59.4), (1796559637866.2, 64.4), (1796559640255.8, 67.5), (1796559643414.3, 70.6), (1796559664615.7, 3.5)] | without the sink's latency: from -176.8 to -83.9 | {"picture": 1796559638023.9, "sound": 1796559637938.6, "offset": -85.3, "offset_mixed": -85.3} | {"picture": 1796559639797.4, "sound": 1796559639647.7, "offset": -149.6, "offset_mixed": -149.6} | {"picture": 1796559641109.5, "sound": 1796559641024.7, "offset": -84.8, "offset_mixed": -84.8} | {"picture": 179655964401
    CHECK ok 16-av-sync-events-min: 14 of 14 events with a sound and a picture (at least 8)
    CHECK FAIL 17-av-sync-early-max: the earliest sound -176.8 ms against its picture without the sink's latency (-176.8 with it), the median -101.9 (at most 100 early)
    CHECK ok 18-av-sync-late-max: the latest sound -83.9 ms after its picture, the median -101.9 (at most 100 late)

