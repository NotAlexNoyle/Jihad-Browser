# Finger suite report — 2026-12-06T12:30:48

First run 2026-12-06T12:15:41; runs marked (rerun) were run again by `--merge`, and the device-check below is the last run's.

Shells: enyo, mochi, mojo. Scripts: 1. 1003 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | hw-fullscreen | **pass** | 19 ok, 0 failed | kernel keyboard: up; frames: kept/enyo-hw-fullscreen-full_.jpg, kept/enyo-hw-fullscreen-full-landscape_.jpg, kept/enyo-hw-fullscreen-after_.jpg | cavekit-youtube-acceleration.md R1 |
| mochi | hw-fullscreen (rerun) | **pass** | 19 ok, 0 failed | kernel keyboard: up; frames: kept/mochi-hw-fullscreen-full_.jpg, kept/mochi-hw-fullscreen-full-landscape_.jpg, kept/mochi-hw-fullscreen-after_.jpg | cavekit-youtube-acceleration.md R1 |
| mojo | hw-fullscreen (rerun) | **pass** | 19 ok, 0 failed | kernel keyboard: up; frames: kept/mojo-hw-fullscreen-full_.jpg, kept/mojo-hw-fullscreen-full-landscape_.jpg, kept/mojo-hw-fullscreen-after_.jpg | cavekit-youtube-acceleration.md R1 |
| enyo | hw-play-480-high-cpu (rerun) | **pass** | 5 ok, 0 failed | WAIT ok 16-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=899/86 first=1970ms painted=667 decoded=900 stall=90 ok EV waiting@0.00+202 resize@0.00+800 loadedmetadata@0.00+800 canplay@0.00+1384 playing@0.00+1384 pause@30.02+32076 ended@30.02+32076] | cavekit-youtube-acceleration.md R2 |
| enyo | hw-play-480-vp-cpu (rerun) | **pass** | 5 ok, 0 failed | WAIT ok 17-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/114 first=1346ms painted=684 decoded=822 stall=112 ok EV waiting@0.00+222 resize@0.00+608 loadedmetadata@0.00+608 canplay@0.00+1120 playing@0.00+1122 pause@30.02+31522 ended@30.02+31522] | cavekit-youtube-acceleration.md R2 |
| enyo | hw-play-480-vp (rerun) | **pass** | 5 ok, 0 failed | WAIT ok 16-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/190 first=1280ms painted=541 decoded=817 stall=102 ok EV waiting@0.00+126 resize@0.00+568 loadedmetadata@0.00+568 canplay@0.00+1198 playing@0.00+1210 pause@30.02+31522 ended@30.02+31524] | cavekit-youtube-acceleration.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (608103/413687390) jihad (start) running, process 15829
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (608108/305657760) jihad-mochi (start) running, process 18928
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (608115/324923388) jihad-mojo (start) running, process 27740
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

### enyo / hw-fullscreen — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4&fs=1&loop=1: connected at +2 s, load done at +10 s, 25 content frames at +10 s; the GPU path, frames off the main th
    WAIT ok 16-text st = [playing]
    WAIT ok 17-log: [jihad-omx] open: executing, 523 ms in all
    WAIT ok 19-text info = [size=640x360 t=7.901 dur=30.02 rs=4 frames=242/72 first=1890ms painted=102 decoded=245 stall=112 ok EV waiting@0.00+352 resize@0.00+1126 loadedmetadata@0.00+1126 canplay@0.00+1750 playing@0.00+1750 fson+9080]
    WAIT ok 20-log: [jihad-bs] the page's full screen entered: the card told (page-fullscreen 1)
    WAIT ok 21-settled: the card's scroll 0 0
    WAIT ok 24-line: [jihad-bs] emitGeometry contentSize=1024x768 win=1024x768 mZoom=1.0449
    WAIT ok 25-settled: the card's scroll 0 0
    WAIT ok 27-text st = [playing]
    WAIT ok 29-line: [jihad-bs] emitGeometry contentSize=768x768 win=768x768 mZoom=0.7500
    WAIT ok 30-settled: the card's scroll 0 0
    WAIT ok 31-text info = [size=640x360 t=17.711 dur=30.02 rs=4 frames=534/158 first=1890ms painted=196 decoded=534 stall=136 ok EV waiting@0.00+352 resize@0.00+1126 loadedmetadata@0.00+1126 canplay@0.00+1750 playing@0.00+1750 fson+9080]
    WAIT ok 32-text st = [playing]
    WAIT ok 34-settled: the card's scroll 0 0
    WAIT ok 36-text info = [size=640x360 t=21.678 dur=30.02 rs=4 frames=656/168 first=1890ms painted=250 decoded=657 stall=136 ok EV waiting@21.11+23978 canplay@21.11+23978 playing@21.11+23978 waiting@21.11+23978 canplay@21.11+23978 playing@21.11+23980 fsoff+24034 waiting@21.62+24948 canplay@21.68+24950 playing@21.68+24950]
    WAIT ok 37-log: [jihad-bs] the page's full screen left: the card told (page-fullscreen 0)
    WAIT ok 38-settled: the card's scroll 0 0
    WAIT ok 40-text st = [playing]
    CHECK ok 41-url: load done uri=http://192.168.1.245:8078/jihad-hwvideo.html?<37 bytes>
    CHECK ok 42-quiet: no line FATAL SIGNAL for 3 s

