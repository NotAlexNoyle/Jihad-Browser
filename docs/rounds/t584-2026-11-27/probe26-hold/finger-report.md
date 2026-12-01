# Finger suite report — 2026-12-01T10:16:00

Shells: enyo, mochi, mojo. Scripts: 2. 476 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | hold-release | **pass** | 3 ok, 0 failed | WAIT ok 12-line: [jihad-bs] core hold: powerd's MPD rule asked on | cavekit-flash.md R14 |
| enyo | hold-still | **pass** | 3 ok, 0 failed | CHECK ok 11-plugin: plugin-container 3257: alive (state S, cpu ticks 237 to 249) | cavekit-flash.md R14 |
| mochi | hold-release | **fail** | 2 ok, 1 failed | CHECK FAIL 10-wait-line: no line core hold: powerd.s MPD rule asked off within the bound; frames: kept/mochi-hold-release-10-wait-line_.jpg | cavekit-flash.md R14 |
| mochi | hold-still | **pass** | 3 ok, 0 failed | CHECK ok 11-plugin: plugin-container 11189: alive (state S, cpu ticks 210 to 222) | cavekit-flash.md R14 |
| mojo | hold-release | **fail** | 2 ok, 1 failed | CHECK FAIL 10-wait-line: no line core hold: powerd.s MPD rule asked off within the bound; frames: kept/mojo-hold-release-10-wait-line_.jpg | cavekit-flash.md R14 |
| mojo | hold-still | **pass** | 3 ok, 0 failed | CHECK ok 11-plugin: plugin-container 19309: alive (state S, cpu ticks 216 to 227) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (168393/149130792) jihad (start) running, process 5596
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (168398/62095829) jihad-mochi (start) running, process 13492
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (168403/572361754) jihad-mojo (start) running, process 21495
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

### enyo / hold-release — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +8 s, 5 content fram
    WAIT ok 9-rect m
    WAIT ok 10-line: [jihad-bs] core hold: powerd's MPD rule asked off, core 1 held on line (a movie draws)
    WAIT ok 12-line: [jihad-bs] core hold: powerd's MPD rule asked on

### enyo / hold-still — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 9-rect m
    CHECK ok 10-quiet: no line core hold: powerd.s MPD rule asked off for 20 s
    CHECK ok 11-plugin: plugin-container 3257: alive (state S, cpu ticks 237 to 249)

### mochi / hold-release — fail

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +2 s, load done at +8 s, 4 content fra
    WAIT ok 9-rect m
    CHECK FAIL 10-wait-line: no line core hold: powerd.s MPD rule asked off within the bound
    WAIT ok 12-line: [jihad-bs] core hold: powerd's MPD rule asked on

### mochi / hold-still — pass

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 9-rect m
    CHECK ok 10-quiet: no line core hold: powerd.s MPD rule asked off for 20 s
    CHECK ok 11-plugin: plugin-container 11189: alive (state S, cpu ticks 210 to 222)

### mojo / hold-release — fail

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-sync-spark.flv: connected at +1 s, load done at +8 s, 14 content fra
    WAIT ok 9-rect m
    CHECK FAIL 10-wait-line: no line core hold: powerd.s MPD rule asked off within the bound
    WAIT ok 12-line: [jihad-bs] core hold: powerd's MPD rule asked on

### mojo / hold-still — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD
    WAIT ok 9-rect m
    CHECK ok 10-quiet: no line core hold: powerd.s MPD rule asked off for 20 s
    CHECK ok 11-plugin: plugin-container 19309: alive (state S, cpu ticks 216 to 227)

