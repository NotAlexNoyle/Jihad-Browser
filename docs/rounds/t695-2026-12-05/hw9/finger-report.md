# Finger suite report — 2026-12-06T09:38:46

First run 2026-12-06T09:27:44; runs marked (rerun) were run again by `--merge`, and the device-check below is the last run's.

Shells: enyo. Scripts: 1. 823 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | hw-over | **pass** | 7 ok, 0 failed | CHECK ok 20-quiet: no line FATAL SIGNAL for 3 s; frames: kept/enyo-hw-over-rest_.jpg | cavekit-youtube-acceleration.md R1 |
| enyo | sw-over (rerun) | **pass** | 6 ok, 0 failed | CHECK ok 19-quiet: no line FATAL SIGNAL for 3 s; frames: kept/enyo-sw-over-rest_.jpg | cavekit-youtube-acceleration.md R1 |
| enyo | hw-round (rerun) | **pass** | 7 ok, 0 failed | CHECK ok 20-quiet: no line FATAL SIGNAL for 3 s; frames: kept/enyo-hw-round-rest_.jpg | cavekit-youtube-acceleration.md R1 |
| enyo | sw-round (rerun) | **pass** | 6 ok, 0 failed | CHECK ok 19-quiet: no line FATAL SIGNAL for 3 s; frames: kept/enyo-sw-round-rest_.jpg | cavekit-youtube-acceleration.md R1 |
| enyo | hw-rot (rerun) | **pass** | 7 ok, 0 failed | CHECK ok 20-quiet: no line FATAL SIGNAL for 3 s; frames: kept/enyo-hw-rot-rest_.jpg | cavekit-youtube-acceleration.md R1 |
| enyo | sw-rot (rerun) | **pass** | 6 ok, 0 failed | CHECK ok 19-quiet: no line FATAL SIGNAL for 3 s; frames: kept/enyo-sw-rot-rest_.jpg | cavekit-youtube-acceleration.md R1 |
| enyo | hw-tall (rerun) | **pass** | 16 ok, 0 failed | CHECK ok 36-quiet: no line FATAL SIGNAL for 3 s; frames: kept/enyo-hw-tall-rest_.jpg, kept/enyo-hw-tall-scrolled_.jpg, kept/enyo-hw-tall-zoomed_.jpg, kept/enyo-hw-tall-landscape_.jpg | cavekit-youtube-acceleration.md R1 |
| enyo | sw-tall (rerun) | **fail** | 13 ok, 2 failed | CHECK FAIL 23-wait-still: the region sel:video never held still / CHECK FAIL 28-wait-still: the region sel:video never held still; frames: kept/enyo-sw-tall-rest_.jpg, kept/enyo-sw-tall-scrolled_.jpg, kept/enyo-sw-tall-23-wait-still_.jpg, kept/enyo-sw-tall-zoomed_.jpg, kept/enyo-sw-tall-28-wait-still_.jpg, kept/enyo-sw-tall-landscape_.jpg | cavekit-youtube-acceleration.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (597851/422644784) jihad (start) running, process 25655
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (597856/345207894) jihad-mochi (start) running, process 31523
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (597861/900908634) jihad-mojo (start) running, process 5129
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

### enyo / hw-over — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4&over=1: connected at +2 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (t
    WAIT ok 11-text st = [playing]
    WAIT ok 12-log: [jihad-omx] open: executing, 450 ms in all
    WAIT ok 14-text cap = [cap t=3.300 640x360 sum=88450012 grid=780b0437ac0453ff02fbf60a4d00f4c20bb5c860a616fee9fe000059a50a36d454c0ae530600fda308f5aa56fa2ffebbb253093ac43c53fd09ffff020001fd9e0ff8ac53fe01fffff9080059a60153ff02ffff020000fda600fdac53fe01fffffe0000629d0a5cf60bffff020000fda500fdac53fd01fffffe0000a95751a3b051ffff020000fd813ce0817ddf01fffffe0000a95751a3b051ffff020000fd8832e58a74e601fffffe0000629d0a5cf60bffff0200]
    WAIT ok 15-settled: the card's scroll 0 0
    WAIT ok 16-still sel:video
    WAIT ok 19-text st = [playing]
    CHECK ok 20-quiet: no line FATAL SIGNAL for 3 s