### mochi / hw-fullscreen — pass

    mochi card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4&fs=1&loop=1: connected at +3 s, load done at +10 s, 18 content frames at +10 s; the GPU path, frames off the main t
    WAIT ok 16-text st = [playing]
    WAIT ok 17-log: [jihad-omx] open: executing, 694 ms in all
    WAIT ok 19-text info = [size=640x360 t=7.684 dur=30.02 rs=4 frames=234/13 first=2292ms painted=119 decoded=236 stall=62 ok EV waiting@0.00+294 resize@0.00+1284 loadedmetadata@0.00+1284 canplay@0.00+1978 playing@0.00+1980 fson+8406]
    WAIT ok 20-log: [jihad-bs] the page's full screen entered: the card told (page-fullscreen 1)
    WAIT ok 21-settled: the card's scroll 0 0
    WAIT ok 24-line: [jihad-bs] emitGeometry contentSize=1024x768 win=1024x768 mZoom=1.0449
    WAIT ok 25-settled: the card's scroll 0 0
    WAIT ok 27-text st = [playing]
    WAIT ok 29-line: [jihad-bs] emitGeometry contentSize=768x1024 win=768x1024 mZoom=0.7500
    WAIT ok 30-settled: the card's scroll 0 0
    WAIT ok 31-text info = [size=640x360 t=19.012 dur=30.02 rs=4 frames=574/70 first=2292ms painted=249 decoded=577 stall=130 ok EV waiting@0.00+294 resize@0.00+1284 loadedmetadata@0.00+1284 canplay@0.00+1978 playing@0.00+1980 fson+8406]
    WAIT ok 32-text st = [playing]
    WAIT ok 34-settled: the card's scroll 0 0
    WAIT ok 36-text info = [size=640x360 t=22.525 dur=30.02 rs=4 frames=680/70 first=2292ms painted=297 decoded=684 stall=130 ok EV waiting@0.00+294 resize@0.00+1284 loadedmetadata@0.00+1284 canplay@0.00+1978 playing@0.00+1980 fson+8406 fsoff+24594]
    WAIT ok 37-log: [jihad-bs] the page's full screen left: the card told (page-fullscreen 0)
    WAIT ok 38-settled: the card's scroll 0 0
    WAIT ok 40-text st = [playing]
    CHECK ok 41-url: load done uri=http://192.168.1.245:8078/jihad-hwvideo.html?<37 bytes>
    CHECK ok 42-quiet: no line FATAL SIGNAL for 3 s

