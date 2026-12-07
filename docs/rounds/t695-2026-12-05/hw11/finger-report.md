# Finger suite report — 2026-12-06T10:46:21

First run 2026-12-06T09:52:39; runs marked (rerun) were run again by `--merge`, and the device-check below is the last run's.

Shells: enyo, mochi, mojo. Scripts: 1. 3259 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | hw-fullscreen | **fail** | 15 ok, 3 failed | kernel keyboard: up; frames: kept/enyo-hw-fullscreen-full_.jpg, kept/enyo-hw-fullscreen-full-landscape_.jpg, kept/enyo-hw-fullscreen-32-wait-text_.jpg, kept/enyo-hw-fullscreen-33-wait-log_.jpg, kept/enyo-hw-fullscreen-after_.jpg, kept/enyo-hw-fullscreen-36-wait-text_.jpg | cavekit-youtube-acceleration.md R1 |
| enyo | sw-fullscreen (rerun) | **fail** | 14 ok, 3 failed | kernel keyboard: up; frames: kept/enyo-sw-fullscreen-full_.jpg, kept/enyo-sw-fullscreen-full-landscape_.jpg, kept/enyo-sw-fullscreen-31-wait-text_.jpg, kept/enyo-sw-fullscreen-32-wait-log_.jpg, kept/enyo-sw-fullscreen-after_.jpg, kept/enyo-sw-fullscreen-35-wait-text_.jpg | cavekit-youtube-acceleration.md R1 |
| enyo | hw-fullscreen-pinched (rerun) | **fail** | 11 ok, 9 failed | kernel keyboard: up; frames: kept/enyo-hw-fullscreen-pinched-19-tap_.jpg, kept/enyo-hw-fullscreen-pinched-20-wait-text_.jpg, kept/enyo-hw-fullscreen-pinched-21-wait-log_.jpg, kept/enyo-hw-fullscreen-pinched-full_.jpg, kept/enyo-hw-fullscreen-pinched-full-landscape_.jpg, kept/enyo-hw-fullscreen-pinched-28-wait-text_.jpg, kept/enyo-hw-fullscreen-pinched-32-wait-text_.jpg, kept/enyo-hw-fullscreen-pinched-33-wait-text_.jpg, kept/enyo-hw-fullscreen-pinched-35-wait-text_.jpg, kept/enyo-hw-fullscreen-pinched-36-wait-log_.jpg, kept/enyo-hw-fullscreen-pinched-after_.jpg, kept/enyo-hw-fullscreen-pinched-39-wait-text_.jpg | cavekit-youtube-acceleration.md R1 |
| mochi | hw-fullscreen (rerun) | **fail** | 15 ok, 3 failed | kernel keyboard: up; frames: kept/mochi-hw-fullscreen-full_.jpg, kept/mochi-hw-fullscreen-full-landscape_.jpg, kept/mochi-hw-fullscreen-32-wait-text_.jpg, kept/mochi-hw-fullscreen-33-wait-log_.jpg, kept/mochi-hw-fullscreen-after_.jpg, kept/mochi-hw-fullscreen-36-wait-text_.jpg | cavekit-youtube-acceleration.md R1 |
| mochi | sw-fullscreen (rerun) | **fail** | 14 ok, 3 failed | kernel keyboard: up; frames: kept/mochi-sw-fullscreen-full_.jpg, kept/mochi-sw-fullscreen-full-landscape_.jpg, kept/mochi-sw-fullscreen-31-wait-text_.jpg, kept/mochi-sw-fullscreen-32-wait-log_.jpg, kept/mochi-sw-fullscreen-after_.jpg, kept/mochi-sw-fullscreen-35-wait-text_.jpg | cavekit-youtube-acceleration.md R1 |
| mochi | hw-fullscreen-pinched (rerun) | **fail** | 17 ok, 3 failed | kernel keyboard: up; frames: kept/mochi-hw-fullscreen-pinched-full_.jpg, kept/mochi-hw-fullscreen-pinched-full-landscape_.jpg, kept/mochi-hw-fullscreen-pinched-34-wait-text_.jpg, kept/mochi-hw-fullscreen-pinched-35-wait-text_.jpg, kept/mochi-hw-fullscreen-pinched-after_.jpg, kept/mochi-hw-fullscreen-pinched-43-wait-text_.jpg | cavekit-youtube-acceleration.md R1 |
| mojo | hw-fullscreen (rerun) | **pass** | 19 ok, 0 failed | kernel keyboard: up; frames: kept/mojo-hw-fullscreen-full_.jpg, kept/mojo-hw-fullscreen-full-landscape_.jpg, kept/mojo-hw-fullscreen-after_.jpg | cavekit-youtube-acceleration.md R1 |
| mojo | sw-fullscreen (rerun) | **pass** | 18 ok, 0 failed | kernel keyboard: up; frames: kept/mojo-sw-fullscreen-full_.jpg, kept/mojo-sw-fullscreen-full-landscape_.jpg, kept/mojo-sw-fullscreen-after_.jpg | cavekit-youtube-acceleration.md R1 |
| mojo | hw-fullscreen-pinched (rerun) | **pass** | 20 ok, 0 failed | kernel keyboard: up; frames: kept/mojo-hw-fullscreen-pinched-full_.jpg, kept/mojo-hw-fullscreen-pinched-full-landscape_.jpg, kept/mojo-hw-fullscreen-pinched-after_.jpg | cavekit-youtube-acceleration.md R1 |
| enyo | hw-play-480-high (rerun) | **pass** | 5 ok, 0 failed | WAIT ok 14-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/161 first=1660ms painted=558 decoded=825 stall=104 ok EV waiting@0.00+108 resize@0.00+1082 loadedmetadata@0.00+1082 canplay@0.00+1704 playing@0.00+1704 pause@30.02+32314 ended@30.02+32314] | cavekit-youtube-acceleration.md R1 |
| enyo | hw-play-480-high-cpu (rerun) | **pass** | 5 ok, 0 failed | WAIT ok 16-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/167 first=1698ms painted=606 decoded=830 stall=130 ok EV waiting@0.00+322 resize@0.00+928 loadedmetadata@0.00+938 canplay@0.00+1562 playing@0.00+1566 pause@30.02+32120 ended@30.02+32120] | cavekit-youtube-acceleration.md R2 |
| enyo | hw-play-360-main (rerun) | **pass** | 5 ok, 0 failed | WAIT ok 14-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=899/52 first=1270ms painted=664 decoded=900 stall=184 ok EV waiting@0.00+138 resize@0.00+526 loadedmetadata@0.00+526 canplay@0.00+1152 playing@0.00+1152 pause@30.02+31664 ended@30.02+31666] | cavekit-youtube-acceleration.md R1 |
| enyo | hw-play-360-main-cpu (rerun) | **pass** | 5 ok, 0 failed | WAIT ok 16-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=899/36 first=1362ms painted=725 decoded=900 stall=72 ok EV waiting@0.00+174 resize@0.00+702 loadedmetadata@0.00+702 canplay@0.00+1118 playing@0.00+1120 pause@30.02+31630 ended@30.02+31632] | cavekit-youtube-acceleration.md R2 |
| enyo | hw-play-720-high (rerun) | **pass** | 5 ok, 0 failed | WAIT ok 14-text info = [size=1280x720 t=30.023 dur=30.02 rs=2 frames=901/452 first=1348ms painted=350 decoded=799 stall=84 ok EV waiting@0.00+186 resize@0.00+754 loadedmetadata@0.00+758 canplay@0.00+1230 playing@0.00+1230 pause@30.02+31752 ended@30.02+31752] | cavekit-youtube-acceleration.md R1 |
| enyo | hw-play-720-high-cpu (rerun) | **pass** | 5 ok, 0 failed | WAIT ok 16-text info = [size=1280x720 t=30.023 dur=30.02 rs=2 frames=900/325 first=1404ms painted=456 decoded=806 stall=116 ok EV waiting@0.00+112 resize@0.00+576 loadedmetadata@0.00+578 canplay@0.00+1170 playing@0.00+1170 pause@30.02+31912 ended@30.02+31914] | cavekit-youtube-acceleration.md R2 |
| enyo | sw-play-480-high (rerun) | **pass** | 4 ok, 0 failed | WAIT ok 13-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=898/696 first=1094ms painted=183 decoded=802 stall=80 ok EV waiting@0.00+100 resize@0.00+690 loadedmetadata@0.00+690 canplay@0.00+896 playing@0.00+898 pause@30.02+31338 ended@30.02+31338] | cavekit-youtube-acceleration.md R1 |
| enyo | sw-play-480-high-cpu (rerun) | **pass** | 4 ok, 0 failed | WAIT ok 15-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=898/499 first=1264ms painted=324 decoded=806 stall=56 ok EV waiting@0.00+100 resize@0.00+798 loadedmetadata@0.00+836 canplay@0.00+1106 playing@0.00+1106 pause@30.02+31308 ended@30.02+31310] | cavekit-youtube-acceleration.md R2 |
| enyo | hw-shot-gpu (rerun) | **pass** | 8 ok, 0 failed | WAIT ok 21-still sel:video; frames: kept/enyo-hw-shot-gpu-a_.jpg, kept/enyo-hw-shot-gpu-b_.jpg | cavekit-youtube-acceleration.md R2 |
| enyo | hw-shot-cpu (rerun) | **pass** | 8 ok, 0 failed | WAIT ok 22-still sel:video; frames: kept/enyo-hw-shot-cpu-a_.jpg, kept/enyo-hw-shot-cpu-b_.jpg | cavekit-youtube-acceleration.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (601815/575969350) jihad (start) running, process 7242
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (601820/842987274) jihad-mochi (start) running, process 14213
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (601825/915942682) jihad-mojo (start) running, process 9340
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
DEVICE ok overall: 2% of /tmp used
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

