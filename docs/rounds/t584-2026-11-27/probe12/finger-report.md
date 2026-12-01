# Finger suite report — 2026-12-01T00:13:39

Shells: enyo. Scripts: 3. 239 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | piano-hover-corner | **fail** | 4 ok, 1 failed | CHECK FAIL 23-sound-onsets-min: 2 sounds begin (at least 3) | cavekit-flash.md R14 |
| enyo | piano-hover-key | **fail** | 4 ok, 1 failed | CHECK FAIL 23-sound-onsets-min: 2 sounds begin (at least 3) | cavekit-flash.md R14 |
| enyo | piano-hover-out | **fail** | 4 ok, 1 failed | CHECK FAIL 23-sound-onsets-min: 2 sounds begin (at least 3) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (132018/31162283) jihad (start) running, process 28319
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (132022/498717689) jihad-mochi (start) running, process 14143
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (132027/269293095) jihad-mojo (start) running, process 27215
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

### enyo / piano-hover-corner — fail

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 10-rect m
    WAIT ok 11-still m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 24-plugin: plugin-container 17802: alive (state S, cpu ticks 231 to 244)
    SOUND sound: 14.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 2 | onsets at ms: 1796102065024 1796102068608 | tap at 1796102061121 ms: the first sound 3903 ms after it | tap at 1796102064835 ms: the first sound 189 ms after it | tap at 1796102068418 ms: the first sound 190 ms after it
    CHECK FAIL 23-sound-onsets-min: 2 sounds begin (at least 3)

### enyo / piano-hover-key — fail

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 10-rect m
    WAIT ok 11-still m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 24-plugin: plugin-container 21810: alive (state S, cpu ticks 252 to 264)
    SOUND sound: 14.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 2 | onsets at ms: 1796102136917 1796102140571 | tap at 1796102133011 ms: the first sound 3906 ms after it | tap at 1796102136715 ms: the first sound 202 ms after it | tap at 1796102140398 ms: the first sound 173 ms after it
    CHECK FAIL 23-sound-onsets-min: 2 sounds begin (at least 3)

### enyo / piano-hover-out — fail

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +3 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 10-rect m
    WAIT ok 11-still m
    CHECK ok 20-quiet: no line FATAL SIGNAL for 4 s
    CHECK ok 24-plugin: plugin-container 25773: alive (state S, cpu ticks 241 to 254)
    SOUND sound: 14.0 s, peak 19426: dropouts 0, clicks 0; named, not counted: cuts 0, edges 0; onsets 2 | onsets at ms: 1796102210577 1796102214301 | tap at 1796102206792 ms: the first sound 3785 ms after it | tap at 1796102210418 ms: the first sound 159 ms after it | tap at 1796102214170 ms: the first sound 131 ms after it
    CHECK FAIL 23-sound-onsets-min: 2 sounds begin (at least 3)