### mojo / hw-fullscreen — pass

    mojo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4&fs=1&loop=1: connected at +3 s, load done at +10 s, 18 content frames at +10 s; the GPU path, frames off the main th
    WAIT ok 16-text st = [playing]
    WAIT ok 17-log: [jihad-omx] open: executing, 542 ms in all
    WAIT ok 19-text info = [size=640x360 t=5.773 dur=30.02 rs=4 frames=178/6 first=2058ms painted=93 decoded=182 stall=554 ok EV waiting@0.00+332 resize@0.00+1272 loadedmetadata@0.00+1272 canplay@0.00+1820 playing@0.00+1820 fson+6672]
    WAIT ok 20-log: [jihad-bs] the page's full screen entered: the card told (page-fullscreen 1)
    WAIT ok 21-settled: the card's scroll 0 0
    WAIT ok 24-line: [jihad-bs] emitGeometry contentSize=1024x768 win=1024x768 mZoom=1.0449
    WAIT ok 25-settled: the card's scroll 0 0
    WAIT ok 27-text st = [playing]
    WAIT ok 29-line: [jihad-bs] emitGeometry contentSize=768x1024 win=768x1024 mZoom=0.7500
    WAIT ok 30-settled: the card's scroll 0 0
    WAIT ok 31-text info = [size=640x360 t=14.807 dur=30.02 rs=4 frames=447/85 first=2058ms painted=186 decoded=451 stall=554 ok EV waiting@0.00+332 resize@0.00+1272 loadedmetadata@0.00+1272 canplay@0.00+1820 playing@0.00+1820 fson+6672]
    WAIT ok 32-text st = [playing]
    WAIT ok 34-settled: the card's scroll 0 0
    WAIT ok 36-text info = [size=640x360 t=19.069 dur=30.02 rs=4 frames=576/91 first=2058ms painted=236 decoded=579 stall=554 ok EV waiting@0.00+332 resize@0.00+1272 loadedmetadata@0.00+1272 canplay@0.00+1820 playing@0.00+1820 fson+6672 fsoff+20634]
    WAIT ok 37-log: [jihad-bs] the page's full screen left: the card told (page-fullscreen 0)
    WAIT ok 38-settled: the card's scroll 0 0
    WAIT ok 40-text st = [playing]
    CHECK ok 41-url: load done uri=http://192.168.1.245:8078/jihad-hwvideo.html?<37 bytes>
    CHECK ok 42-quiet: no line FATAL SIGNAL for 3 s

### enyo / hw-play-480-high-cpu — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-480-high.mp4: connected at +2 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the expre
    WAIT ok 12-text st = [playing]
    WAIT ok 13-log: [jihad-omx] open: executing, 504 ms in all
    WAIT ok 14-text st = [ended]
    WAIT ok 15-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=899/86 first=1970ms painted=667 decoded=900 stall=90 ok EV waiting@0.00+202 resize@0.00+800 loadedmetadata@0.00+800 canplay@0.00+1384 playing@0.00+1384 pause@30.02+32076 ended@30.02+32076]
    WAIT ok 16-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=899/86 first=1970ms painted=667 decoded=900 stall=90 ok EV waiting@0.00+202 resize@0.00+800 loadedmetadata@0.00+800 canplay@0.00+1384 playing@0.00+1384 pause@30.02+32076 ended@30.02+32076]

### enyo / hw-play-480-vp-cpu — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-480-high.mp4&vp=1: connected at +1 s, load done at +7 s, 12 content frames at +7 s; the GPU path, frames off the main thread (the
    WAIT ok 13-text st = [playing]
    WAIT ok 14-log: [jihad-omx] open: executing, 461 ms in all
    WAIT ok 15-text st = [ended]
    WAIT ok 16-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/114 first=1346ms painted=684 decoded=822 stall=112 ok EV waiting@0.00+222 resize@0.00+608 loadedmetadata@0.00+608 canplay@0.00+1120 playing@0.00+1122 pause@30.02+31522 ended@30.02+31522]
    WAIT ok 17-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/114 first=1346ms painted=684 decoded=822 stall=112 ok EV waiting@0.00+222 resize@0.00+608 loadedmetadata@0.00+608 canplay@0.00+1120 playing@0.00+1122 pause@30.02+31522 ended@30.02+31522]

### enyo / hw-play-480-vp — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-480-high.mp4&vp=1: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the 
    WAIT ok 12-text st = [playing]
    WAIT ok 13-log: [jihad-omx] open: executing, 434 ms in all
    WAIT ok 14-text st = [ended]
    WAIT ok 15-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/190 first=1280ms painted=541 decoded=817 stall=102 ok EV waiting@0.00+126 resize@0.00+568 loadedmetadata@0.00+568 canplay@0.00+1198 playing@0.00+1210 pause@30.02+31522 ended@30.02+31524]
    WAIT ok 16-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/190 first=1280ms painted=541 decoded=817 stall=102 ok EV waiting@0.00+126 resize@0.00+568 loadedmetadata@0.00+568 canplay@0.00+1198 playing@0.00+1210 pause@30.02+31522 ended@30.02+31524]

