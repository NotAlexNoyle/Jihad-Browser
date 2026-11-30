# Finger suite report — 2026-11-30T05:12:52

Shells: enyo, mochi, mojo. Scripts: 1. 262 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | image-menu-photos | **pass** | 7 ok, 0 failed | photos: 0 of the scripts' own pictures at the top of the media storage before the run; the system's file watcher is working; frames: kept/enyo-image-menu-photos-menu_-screen.jpg, kept/enyo-image-menu-photos-word_-screen.jpg | cavekit-image-menu.md R4 |
| mochi | image-menu-photos | **pass** | 7 ok, 0 failed | photos: 0 of the scripts' own pictures at the top of the media storage before the run; the system's file watcher is working; frames: kept/mochi-image-menu-photos-menu_-screen.jpg, kept/mochi-image-menu-photos-word_-screen.jpg | cavekit-image-menu.md R4 |
| mojo | image-menu-photos | **pass** | 7 ok, 0 failed | photos: 0 of the scripts' own pictures at the top of the media storage before the run; the system's file watcher is working; frames: kept/mojo-image-menu-photos-menu_-screen.jpg, kept/mojo-image-menu-photos-word_-screen.jpg | cavekit-image-menu.md R4 |

## The device at the end

```
DEVICE ok job-enyo: (63593/579267684) jihad (start) running, process 19236
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (63598/93069758) jihad-mochi (start) running, process 22917
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (63603/886521461) jihad-mojo (start) running, process 26845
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

### enyo / image-menu-photos — pass

    enyo card on http://192.168.1.245:8077/jihad-image-one.html?k=earth: connected at +2 s, load done at +8 s, 13 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 13-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] saveImage q=1: saved (172847 bytes) in the folder asked, shown, a name of 25 characters
    CHECK ok 20-file-sum: /media/internal/jihad-wallpaper-earth.jpg (172847 bytes) has the md5 adac5265f677cd5e32125e2caed376c8
    CHECK ok 21-photos: the media index lists /media/internal/jihad-wallpaper-earth.jpg in the album Miscellaneous
    WAIT ok 25-line: [jihad-bs] saveImage q=3: saved (172847 bytes) in the folder asked, shown, a name of 27 characters
    CHECK ok 26-file-sum: /media/internal/jihad-wallpaper-earth-2.jpg (172847 bytes) has the md5 adac5265f677cd5e32125e2caed376c8
    CHECK ok 27-photos: the media index lists /media/internal/jihad-wallpaper-earth-2.jpg in the album Miscellaneous

### mochi / image-menu-photos — pass

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=earth: connected at +2 s, load done at +7 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the 
    WAIT ok 13-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] saveImage q=1: saved (172847 bytes) in the folder asked, shown, a name of 25 characters
    CHECK ok 20-file-sum: /media/internal/jihad-wallpaper-earth.jpg (172847 bytes) has the md5 adac5265f677cd5e32125e2caed376c8
    CHECK ok 21-photos: the media index lists /media/internal/jihad-wallpaper-earth.jpg in the album Miscellaneous
    WAIT ok 25-line: [jihad-bs] saveImage q=3: saved (172847 bytes) in the folder asked, shown, a name of 27 characters
    CHECK ok 26-file-sum: /media/internal/jihad-wallpaper-earth-2.jpg (172847 bytes) has the md5 adac5265f677cd5e32125e2caed376c8
    CHECK ok 27-photos: the media index lists /media/internal/jihad-wallpaper-earth-2.jpg in the album Miscellaneous

### mojo / image-menu-photos — pass

    mojo card on http://192.168.1.245:8077/jihad-image-one.html?k=earth: connected at +3 s, load done at +8 s, 16 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 13-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] saveImage q=3: saved (172847 bytes) in the folder asked, shown, a name of 25 characters
    CHECK ok 20-file-sum: /media/internal/jihad-wallpaper-earth.jpg (172847 bytes) has the md5 adac5265f677cd5e32125e2caed376c8
    CHECK ok 21-photos: the media index lists /media/internal/jihad-wallpaper-earth.jpg in the album Miscellaneous
    WAIT ok 25-line: [jihad-bs] saveImage q=7: saved (172847 bytes) in the folder asked, shown, a name of 27 characters
    CHECK ok 26-file-sum: /media/internal/jihad-wallpaper-earth-2.jpg (172847 bytes) has the md5 adac5265f677cd5e32125e2caed376c8
    CHECK ok 27-photos: the media index lists /media/internal/jihad-wallpaper-earth-2.jpg in the album Miscellaneous

