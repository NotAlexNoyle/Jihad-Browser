# Finger suite report — 2026-12-06T07:54:19

First run 2026-12-06T07:50:50; runs marked (rerun) were run again by `--merge`, and the device-check below is the last run's.

Shells: enyo. Scripts: 1. 309 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | hw-play-480-high | **pass** | 5 ok, 0 failed | WAIT ok 14-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/147 first=1970ms painted=562 decoded=820 stall=82 ok EV waiting@0.00+386 resize@0.00+792 loadedmetadata@0.00+794 canplay@0.00+1734 playing@0.00+1734 pause@30.02+32068 ended@30.02+32068] | cavekit-youtube-acceleration.md R1 |
| enyo | hw-play-360-main (rerun) | **pass** | 5 ok, 0 failed | WAIT ok 14-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=899/29 first=1614ms painted=686 decoded=900 stall=126 ok EV waiting@0.00+168 resize@0.00+792 loadedmetadata@0.00+794 canplay@0.00+1486 playing@0.00+1486 pause@30.02+31874 ended@30.02+31876] | cavekit-youtube-acceleration.md R1 |
| enyo | hw-play-720-high (rerun) | **pass** | 5 ok, 0 failed | WAIT ok 14-text info = [size=1280x720 t=30.023 dur=30.02 rs=2 frames=900/502 first=1544ms painted=306 decoded=800 stall=90 ok EV waiting@0.00+186 resize@0.00+844 loadedmetadata@0.00+844 canplay@0.00+1430 playing@0.00+1460 pause@30.02+31946 ended@30.02+31948] | cavekit-youtube-acceleration.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (591516/184021567) jihad (start) running, process 6317
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (591520/882738751) jihad-mochi (start) running, process 16173
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (591525/311408231) jihad-mojo (start) running, process 19954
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

### enyo / hw-play-480-high — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-480-high.mp4: connected at +2 s, load done at +9 s, 26 content frames at +9 s; the GPU path, frames off the main thread (the expr
    WAIT ok 10-text st = [playing]
    WAIT ok 11-log: [jihad-omx] open: executing, 662 ms in all
    WAIT ok 12-text st = [ended]
    WAIT ok 13-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/147 first=1970ms painted=562 decoded=820 stall=82 ok EV waiting@0.00+386 resize@0.00+792 loadedmetadata@0.00+794 canplay@0.00+1734 playing@0.00+1734 pause@30.02+32068 ended@30.02+32068]
    WAIT ok 14-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=900/147 first=1970ms painted=562 decoded=820 stall=82 ok EV waiting@0.00+386 resize@0.00+792 loadedmetadata@0.00+794 canplay@0.00+1734 playing@0.00+1734 pause@30.02+32068 ended@30.02+32068]

### enyo / hw-play-360-main — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +2 s, load done at +8 s, 38 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 10-text st = [playing]
    WAIT ok 11-log: [jihad-omx] open: executing, 502 ms in all
    WAIT ok 12-text st = [ended]
    WAIT ok 13-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=899/29 first=1614ms painted=686 decoded=900 stall=126 ok EV waiting@0.00+168 resize@0.00+792 loadedmetadata@0.00+794 canplay@0.00+1486 playing@0.00+1486 pause@30.02+31874 ended@30.02+31876]
    WAIT ok 14-text info = [size=640x360 t=30.023 dur=30.02 rs=2 frames=899/29 first=1614ms painted=686 decoded=900 stall=126 ok EV waiting@0.00+168 resize@0.00+792 loadedmetadata@0.00+794 canplay@0.00+1486 playing@0.00+1486 pause@30.02+31874 ended@30.02+31876]

### enyo / hw-play-720-high — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-720-high.mp4: connected at +2 s, load done at +8 s, 15 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 10-text st = [playing]
    WAIT ok 11-log: [jihad-omx] open: executing, 441 ms in all
    WAIT ok 12-text st = [ended]
    WAIT ok 13-text info = [size=1280x720 t=30.023 dur=30.02 rs=2 frames=900/502 first=1544ms painted=306 decoded=800 stall=90 ok EV waiting@0.00+186 resize@0.00+844 loadedmetadata@0.00+844 canplay@0.00+1430 playing@0.00+1460 pause@30.02+31946 ended@30.02+31948]
    WAIT ok 14-text info = [size=1280x720 t=30.023 dur=30.02 rs=2 frames=900/502 first=1544ms painted=306 decoded=800 stall=90 ok EV waiting@0.00+186 resize@0.00+844 loadedmetadata@0.00+844 canplay@0.00+1430 playing@0.00+1460 pause@30.02+31946 ended@30.02+31948]

