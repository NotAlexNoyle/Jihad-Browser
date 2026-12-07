# Finger suite report — 2026-12-06T13:42:26

First run 2026-12-06T13:29:28; runs marked (rerun) were run again by `--merge`, and the device-check below is the last run's.

Shells: enyo. Scripts: 1. 860 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | hw-rotate | **pass** | 2 ok, 0 failed | WAIT ok 11-settled: the card's scroll 0 0; frames: kept/enyo-hw-rotate-rows_.jpg | cavekit-gpu-rendering.md R3 |
| enyo | sw-rotate (rerun) | **pass** | 2 ok, 0 failed | WAIT ok 11-settled: the card's scroll 0 0; frames: kept/enyo-sw-rotate-rows_.jpg | cavekit-gpu-rendering.md R3 |
| enyo | hw-play-480-high (rerun) | **pass** | 5 ok, 0 failed | WAIT ok 14-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/157 first=1684ms painted=558 decoded=820 stall=176 ok EV waiting@0.00+252 resize@0.00+964 loadedmetadata@0.00+980 canplay@0.00+1534 playing@0.00+1534 pause@30.02+31982 ended@30.02+31982] | cavekit-youtube-acceleration.md R1 |
| enyo | hw-play-480-high-cpu (rerun) | **pass** | 5 ok, 0 failed | WAIT ok 16-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/155 first=1284ms painted=600 decoded=819 stall=138 ok EV waiting@0.00+148 resize@0.00+540 loadedmetadata@0.00+540 canplay@0.00+1158 playing@0.00+1158 pause@30.02+31544 ended@30.02+31544] | cavekit-youtube-acceleration.md R2 |
| enyo | hw-play-480-ov-cpu (rerun) | **pass** | 4 ok, 0 failed | WAIT ok 14-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/173 first=1532ms painted=615 decoded=823 stall=88 ok EV waiting@0.00+166 resize@0.00+682 loadedmetadata@0.00+682 canplay@0.00+1460 playing@0.00+1462 pause@30.02+31900 ended@30.02+31900] | cavekit-youtube-acceleration.md R2 |
| enyo | hw-play-480-ov-gpu (rerun) | **pass** | 4 ok, 0 failed | WAIT ok 14-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/163 first=1540ms painted=540 decoded=833 stall=120 ok EV waiting@0.00+346 resize@0.00+892 loadedmetadata@0.00+892 canplay@0.00+1548 playing@0.00+1548 pause@30.02+31856 ended@30.02+31856] | cavekit-youtube-acceleration.md R2 |
| enyo | hw-play-480-vp-ov-cpu (rerun) | **pass** | 4 ok, 0 failed | WAIT ok 14-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/125 first=2356ms painted=692 decoded=823 stall=94 ok EV waiting@0.00+916 resize@0.00+1634 loadedmetadata@0.00+1634 canplay@0.00+2208 playing@0.00+2216 pause@30.02+32694 ended@30.02+32694] | cavekit-youtube-acceleration.md R2 |
| enyo | hw-play-480-ov-verify (rerun) | **pass** | 4 ok, 0 failed | WAIT ok 14-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/42 first=4548ms painted=206 decoded=900 stall=658 ok EV waiting@0.00+374 resize@0.00+1724 loadedmetadata@0.00+1724 canplay@0.00+3568 playing@0.00+3568 pause@30.02+32836 ended@30.02+32838] | cavekit-youtube-acceleration.md R2 |
| enyo | hw-play-480-timeline (rerun) | **pass** | 4 ok, 0 failed | WAIT ok 14-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/148 first=1556ms painted=608 decoded=817 stall=130 ok EV waiting@0.00+146 resize@0.00+840 loadedmetadata@0.00+840 canplay@0.00+1238 playing@0.00+1238 pause@30.02+31816 ended@30.02+31816] | cavekit-youtube-acceleration.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (612398/550912040) jihad (start) running, process 21861
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (612403/189058410) jihad-mochi (start) running, process 31582
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (612408/840221521) jihad-mojo (start) running, process 32640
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

### enyo / hw-rotate — pass

    enyo card on http://192.168.1.245:8078/jihad-rotate.html: connected at +2 s, load done at +9 s, 12 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 10-text st = [ready]
    WAIT ok 11-settled: the card's scroll 0 0

### enyo / sw-rotate — pass

    enyo card on http://192.168.1.245:8078/jihad-rotate.html: connected at +2 s, load done at +9 s, 14 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_
    WAIT ok 10-text st = [ready]
    WAIT ok 11-settled: the card's scroll 0 0

