# Finger suite report — 2026-12-06T02:56:58

Shells: enyo. Scripts: 1. 89 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | sw-720-high | **pass** | 7 ok, 0 failed | WAIT ok 23-text info = [size=1280x720 t=30.023 dur=30.02 rs=2 frames=292/246 first=1466ms painted=31 decoded=227 EV seeked@3.30+9700 seeking@14.97+10648 canplay@14.97+12638 seeked@14.97+12638 seeking@25.00+13748 canplay@25.00+15570 seeked@25.00+15606 playing@25.00+16478 pause@30.02+22040 ended@30.02 | cavekit-youtube-acceleration.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (573658/944476730) jihad (start) running, process 25670
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (573663/192456137) jihad-mochi (start) running, process 11265
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (573668/238048432) jihad-mojo (start) running, process 12374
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

### enyo / sw-720-high — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-720-high.mp4: connected at +2 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off the main thread (the expr
    WAIT ok 13-text st = [playing]
    CHECK ok 14-quiet: no line [jihad-omx] open for 2 s
    WAIT ok 16-text cap = [cap t=3.300 1280x720 sum=355464580 grid=d4040256a90153ff02fdfb062900f9b605d8ba5bd117fee6fe000056a90545e82edfd62b0100fda704f9ab54fc0cffebd52c0547b81f53ff03ffff020001fda507faac53fe01fffffe010056a90153ff02ffff020000fda900fdac53fe01fffffe00005da2085af809ffff020000fda900fdac53fe01fffffe0000a45b4fa1b14fffff020000fd823fde817edf01fffffe0000a45b4fa1b14fffff020000fd833edf827ce001fffffe00005da2085af809ffff02]
    WAIT ok 18-text cap = [cap t=14.967 1280x720 sum=350774046 grid=d4050256a90153ff02ffff020000fda900fdbd4fe528fcd2fe000056a90153ff02ffff021501fcb903e1ab5be301fffffe000056a90144f417d8d42f1000fda504fcac53fe01ffffea150247b81b53fb1affff020000fda805fbac53fe01ffffef180156a90253ff02ffff020000fda900fdac53fe01fffffe000059a60556fc06ffff020000fd8140de817edf01fffffe000059a60556fc05ffff020000fd843cdf827ce001fffffe000056a90153ff02ffff0]
    WAIT ok 20-text cap = [cap t=25.000 1280x720 sum=350505662 grid=d4040256a90153ff02ffff020000fda900fdad53fd01fffffe000056a90153ff02ffff020000fda900fda857fc01fffffe000056a90153ff02ffff020000fda900fdac58f502fffefd070156a90153ff02ffff020000fda900fdab54fc01fffffc1e0058b80253ff03ffff020000fda900fdac53fe01fffffe000057a80246fe12d2f82c0005fd8141de817ede01fffffe000057a80254fe03ffff020203fd813ddf837ce001fffffe000056a90153ff02ffff0]
    WAIT ok 22-text st = [ended]
    WAIT ok 23-text info = [size=1280x720 t=30.023 dur=30.02 rs=2 frames=292/246 first=1466ms painted=31 decoded=227 EV seeked@3.30+9700 seeking@14.97+10648 canplay@14.97+12638 seeked@14.97+12638 seeking@25.00+13748 canplay@25.00+15570 seeked@25.00+15606 playing@25.00+16478 pause@30.02+22040 ended@30.02+22040]

