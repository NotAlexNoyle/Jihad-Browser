# Finger suite report — 2026-12-01T15:22:03

Shells: enyo, mochi, mojo. Scripts: 2. 525 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | hold-release | **pass** | 4 ok, 0 failed | WAIT ok 14-line: [jihad-bs] core hold: powerd's MPD rule asked on | cavekit-flash.md R14 |
| enyo | hold-still | **pass** | 3 ok, 0 failed | CHECK ok 11-plugin: plugin-container 9609: alive (state S, cpu ticks 217 to 228) | cavekit-flash.md R14 |
| mochi | hold-release | **pass** | 4 ok, 0 failed | WAIT ok 14-line: [jihad-bs] core hold: powerd's MPD rule asked on | cavekit-flash.md R14 |
| mochi | hold-still | **pass** | 3 ok, 0 failed | CHECK ok 11-plugin: plugin-container 17237: alive (state S, cpu ticks 222 to 234) | cavekit-flash.md R14 |
| mojo | hold-release | **pass** | 4 ok, 0 failed | WAIT ok 14-line: [jihad-bs] core hold: powerd's MPD rule asked on | cavekit-flash.md R14 |
| mojo | hold-still | **pass** | 3 ok, 0 failed | CHECK ok 11-plugin: plugin-container 24982: alive (state S, cpu ticks 222 to 234) | cavekit-flash.md R14 |

## The device at the end

```
DEVICE ok job-enyo: (186807/183695521) jihad (start) running, process 11976
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (186811/252405446) jihad-mochi (start) running, process 19544
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (186817/75485889) jihad-mojo (start) running, process 27370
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

    enyo card on about:blank: connected at +3 s, load done at +7 s, 0 content frames at +37 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITOR)
    WAIT ok 10-launch: load done
    WAIT ok 11-rect m
    WAIT ok 12-line: [jihad-bs] core hold: powerd's MPD rule asked off, core 1 held on line (a movie draws or was touched)
    WAIT ok 14-line: [jihad-bs] core hold: powerd's MPD rule asked on

### enyo / hold-still — pass

    enyo card on http://192.168.1.245:8097/title/virtual-piano: connected at +2 s, load done at +9 s, 11 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 9-rect m
    CHECK ok 10-quiet: no line core hold: powerd.s MPD rule asked off for 20 s
    CHECK ok 11-plugin: plugin-container 9609: alive (state S, cpu ticks 217 to 228)

### mochi / hold-release — pass

    mochi card on about:blank: connected at +3 s, load done at +7 s, 0 content frames at +37 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITOR)
    WAIT ok 10-launch: load done
    WAIT ok 11-rect m
    WAIT ok 12-line: [jihad-bs] core hold: powerd's MPD rule asked off, core 1 held on line (a movie draws or was touched)
    WAIT ok 14-line: [jihad-bs] core hold: powerd's MPD rule asked on

### mochi / hold-still — pass

    mochi card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 9-rect m
    CHECK ok 10-quiet: no line core hold: powerd.s MPD rule asked off for 20 s
    CHECK ok 11-plugin: plugin-container 17237: alive (state S, cpu ticks 222 to 234)

### mojo / hold-release — pass

    mojo card on about:blank: connected at +1 s, load done at +5 s, 0 content frames at +35 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITOR)
    WAIT ok 10-launch: load done
    WAIT ok 11-rect m
    WAIT ok 12-line: [jihad-bs] core hold: powerd's MPD rule asked off, core 1 held on line (a movie draws or was touched)
    WAIT ok 14-line: [jihad-bs] core hold: powerd's MPD rule asked on

### mojo / hold-still — pass

    mojo card on http://192.168.1.245:8097/title/virtual-piano: connected at +1 s, load done at +7 s, 12 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 9-rect m
    CHECK ok 10-quiet: no line core hold: powerd.s MPD rule asked off for 20 s
    CHECK ok 11-plugin: plugin-container 24982: alive (state S, cpu ticks 222 to 234)