### enyo / hw-play-480-high — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-480-high.mp4: connected at +2 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 10-text st = [playing]
    WAIT ok 11-log: [jihad-omx] open: executing, 502 ms in all
    WAIT ok 12-text st = [ended]
    WAIT ok 13-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/157 first=1684ms painted=558 decoded=820 stall=176 ok EV waiting@0.00+252 resize@0.00+964 loadedmetadata@0.00+980 canplay@0.00+1534 playing@0.00+1534 pause@30.02+31982 ended@30.02+31982]
    WAIT ok 14-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/157 first=1684ms painted=558 decoded=820 stall=176 ok EV waiting@0.00+252 resize@0.00+964 loadedmetadata@0.00+980 canplay@0.00+1534 playing@0.00+1534 pause@30.02+31982 ended@30.02+31982]

### enyo / hw-play-480-high-cpu — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-480-high.mp4: connected at +2 s, load done at +7 s, 9 content frames at +7 s; the GPU path, frames off the main thread (the expre
    WAIT ok 12-text st = [playing]
    WAIT ok 13-log: [jihad-omx] open: executing, 532 ms in all
    WAIT ok 14-text st = [ended]
    WAIT ok 15-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/155 first=1284ms painted=600 decoded=819 stall=138 ok EV waiting@0.00+148 resize@0.00+540 loadedmetadata@0.00+540 canplay@0.00+1158 playing@0.00+1158 pause@30.02+31544 ended@30.02+31544]
    WAIT ok 16-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/155 first=1284ms painted=600 decoded=819 stall=138 ok EV waiting@0.00+148 resize@0.00+540 loadedmetadata@0.00+540 canplay@0.00+1158 playing@0.00+1158 pause@30.02+31544 ended@30.02+31544]

### enyo / hw-play-480-ov-cpu — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-480-high.mp4: connected at +2 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 11-text st = [playing]
    WAIT ok 12-log: [jihad-omx] open: executing, 508 ms in all
    WAIT ok 13-text st = [ended]
    WAIT ok 14-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/173 first=1532ms painted=615 decoded=823 stall=88 ok EV waiting@0.00+166 resize@0.00+682 loadedmetadata@0.00+682 canplay@0.00+1460 playing@0.00+1462 pause@30.02+31900 ended@30.02+31900]

### enyo / hw-play-480-ov-gpu — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-480-high.mp4: connected at +2 s, load done at +9 s, 18 content frames at +9 s; the GPU path, frames off the main thread (the expr
    WAIT ok 11-text st = [playing]
    WAIT ok 12-log: [jihad-omx] open: executing, 435 ms in all
    WAIT ok 13-text st = [ended]
    WAIT ok 14-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/163 first=1540ms painted=540 decoded=833 stall=120 ok EV waiting@0.00+346 resize@0.00+892 loadedmetadata@0.00+892 canplay@0.00+1548 playing@0.00+1548 pause@30.02+31856 ended@30.02+31856]

### enyo / hw-play-480-vp-ov-cpu — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-480-high.mp4&vp=1: connected at +2 s, load done at +8 s, 16 content frames at +8 s; the GPU path, frames off the main thread (the
    WAIT ok 11-text st = [playing]
    WAIT ok 12-log: [jihad-omx] open: executing, 483 ms in all
    WAIT ok 13-text st = [ended]
    WAIT ok 14-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/125 first=2356ms painted=692 decoded=823 stall=94 ok EV waiting@0.00+916 resize@0.00+1634 loadedmetadata@0.00+1634 canplay@0.00+2208 playing@0.00+2216 pause@30.02+32694 ended@30.02+32694]

### enyo / hw-play-480-ov-verify — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-480-high.mp4: connected at +2 s, load done at +10 s, 15 content frames at +10 s; the GPU path, frames off the main thread (the ex
    WAIT ok 11-text st = [playing]
    WAIT ok 12-log: [jihad-omx] open: executing, 554 ms in all
    WAIT ok 13-text st = [ended]
    WAIT ok 14-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/42 first=4548ms painted=206 decoded=900 stall=658 ok EV waiting@0.00+374 resize@0.00+1724 loadedmetadata@0.00+1724 canplay@0.00+3568 playing@0.00+3568 pause@30.02+32836 ended@30.02+32838]

### enyo / hw-play-480-timeline — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-480-high.mp4: connected at +2 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the expre
    WAIT ok 11-text st = [playing]
    WAIT ok 12-log: [jihad-omx] open: executing, 419 ms in all
    WAIT ok 13-text st = [ended]
    WAIT ok 14-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/148 first=1556ms painted=608 decoded=817 stall=130 ok EV waiting@0.00+146 resize@0.00+840 loadedmetadata@0.00+840 canplay@0.00+1238 playing@0.00+1238 pause@30.02+31816 ended@30.02+31816]