### enyo / hw-fullscreen — fail

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4&fs=1: connected at +2 s, load done at +11 s, 12 content frames at +11 s; the GPU path, frames off the main thread (t
    WAIT ok 14-text st = [playing]
    WAIT ok 15-log: [jihad-omx] open: executing, 491 ms in all
    WAIT ok 17-text info = [size=640x360 t=6.833 dur=30.02 rs=4 frames=208/58 first=2410ms painted=86 decoded=211 stall=16 ok EV waiting@0.00+642 resize@0.00+1640 loadedmetadata@0.00+1640 canplay@0.00+2300 playing@0.00+2300 fson+8774]
    WAIT ok 18-log: [jihad-bs] the page's full screen entered: the card told (page-fullscreen 1)
    WAIT ok 19-settled: the card's scroll 0 0
    WAIT ok 22-line: [jihad-bs] emitGeometry contentSize=1024x768 win=1024x768 mZoom=1.0449
    WAIT ok 23-settled: the card's scroll 0 0
    WAIT ok 25-text st = [playing]
    WAIT ok 27-line: [jihad-bs] emitGeometry contentSize=768x1024 win=768x1024 mZoom=0.7500
    WAIT ok 28-settled: the card's scroll 0 0
    WAIT ok 29-text info = [size=640x360 t=16.400 dur=30.02 rs=4 frames=499/142 first=2410ms painted=183 decoded=501 stall=102 ok EV waiting@0.00+642 resize@0.00+1640 loadedmetadata@0.00+1640 canplay@0.00+2300 playing@0.00+2300 fson+8774]
    WAIT ok 30-text st = [playing]
    CHECK FAIL 32-wait-text: info never read fsoff within the bound
    CHECK FAIL 33-wait-log: no line the page.s full screen left in the daemon log within the bound
    WAIT ok 34-settled: the card's scroll 0 0
    CHECK FAIL 36-wait-text: st never read playing within the bound
    CHECK ok 37-url: load done uri=http://192.168.1.245:8078/jihad-hwvideo.html?<30 bytes>
    CHECK ok 38-quiet: no line FATAL SIGNAL for 3 s

### enyo / sw-fullscreen — fail

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4&fs=1: connected at +2 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the 
    WAIT ok 14-text st = [playing]
    WAIT ok 16-text info = [size=640x360 t=4.630 dur=30.02 rs=4 frames=144/113 first=1122ms painted=9 decoded=67 stall=4 ok EV waiting@0.00+412 resize@0.00+868 loadedmetadata@0.00+872 canplay@0.00+988 playing@0.00+988 fson+5144]
    WAIT ok 17-log: [jihad-bs] the page's full screen entered: the card told (page-fullscreen 1)
    WAIT ok 18-settled: the card's scroll 0 0
    WAIT ok 21-line: [jihad-bs] emitGeometry contentSize=1024x768 win=1024x768 mZoom=1.0449
    WAIT ok 22-settled: the card's scroll 0 0
    WAIT ok 24-text st = [playing]
    WAIT ok 26-line: [jihad-bs] emitGeometry contentSize=768x1024 win=768x1024 mZoom=0.7500
    WAIT ok 27-settled: the card's scroll 0 0
    WAIT ok 28-text info = [size=640x360 t=13.893 dur=30.02 rs=4 frames=423/310 first=1122ms painted=56 decoded=279 stall=200 ok EV waiting@0.00+412 resize@0.00+868 loadedmetadata@0.00+872 canplay@0.00+988 playing@0.00+988 fson+5144]
    WAIT ok 29-text st = [playing]
    CHECK FAIL 31-wait-text: info never read fsoff within the bound
    CHECK FAIL 32-wait-log: no line the page.s full screen left in the daemon log within the bound
    WAIT ok 33-settled: the card's scroll 0 0
    CHECK FAIL 35-wait-text: st never read playing within the bound
    CHECK ok 36-url: load done uri=http://192.168.1.245:8078/jihad-hwvideo.html?<30 bytes>
    CHECK ok 37-quiet: no line FATAL SIGNAL for 3 s

### enyo / hw-fullscreen-pinched — fail

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4&fs=1: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the 
    WAIT ok 15-text st = [playing]
    WAIT ok 16-log: [jihad-omx] open: executing, 418 ms in all
    WAIT ok 18-settled: the card's scroll 196 111
    CHECK FAIL 19-tap: the tap on fs reached no clickAt
    CHECK FAIL 20-wait-text: info never read fson within the bound
    CHECK FAIL 21-wait-log: no line the page.s full screen entered in the daemon log within the bound
    WAIT ok 22-settled: the card's scroll 196 111
    WAIT ok 25-line: [jihad-bs] emitGeometry contentSize=1024x686 win=1024x686 mZoom=1.3044
    WAIT ok 26-settled: the card's scroll 196 111
    CHECK FAIL 28-wait-text: st never read playing within the bound
    WAIT ok 30-line: [jihad-bs] emitGeometry contentSize=768x942 win=768x942 mZoom=1.3044
    WAIT ok 31-settled: the card's scroll 179 19
    CHECK FAIL 32-wait-text: info never read  t=1 within the bound
    CHECK FAIL 33-wait-text: st never read playing within the bound
    CHECK FAIL 35-wait-text: info never read fsoff within the bound
    CHECK FAIL 36-wait-log: no line the page.s full screen left in the daemon log within the bound
    WAIT ok 37-settled: the card's scroll 179 19
    CHECK FAIL 39-wait-text: st never read playing within the bound
    CHECK ok 40-url: load done uri=http://192.168.1.245:8078/jihad-hwvideo.html?<30 bytes>
    CHECK ok 41-quiet: no line FATAL SIGNAL for 3 s

### mochi / hw-fullscreen — fail

    mochi card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4&fs=1: connected at +3 s, load done at +11 s, 11 content frames at +11 s; the GPU path, frames off the main thread (
    WAIT ok 14-text st = [playing]
    WAIT ok 15-log: [jihad-omx] open: executing, 670 ms in all
    WAIT ok 17-text info = [size=640x360 t=5.525 dur=30.02 rs=4 frames=169/31 first=2706ms painted=80 decoded=172 stall=120 ok EV waiting@0.00+254 resize@0.00+1686 loadedmetadata@0.00+1694 canplay@0.00+2416 playing@0.00+2416 fson+7152]
    WAIT ok 18-log: [jihad-bs] the page's full screen entered: the card told (page-fullscreen 1)
    WAIT ok 19-settled: the card's scroll 0 0
    WAIT ok 22-line: [jihad-bs] emitGeometry contentSize=1024x768 win=1024x768 mZoom=1.0449
    WAIT ok 23-settled: the card's scroll 0 0
    WAIT ok 25-text st = [playing]
    WAIT ok 27-line: [jihad-bs] emitGeometry contentSize=768x1024 win=768x1024 mZoom=0.7500
    WAIT ok 28-settled: the card's scroll 0 0
    WAIT ok 29-text info = [size=640x360 t=15.461 dur=30.02 rs=4 frames=469/110 first=2706ms painted=184 decoded=472 stall=126 ok EV waiting@0.00+254 resize@0.00+1686 loadedmetadata@0.00+1694 canplay@0.00+2416 playing@0.00+2416 fson+7152]
    WAIT ok 30-text st = [playing]
    CHECK FAIL 32-wait-text: info never read fsoff within the bound
    CHECK FAIL 33-wait-log: no line the page.s full screen left in the daemon log within the bound
    WAIT ok 34-settled: the card's scroll 0 0
    CHECK FAIL 36-wait-text: st never read playing within the bound
    CHECK ok 37-url: load done uri=http://192.168.1.245:8078/jihad-hwvideo.html?<30 bytes>
    CHECK ok 38-quiet: no line FATAL SIGNAL for 3 s

### mochi / sw-fullscreen — fail

    mochi card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4&fs=1: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the
    WAIT ok 14-text st = [playing]
    WAIT ok 16-text info = [size=640x360 t=5.875 dur=30.02 rs=4 frames=179/93 first=1308ms painted=49 decoded=179 stall=142 ok EV waiting@0.00+156 resize@0.00+816 loadedmetadata@0.00+816 canplay@0.00+986 playing@0.00+1008 fson+5982]
    WAIT ok 17-log: [jihad-bs] the page's full screen entered: the card told (page-fullscreen 1)
    WAIT ok 18-settled: the card's scroll 0 0
    WAIT ok 21-line: [jihad-bs] emitGeometry contentSize=1024x768 win=1024x768 mZoom=1.0449
    WAIT ok 22-settled: the card's scroll 0 0
    WAIT ok 24-text st = [playing]
    WAIT ok 26-line: [jihad-bs] emitGeometry contentSize=768x1024 win=768x1024 mZoom=0.7500
    WAIT ok 27-settled: the card's scroll 0 0
    WAIT ok 28-text info = [size=640x360 t=14.625 dur=30.02 rs=4 frames=441/268 first=1308ms painted=92 decoded=442 stall=142 ok EV waiting@0.00+156 resize@0.00+816 loadedmetadata@0.00+816 canplay@0.00+986 playing@0.00+1008 fson+5982]
    WAIT ok 29-text st = [playing]
    CHECK FAIL 31-wait-text: info never read fsoff within the bound
    CHECK FAIL 32-wait-log: no line the page.s full screen left in the daemon log within the bound
    WAIT ok 33-settled: the card's scroll 0 0
    CHECK FAIL 35-wait-text: st never read playing within the bound
    CHECK ok 36-url: load done uri=http://192.168.1.245:8078/jihad-hwvideo.html?<30 bytes>
    CHECK ok 37-quiet: no line FATAL SIGNAL for 3 s

### mochi / hw-fullscreen-pinched — fail

    mochi card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4&fs=1: connected at +2 s, load done at +9 s, 21 content frames at +9 s; the GPU path, frames off the main thread (th
    WAIT ok 17-text st = [playing]
    WAIT ok 18-log: [jihad-omx] open: executing, 490 ms in all
    WAIT ok 20-settled: the card's scroll 42 62
    WAIT ok 22-text info = [size=640x360 t=10.056 dur=30.02 rs=4 frames=317/56 first=1768ms painted=132 decoded=320 stall=400 ok EV waiting@0.00+294 resize@0.00+798 loadedmetadata@0.00+800 canplay@0.00+1586 playing@0.00+1586 fson+11862]
    WAIT ok 23-log: [jihad-bs] the page's full screen entered: the card told (page-fullscreen 1)
    WAIT ok 24-settled: the card's scroll 42 62
    WAIT ok 27-line: [jihad-bs] emitGeometry contentSize=1024x768 win=1024x768 mZoom=1.0036
    WAIT ok 28-settled: the card's scroll 2 3
    WAIT ok 30-text st = [playing]
    WAIT ok 32-line: [jihad-bs] emitGeometry contentSize=768x1024 win=768x1024 mZoom=1.0036
    WAIT ok 33-settled: the card's scroll 2 0
    CHECK FAIL 34-wait-text: info never read  t=1 within the bound
    CHECK FAIL 35-wait-text: st never read playing within the bound
    WAIT ok 37-settled: the card's scroll 2 0
    WAIT ok 39-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=899/246 first=1768ms painted=298 decoded=900 stall=400 ok EV waiting@0.00+294 resize@0.00+798 loadedmetadata@0.00+800 canplay@0.00+1586 playing@0.00+1586 fson+11862 pause@30.02+32082 ended@30.02+32084 fsoff+56836]
    WAIT ok 40-log: [jihad-bs] the page's full screen left: the card told (page-fullscreen 0)
    WAIT ok 41-settled: the card's scroll 3 0
    CHECK FAIL 43-wait-text: st never read playing within the bound
    CHECK ok 44-url: load done uri=http://192.168.1.245:8078/jihad-hwvideo.html?<30 bytes>
    CHECK ok 45-quiet: no line FATAL SIGNAL for 3 s

### mojo / hw-fullscreen — pass

    mojo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4&fs=1: connected at +3 s, load done at +9 s, 16 content frames at +9 s; the GPU path, frames off the main thread (the
    WAIT ok 16-text st = [playing]
    WAIT ok 17-log: [jihad-omx] open: executing, 488 ms in all
    WAIT ok 19-text info = [size=640x360 t=6.128 dur=30.02 rs=4 frames=190/5 first=2124ms painted=97 decoded=192 stall=280 ok EV waiting@0.00+458 resize@0.00+1324 loadedmetadata@0.00+1326 canplay@0.00+1978 playing@0.00+1978 fson+7328]
    WAIT ok 20-log: [jihad-bs] the page's full screen entered: the card told (page-fullscreen 1)
    WAIT ok 21-settled: the card's scroll 0 0
    WAIT ok 24-line: [jihad-bs] emitGeometry contentSize=1024x768 win=1024x768 mZoom=1.0449
    WAIT ok 25-settled: the card's scroll 0 0
    WAIT ok 27-text st = [playing]
    WAIT ok 29-line: [jihad-bs] emitGeometry contentSize=768x1024 win=768x1024 mZoom=0.7500
    WAIT ok 30-settled: the card's scroll 0 0
    WAIT ok 31-text info = [size=640x360 t=16.067 dur=30.02 rs=4 frames=486/44 first=2124ms painted=209 decoded=489 stall=280 ok EV waiting@0.00+458 resize@0.00+1324 loadedmetadata@0.00+1326 canplay@0.00+1978 playing@0.00+1978 fson+7328]
    WAIT ok 32-text st = [playing]
    WAIT ok 34-settled: the card's scroll 0 0
    WAIT ok 36-text info = [size=640x360 t=20.075 dur=30.02 rs=4 frames=604/59 first=2124ms painted=258 decoded=604 stall=280 ok EV waiting@0.00+458 resize@0.00+1324 loadedmetadata@0.00+1326 canplay@0.00+1978 playing@0.00+1978 fson+7328 fsoff+21618]
    WAIT ok 37-log: [jihad-bs] the page's full screen left: the card told (page-fullscreen 0)
    WAIT ok 38-settled: the card's scroll 0 0
    WAIT ok 40-text st = [playing]
    CHECK ok 41-url: load done uri=http://192.168.1.245:8078/jihad-hwvideo.html?<30 bytes>
    CHECK ok 42-quiet: no line FATAL SIGNAL for 3 s

### mojo / sw-fullscreen — pass

    mojo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4&fs=1: connected at +3 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the 
    WAIT ok 16-text st = [playing]
    WAIT ok 18-text info = [size=640x360 t=4.762 dur=30.02 rs=4 frames=148/109 first=1218ms painted=16 decoded=87 stall=62 ok EV waiting@0.00+324 resize@0.00+1016 loadedmetadata@0.00+1016 canplay@0.00+1112 playing@0.00+1112 fson+5956]
    WAIT ok 19-log: [jihad-bs] the page's full screen entered: the card told (page-fullscreen 1)
    WAIT ok 20-settled: the card's scroll 0 0
    WAIT ok 23-line: [jihad-bs] emitGeometry contentSize=1024x768 win=1024x768 mZoom=1.0449
    WAIT ok 24-settled: the card's scroll 0 0
    WAIT ok 26-text st = [playing]
    WAIT ok 28-line: [jihad-bs] emitGeometry contentSize=768x1024 win=768x1024 mZoom=0.7500
    WAIT ok 29-settled: the card's scroll 0 0
    WAIT ok 30-text info = [size=640x360 t=13.573 dur=30.02 rs=4 frames=423/312 first=1218ms painted=44 decoded=226 stall=62 ok EV waiting@0.00+324 resize@0.00+1016 loadedmetadata@0.00+1016 canplay@0.00+1112 playing@0.00+1112 fson+5956]
    WAIT ok 31-text st = [playing]
    WAIT ok 33-settled: the card's scroll 0 0
    WAIT ok 35-text info = [size=640x360 t=17.301 dur=30.02 rs=4 frames=517/349 first=1218ms painted=74 decoded=309 stall=62 ok EV waiting@0.00+324 resize@0.00+1016 loadedmetadata@0.00+1016 canplay@0.00+1112 playing@0.00+1112 fson+5956 fsoff+17812]
    WAIT ok 36-log: [jihad-bs] the page's full screen left: the card told (page-fullscreen 0)
    WAIT ok 37-settled: the card's scroll 0 0
    WAIT ok 39-text st = [playing]
    CHECK ok 40-url: load done uri=http://192.168.1.245:8078/jihad-hwvideo.html?<30 bytes>
    CHECK ok 41-quiet: no line FATAL SIGNAL for 3 s

### mojo / hw-fullscreen-pinched — pass

    mojo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4&fs=1&loop=1: connected at +3 s, load done at +8 s, 18 content frames at +8 s; the GPU path, frames off the main thre
    WAIT ok 17-text st = [playing]
    WAIT ok 18-log: [jihad-omx] open: executing, 525 ms in all
    WAIT ok 20-settled: the card's scroll 42 18
    WAIT ok 22-text info = [size=640x360 t=12.146 dur=30.02 rs=4 frames=368/37 first=1528ms painted=167 decoded=372 stall=148 ok EV waiting@0.00+172 resize@0.00+816 loadedmetadata@0.00+816 canplay@0.00+1326 playing@0.00+1326 fson+12538]
    WAIT ok 23-log: [jihad-bs] the page's full screen entered: the card told (page-fullscreen 1)
    WAIT ok 24-settled: the card's scroll 42 18
    WAIT ok 27-line: [jihad-bs] emitGeometry contentSize=1024x768 win=1024x768 mZoom=1.0026
    WAIT ok 28-settled: the card's scroll 3 2
    WAIT ok 30-text st = [playing]
    WAIT ok 32-line: [jihad-bs] emitGeometry contentSize=768x1024 win=768x1024 mZoom=1.0026
    WAIT ok 33-settled: the card's scroll 3 0
    WAIT ok 34-text info = [size=640x360 t=1.864 dur=30.02 rs=4 frames=958/218 first=1528ms painted=346 decoded=962 stall=240 ok EV resize@0.00+816 loadedmetadata@0.00+816 canplay@0.00+1326 playing@0.00+1326 fson+12538 waiting@0.00+31968 seeking@0.00+31968 canplay@0.00+32624 playing@0.00+32626 seeked@0.00+32698]
    WAIT ok 35-text st = [playing]
    WAIT ok 37-settled: the card's scroll 3 0
    WAIT ok 39-text info = [size=640x360 t=5.573 dur=30.02 rs=4 frames=1070/218 first=1528ms painted=386 decoded=1073 stall=240 ok EV loadedmetadata@0.00+816 canplay@0.00+1326 playing@0.00+1326 fson+12538 waiting@0.00+31968 seeking@0.00+31968 canplay@0.00+32624 playing@0.00+32626 seeked@0.00+32698 fsoff+37978]
    WAIT ok 40-log: [jihad-bs] the page's full screen left: the card told (page-fullscreen 0)
    WAIT ok 41-settled: the card's scroll 2 0
    WAIT ok 43-text st = [playing]
    CHECK ok 44-url: load done uri=http://192.168.1.245:8078/jihad-hwvideo.html?<37 bytes>
    CHECK ok 45-quiet: no line FATAL SIGNAL for 3 s

### enyo / hw-play-480-high — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-480-high.mp4: connected at +2 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 10-text st = [playing]
    WAIT ok 11-log: [jihad-omx] open: executing, 475 ms in all
    WAIT ok 12-text st = [ended]
    WAIT ok 13-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/161 first=1660ms painted=558 decoded=825 stall=104 ok EV waiting@0.00+108 resize@0.00+1082 loadedmetadata@0.00+1082 canplay@0.00+1704 playing@0.00+1704 pause@30.02+32314 ended@30.02+32314]
    WAIT ok 14-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/161 first=1660ms painted=558 decoded=825 stall=104 ok EV waiting@0.00+108 resize@0.00+1082 loadedmetadata@0.00+1082 canplay@0.00+1704 playing@0.00+1704 pause@30.02+32314 ended@30.02+32314]

### enyo / hw-play-480-high-cpu — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-480-high.mp4: connected at +2 s, load done at +8 s, 15 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 12-text st = [playing]
    WAIT ok 13-log: [jihad-omx] open: executing, 495 ms in all
    WAIT ok 14-text st = [ended]
    WAIT ok 15-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/167 first=1698ms painted=606 decoded=830 stall=130 ok EV waiting@0.00+322 resize@0.00+928 loadedmetadata@0.00+938 canplay@0.00+1562 playing@0.00+1566 pause@30.02+32120 ended@30.02+32120]
    WAIT ok 16-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/167 first=1698ms painted=606 decoded=830 stall=130 ok EV waiting@0.00+322 resize@0.00+928 loadedmetadata@0.00+938 canplay@0.00+1562 playing@0.00+1566 pause@30.02+32120 ended@30.02+32120]

