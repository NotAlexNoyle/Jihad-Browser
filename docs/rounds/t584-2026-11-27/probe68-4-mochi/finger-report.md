# Finger suite report — 2026-12-05T14:59:02

Shells: mochi. Scripts: 1. 117 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | h264-pause-seek | **pass** | 7 ok, 0 failed | CHECK ok 24-plugin: plugin-container 13553: alive (state S, cpu ticks 1876 to 1897) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (530610/827373810) jihad (start) running, process 3999
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (530615/360841956) jihad-mochi (start) running, process 15992
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (530620/887112771) jihad-mojo (start) running, process 10070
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

### mochi / h264-pause-seek — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv%26seek=20: connected at +3 s, load done at +10 s, 9 content f
    WAIT ok 12-text vmeta = [vmeta codec=7 w=426 h=240 d=30.025]
    WAIT ok 13-text video = [video t=0.731 dropped=0 fps=36.58536585365854]
    WAIT ok 16-text vctl = [vctl pause t=6.692]
    WAIT ok 19-text vctl = [vctl resume t=6.692]
    WAIT ok 22-text vctl = [vctl seek 20 t=14.811]
    CHECK ok 23-quiet: no line FATAL SIGNAL for 9 s
    CHECK ok 24-plugin: plugin-container 13553: alive (state S, cpu ticks 1876 to 1897)

