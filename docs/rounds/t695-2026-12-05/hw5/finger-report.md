# Finger suite report — 2026-12-06T06:46:04

First run 2026-12-06T06:40:03; runs marked (rerun) were run again by `--merge`, and the device-check below is the last run's.

Shells: enyo. Scripts: 1. 456 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | gb-behind (rerun) | **fail** | 8 ok, 1 failed | CHECK FAIL 14-wait-log: no line hardware given back in the daemon log within the bound; frames: kept/enyo-gb-behind-14-wait-log_.jpg | cavekit-youtube-acceleration.md R1 |
| enyo | gb-pause (rerun) | **pass** | 10 ok, 0 failed | WAIT ok 21-text cap = [cap t=14.967 640x360 sum=87310618 grid=780b0439ad0453ff02ffff020000fda600fdcc4ccd50f9a5fe000059a60253ff02ffff022901fbc606c6ac60c901fffffe000059a60239ea2db1ab5b1f00fd9f07fbac53fe01ffffd62b033ac53550f630ffff020000fda40afaac53fe01ffffdf2f0159a60253ff02ffff020000fda500fdac53fd01ff | cavekit-youtube-acceleration.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (587447/541826652) jihad (start) running, process 7405
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (587456/122064132) jihad-mochi (start) running, process 18960
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (587463/795816576) jihad-mojo (start) running, process 20067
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
DEVICE ok overall: 6% of /tmp used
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

### enyo / gb-behind — fail

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +2 s, load done at +20 s, 11 content frames at +20 s; the GPU path, frames off the main thread (the ex
    WAIT ok 9-text st = [playing]
    WAIT ok 10-log: [jihad-omx] open: executing, 1018 ms in all
    WAIT ok 11-text info = [size=640x360 t=3.394 dur=30.02 rs=4 frames=121/114 first=3694ms painted=4 decoded=51 stall=0 ok EV waiting@0.00+460 resize@0.00+2248 loadedmetadata@0.00+2250 canplay@0.00+3364 playing@0.00+3364]
    WAIT ok 13-log: [jihad-omx] give back: the video plays in a page that is not shown
    CHECK FAIL 14-wait-log: no line hardware given back in the daemon log within the bound
    WAIT ok 16-text st = [playing]
    WAIT ok 18-text cap = [cap t=16.451 640x360 sum=87413898 grid=7a0c0438ad0453ff02ffff020000fda600fda164f201fffffe000059a60153ff02ffff020000fda600fda262f401fffff1001b59a60153ff02ffff020000fda600fdaa55fb01fffff2003e946b306ee503ffff020000fda600fdac53fa01fffffe000059a60174d503f8f5020d1be2a500fdac53fd01fffffc000567981162ef12ffff020d3fbf5680bc6d91dc01fffffe000067981162ef12ffff020000fd8930e6727ee509aefdfe000059a60153ff02ffff020]
    WAIT ok 20-text cap = [cap t=14.967 640x360 sum=87310618 grid=780b0439ad0453ff02ffff020000fda600fdcc4ccd50f9a5fe000059a60253ff02ffff022901fbc606c6ac60c901fffffe000059a60239ea2db1ab5b1f00fd9f07fbac53fe01ffffd62b033ac53550f630ffff020000fda40afaac53fe01ffffdf2f0159a60253ff02ffff020000fda500fdac53fd01fffffe0000609f085af809ffff020000fd823ce0807fdd01fffffe0000609f085af809ffff020000fd8831e58a75e501fffffe000059a60153ff02ffff020]
    WAIT ok 22-text info = [size=640x360 t=17.990 dur=30.02 rs=4 frames=649/456 first=3694ms painted=14 decoded=385 stall=794 ok EV waiting@0.00+460 resize@0.00+2248 loadedmetadata@0.00+2250 canplay@0.00+3364 playing@0.00+3364 pause@14.97+26686 seeking@14.97+26804 canplay@14.97+28490 seeked@14.97+28490 playing@14.97+29546]

### enyo / gb-pause — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4: connected at +2 s, load done at +16 s, 19 content frames at +16 s; the GPU path, frames off the main thread (the ex
    WAIT ok 9-text st = [playing]
    WAIT ok 10-log: [jihad-omx] open: executing, 979 ms in all
    WAIT ok 11-text info = [size=640x360 t=3.002 dur=30.02 rs=4 frames=121/102 first=2474ms painted=8 decoded=42 stall=0 ok EV waiting@0.00+578 resize@0.00+1384 loadedmetadata@0.00+1386 canplay@0.00+2386 playing@0.00+2416]
    WAIT ok 13-text tm = [tm pause=14 ok]
    WAIT ok 14-log: [jihad-omx] give back: the video is paused
    WAIT ok 15-log: [jihad-omx] shutdown: closed and the hardware given back, 29 ms; 58 samples in, 46 pictures out
    WAIT ok 17-text tm = [tm play=2044 slow]
    WAIT ok 18-text info = [size=640x360 t=8.273 dur=30.02 rs=4 frames=261/132 first=2474ms painted=58 decoded=234 stall=2108 ok EV waiting@0.00+578 resize@0.00+1384 loadedmetadata@0.00+1386 canplay@0.00+2386 playing@0.00+2416 pause@3.58+6496 playing@3.62+11216]
    WAIT ok 19-text st = [playing]
    WAIT ok 21-text cap = [cap t=14.967 640x360 sum=87310618 grid=780b0439ad0453ff02ffff020000fda600fdcc4ccd50f9a5fe000059a60253ff02ffff022901fbc606c6ac60c901fffffe000059a60239ea2db1ab5b1f00fd9f07fbac53fe01ffffd62b033ac53550f630ffff020000fda40afaac53fe01ffffdf2f0159a60253ff02ffff020000fda500fdac53fd01fffffe0000609f085af809ffff020000fd823ce0807fdd01fffffe0000609f085af809ffff020000fd8831e58a75e501fffffe000059a60153ff02ffff020]

