# Finger suite report — 2026-12-06T08:47:29

First run 2026-12-06T07:58:17; runs marked (rerun) were run again by `--merge`, and the device-check below is the last run's.

Shells: enyo, mochi, mojo. Scripts: 1. 3015 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | hw-page | **fail** | 13 ok, 1 failed | CHECK FAIL 33-wait-text: info never read fson within the bound; frames: kept/enyo-hw-page-rest_.jpg, kept/enyo-hw-page-scrolled_.jpg, kept/enyo-hw-page-zoomed_.jpg, kept/enyo-hw-page-landscape_.jpg, kept/enyo-hw-page-33-wait-text_.jpg, kept/enyo-hw-page-full_.jpg | cavekit-youtube-acceleration.md R1 |
| enyo | sw-page (rerun) | **fail** | 12 ok, 1 failed | CHECK FAIL 32-wait-text: info never read fson within the bound; frames: kept/enyo-sw-page-rest_.jpg, kept/enyo-sw-page-scrolled_.jpg, kept/enyo-sw-page-zoomed_.jpg, kept/enyo-sw-page-landscape_.jpg, kept/enyo-sw-page-32-wait-text_.jpg, kept/enyo-sw-page-full_.jpg | cavekit-youtube-acceleration.md R1 |
| enyo | fb-open-fail (rerun) | **pass** | 5 ok, 0 failed | CHECK ok 15-quiet: no line FATAL SIGNAL for 2 s | cavekit-youtube-acceleration.md R1 |
| enyo | fb-open-hang (rerun) | **pass** | 5 ok, 0 failed | CHECK ok 15-quiet: no line FATAL SIGNAL for 2 s | cavekit-youtube-acceleration.md R1 |
| enyo | fb-error (rerun) | **pass** | 5 ok, 0 failed | CHECK ok 15-quiet: no line FATAL SIGNAL for 2 s | cavekit-youtube-acceleration.md R1 |
| enyo | fb-no-picture (rerun) | **pass** | 5 ok, 0 failed | CHECK ok 15-quiet: no line FATAL SIGNAL for 2 s | cavekit-youtube-acceleration.md R1 |
| enyo | hw-sync (rerun) | **pass** | 7 ok, 0 failed | CHECK ok 19-av-sync-late-max: the latest sound 50.3 ms after its picture, the median 22.6 (at most 100 late) | cavekit-youtube-acceleration.md R1 |
| mochi | hw-360-main (rerun) | **pass** | 8 ok, 0 failed | CHECK ok 25-quiet: no line jihad-omx. not taken for 2 s | cavekit-youtube-acceleration.md R1 |
| mochi | sw-360-main (rerun) | **pass** | 7 ok, 0 failed | WAIT ok 23-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=295/147 first=1026ms painted=99 decoded=354 stall=120 ok EV seeked@3.30+6740 seeking@14.97+8098 canplay@14.97+8538 seeked@14.97+8540 seeking@25.00+9714 canplay@25.00+10474 seeked@25.00+10474 playing@25.00+11780 pause@30.02+17034 end | cavekit-youtube-acceleration.md R1 |
| mochi | hw-mse-switch (rerun) | **pass** | 9 ok, 0 failed | WAIT ok 23-log: [jihad-omx] create: 854x480 (shown 854x480), BT.601, limited range; swap-chroma 0, flush mode 1, split-headers 1 | cavekit-youtube-acceleration.md R1 |
| mochi | hw-steps (rerun) | **pass** | 9 ok, 0 failed | WAIT ok 24-text cap = [cap t=30.023 640x360 sum=87172181 grid=790b0439ac0553ff02ffff020000fda600fdac53fe01fffffe000059a60253ff02ffff020000fda600fdac53fe01fffffe000059a60153ff02ffff020100fda806f7a45ff501fffffe000059a60153ff02ffff020000fda600fdaf52f806fcf9fe000059a60153ff02ffff020000fda10bf3828aac03fa | cavekit-youtube-acceleration.md R1 |
| mochi | hw-sync (rerun) | **pass** | 7 ok, 0 failed | CHECK ok 19-av-sync-late-max: the latest sound 60.3 ms after its picture, the median 30.2 (at most 100 late) | cavekit-youtube-acceleration.md R1 |
| mochi | gb-pause (rerun) | **fail** | 8 ok, 2 failed | CHECK FAIL 18-wait-text: info never read  t=8. within the bound / CHECK FAIL 19-wait-text: st never read playing within the bound; frames: kept/mochi-gb-pause-18-wait-text_.jpg, kept/mochi-gb-pause-19-wait-text_.jpg | cavekit-youtube-acceleration.md R1 |
| mochi | gb-behind (rerun) | **pass** | 9 ok, 0 failed | WAIT ok 22-text info = [size=640x360 t=17.284 dur=30.02 rs=4 frames=521/97 first=1966ms painted=112 decoded=564 stall=302 ok EV waiting@0.00+252 resize@0.00+900 loadedmetadata@0.00+904 canplay@0.00+1442 playing@0.00+1442 pause@14.97+17238 seeking@14.97+17308 canplay@14.97+17740 seeked@14.97+17740 pl | cavekit-youtube-acceleration.md R1 |
| mochi | two-videos (rerun) | **pass** | 5 ok, 0 failed | WAIT ok 13-text st = [A:playing B:playing] | cavekit-youtube-acceleration.md R1 |
| mochi | fb-open-fail (rerun) | **pass** | 5 ok, 0 failed | CHECK ok 15-quiet: no line FATAL SIGNAL for 2 s | cavekit-youtube-acceleration.md R1 |
| mochi | hw-page (rerun) | **fail** | 13 ok, 1 failed | CHECK FAIL 33-wait-text: info never read fson within the bound; frames: kept/mochi-hw-page-rest_.jpg, kept/mochi-hw-page-scrolled_.jpg, kept/mochi-hw-page-zoomed_.jpg, kept/mochi-hw-page-landscape_.jpg, kept/mochi-hw-page-33-wait-text_.jpg, kept/mochi-hw-page-full_.jpg | cavekit-youtube-acceleration.md R1 |
| mochi | sw-page (rerun) | **fail** | 12 ok, 1 failed | CHECK FAIL 32-wait-text: info never read fson within the bound; frames: kept/mochi-sw-page-rest_.jpg, kept/mochi-sw-page-scrolled_.jpg, kept/mochi-sw-page-zoomed_.jpg, kept/mochi-sw-page-landscape_.jpg, kept/mochi-sw-page-32-wait-text_.jpg, kept/mochi-sw-page-full_.jpg | cavekit-youtube-acceleration.md R1 |
| mojo | hw-360-main (rerun) | **pass** | 8 ok, 0 failed | CHECK ok 25-quiet: no line jihad-omx. not taken for 2 s | cavekit-youtube-acceleration.md R1 |
| mojo | sw-360-main (rerun) | **pass** | 7 ok, 0 failed | WAIT ok 23-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=296/125 first=1022ms painted=125 decoded=350 stall=56 ok EV seeked@3.30+6612 seeking@14.97+7864 canplay@14.97+8300 seeked@14.97+8300 seeking@25.00+8816 canplay@25.00+9256 seeked@25.00+9256 playing@25.00+9928 pause@30.02+15134 ended@ | cavekit-youtube-acceleration.md R1 |
| mojo | hw-mse-switch (rerun) | **pass** | 9 ok, 0 failed | WAIT ok 23-log: [jihad-omx] create: 854x480 (shown 854x480), BT.601, limited range; swap-chroma 0, flush mode 1, split-headers 1 | cavekit-youtube-acceleration.md R1 |
| mojo | hw-steps (rerun) | **pass** | 9 ok, 0 failed | WAIT ok 24-text cap = [cap t=30.023 640x360 sum=87172181 grid=790b0439ac0553ff02ffff020000fda600fdac53fe01fffffe000059a60253ff02ffff020000fda600fdac53fe01fffffe000059a60153ff02ffff020100fda806f7a45ff501fffffe000059a60153ff02ffff020000fda600fdaf52f806fcf9fe000059a60153ff02ffff020000fda10bf3828aac03fa | cavekit-youtube-acceleration.md R1 |
| mojo | hw-sync (rerun) | **pass** | 7 ok, 0 failed | CHECK ok 19-av-sync-late-max: the latest sound 57.6 ms after its picture, the median 5.5 (at most 100 late) | cavekit-youtube-acceleration.md R1 |
| mojo | gb-pause (rerun) | **pass** | 10 ok, 0 failed | WAIT ok 21-text cap = [cap t=14.967 640x360 sum=87310618 grid=780b0439ad0453ff02ffff020000fda600fdcc4ccd50f9a5fe000059a60253ff02ffff022901fbc606c6ac60c901fffffe000059a60239ea2db1ab5b1f00fd9f07fbac53fe01ffffd62b033ac53550f630ffff020000fda40afaac53fe01ffffdf2f0159a60253ff02ffff020000fda500fdac53fd01ff | cavekit-youtube-acceleration.md R1 |
| mojo | gb-behind (rerun) | **pass** | 9 ok, 0 failed | WAIT ok 22-text info = [size=640x360 t=17.447 dur=30.02 rs=4 frames=516/73 first=1806ms painted=112 decoded=557 stall=524 ok EV waiting@0.00+344 resize@0.00+772 loadedmetadata@0.00+772 canplay@0.00+1570 playing@0.00+1570 pause@14.97+17314 seeking@14.97+17356 canplay@14.97+17922 seeked@14.97+17922 pl | cavekit-youtube-acceleration.md R1 |
| mojo | two-videos (rerun) | **pass** | 5 ok, 0 failed | WAIT ok 13-text st = [A:playing B:playing] | cavekit-youtube-acceleration.md R1 |
| mojo | fb-open-fail (rerun) | **pass** | 5 ok, 0 failed | CHECK ok 15-quiet: no line FATAL SIGNAL for 2 s | cavekit-youtube-acceleration.md R1 |
| mojo | hw-page (rerun) | **fail** | 13 ok, 1 failed | CHECK FAIL 33-wait-text: info never read fson within the bound; frames: kept/mojo-hw-page-rest_.jpg, kept/mojo-hw-page-scrolled_.jpg, kept/mojo-hw-page-zoomed_.jpg, kept/mojo-hw-page-landscape_.jpg, kept/mojo-hw-page-33-wait-text_.jpg, kept/mojo-hw-page-full_.jpg | cavekit-youtube-acceleration.md R1 |
| mojo | sw-page (rerun) | **fail** | 12 ok, 1 failed | CHECK FAIL 32-wait-text: info never read fson within the bound; frames: kept/mojo-sw-page-rest_.jpg, kept/mojo-sw-page-scrolled_.jpg, kept/mojo-sw-page-zoomed_.jpg, kept/mojo-sw-page-landscape_.jpg, kept/mojo-sw-page-32-wait-text_.jpg, kept/mojo-sw-page-full_.jpg | cavekit-youtube-acceleration.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (594726/145550575) jihad (start) running, process 23204
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (594731/159240648) jihad-mochi (start) running, process 27408
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (594736/676396499) jihad-mojo (start) running, process 30171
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

### enyo / hw-page — fail

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4&page=1: connected at +2 s, load done at +9 s, 18 content frames at +9 s; the GPU path, frames off the main thread (t
    WAIT ok 13-text st = [playing]
    WAIT ok 14-log: [jihad-omx] open: executing, 418 ms in all
    WAIT ok 16-text cap = [cap t=3.300 640x360 sum=88450012 grid=780b0437ac0453ff02fbf60a4d00f4c20bb5c860a616fee9fe000059a50a36d454c0ae530600fda308f5aa56fa2ffebbb253093ac43c53fd09ffff020001fd9e0ff8ac53fe01fffff9080059a60153ff02ffff020000fda600fdac53fe01fffffe0000629d0a5cf60bffff020000fda500fdac53fd01fffffe0000a95751a3b051ffff020000fd813ce0817ddf01fffffe0000a95751a3b051ffff020000fd8832e58a74e601fffffe0000629d0a5cf60bffff0200]
    WAIT ok 17-settled: the card's scroll 0 0
    WAIT ok 20-settled: the card's scroll 0 304
    WAIT ok 23-settled: the card's scroll 166 484
    WAIT ok 26-line: [jihad-bs] emitGeometry contentSize=1024x2024 win=1024x686 mZoom=1.1984
    WAIT ok 27-settled: the card's scroll 141 484
    WAIT ok 30-line: [jihad-bs] emitGeometry contentSize=768x2024 win=768x686 mZoom=1.1984
    WAIT ok 31-settled: the card's scroll 127 484
    CHECK FAIL 33-wait-text: info never read fson within the bound
    WAIT ok 34-settled: the card's scroll 0 84
    WAIT ok 37-text st = [playing]
    CHECK ok 38-quiet: no line FATAL SIGNAL for 3 s

### enyo / sw-page — fail

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4&page=1: connected at +3 s, load done at +9 s, 12 content frames at +9 s; the GPU path, frames off the main thread (t
    WAIT ok 13-text st = [playing]
    WAIT ok 15-text cap = [cap t=3.300 640x360 sum=88450012 grid=780b0437ac0453ff02fbf60a4d00f4c20bb5c860a616fee9fe000059a50a36d454c0ae530600fda308f5aa56fa2ffebbb253093ac43c53fd09ffff020001fd9e0ff8ac53fe01fffff9080059a60153ff02ffff020000fda600fdac53fe01fffffe0000629d0a5cf60bffff020000fda500fdac53fd01fffffe0000a95751a3b051ffff020000fd813ce0817ddf01fffffe0000a95751a3b051ffff020000fd8832e58a74e601fffffe0000629d0a5cf60bffff0200]
    WAIT ok 16-settled: the card's scroll 0 0
    WAIT ok 19-settled: the card's scroll 0 300
    WAIT ok 22-settled: the card's scroll 166 480
    WAIT ok 25-line: [jihad-bs] emitGeometry contentSize=1024x2025 win=1024x686 mZoom=1.1989
    WAIT ok 26-settled: the card's scroll 139 480
    WAIT ok 29-line: [jihad-bs] emitGeometry contentSize=768x2025 win=768x686 mZoom=1.1989
    WAIT ok 30-settled: the card's scroll 128 480
    CHECK FAIL 32-wait-text: info never read fson within the bound
    WAIT ok 33-settled: the card's scroll 0 84
    WAIT ok 36-text st = [playing]
    CHECK ok 37-quiet: no line FATAL SIGNAL for 3 s

### enyo / fb-open-fail — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +2 s, load done at +8 s, 19 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 11-text st = [playing]
    WAIT ok 12-log: [jihad-omx] fallback: the hardware decoder could not be opened (the open failed): software plays this video, 11 ms after the hardware was asked for
    WAIT ok 13-text st = [ended]
    WAIT ok 14-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=898/100 first=984ms painted=607 decoded=821 stall=106 ok EV waiting@0.00+162 resize@0.00+1032 loadedmetadata@0.00+1032 canplay@0.00+1088 playing@0.00+1088 pause@30.02+31342 ended@30.02+31342]
    CHECK ok 15-quiet: no line FATAL SIGNAL for 2 s

### enyo / fb-open-hang — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +2 s, load done at +9 s, 18 content frames at +9 s; the GPU path, frames off the main thread (the expr
    WAIT ok 11-text st = [playing]
    WAIT ok 12-log: [jihad-omx] fallback: the hardware decoder could not be opened (the open was not answered in time): software plays this video, 1500 ms after the hardware was asked for
    WAIT ok 13-text st = [ended]
    WAIT ok 14-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=898/117 first=2338ms painted=597 decoded=813 stall=110 ok EV waiting@0.00+156 resize@0.00+580 loadedmetadata@0.00+580 canplay@0.00+2106 playing@0.00+2106 pause@30.02+32750 ended@30.02+32750]
    CHECK ok 15-quiet: no line FATAL SIGNAL for 2 s

### enyo / fb-error — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +2 s, load done at +9 s, 28 content frames at +9 s; the GPU path, frames off the main thread (the expr
    WAIT ok 11-text st = [playing]
    WAIT ok 12-log: [jihad-omx] fallback: the hardware decoder was given up in mid-stream (the component reported error 0x80001009); the reader was told 34 ms after that, 43 ms after the hardware's last picture (or its open or flush); software goes on from the last picture returned
    WAIT ok 13-text st = [ended]
    WAIT ok 14-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=898/130 first=1512ms painted=580 decoded=828 stall=62 ok EV waiting@0.00+306 resize@0.00+858 loadedmetadata@0.00+858 canplay@0.00+1418 playing@0.00+1418 pause@30.02+31986 ended@30.02+31990]
    CHECK ok 15-quiet: no line FATAL SIGNAL for 2 s

### enyo / fb-no-picture — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +2 s, load done at +8 s, 32 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 11-text st = [playing]
    WAIT ok 12-log: [jihad-omx] fallback: the hardware decoder was given up in mid-stream (174 samples in and no picture for 2001 ms); the reader was told 36 ms after that, 2057 ms after the hardware's last picture (or its open or flush); software goes on from the last picture returned
    WAIT ok 13-text st = [ended]
    WAIT ok 14-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=898/183 first=1826ms painted=543 decoded=759 stall=114 ok EV waiting@0.00+468 resize@0.00+992 loadedmetadata@0.00+992 canplay@0.00+1654 playing@0.00+1654 pause@30.02+32034 ended@30.02+32034]
    CHECK ok 15-quiet: no line FATAL SIGNAL for 2 s

### enyo / hw-sync — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clipsync-h264-main.mp4&play=0&sound=1: connected at +3 s, load done at +9 s, 12 content frames at +9 s; the GPU path, frames off the main th
    WAIT ok 10-text info = [size=426x240 t=0.000 dur=30.02 rs=4 frames=0/0 first=1062ms painted=1 decoded=4 stall=0 ok EV resize@0.00+588 loadedmetadata@0.00+588 canplay@0.00+958]
    WAIT ok 11-log: [jihad-omx] open: executing, 460 ms in all
    WAIT ok 14-text st = [ended]
    SOUND sound: 36.0 s, peak 19266: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796562632120 1796562633828 1796562635203 1796562638036 1796562639411 1796562641703 1796562643328 1796562646036 1796562647536 1796562649911 1796562651620 1796562654203 1796562655703 1796562658120
    CHECK ok 16-sound-onsets-min: 14 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796562629537.2 ms by the reads' lowest (1796562629843.4 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 693 reads, 665 flips | 14 of 14 events paired: the sound 22.6 ms after its picture at the median, from -44.5 to 50.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796562629866.6, 63.3), (1796562631866.5, 69.1), (1796562634256.6, 73.7), (1796562651415.4, 77.5), (1796562651535.8, 73.8), (1796562658047.3, 77.7), (1796562658186.9, 74.1), (1796562658535.0, 28.7)] | without the sink's latency: from -44.5 to 50.3 | {"picture": 1796562631861.9, "sound": 1796562631884.2, "offset": 22.3, "offset_mixed": 22.3} | {"picture": 1796562633584.0, "sound": 1796562633594.2, "offset": 10.2, "offset_mixed": 10.2} | {"picture": 1796562634975.6, "sound": 1796562634971.8, "o
    CHECK ok 17-av-sync-events-min: 14 of 14 events with a sound and a picture (at least 8)
    CHECK ok 18-av-sync-early-max: the earliest sound -44.5 ms against its picture without the sink's latency (-44.5 with it), the median 22.6 (at most 100 early)
    CHECK ok 19-av-sync-late-max: the latest sound 50.3 ms after its picture, the median 22.6 (at most 100 late)

### mochi / hw-360-main — pass

    mochi card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +2 s, load done at +9 s, 18 content frames at +9 s; the GPU path, frames off the main thread (the exp
    WAIT ok 14-text st = [playing]
    WAIT ok 15-log: [jihad-omx] open: executing, 430 ms in all
    WAIT ok 17-text cap = [cap t=3.300 640x360 sum=88450012 grid=780b0437ac0453ff02fbf60a4d00f4c20bb5c860a616fee9fe000059a50a36d454c0ae530600fda308f5aa56fa2ffebbb253093ac43c53fd09ffff020001fd9e0ff8ac53fe01fffff9080059a60153ff02ffff020000fda600fdac53fe01fffffe0000629d0a5cf60bffff020000fda500fdac53fd01fffffe0000a95751a3b051ffff020000fd813ce0817ddf01fffffe0000a95751a3b051ffff020000fd8832e58a74e601fffffe0000629d0a5cf60bffff0200]
    WAIT ok 19-text cap = [cap t=14.967 640x360 sum=87310618 grid=780b0439ad0453ff02ffff020000fda600fdcc4ccd50f9a5fe000059a60253ff02ffff022901fbc606c6ac60c901fffffe000059a60239ea2db1ab5b1f00fd9f07fbac53fe01ffffd62b033ac53550f630ffff020000fda40afaac53fe01ffffdf2f0159a60253ff02ffff020000fda500fdac53fd01fffffe0000609f085af809ffff020000fd823ce0807fdd01fffffe0000609f085af809ffff020000fd8831e58a75e501fffffe000059a60153ff02ffff020]
    WAIT ok 21-text cap = [cap t=25.000 640x360 sum=87163420 grid=790b0438ac0453ff02ffff020000fda600fdac53fb02fefefe000059a60253ff02ffff020000fda600fda45bfb01fffffe000059a60153ff02ffff020000fda600fdab5dee04fefcfb100559a60153ff02ffff020000fda600fda956fa01fffffa3c015cc50253ff05ffff020000fda500fcac53fd01fffffe00005ca30439fc22a5f0570009fd823ce07f7fdc01fffffe00005ca30456fc05feff030308fd8132e58975e201fffffe000059a60153ff02ffff020]
    WAIT ok 23-text st = [ended]
    WAIT ok 24-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=258/14 first=1786ms painted=162 decoded=366 stall=156 ok EV seeked@3.30+5926 seeking@14.97+7072 canplay@14.97+7544 seeked@14.97+7544 seeking@25.00+8696 canplay@25.00+9216 seeked@25.00+9226 playing@25.00+10448 pause@30.02+15756 ended@30.02+15758]
    CHECK ok 25-quiet: no line jihad-omx. not taken for 2 s

### mochi / sw-360-main — pass

    mochi card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +1 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the expr
    WAIT ok 13-text st = [playing]
    CHECK ok 14-quiet: no line [jihad-omx] open for 2 s
    WAIT ok 16-text cap = [cap t=3.300 640x360 sum=88450012 grid=780b0437ac0453ff02fbf60a4d00f4c20bb5c860a616fee9fe000059a50a36d454c0ae530600fda308f5aa56fa2ffebbb253093ac43c53fd09ffff020001fd9e0ff8ac53fe01fffff9080059a60153ff02ffff020000fda600fdac53fe01fffffe0000629d0a5cf60bffff020000fda500fdac53fd01fffffe0000a95751a3b051ffff020000fd813ce0817ddf01fffffe0000a95751a3b051ffff020000fd8832e58a74e601fffffe0000629d0a5cf60bffff0200]
    WAIT ok 18-text cap = [cap t=14.967 640x360 sum=87310618 grid=780b0439ad0453ff02ffff020000fda600fdcc4ccd50f9a5fe000059a60253ff02ffff022901fbc606c6ac60c901fffffe000059a60239ea2db1ab5b1f00fd9f07fbac53fe01ffffd62b033ac53550f630ffff020000fda40afaac53fe01ffffdf2f0159a60253ff02ffff020000fda500fdac53fd01fffffe0000609f085af809ffff020000fd823ce0807fdd01fffffe0000609f085af809ffff020000fd8831e58a75e501fffffe000059a60153ff02ffff020]
    WAIT ok 20-text cap = [cap t=25.000 640x360 sum=87163420 grid=790b0438ac0453ff02ffff020000fda600fdac53fb02fefefe000059a60253ff02ffff020000fda600fda45bfb01fffffe000059a60153ff02ffff020000fda600fdab5dee04fefcfb100559a60153ff02ffff020000fda600fda956fa01fffffa3c015cc50253ff05ffff020000fda500fcac53fd01fffffe00005ca30439fc22a5f0570009fd823ce07f7fdc01fffffe00005ca30456fc05feff030308fd8132e58975e201fffffe000059a60153ff02ffff020]
    WAIT ok 22-text st = [ended]
    WAIT ok 23-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=295/147 first=1026ms painted=99 decoded=354 stall=120 ok EV seeked@3.30+6740 seeking@14.97+8098 canplay@14.97+8538 seeked@14.97+8540 seeking@25.00+9714 canplay@25.00+10474 seeked@25.00+10474 playing@25.00+11780 pause@30.02+17034 ended@30.02+17034]

### mochi / hw-mse-switch — pass

    mochi card on http://192.168.1.245:8078/jihad-hwvideo.html?mse=1&v=clip30h264-360-main-frag.mp4&v2=clip30h264-480-high-frag.mp4&at=10: connected at +2 s, load done at +8 s, 11 content frames at +8 s; 
    WAIT ok 10-text st = [playing]
    WAIT ok 11-log: [jihad-omx] open: executing, 428 ms in all
    WAIT ok 13-text cap = [cap t=3.300 640x360 sum=88135078 grid=780b0436ab0453ff02fffe033f00f6c20ab5c860a529fed2fe000059a60236da44bca65b1300fda308f5a956fb1dffd2bf43083ac44253f91affff020000fd9d0ef8ac53fe01ffffeb180059a60153ff02ffff020001fda702fcac53fe01fffffe000059a60153ff02ffff020000fda500fdac53fd01fffffe00009e624598bb46ffff020000fd813ddf817edd01fffffe00009e614598bb46ffff020000fd8931e68974e501fffffe000059a60153ff02ffff0200]
    WAIT ok 15-text cap = [cap t=14.967 854x480 sum=155936724 grid=a10a0353ac0153ff02ffff020202fba900fdbb51e93bfabcfe000053ac0153ff02ffff021203f9c105d5b05fc601fffffe000053ac0146f611c5bf452a02faa406fbaa56fe01fffff00e013ec1284bf136ffff020202fba707faaa56fe01ffffd6350253ac0253ff02ffff020202fba900fda956fd01fffffe00005ca30a5bf809ffff020302fb8140dd7f80e001fffffe00005ca30a5bf809ffff020202fb8836e3847be401fffffe000053ac0153ff02ffff02]
    WAIT ok 17-text cap = [cap t=8.500 640x360 sum=87407480 grid=790b0438ac0553ff02ffff020000fd9d09faa95cf501ffffed001b59a60153ff02ffff020000fda204fca75cf701ffffe9013f936c3f6ee406ffff020000fda600fdaa55fb01fffffe000059a50174cb04fcec02121be2a600fdb050fa01fffffe000059a60153ff02ffff02173fbf6b5abf916ef901fffffe0000609f185be819ffff020000fd833be0678fdd04b7fefc0005609f185be818ffff020000fd8931e58a75e601fffffe000059a60153ff02ffff0200]
    WAIT ok 19-text info = [size=854x480 t=10.928 dur=30.07 rs=4 frames=93/28 first=4548ms painted=51 decoded=184 stall=344 ok EV seeking@14.97+7040 canplay@14.97+8122 resize@14.97+8124 seeked@14.97+8124 seeking@8.50+8982 canplay@8.50+9728 resize@8.50+9728 seeked@8.50+9728 playing@8.50+10586 resize@10.67+12770]
    WAIT ok 21-text tm = [tm seek=864 ok]
    WAIT ok 22-text st = [ended]
    WAIT ok 23-log: [jihad-omx] create: 854x480 (shown 854x480), BT.601, limited range; swap-chroma 0, flush mode 1, split-headers 1

### mochi / hw-steps — pass

    mochi card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +3 s, load done at +9 s, 21 content frames at +9 s; the GPU path, frames off the main thread (the exp
    WAIT ok 10-text st = [playing]
    WAIT ok 11-log: [jihad-omx] open: executing, 459 ms in all
    WAIT ok 13-text tm = [tm pause=4 ok]
    WAIT ok 15-text tm = [tm play=112 ok]
    WAIT ok 17-text tm = [tm seek=1112 slow]
    WAIT ok 19-text tm = [tm seek=764 ok]
    WAIT ok 21-text tm = [tm seek=1108 slow]
    WAIT ok 22-text st = [ended]
    WAIT ok 24-text cap = [cap t=30.023 640x360 sum=87172181 grid=790b0439ac0553ff02ffff020000fda600fdac53fe01fffffe000059a60253ff02ffff020000fda600fdac53fe01fffffe000059a60153ff02ffff020100fda806f7a45ff501fffffe000059a60153ff02ffff020000fda600fdaf52f806fcf9fe000059a60153ff02ffff020000fda10bf3828aac03fadefe00005ca30456fc05fff403551faa8e75a57c84d901fffffe000060980f7da755feb0250600f78831e58b74e501ffffa43b5a437b5056f907ffff020]

### mochi / hw-sync — pass

    mochi card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clipsync-h264-main.mp4&play=0&sound=1: connected at +1 s, load done at +7 s, 11 content frames at +7 s; the GPU path, frames off the main t
    WAIT ok 10-text info = [size=426x240 t=0.000 dur=30.02 rs=4 frames=0/0 first=1368ms painted=1 decoded=4 stall=0 ok EV resize@0.00+692 loadedmetadata@0.00+694 canplay@0.00+1226]
    WAIT ok 11-log: [jihad-omx] open: executing, 413 ms in all
    WAIT ok 14-text st = [ended]
    SOUND sound: 36.0 s, peak 19266: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796563120612 1796563122319 1796563123695 1796563126528 1796563127903 1796563130194 1796563131820 1796563134528 1796563136028 1796563138403 1796563140112 1796563142695 1796563144195 1796563146612
    CHECK ok 16-sound-onsets-min: 14 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796563118090.6 ms by the reads' lowest (1796563118361.0 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 676 reads, 650 flips | 13 of 13 events paired: the sound 30.2 ms after its picture at the median, from -49.6 to 60.3 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796563118384.2, 81.3), (1796563121089.6, 86.5), (1796563126041.3, 89.7), (1796563149670.5, 19.8), (1796563153931.4, 26.5)] | without the sink's latency: from -49.6 to 60.3 | {"picture": 1796563120363.0, "sound": 1796563120423.3, "offset": 60.3, "offset_mixed": 60.3} | {"picture": 1796563123480.2, "sound": 1796563123509.7, "offset": 29.5, "offset_mixed": 29.5} | {"picture": 1796563126335.3, "sound": 1796563126347.3, "offset": 12.0, "offset_mixed": 12.0} | {"picture": 1796563127691.2, "sound":
    CHECK ok 17-av-sync-events-min: 13 of 13 events with a sound and a picture (at least 8)
    CHECK ok 18-av-sync-early-max: the earliest sound -49.6 ms against its picture without the sink's latency (-49.6 with it), the median 30.2 (at most 100 early)
    CHECK ok 19-av-sync-late-max: the latest sound 60.3 ms after its picture, the median 30.2 (at most 100 late)

### mochi / gb-pause — fail

    mochi card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +2 s, load done at +8 s, 15 content frames at +8 s; the GPU path, frames off the main thread (the exp
    WAIT ok 9-text st = [playing]
    WAIT ok 10-log: [jihad-omx] open: executing, 575 ms in all
    WAIT ok 11-text info = [size=640x360 t=3.676 dur=30.02 rs=4 frames=113/18 first=1964ms painted=61 decoded=117 stall=62 ok EV waiting@0.00+498 resize@0.00+980 loadedmetadata@0.00+980 canplay@0.00+1798 playing@0.00+1798]
    WAIT ok 13-text tm = [tm pause=38 ok]
    WAIT ok 14-log: [jihad-omx] give back: the video is paused
    WAIT ok 15-log: [jihad-omx] shutdown: closed and the hardware given back, 32 ms; 146 samples in, 140 pictures out
    WAIT ok 17-text tm = [tm play=702 ok]
    CHECK FAIL 18-wait-text: info never read  t=8. within the bound
    CHECK FAIL 19-wait-text: st never read playing within the bound
    WAIT ok 21-text cap = [cap t=14.967 640x360 sum=87310618 grid=780b0439ad0453ff02ffff020000fda600fdcc4ccd50f9a5fe000059a60253ff02ffff022901fbc606c6ac60c901fffffe000059a60239ea2db1ab5b1f00fd9f07fbac53fe01ffffd62b033ac53550f630ffff020000fda40afaac53fe01ffffdf2f0159a60253ff02ffff020000fda500fdac53fd01fffffe0000609f085af809ffff020000fd823ce0807fdd01fffffe0000609f085af809ffff020000fd8831e58a75e501fffffe000059a60153ff02ffff020]

### mochi / gb-behind — pass

    mochi card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +1 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the exp
    WAIT ok 9-text st = [playing]
    WAIT ok 10-log: [jihad-omx] open: executing, 426 ms in all
    WAIT ok 11-text info = [size=640x360 t=3.221 dur=30.02 rs=4 frames=99/21 first=1966ms painted=52 decoded=103 stall=50 ok EV waiting@0.00+252 resize@0.00+900 loadedmetadata@0.00+904 canplay@0.00+1442 playing@0.00+1442]
    WAIT ok 13-log: [jihad-omx] give back: the video plays in a page that is not shown
    WAIT ok 14-log: [jihad-omx] shutdown: closed and the hardware given back, 28 ms; 292 samples in, 285 pictures out
    WAIT ok 16-text st = [playing]
    WAIT ok 18-text cap = [cap t=14.044 640x360 sum=87506848 grid=790b0438ac0553ff02ffff020000fda600fda95cf501fffffe000059a60153ff02ffff020000fda600fda65ef302fefefe000059a60153ff02ffff020000fda600fda659fa01fffffe00005ba10653ff02ffff020000fda600fda956fa01fffffe0000639c0b5df50cffff020000fda500fdac53fd01fffff9003766990e60f20fffff020000fd833be17f80dd06f6fffe00179769218ada0fffff020000fd8038e55d7de519adfefe0000639c0b66ee0ce1ff020]
    WAIT ok 20-text cap = [cap t=14.967 640x360 sum=87310618 grid=780b0439ad0453ff02ffff020000fda600fdcc4ccd50f9a5fe000059a60253ff02ffff022901fbc606c6ac60c901fffffe000059a60239ea2db1ab5b1f00fd9f07fbac53fe01ffffd62b033ac53550f630ffff020000fda40afaac53fe01ffffdf2f0159a60253ff02ffff020000fda500fdac53fd01fffffe0000609f085af809ffff020000fd823ce0807fdd01fffffe0000609f085af809ffff020000fd8831e58a75e501fffffe000059a60153ff02ffff020]
    WAIT ok 22-text info = [size=640x360 t=17.284 dur=30.02 rs=4 frames=521/97 first=1966ms painted=112 decoded=564 stall=302 ok EV waiting@0.00+252 resize@0.00+900 loadedmetadata@0.00+904 canplay@0.00+1442 playing@0.00+1442 pause@14.97+17238 seeking@14.97+17308 canplay@14.97+17740 seeked@14.97+17740 playing@14.97+19046]

### mochi / two-videos — pass

    mochi card on http://192.168.1.245:8078/jihad-hwvideo2.html: connected at +1 s, load done at +9 s, 27 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 9-text st = [A:playing B:playing]
    WAIT ok 10-log: [jihad-omx] open: executing, 874 ms in all
    WAIT ok 11-log: [jihad-omx] not taken: the hardware decoder is held, software plays this video
    WAIT ok 12-text info = [A size=640x360 t=4.07 frames=125/59 B size=640x360 t=3.11 frames=95/44 both moving]
    WAIT ok 13-text st = [A:playing B:playing]

### mochi / fb-open-fail — pass

    mochi card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +1 s, load done at +7 s, 9 content frames at +7 s; the GPU path, frames off the main thread (the expr
    WAIT ok 11-text st = [playing]
    WAIT ok 12-log: [jihad-omx] fallback: the hardware decoder could not be opened (the open failed): software plays this video, 3 ms after the hardware was asked for
    WAIT ok 13-text st = [ended]
    WAIT ok 14-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=897/67 first=818ms painted=622 decoded=898 stall=142 ok EV waiting@0.00+122 resize@0.00+696 loadedmetadata@0.00+696 canplay@0.00+860 playing@0.00+882 pause@30.02+31318 ended@30.02+31318]
    CHECK ok 15-quiet: no line FATAL SIGNAL for 2 s

### mochi / hw-page — fail

    mochi card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4&page=1: connected at +1 s, load done at +8 s, 18 content frames at +8 s; the GPU path, frames off the main thread (
    WAIT ok 13-text st = [playing]
    WAIT ok 14-log: [jihad-omx] open: executing, 824 ms in all
    WAIT ok 16-text cap = [cap t=3.300 640x360 sum=88450012 grid=780b0437ac0453ff02fbf60a4d00f4c20bb5c860a616fee9fe000059a50a36d454c0ae530600fda308f5aa56fa2ffebbb253093ac43c53fd09ffff020001fd9e0ff8ac53fe01fffff9080059a60153ff02ffff020000fda600fdac53fe01fffffe0000629d0a5cf60bffff020000fda500fdac53fd01fffffe0000a95751a3b051ffff020000fd813ce0817ddf01fffffe0000a95751a3b051ffff020000fd8832e58a74e601fffffe0000629d0a5cf60bffff0200]
    WAIT ok 17-settled: the card's scroll 0 0
    WAIT ok 20-settled: the card's scroll 0 295
    WAIT ok 23-settled: the card's scroll 166 476
    WAIT ok 26-line: [jihad-bs] emitGeometry contentSize=1024x2024 win=1024x690 mZoom=1.1984
    WAIT ok 27-settled: the card's scroll 133 476
    WAIT ok 30-line: [jihad-bs] emitGeometry contentSize=768x2024 win=768x946 mZoom=1.1984
    WAIT ok 31-settled: the card's scroll 127 476
    CHECK FAIL 33-wait-text: info never read fson within the bound
    WAIT ok 34-settled: the card's scroll 0 80
    WAIT ok 37-text st = [playing]
    CHECK ok 38-quiet: no line FATAL SIGNAL for 3 s

### mochi / sw-page — fail

    mochi card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4&page=1: connected at +1 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (
    WAIT ok 13-text st = [playing]
    WAIT ok 15-text cap = [cap t=3.300 640x360 sum=88450012 grid=780b0437ac0453ff02fbf60a4d00f4c20bb5c860a616fee9fe000059a50a36d454c0ae530600fda308f5aa56fa2ffebbb253093ac43c53fd09ffff020001fd9e0ff8ac53fe01fffff9080059a60153ff02ffff020000fda600fdac53fe01fffffe0000629d0a5cf60bffff020000fda500fdac53fd01fffffe0000a95751a3b051ffff020000fd813ce0817ddf01fffffe0000a95751a3b051ffff020000fd8832e58a74e601fffffe0000629d0a5cf60bffff0200]
    WAIT ok 16-settled: the card's scroll 0 0
    WAIT ok 19-settled: the card's scroll 0 300
    WAIT ok 22-settled: the card's scroll 166 482
    WAIT ok 25-line: [jihad-bs] emitGeometry contentSize=1024x2024 win=1024x690 mZoom=1.1984
    WAIT ok 26-settled: the card's scroll 138 482
    WAIT ok 29-line: [jihad-bs] emitGeometry contentSize=768x2024 win=768x946 mZoom=1.1984
    WAIT ok 30-settled: the card's scroll 127 482
    CHECK FAIL 32-wait-text: info never read fson within the bound
    WAIT ok 33-settled: the card's scroll 0 81
    WAIT ok 36-text st = [playing]
    CHECK ok 37-quiet: no line FATAL SIGNAL for 3 s

### mojo / hw-360-main — pass

    mojo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +1 s, load done at +8 s, 30 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 14-text st = [playing]
    WAIT ok 15-log: [jihad-omx] open: executing, 773 ms in all
    WAIT ok 17-text cap = [cap t=3.300 640x360 sum=88450012 grid=780b0437ac0453ff02fbf60a4d00f4c20bb5c860a616fee9fe000059a50a36d454c0ae530600fda308f5aa56fa2ffebbb253093ac43c53fd09ffff020001fd9e0ff8ac53fe01fffff9080059a60153ff02ffff020000fda600fdac53fe01fffffe0000629d0a5cf60bffff020000fda500fdac53fd01fffffe0000a95751a3b051ffff020000fd813ce0817ddf01fffffe0000a95751a3b051ffff020000fd8832e58a74e601fffffe0000629d0a5cf60bffff0200]
    WAIT ok 19-text cap = [cap t=14.967 640x360 sum=87310618 grid=780b0439ad0453ff02ffff020000fda600fdcc4ccd50f9a5fe000059a60253ff02ffff022901fbc606c6ac60c901fffffe000059a60239ea2db1ab5b1f00fd9f07fbac53fe01ffffd62b033ac53550f630ffff020000fda40afaac53fe01ffffdf2f0159a60253ff02ffff020000fda500fdac53fd01fffffe0000609f085af809ffff020000fd823ce0807fdd01fffffe0000609f085af809ffff020000fd8831e58a75e501fffffe000059a60153ff02ffff020]
    WAIT ok 21-text cap = [cap t=25.000 640x360 sum=87163420 grid=790b0438ac0453ff02ffff020000fda600fdac53fb02fefefe000059a60253ff02ffff020000fda600fda45bfb01fffffe000059a60153ff02ffff020000fda600fdab5dee04fefcfb100559a60153ff02ffff020000fda600fda956fa01fffffa3c015cc50253ff05ffff020000fda500fcac53fd01fffffe00005ca30439fc22a5f0570009fd823ce07f7fdc01fffffe00005ca30456fc05feff030308fd8132e58975e201fffffe000059a60153ff02ffff020]
    WAIT ok 23-text st = [ended]
    WAIT ok 24-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=258/15 first=2036ms painted=177 decoded=366 stall=108 ok EV seeked@3.30+6232 seeking@14.97+7384 canplay@14.97+7810 seeked@14.97+7812 seeking@25.00+8862 canplay@25.00+9316 seeked@25.00+9330 playing@25.00+10102 pause@30.02+15344 ended@30.02+15346]
    CHECK ok 25-quiet: no line jihad-omx. not taken for 2 s

### mojo / sw-360-main — pass

    mojo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the expre
    WAIT ok 13-text st = [playing]
    CHECK ok 14-quiet: no line [jihad-omx] open for 2 s
    WAIT ok 16-text cap = [cap t=3.300 640x360 sum=88450012 grid=780b0437ac0453ff02fbf60a4d00f4c20bb5c860a616fee9fe000059a50a36d454c0ae530600fda308f5aa56fa2ffebbb253093ac43c53fd09ffff020001fd9e0ff8ac53fe01fffff9080059a60153ff02ffff020000fda600fdac53fe01fffffe0000629d0a5cf60bffff020000fda500fdac53fd01fffffe0000a95751a3b051ffff020000fd813ce0817ddf01fffffe0000a95751a3b051ffff020000fd8832e58a74e601fffffe0000629d0a5cf60bffff0200]
    WAIT ok 18-text cap = [cap t=14.967 640x360 sum=87310618 grid=780b0439ad0453ff02ffff020000fda600fdcc4ccd50f9a5fe000059a60253ff02ffff022901fbc606c6ac60c901fffffe000059a60239ea2db1ab5b1f00fd9f07fbac53fe01ffffd62b033ac53550f630ffff020000fda40afaac53fe01ffffdf2f0159a60253ff02ffff020000fda500fdac53fd01fffffe0000609f085af809ffff020000fd823ce0807fdd01fffffe0000609f085af809ffff020000fd8831e58a75e501fffffe000059a60153ff02ffff020]
    WAIT ok 20-text cap = [cap t=25.000 640x360 sum=87163420 grid=790b0438ac0453ff02ffff020000fda600fdac53fb02fefefe000059a60253ff02ffff020000fda600fda45bfb01fffffe000059a60153ff02ffff020000fda600fdab5dee04fefcfb100559a60153ff02ffff020000fda600fda956fa01fffffa3c015cc50253ff05ffff020000fda500fcac53fd01fffffe00005ca30439fc22a5f0570009fd823ce07f7fdc01fffffe00005ca30456fc05feff030308fd8132e58975e201fffffe000059a60153ff02ffff020]
    WAIT ok 22-text st = [ended]
    WAIT ok 23-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=296/125 first=1022ms painted=125 decoded=350 stall=56 ok EV seeked@3.30+6612 seeking@14.97+7864 canplay@14.97+8300 seeked@14.97+8300 seeking@25.00+8816 canplay@25.00+9256 seeked@25.00+9256 playing@25.00+9928 pause@30.02+15134 ended@30.02+15140]

### mojo / hw-mse-switch — pass

    mojo card on http://192.168.1.245:8078/jihad-hwvideo.html?mse=1&v=clip30h264-360-main-frag.mp4&v2=clip30h264-480-high-frag.mp4&at=10: connected at +2 s, load done at +8 s, 4 content frames at +9 s; th
    WAIT ok 10-text st = [playing]
    WAIT ok 11-log: [jihad-omx] open: executing, 588 ms in all
    WAIT ok 13-text cap = [cap t=3.300 640x360 sum=88135078 grid=780b0436ab0453ff02fffe033f00f6c20ab5c860a529fed2fe000059a60236da44bca65b1300fda308f5a956fb1dffd2bf43083ac44253f91affff020000fd9d0ef8ac53fe01ffffeb180059a60153ff02ffff020001fda702fcac53fe01fffffe000059a60153ff02ffff020000fda500fdac53fd01fffffe00009e624598bb46ffff020000fd813ddf817edd01fffffe00009e614598bb46ffff020000fd8931e68974e501fffffe000059a60153ff02ffff0200]
    WAIT ok 15-text cap = [cap t=14.967 854x480 sum=155936724 grid=a10a0353ac0153ff02ffff020202fba900fdbb51e93bfabcfe000053ac0153ff02ffff021203f9c105d5b05fc601fffffe000053ac0146f611c5bf452a02faa406fbaa56fe01fffff00e013ec1284bf136ffff020202fba707faaa56fe01ffffd6350253ac0253ff02ffff020202fba900fda956fd01fffffe00005ca30a5bf809ffff020302fb8140dd7f80e001fffffe00005ca30a5bf809ffff020202fb8836e3847be401fffffe000053ac0153ff02ffff02]
    WAIT ok 17-text cap = [cap t=8.500 640x360 sum=87407480 grid=790b0438ac0553ff02ffff020000fd9d09faa95cf501ffffed001b59a60153ff02ffff020000fda204fca75cf701ffffe9013f936c3f6ee406ffff020000fda600fdaa55fb01fffffe000059a50174cb04fcec02121be2a600fdb050fa01fffffe000059a60153ff02ffff02173fbf6b5abf916ef901fffffe0000609f185be819ffff020000fd833be0678fdd04b7fefc0005609f185be818ffff020000fd8931e58a75e601fffffe000059a60153ff02ffff0200]
    WAIT ok 19-text info = [size=854x480 t=11.178 dur=30.07 rs=4 frames=113/31 first=4840ms painted=58 decoded=206 stall=250 ok EV seeking@14.97+7740 canplay@14.97+8638 resize@14.97+8640 seeked@14.97+8640 seeking@8.50+9260 canplay@8.50+9970 resize@8.50+10012 seeked@8.50+10012 playing@8.50+11402 resize@10.96+13868]
    WAIT ok 21-text tm = [tm seek=786 ok]
    WAIT ok 22-text st = [ended]
    WAIT ok 23-log: [jihad-omx] create: 854x480 (shown 854x480), BT.601, limited range; swap-chroma 0, flush mode 1, split-headers 1

### mojo / hw-steps — pass

    mojo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +1 s, load done at +7 s, 20 content frames at +7 s; the GPU path, frames off the main thread (the expr
    WAIT ok 10-text st = [playing]
    WAIT ok 11-log: [jihad-omx] open: executing, 531 ms in all
    WAIT ok 13-text tm = [tm pause=82 ok]
    WAIT ok 15-text tm = [tm play=128 ok]
    WAIT ok 17-text tm = [tm seek=1112 slow]
    WAIT ok 19-text tm = [tm seek=766 ok]
    WAIT ok 21-text tm = [tm seek=1058 slow]
    WAIT ok 22-text st = [ended]
    WAIT ok 24-text cap = [cap t=30.023 640x360 sum=87172181 grid=790b0439ac0553ff02ffff020000fda600fdac53fe01fffffe000059a60253ff02ffff020000fda600fdac53fe01fffffe000059a60153ff02ffff020100fda806f7a45ff501fffffe000059a60153ff02ffff020000fda600fdaf52f806fcf9fe000059a60153ff02ffff020000fda10bf3828aac03fadefe00005ca30456fc05fff403551faa8e75a57c84d901fffffe000060980f7da755feb0250600f78831e58b74e501ffffa43b5a437b5056f907ffff020]

### mojo / hw-sync — pass

    mojo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clipsync-h264-main.mp4&play=0&sound=1: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thr
    WAIT ok 10-text info = [size=426x240 t=0.000 dur=30.02 rs=4 frames=0/0 first=1720ms painted=1 decoded=4 stall=0 ok EV resize@0.00+826 loadedmetadata@0.00+826 canplay@0.00+1384]
    WAIT ok 11-log: [jihad-omx] open: executing, 436 ms in all
    WAIT ok 14-text st = [ended]
    SOUND sound: 36.0 s, peak 19266: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 14 | onsets at ms: 1796564263845 1796564265553 1796564266928 1796564269762 1796564271137 1796564273428 1796564275053 1796564277762 1796564279262 1796564281637 1796564283345 1796564285928 1796564287428 1796564289845
    CHECK ok 16-sound-onsets-min: 14 sounds begin (at least 8)
    AVSYNC av-sync: first sample at 1796564261042.9 ms by the reads' lowest (1796564261354.8 by the first read's), pcm_output read but not running: nothing added, the recorder's own latency 0.0 ms; 14 sounds, 674 reads, 647 flips | 14 of 14 events paired: the sound 5.5 ms after its picture at the median, from -72.1 to 57.6 (negative: early) | the monitor's samples had gaps (time, ms late against the start): [(1796564261378.0, 68.5), (1796564263866.3, 75.7), (1796564264186.8, 78.7), (1796564276277.1, 81.8), (1796564283706.3, 78.5), (1796564290255.9, 24.9), (1796564290315.8, 16.4), (1796564290396.2, 8.8)] | without the sink's latency: from -72.1 to 57.6 | {"picture": 1796564263546.6, "sound": 1796564263604.3, "offset": 57.6, "offset_mixed": 57.6} | {"picture": 1796564265370.6, "sound": 1796564265320.4, "offset": -50.1, "offset_mixed": -50.1} | {"picture": 1796564266731.1, "sound": 1796564266695.6, "o
    CHECK ok 17-av-sync-events-min: 14 of 14 events with a sound and a picture (at least 8)
    CHECK ok 18-av-sync-early-max: the earliest sound -72.1 ms against its picture without the sink's latency (-72.1 with it), the median 5.5 (at most 100 early)
    CHECK ok 19-av-sync-late-max: the latest sound 57.6 ms after its picture, the median 5.5 (at most 100 late)

### mojo / gb-pause — pass

    mojo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +1 s, load done at +7 s, 13 content frames at +7 s; the GPU path, frames off the main thread (the expr
    WAIT ok 9-text st = [playing]
    WAIT ok 10-log: [jihad-omx] open: executing, 455 ms in all
    WAIT ok 11-text info = [size=640x360 t=3.653 dur=30.02 rs=4 frames=112/3 first=1424ms painted=67 decoded=116 stall=30 ok EV waiting@0.00+310 resize@0.00+868 loadedmetadata@0.00+868 canplay@0.00+1336 playing@0.00+1338]
    WAIT ok 13-text tm = [tm pause=26 ok]
    WAIT ok 14-log: [jihad-omx] give back: the video is paused
    WAIT ok 15-log: [jihad-omx] shutdown: closed and the hardware given back, 26 ms; 136 samples in, 130 pictures out
    WAIT ok 17-text tm = [tm play=740 ok]
    WAIT ok 18-text info = [size=640x360 t=8.236 dur=30.02 rs=4 frames=254/10 first=1424ms painted=169 decoded=264 stall=734 ok EV waiting@0.00+310 resize@0.00+868 loadedmetadata@0.00+868 canplay@0.00+1336 playing@0.00+1338 pause@4.04+5672 playing@4.08+10282]
    WAIT ok 19-text st = [playing]
    WAIT ok 21-text cap = [cap t=14.967 640x360 sum=87310618 grid=780b0439ad0453ff02ffff020000fda600fdcc4ccd50f9a5fe000059a60253ff02ffff022901fbc606c6ac60c901fffffe000059a60239ea2db1ab5b1f00fd9f07fbac53fe01ffffd62b033ac53550f630ffff020000fda40afaac53fe01ffffdf2f0159a60253ff02ffff020000fda500fdac53fd01fffffe0000609f085af809ffff020000fd823ce0807fdd01fffffe0000609f085af809ffff020000fd8831e58a75e501fffffe000059a60153ff02ffff020]

### mojo / gb-behind — pass

    mojo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +1 s, load done at +7 s, 12 content frames at +7 s; the GPU path, frames off the main thread (the expr
    WAIT ok 9-text st = [playing]
    WAIT ok 10-log: [jihad-omx] open: executing, 716 ms in all
    WAIT ok 11-text info = [size=640x360 t=3.027 dur=30.02 rs=4 frames=94/17 first=1806ms painted=54 decoded=96 stall=66 ok EV waiting@0.00+344 resize@0.00+772 loadedmetadata@0.00+772 canplay@0.00+1570 playing@0.00+1570]
    WAIT ok 13-log: [jihad-omx] give back: the video plays in a page that is not shown
    WAIT ok 14-log: [jihad-omx] shutdown: closed and the hardware given back, 21 ms; 295 samples in, 289 pictures out
    WAIT ok 16-text st = [playing]
    WAIT ok 18-text cap = [cap t=14.111 640x360 sum=87513364 grid=790b0438ac0453ff02ffff020000fda600fda95cf501fffffe000059a60153ff02ffff020000fda600fda95bf601fffffe000059a60155fa06ffff020000fda600fda25df602fefefe000059a60153ff02ffff020000fda600fda957fa01fffffe0000639c0b5df50cffff020000fda500fdac53fd01fffffe000066990e60f20fffff020000fd813ddf827add25adfefb0049827d1b60f20fffff020008f95971dc5f7ae502f6fffe000078880c90dc0cdaff020]
    WAIT ok 20-text cap = [cap t=14.967 640x360 sum=87310618 grid=780b0439ad0453ff02ffff020000fda600fdcc4ccd50f9a5fe000059a60253ff02ffff022901fbc606c6ac60c901fffffe000059a60239ea2db1ab5b1f00fd9f07fbac53fe01ffffd62b033ac53550f630ffff020000fda40afaac53fe01ffffdf2f0159a60253ff02ffff020000fda500fdac53fd01fffffe0000609f085af809ffff020000fd823ce0807fdd01fffffe0000609f085af809ffff020000fd8831e58a75e501fffffe000059a60153ff02ffff020]
    WAIT ok 22-text info = [size=640x360 t=17.447 dur=30.02 rs=4 frames=516/73 first=1806ms painted=112 decoded=557 stall=524 ok EV waiting@0.00+344 resize@0.00+772 loadedmetadata@0.00+772 canplay@0.00+1570 playing@0.00+1570 pause@14.97+17314 seeking@14.97+17356 canplay@14.97+17922 seeked@14.97+17922 playing@14.97+19118]

### mojo / two-videos — pass

    mojo card on http://192.168.1.245:8078/jihad-hwvideo2.html: connected at +2 s, load done at +9 s, 25 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 9-text st = [A:playing B:playing]
    WAIT ok 10-log: [jihad-omx] open: executing, 457 ms in all
    WAIT ok 11-log: [jihad-omx] not taken: the hardware decoder is held, software plays this video
    WAIT ok 12-text info = [A size=640x360 t=5.11 frames=157/52 B size=640x360 t=4.28 frames=181/128 both moving]
    WAIT ok 13-text st = [A:playing B:playing]

### mojo / fb-open-fail — pass

    mojo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the expre
    WAIT ok 11-text st = [playing]
    WAIT ok 12-log: [jihad-omx] fallback: the hardware decoder could not be opened (the open failed): software plays this video, 2 ms after the hardware was asked for
    WAIT ok 13-text st = [ended]
    WAIT ok 14-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=898/119 first=870ms painted=580 decoded=835 stall=110 ok EV waiting@0.00+254 resize@0.00+730 loadedmetadata@0.00+730 canplay@0.00+796 playing@0.00+796 pause@30.02+31326 ended@30.02+31326]
    CHECK ok 15-quiet: no line FATAL SIGNAL for 2 s

### mojo / hw-page — fail

    mojo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4&page=1: connected at +1 s, load done at +8 s, 18 content frames at +8 s; the GPU path, frames off the main thread (t
    WAIT ok 13-text st = [playing]
    WAIT ok 14-log: [jihad-omx] open: executing, 706 ms in all
    WAIT ok 16-text cap = [cap t=3.300 640x360 sum=88450012 grid=780b0437ac0453ff02fbf60a4d00f4c20bb5c860a616fee9fe000059a50a36d454c0ae530600fda308f5aa56fa2ffebbb253093ac43c53fd09ffff020001fd9e0ff8ac53fe01fffff9080059a60153ff02ffff020000fda600fdac53fe01fffffe0000629d0a5cf60bffff020000fda500fdac53fd01fffffe0000a95751a3b051ffff020000fd813ce0817ddf01fffffe0000a95751a3b051ffff020000fd8832e58a74e601fffffe0000629d0a5cf60bffff0200]
    WAIT ok 17-settled: the card's scroll 0 0
    WAIT ok 20-settled: the card's scroll 0 243
    WAIT ok 23-settled: the card's scroll 164 444
    WAIT ok 26-line: [jihad-bs] emitGeometry contentSize=1024x2024 win=1024x740 mZoom=1.1908
    WAIT ok 27-settled: the card's scroll 133 444
    WAIT ok 30-line: [jihad-bs] emitGeometry contentSize=768x2024 win=768x996 mZoom=1.1908
    WAIT ok 31-settled: the card's scroll 123 444
    CHECK FAIL 33-wait-text: info never read fson within the bound
    WAIT ok 34-settled: the card's scroll 0 27
    WAIT ok 37-text st = [playing]
    CHECK ok 38-quiet: no line FATAL SIGNAL for 3 s

### mojo / sw-page — fail

    mojo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4&page=1: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (th
    WAIT ok 13-text st = [playing]
    WAIT ok 15-text cap = [cap t=3.300 640x360 sum=88450012 grid=780b0437ac0453ff02fbf60a4d00f4c20bb5c860a616fee9fe000059a50a36d454c0ae530600fda308f5aa56fa2ffebbb253093ac43c53fd09ffff020001fd9e0ff8ac53fe01fffff9080059a60153ff02ffff020000fda600fdac53fe01fffffe0000629d0a5cf60bffff020000fda500fdac53fd01fffffe0000a95751a3b051ffff020000fd813ce0817ddf01fffffe0000a95751a3b051ffff020000fd8832e58a74e601fffffe0000629d0a5cf60bffff0200]
    WAIT ok 16-settled: the card's scroll 0 0
    WAIT ok 19-settled: the card's scroll 0 238
    WAIT ok 22-settled: the card's scroll 164 440
    WAIT ok 25-line: [jihad-bs] emitGeometry contentSize=1024x2024 win=1024x740 mZoom=1.1931
    WAIT ok 26-settled: the card's scroll 164 440
    WAIT ok 29-line: [jihad-bs] emitGeometry contentSize=768x2024 win=768x996 mZoom=1.1931
    WAIT ok 30-settled: the card's scroll 124 440
    CHECK FAIL 32-wait-text: info never read fson within the bound
    WAIT ok 33-settled: the card's scroll 0 28
    WAIT ok 36-text st = [playing]
    CHECK ok 37-quiet: no line FATAL SIGNAL for 3 s