### enyo / sw-over — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4&over=1: connected at +2 s, load done at +7 s, 12 content frames at +7 s; the GPU path, frames off the main thread (t
    WAIT ok 11-text st = [playing]
    WAIT ok 13-text cap = [cap t=3.300 640x360 sum=88450012 grid=780b0437ac0453ff02fbf60a4d00f4c20bb5c860a616fee9fe000059a50a36d454c0ae530600fda308f5aa56fa2ffebbb253093ac43c53fd09ffff020001fd9e0ff8ac53fe01fffff9080059a60153ff02ffff020000fda600fdac53fe01fffffe0000629d0a5cf60bffff020000fda500fdac53fd01fffffe0000a95751a3b051ffff020000fd813ce0817ddf01fffffe0000a95751a3b051ffff020000fd8832e58a74e601fffffe0000629d0a5cf60bffff0200]
    WAIT ok 14-settled: the card's scroll 0 0
    WAIT ok 15-still sel:video
    WAIT ok 18-text st = [playing]
    CHECK ok 19-quiet: no line FATAL SIGNAL for 3 s

### enyo / hw-round — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4&round=1: connected at +2 s, load done at +8 s, 31 content frames at +8 s; the GPU path, frames off the main thread (
    WAIT ok 11-text st = [playing]
    WAIT ok 12-log: [jihad-omx] open: executing, 425 ms in all
    WAIT ok 14-text cap = [cap t=3.300 640x360 sum=88450012 grid=780b0437ac0453ff02fbf60a4d00f4c20bb5c860a616fee9fe000059a50a36d454c0ae530600fda308f5aa56fa2ffebbb253093ac43c53fd09ffff020001fd9e0ff8ac53fe01fffff9080059a60153ff02ffff020000fda600fdac53fe01fffffe0000629d0a5cf60bffff020000fda500fdac53fd01fffffe0000a95751a3b051ffff020000fd813ce0817ddf01fffffe0000a95751a3b051ffff020000fd8832e58a74e601fffffe0000629d0a5cf60bffff0200]
    WAIT ok 15-settled: the card's scroll 0 0
    WAIT ok 16-still sel:video
    WAIT ok 19-text st = [playing]
    CHECK ok 20-quiet: no line FATAL SIGNAL for 3 s

### enyo / sw-round — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4&round=1: connected at +2 s, load done at +7 s, 9 content frames at +7 s; the GPU path, frames off the main thread (t
    WAIT ok 11-text st = [playing]
    WAIT ok 13-text cap = [cap t=3.300 640x360 sum=88450012 grid=780b0437ac0453ff02fbf60a4d00f4c20bb5c860a616fee9fe000059a50a36d454c0ae530600fda308f5aa56fa2ffebbb253093ac43c53fd09ffff020001fd9e0ff8ac53fe01fffff9080059a60153ff02ffff020000fda600fdac53fe01fffffe0000629d0a5cf60bffff020000fda500fdac53fd01fffffe0000a95751a3b051ffff020000fd813ce0817ddf01fffffe0000a95751a3b051ffff020000fd8832e58a74e601fffffe0000629d0a5cf60bffff0200]
    WAIT ok 14-settled: the card's scroll 0 0
    WAIT ok 15-still sel:video
    WAIT ok 18-text st = [playing]
    CHECK ok 19-quiet: no line FATAL SIGNAL for 3 s

### enyo / hw-rot — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4&rot=1: connected at +3 s, load done at +9 s, 34 content frames at +9 s; the GPU path, frames off the main thread (th
    WAIT ok 11-text st = [playing]
    WAIT ok 12-log: [jihad-omx] open: executing, 451 ms in all
    WAIT ok 14-text cap = [cap t=3.300 640x360 sum=88450012 grid=780b0437ac0453ff02fbf60a4d00f4c20bb5c860a616fee9fe000059a50a36d454c0ae530600fda308f5aa56fa2ffebbb253093ac43c53fd09ffff020001fd9e0ff8ac53fe01fffff9080059a60153ff02ffff020000fda600fdac53fe01fffffe0000629d0a5cf60bffff020000fda500fdac53fd01fffffe0000a95751a3b051ffff020000fd813ce0817ddf01fffffe0000a95751a3b051ffff020000fd8832e58a74e601fffffe0000629d0a5cf60bffff0200]
    WAIT ok 15-settled: the card's scroll 0 0
    WAIT ok 16-still sel:video
    WAIT ok 19-text st = [playing]
    CHECK ok 20-quiet: no line FATAL SIGNAL for 3 s

