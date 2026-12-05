# Finger suite report — 2026-12-05T15:42:18

Shells: mochi. Scripts: 1. 181 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | h264-legs | **fail** | 3 ok, 7 failed | CHECK FAIL 19-wait-rect: no element m with a size within the bound / CHECK FAIL 23-wait-text: vmeta never read codec=7 within the bound / CHECK FAIL 30-plugin: plugin-container none: gone, wanted alive (state ?, cpu ticks ? to ?) / CHECK FAIL 24-sound-onsets-min: 0 sounds begin (at least 8) / CHECK ; frames: kept/mochi-h264-legs-19-wait-rect_.jpg, kept/mochi-h264-legs-23-wait-text_.jpg, kept/mochi-h264-legs-30-plugin_.jpg | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (533272/467051072) jihad (start) running, process 28811
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (533277/127616701) jihad-mochi (start) running, process 11552
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (533281/945883219) jihad-mojo (start) running, process 2348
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

### mochi / h264-legs — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-h264.flv: connected at +2 s, load done at +15 s, 4 content fra
    CHECK FAIL 19-wait-rect: no element m with a size within the bound
    CHECK ok 21-quiet: no line FATAL SIGNAL for 29 s
    CHECK FAIL 23-wait-text: vmeta never read codec=7 within the bound
    CHECK FAIL 30-plugin: plugin-container none: gone, wanted alive (state ?, cpu ticks ? to ?)
    SOUND sound: 28.0 s, peak 0: too quiet to read (a peak under 200 of 32768)
    CHECK FAIL 24-sound-onsets-min: 0 sounds begin (at least 8)
    CHECK ok 25-sound-dropouts: dropouts 0 in 28.003 s (at most 0)
    CHECK ok 26-sound-clicks: clicks 0 in 28.003 s (at most 0)
    CHECK FAIL 27-av-sync-events-min: no pictures or no read times pulled (sound-record needs a REGION)
    CHECK FAIL 28-av-sync-early-max: no pictures or no read times pulled (sound-record needs a REGION)
    CHECK FAIL 29-av-sync-late-max: no pictures or no read times pulled (sound-record needs a REGION)