### enyo / hw-play-360-main — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +2 s, load done at +8 s, 14 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 10-text st = [playing]
    WAIT ok 11-log: [jihad-omx] open: executing, 503 ms in all
    WAIT ok 12-text st = [ended]
    WAIT ok 13-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=899/52 first=1270ms painted=664 decoded=900 stall=184 ok EV waiting@0.00+138 resize@0.00+526 loadedmetadata@0.00+526 canplay@0.00+1152 playing@0.00+1152 pause@30.02+31664 ended@30.02+31666]
    WAIT ok 14-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=899/52 first=1270ms painted=664 decoded=900 stall=184 ok EV waiting@0.00+138 resize@0.00+526 loadedmetadata@0.00+526 canplay@0.00+1152 playing@0.00+1152 pause@30.02+31664 ended@30.02+31666]

### enyo / hw-play-360-main-cpu — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +2 s, load done at +7 s, 11 content frames at +7 s; the GPU path, frames off the main thread (the expr
    WAIT ok 12-text st = [playing]
    WAIT ok 13-log: [jihad-omx] open: executing, 419 ms in all
    WAIT ok 14-text st = [ended]
    WAIT ok 15-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=899/36 first=1362ms painted=725 decoded=900 stall=72 ok EV waiting@0.00+174 resize@0.00+702 loadedmetadata@0.00+702 canplay@0.00+1118 playing@0.00+1120 pause@30.02+31630 ended@30.02+31632]
    WAIT ok 16-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=899/36 first=1362ms painted=725 decoded=900 stall=72 ok EV waiting@0.00+174 resize@0.00+702 loadedmetadata@0.00+702 canplay@0.00+1118 playing@0.00+1120 pause@30.02+31630 ended@30.02+31632]

