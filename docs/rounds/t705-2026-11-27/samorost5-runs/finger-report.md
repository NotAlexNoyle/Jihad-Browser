# Finger suite report — 2026-11-28T23:41:22

Shells: enyo. Scripts: 2. 351 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | samorost-scene-direct | **pass** | 4 ok, 0 failed | WAIT ok 21-differs m@800,660:343,413,491,566; frames: kept/enyo-samorost-scene-direct-scene_.jpg, kept/enyo-samorost-scene-direct-after-cable_.jpg, kept/enyo-samorost-scene-direct-after-hook_.jpg | cavekit-flash.md R6 |
| enyo | samorost-scene-intro | **fail** | 5 ok, 1 failed | CHECK FAIL 21-wait-differs: m@800,660:517,76,646,209 still shows the sample cable after the bound; frames: kept/enyo-samorost-scene-intro-scene_.jpg, kept/enyo-samorost-scene-intro-21-wait-differs_.jpg, kept/enyo-samorost-scene-intro-after-cable_.jpg, kept/enyo-samorost-scene-intro-after-hook_.jpg | cavekit-flash.md R6 |

## The device at the end

```
DEVICE ok job-enyo: (14443/986600167) jihad (start) running, process 22233
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (14449/333717500) jihad-mochi (start) running, process 7844
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (14453/830747573) jihad-mojo (start) running, process 4109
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

### enyo / samorost-scene-direct — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?swf=http%3A%2F%2F192.168.1.245%3A8097%2Ftitle%2Flyzar1.swf&w=640&h=528&scale=showAll: connected at +2 s, load done at +9 s, 10 content fra
    WAIT ok 12-rect m
    WAIT ok 13-settled: the card's scroll 0 0
    WAIT ok 17-differs m@800,660:517,76,646,209
    WAIT ok 21-differs m@800,660:343,413,491,566

### enyo / samorost-scene-intro — fail

    enyo card on http://192.168.1.245:8097/title/samorost-intro: connected at +2 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 12-rect m
    WAIT ok 13-dialogs-ok
    WAIT ok 15-dialogs-ok
    WAIT ok 17-dialogs-ok
    CHECK FAIL 21-wait-differs: m@800,660:517,76,646,209 still shows the sample cable after the bound
    WAIT ok 25-differs m@800,660:343,413,491,566

