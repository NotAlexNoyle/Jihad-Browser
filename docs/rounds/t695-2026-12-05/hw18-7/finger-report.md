# Finger suite report — 2026-12-06T14:25:58

Shells: enyo. Scripts: 1. 133 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | hw-play-480-sk400 | **pass** | 4 ok, 0 failed | WAIT ok 16-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=901/325 first=2026ms painted=407 decoded=813 stall=238 ok EV waiting@0.00+380 resize@0.00+1186 loadedmetadata@0.00+1186 canplay@0.00+1762 playing@0.00+1764 pause@30.02+32256 ended@30.02+32256] | cavekit-youtube-acceleration.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (615018/36174052) jihad (start) running, process 9601
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (615025/86392421) jihad-mochi (start) running, process 11024
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE FAIL job-mojo: (615031/574390049) jihad-mojo (stop) waiting
DEVICE FAIL daemons-mojo: 0 daemons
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
DEVICE FAIL tmp-dumps: /tmp/ua.png 
DEVICE ok volume-subscribers: none without its daemon
DEVICE FAIL media-scratch: /media/internal/.jihad-finger 
DEVICE FAIL overall: 2% of /tmp used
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

novacom: unexpected EOF from server
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### enyo / hw-play-480-sk400 — pass

    enyo card on http://192.168.1.245:8078/jihad-hwvideo.html?v=clip30h264-480-high.mp4: connected at +2 s, load done at +9 s, 13 content frames at +9 s; the GPU path, frames off the main thread (the expr
    WAIT ok 13-text st = [playing]
    WAIT ok 14-log: [jihad-omx] open: executing, 493 ms in all
    WAIT ok 15-text st = [ended]
    WAIT ok 16-text info = [size=854x480 t=30.023 dur=30.02 rs=2 frames=901/325 first=2026ms painted=407 decoded=813 stall=238 ok EV waiting@0.00+380 resize@0.00+1186 loadedmetadata@0.00+1186 canplay@0.00+1762 playing@0.00+1764 pause@30.02+32256 ended@30.02+32256]