### enyo / hw-play-720-high — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-720-high.mp4: connected at +2 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the expre
    WAIT ok 10-text st = [playing]
    WAIT ok 11-log: [jihad-omx] open: executing, 427 ms in all
    WAIT ok 12-text st = [ended]
    WAIT ok 13-text info = [size=1280x720 t=30.023 dur=30.02 rs=2 frames=901/452 first=1348ms painted=350 decoded=799 stall=84 ok EV waiting@0.00+186 resize@0.00+754 loadedmetadata@0.00+758 canplay@0.00+1230 playing@0.00+1230 pause@30.02+31752 ended@30.02+31752]
    WAIT ok 14-text info = [size=1280x720 t=30.023 dur=30.02 rs=2 frames=901/452 first=1348ms painted=350 decoded=799 stall=84 ok EV waiting@0.00+186 resize@0.00+754 loadedmetadata@0.00+758 canplay@0.00+1230 playing@0.00+1230 pause@30.02+31752 ended@30.02+31752]

### enyo / hw-play-720-high-cpu — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-720-high.mp4: connected at +2 s, load done at +8 s, 16 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 12-text st = [playing]
    WAIT ok 13-log: [jihad-omx] open: executing, 462 ms in all
    WAIT ok 14-text st = [ended]
    WAIT ok 15-text info = [size=1280x720 t=30.023 dur=30.02 rs=2 frames=900/325 first=1404ms painted=456 decoded=806 stall=116 ok EV waiting@0.00+112 resize@0.00+576 loadedmetadata@0.00+578 canplay@0.00+1170 playing@0.00+1170 pause@30.02+31912 ended@30.02+31914]
    WAIT ok 16-text info = [size=1280x720 t=30.023 dur=30.02 rs=2 frames=900/325 first=1404ms painted=456 decoded=806 stall=116 ok EV waiting@0.00+112 resize@0.00+576 loadedmetadata@0.00+578 canplay@0.00+1170 playing@0.00+1170 pause@30.02+31912 ended@30.02+31914]