### enyo / sw-rot — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4&rot=1: connected at +2 s, load done at +8 s, 10 content frames at +8 s; the GPU path, frames off the main thread (th
    WAIT ok 11-text st = [playing]
    WAIT ok 13-text cap = [cap t=3.300 640x360 sum=88450012 grid=780b0437ac0453ff02fbf60a4d00f4c20bb5c860a616fee9fe000059a50a36d454c0ae530600fda308f5aa56fa2ffebbb253093ac43c53fd09ffff020001fd9e0ff8ac53fe01fffff9080059a60153ff02ffff020000fda600fdac53fe01fffffe0000629d0a5cf60bffff020000fda500fdac53fd01fffffe0000a95751a3b051ffff020000fd813ce0817ddf01fffffe0000a95751a3b051ffff020000fd8832e58a74e601fffffe0000629d0a5cf60bffff0200]
    WAIT ok 14-settled: the card's scroll 0 0
    WAIT ok 15-still sel:video
    WAIT ok 18-text st = [playing]
    CHECK ok 19-quiet: no line FATAL SIGNAL for 3 s

### enyo / hw-tall — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4&tall=1: connected at +2 s, load done at +7 s, 15 content frames at +7 s; the GPU path, frames off the main thread (t
    WAIT ok 11-text st = [playing]
    WAIT ok 12-log: [jihad-omx] open: executing, 492 ms in all
    WAIT ok 14-text cap = [cap t=3.300 640x360 sum=88450012 grid=780b0437ac0453ff02fbf60a4d00f4c20bb5c860a616fee9fe000059a50a36d454c0ae530600fda308f5aa56fa2ffebbb253093ac43c53fd09ffff020001fd9e0ff8ac53fe01fffff9080059a60153ff02ffff020000fda600fdac53fe01fffffe0000629d0a5cf60bffff020000fda500fdac53fd01fffffe0000a95751a3b051ffff020000fd813ce0817ddf01fffffe0000a95751a3b051ffff020000fd8832e58a74e601fffffe0000629d0a5cf60bffff0200]
    WAIT ok 15-settled: the card's scroll 0 0
    WAIT ok 16-still sel:video
    WAIT ok 19-settled: the card's scroll 0 300
    WAIT ok 20-still sel:video
    WAIT ok 23-settled: the card's scroll 0 197
    WAIT ok 24-still sel:video
    WAIT ok 27-line: [jihad-bs] emitGeometry contentSize=1024x2024 win=1024x686 mZoom=1.2005
    WAIT ok 28-settled: the card's scroll 0 197
    WAIT ok 29-still sel:video
    WAIT ok 32-line: [jihad-bs] emitGeometry contentSize=768x2024 win=768x686 mZoom=1.2005
    WAIT ok 33-settled: the card's scroll 0 197
    WAIT ok 35-text st = [playing]
    CHECK ok 36-quiet: no line FATAL SIGNAL for 3 s

### enyo / sw-tall — fail

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-360-main.mp4&tall=1: connected at +2 s, load done at +8 s, 15 content frames at +8 s; the GPU path, frames off the main thread (t
    WAIT ok 11-text st = [playing]
    WAIT ok 13-text cap = [cap t=3.300 640x360 sum=88450012 grid=780b0437ac0453ff02fbf60a4d00f4c20bb5c860a616fee9fe000059a50a36d454c0ae530600fda308f5aa56fa2ffebbb253093ac43c53fd09ffff020001fd9e0ff8ac53fe01fffff9080059a60153ff02ffff020000fda600fdac53fe01fffffe0000629d0a5cf60bffff020000fda500fdac53fd01fffffe0000a95751a3b051ffff020000fd813ce0817ddf01fffffe0000a95751a3b051ffff020000fd8832e58a74e601fffffe0000629d0a5cf60bffff0200]
    WAIT ok 14-settled: the card's scroll 0 0
    WAIT ok 15-still sel:video
    WAIT ok 18-settled: the card's scroll 0 300
    WAIT ok 19-still sel:video
    WAIT ok 22-settled: the card's scroll 164 436
    CHECK FAIL 23-wait-still: the region sel:video never held still
    WAIT ok 26-line: [jihad-bs] emitGeometry contentSize=1024x2024 win=1024x686 mZoom=1.1910
    WAIT ok 27-settled: the card's scroll 139 436
    CHECK FAIL 28-wait-still: the region sel:video never held still
    WAIT ok 31-line: [jihad-bs] emitGeometry contentSize=768x2024 win=768x686 mZoom=1.1910
    WAIT ok 32-settled: the card's scroll 123 436
    WAIT ok 34-text st = [playing]
    CHECK ok 35-quiet: no line FATAL SIGNAL for 3 s

