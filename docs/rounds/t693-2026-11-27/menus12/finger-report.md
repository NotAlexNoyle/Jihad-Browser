# Finger suite report — 2026-11-30T14:30:20

Shells: enyo, mochi, mojo. Scripts: 1. 285 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | image-menu-persona | **pass** | 10 ok, 0 failed | persona file: put; frames: kept/enyo-image-menu-persona-menu-persona_-screen.jpg, kept/enyo-image-menu-persona-word-persona_-screen.jpg | cavekit-image-menu.md R1 |
| mochi | image-menu-persona | **pass** | 10 ok, 0 failed | persona file: put; frames: kept/mochi-image-menu-persona-menu-persona_-screen.jpg, kept/mochi-image-menu-persona-word-persona_-screen.jpg | cavekit-image-menu.md R1 |
| mojo | image-menu-persona | **pass** | 10 ok, 0 failed | persona file: put; frames: kept/mojo-image-menu-persona-menu-persona_-screen.jpg, kept/mojo-image-menu-persona-word-persona_-screen.jpg | cavekit-image-menu.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (97064/921841499) jihad (start) running, process 20051
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (97069/733903273) jihad-mochi (start) running, process 24060
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (97075/698982828) jihad-mojo (start) running, process 28277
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

### enyo / image-menu-persona — pass

    enyo card on about:personas: connected at +4 s, load done at +10 s, 6 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITOR)
    WAIT ok 13-rect sel:#mine .card
    WAIT ok 15-rect sel:#files button
    CHECK ok 17-dialog: the dialog's reply pipe stands: /var/palm/jihad/enyo/dialog-1.fifo
    CHECK ok 19-dialog: [jihad-bs] dialog confirm -> ACCEPT (answer=1)
    WAIT ok 20-pref lightweightThemes.isThemeSelected = [true]
    WAIT ok 21-launch: load done
    WAIT ok 22-text state = [loaded]
    WAIT ok 28-line: [jihad-bs] imageInfo q=3: an image (2x2 image/png)
    CHECK ok 29-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-plain-ok.png]
    WAIT ok 30-word: the card said [Image address copied]

### mochi / image-menu-persona — pass

    mochi card on about:personas: connected at +2 s, load done at +9 s, 3 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITOR)
    WAIT ok 13-rect sel:#mine .card
    WAIT ok 15-rect sel:#files button
    CHECK ok 17-dialog: the dialog's reply pipe stands: /var/palm/jihad/mochi/dialog-1.fifo
    CHECK ok 19-dialog: [jihad-bs] dialog confirm -> ACCEPT (answer=1)
    WAIT ok 20-pref lightweightThemes.isThemeSelected = [true]
    WAIT ok 21-launch: load done
    WAIT ok 22-text state = [loaded]
    WAIT ok 28-line: [jihad-bs] imageInfo q=3: an image (2x2 image/png)
    CHECK ok 29-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-plain-ok.png]
    WAIT ok 30-word: the card said [Image address copied]

### mojo / image-menu-persona — pass

    mojo card on about:personas: connected at +1 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITOR)
    WAIT ok 13-rect sel:#mine .card
    WAIT ok 15-rect sel:#files button
    CHECK ok 17-dialog: the dialog's reply pipe stands: /var/palm/jihad/mojo/dialog-1.fifo
    CHECK ok 19-dialog: [jihad-bs] dialog confirm -> ACCEPT (answer=1)
    WAIT ok 20-pref lightweightThemes.isThemeSelected = [true]
    WAIT ok 21-launch: load done
    WAIT ok 22-text state = [loaded]
    WAIT ok 28-line: [jihad-bs] imageInfo q=5: an image (2x2 image/png)
    CHECK ok 29-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-plain-ok.png]
    WAIT ok 30-word: the card said [Image address copied]