### enyo / sw-play-480-high — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-480-high.mp4: connected at +2 s, load done at +7 s, 9 content frames at +7 s; the GPU path, frames off the main thread (the expre
    WAIT ok 10-text st = [playing]
    WAIT ok 11-text st = [ended]
    WAIT ok 12-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=898/696 first=1094ms painted=183 decoded=802 stall=80 ok EV waiting@0.00+100 resize@0.00+690 loadedmetadata@0.00+690 canplay@0.00+896 playing@0.00+898 pause@30.02+31338 ended@30.02+31338]
    WAIT ok 13-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=898/696 first=1094ms painted=183 decoded=802 stall=80 ok EV waiting@0.00+100 resize@0.00+690 loadedmetadata@0.00+690 canplay@0.00+896 playing@0.00+898 pause@30.02+31338 ended@30.02+31338]

### enyo / sw-play-480-high-cpu — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-480-high.mp4: connected at +2 s, load done at +8 s, 15 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 12-text st = [playing]
    WAIT ok 13-text st = [ended]
    WAIT ok 14-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=898/499 first=1264ms painted=324 decoded=806 stall=56 ok EV waiting@0.00+100 resize@0.00+798 loadedmetadata@0.00+836 canplay@0.00+1106 playing@0.00+1106 pause@30.02+31308 ended@30.02+31310]
    WAIT ok 15-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=898/499 first=1264ms painted=324 decoded=806 stall=56 ok EV waiting@0.00+100 resize@0.00+798 loadedmetadata@0.00+836 canplay@0.00+1106 playing@0.00+1106 pause@30.02+31308 ended@30.02+31310]

### enyo / hw-shot-gpu — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-480-high.mp4: connected at +2 s, load done at +8 s, 19 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 11-text st = [playing]
    WAIT ok 12-log: [jihad-omx] open: executing, 456 ms in all
    WAIT ok 14-text cap = [cap t=3.300 854x480 sum=157948477 grid=a0090453ac0153ff02fcf9083d02f5bd08c7bf61ba19fee5fe000053ab073edd42cfc23f0502fba706f6a758fb1bffd6c241083dc12d53fe05ffff020304faa30cf9aa56fe01fffffc030053ac0153ff02ffff020202fba900fdaa56fe01fffffe00005ba40a5bf70affff020202fba900fda956fe01fffffe0000a45b52a2b150ffff020202fb8140de7e80e001fffffe0000a45b52a2b150ffff020202fb8836e3847ae501fffffe00005ba30a5bf70affff020]
    WAIT ok 15-settled: the card's scroll 0 0
    WAIT ok 16-still sel:video
    WAIT ok 19-text cap = [cap t=14.967 854x480 sum=155874676 grid=a10a0453ac0153ff02ffff020202fba900fdc350d83bfbbbfe000053ac0153ff02ffff022203f8c005d3a861d601fffffe000053ac013eee22c5bf451a02fba406fbaa56fe01ffffe020023dc12853f925ffff020202fba707faaa56fe01ffffe6240153ac0253ff02ffff020202fba900fda956fe01fffffe000059a60758fa07ffff020302fb8140de7f80e101fffffe000059a60758fa07ffff020202fb8836e2857ae401fffffe000053ac0153ff02ffff02]
    WAIT ok 20-settled: the card's scroll 0 0
    WAIT ok 21-still sel:video

### enyo / hw-shot-cpu — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-480-high.mp4: connected at +3 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 12-text st = [playing]
    WAIT ok 13-log: [jihad-omx] open: executing, 474 ms in all
    WAIT ok 15-text cap = [cap t=3.300 854x480 sum=157948477 grid=a0090453ac0153ff02fcf9083d02f5bd08c7bf61ba19fee5fe000053ab073edd42cfc23f0502fba706f6a758fb1bffd6c241083dc12d53fe05ffff020304faa30cf9aa56fe01fffffc030053ac0153ff02ffff020202fba900fdaa56fe01fffffe00005ba40a5bf70affff020202fba900fda956fe01fffffe0000a45b52a2b150ffff020202fb8140de7e80e001fffffe0000a45b52a2b150ffff020202fb8836e3847ae501fffffe00005ba30a5bf70affff020]
    WAIT ok 16-settled: the card's scroll 0 0
    WAIT ok 17-still sel:video
    WAIT ok 20-text cap = [cap t=14.967 854x480 sum=155874676 grid=a10a0453ac0153ff02ffff020202fba900fdc350d83bfbbbfe000053ac0153ff02ffff022203f8c005d3a861d601fffffe000053ac013eee22c5bf451a02fba406fbaa56fe01ffffe020023dc12853f925ffff020202fba707faaa56fe01ffffe6240153ac0253ff02ffff020202fba900fda956fe01fffffe000059a60758fa07ffff020302fb8140de7f80e101fffffe000059a60758fa07ffff020202fb8836e2857ae401fffffe000053ac0153ff02ffff02]
    WAIT ok 21-settled: the card's scroll 0 0
    WAIT ok 22-still sel:video

