# Finger suite report — 2026-11-30T07:40:41

Shells: enyo, mochi, mojo. Scripts: 11. 2731 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | find-hold-menu | **pass** | 8 ok, 0 failed | CHECK ok 23-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused) | cavekit-find-on-page.md R1 |
| enyo | flash-clipboard-out | **pass** | 10 ok, 0 failed | CHECK ok 34-quiet: no line jihad-dl\/dialog  for 4 s; frames: kept/enyo-flash-clipboard-out-menu_.jpg | cavekit-flash.md R7 |
| enyo | frame-field-hold | **pass** | 14 ok, 0 failed | WAIT ok 35-line: [jihad-bs] js-console (no source):0:0 page: hold: editable=true readOnly=false selected=false; frames: kept/enyo-frame-field-hold-field-menu_.jpg | cavekit-ui-shell.md R7 |
| enyo | image-menu-copy-frame | **pass** | 8 ok, 0 failed | CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused) | cavekit-image-menu.md R2 |
| enyo | image-menu-copy | **pass** | 16 ok, 0 failed | CHECK ok 54-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused); frames: kept/enyo-image-menu-copy-menu_-screen.jpg, kept/enyo-image-menu-copy-word_-screen.jpg, kept/enyo-image-menu-copy-rich-menu_-screen.jpg, kept/enyo-image-menu-copy-pasted_-screen.jpg | cavekit-image-menu.md R2 |
| enyo | image-menu-daemon | **pass** | 20 ok, 0 failed | WAIT ok 55-text richstate = [rich imgs=1 text=0 plain=44]; frames: kept/enyo-image-menu-daemon-page_.jpg | cavekit-image-menu.md R4 |
| enyo | keyboard-fields | **pass** | 6 ok, 0 failed | CHECK ok 17-visible: field on the screen at 16,284-522,319 (the reach ends at 600, keyboard 1) | cavekit-input-bridging.md R2 |
| enyo | long-press-menu | **pass** | 4 ok, 0 failed | CHECK ok 15-url: load done uri=http://192.168.1.245:8077/jihad-long-static.html | cavekit-ui-shell.md R7 |
| enyo | long-press-text-field | **pass** | 6 ok, 0 failed | CHECK ok 21-url: load done uri=http://192.168.1.245:8077/jihad-long-static.html; frames: kept/enyo-long-press-text-field-hold-text_.jpg, kept/enyo-long-press-text-field-hold-field_.jpg | cavekit-ui-shell.md R7 |
| enyo | settings-typing | **pass** | 5 ok, 0 failed | CHECK ok 17-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused) | cavekit-preferences-ui.md R6 |
| enyo | typing-caret | **pass** | 4 ok, 0 failed | CHECK ok 15-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused) | cavekit-input-bridging.md R2 |
| mochi | find-hold-menu | **fail** | 3 ok, 5 failed | CHECK FAIL 13-wait-differs: 0,100,500,500 still shows the sample before-hold after the bound / CHECK FAIL 16-keyboard: the keyboard is not up within 8 s (its last reading: focused 1 wanted, 0 read) / CHECK FAIL 18-wait-line: no line find .5 bytes. -> 1 within the bound / CHECK FAIL 19-wait-line: no ; frames: kept/mochi-find-hold-menu-13-wait-differs_.jpg, kept/mochi-find-hold-menu-16-keyboard_.jpg, kept/mochi-find-hold-menu-18-wait-line_.jpg, kept/mochi-find-hold-menu-19-wait-line_.jpg, kept/mochi-find-hold-menu-22-wait-line_.jpg | cavekit-find-on-page.md R1 |
| mochi | flash-clipboard-out | **pass** | 10 ok, 0 failed | CHECK ok 34-quiet: no line jihad-dl\/dialog  for 4 s; frames: kept/mochi-flash-clipboard-out-menu_.jpg | cavekit-flash.md R7 |
| mochi | frame-field-hold | **pass** | 14 ok, 0 failed | WAIT ok 35-line: [jihad-bs] js-console (no source):0:0 page: hold: editable=true readOnly=false selected=false; frames: kept/mochi-frame-field-hold-field-menu_.jpg | cavekit-ui-shell.md R7 |
| mochi | image-menu-copy-frame | **pass** | 8 ok, 0 failed | CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused) | cavekit-image-menu.md R2 |
| mochi | image-menu-copy | **pass** | 16 ok, 0 failed | CHECK ok 54-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused); frames: kept/mochi-image-menu-copy-menu_-screen.jpg, kept/mochi-image-menu-copy-word_-screen.jpg, kept/mochi-image-menu-copy-rich-menu_-screen.jpg, kept/mochi-image-menu-copy-pasted_-screen.jpg | cavekit-image-menu.md R2 |
| mochi | image-menu-daemon | **pass** | 20 ok, 0 failed | WAIT ok 55-text richstate = [rich imgs=1 text=0 plain=44]; frames: kept/mochi-image-menu-daemon-page_.jpg | cavekit-image-menu.md R4 |
| mochi | keyboard-fields | **pass** | 6 ok, 0 failed | CHECK ok 17-visible: field on the screen at 16,280-522,315 (the reach ends at 600, keyboard 1) | cavekit-input-bridging.md R2 |
| mochi | long-press-menu | **pass** | 4 ok, 0 failed | CHECK ok 15-url: load done uri=http://192.168.1.245:8077/jihad-long-static.html | cavekit-ui-shell.md R7 |
| mochi | long-press-text-field | **pass** | 6 ok, 0 failed | CHECK ok 21-url: load done uri=http://192.168.1.245:8077/jihad-long-static.html; frames: kept/mochi-long-press-text-field-hold-text_.jpg, kept/mochi-long-press-text-field-hold-field_.jpg | cavekit-ui-shell.md R7 |
| mochi | settings-typing | **pass** | 5 ok, 0 failed | CHECK ok 17-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused) | cavekit-preferences-ui.md R6 |
| mochi | typing-caret | **pass** | 4 ok, 0 failed | CHECK ok 15-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused) | cavekit-input-bridging.md R2 |
| mojo | find-hold-menu | **pass** | 8 ok, 0 failed | CHECK ok 23-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused) | cavekit-find-on-page.md R1 |
| mojo | flash-clipboard-out | **pass** | 10 ok, 0 failed | CHECK ok 34-quiet: no line jihad-dl\/dialog  for 4 s; frames: kept/mojo-flash-clipboard-out-menu_.jpg | cavekit-flash.md R7 |
| mojo | frame-field-hold | **pass** | 14 ok, 0 failed | WAIT ok 35-line: [jihad-bs] js-console (no source):0:0 page: hold: editable=true readOnly=false selected=false; frames: kept/mojo-frame-field-hold-field-menu_.jpg | cavekit-ui-shell.md R7 |
| mojo | image-menu-copy-frame | **pass** | 8 ok, 0 failed | CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused) | cavekit-image-menu.md R2 |
| mojo | image-menu-copy | **pass** | 16 ok, 0 failed | CHECK ok 54-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused); frames: kept/mojo-image-menu-copy-menu_-screen.jpg, kept/mojo-image-menu-copy-word_-screen.jpg, kept/mojo-image-menu-copy-rich-menu_-screen.jpg, kept/mojo-image-menu-copy-pasted_-screen.jpg | cavekit-image-menu.md R2 |
| mojo | image-menu-daemon | **pass** | 20 ok, 0 failed | WAIT ok 55-text richstate = [rich imgs=1 text=0 plain=44]; frames: kept/mojo-image-menu-daemon-page_.jpg | cavekit-image-menu.md R4 |
| mojo | keyboard-fields | **pass** | 6 ok, 0 failed | CHECK ok 17-visible: field on the screen at 16,275-522,310 (the reach ends at 600, keyboard 1) | cavekit-input-bridging.md R2 |
| mojo | long-press-menu | **pass** | 4 ok, 0 failed | CHECK ok 15-url: load done uri=http://192.168.1.245:8077/jihad-long-static.html | cavekit-ui-shell.md R7 |
| mojo | long-press-text-field | **pass** | 6 ok, 0 failed | CHECK ok 21-url: load done uri=http://192.168.1.245:8077/jihad-long-static.html; frames: kept/mojo-long-press-text-field-hold-text_.jpg, kept/mojo-long-press-text-field-hold-field_.jpg | cavekit-ui-shell.md R7 |
| mojo | settings-typing | **pass** | 5 ok, 0 failed | CHECK ok 17-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused) | cavekit-preferences-ui.md R6 |
| mojo | typing-caret | **pass** | 4 ok, 0 failed | CHECK ok 15-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused) | cavekit-input-bridging.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (74933/333935562) jihad (start) running, process 27669
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (74937/819796005) jihad-mochi (start) running, process 8810
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (74942/712139709) jihad-mojo (start) running, process 20203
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

### enyo / find-hold-menu — pass

    enyo card on http://192.168.1.245:8077/jihad-find.html: connected at +2 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 133 landed on document y 51)
    WAIT ok 12-line: [jihad-bs] notify: page-hold: {"editable":false,"readOnly":false,"selected":false} (pushed)
    WAIT ok 13-differs 0,100,500,500
    WAIT ok 14-still 0,100,500,500
    CHECK ok 16-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 18-line: [jihad-bs] find (5 bytes) -> 1
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":1,"total":6,"more":false,"wrapped":false} (pushed)
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 page: find: cleared
    CHECK ok 23-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)

### enyo / flash-clipboard-out — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=text&clip=1: connected at +2 s, load done at +9 s, 7 content frames at +9 s; the GPU path, frames off the main thread (the express l
    WAIT ok 16-text ready = [ready text ver=WEB 10,3,185,65 stage=400x300]
    WAIT ok 19-text clip = [clip set]
    CHECK ok 20-clipboard: the system clipboard holds [jihad-prime-41]
    CHECK ok 22-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 24-line: [jihad-bs] hold at 224,385 editable=1 wasFocused=1
    WAIT ok 27-text pfv = [pf jihad-prime-41]
    CHECK ok 29-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 31-text file = [file browse false]
    WAIT ok 33-text file = [file download false]
    CHECK ok 34-quiet: no line jihad-dl\|dialog  for 4 s

### enyo / frame-field-hold — pass

    enyo card on http://192.168.1.245:8077/jihad-frame-field.html: connected at +2 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 9-rect f
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 151 landed on document y 88)
    WAIT ok 12-line: [jihad-bs] hold at 77,336 editable=0 wasFocused=0
    WAIT ok 13-line: [jihad-bs] js-console (no source):0:0 page: hold: editable=false readOnly=false selected=true
    WAIT ok 15-still f
    WAIT ok 18-line: [jihad-bs] hold at 117,396 editable=1 wasFocused=0
    WAIT ok 19-line: [jihad-bs] js-console (no source):0:0 page: hold: editable=true readOnly=false selected=false
    WAIT ok 22-line: [jihad-bs] notify: page-hold: {"editable":true,"readOnly":false,"selected":false} (pushed)
    WAIT ok 23-differs f
    CHECK ok 24-region-changed: region 13,323-756,528: colours 299 hash 49e48b9b rows 205 uniform 0 light 324-526 blue none against the sample's hash 261e5084
    CHECK ok 25-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 30-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 32-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 34-line: [jihad-bs] hold at 117,396 editable=1 wasFocused=1
    WAIT ok 35-line: [jihad-bs] js-console (no source):0:0 page: hold: editable=true readOnly=false selected=false

### enyo / image-menu-copy-frame — pass

    enyo card on http://192.168.1.245:8079/jihad-image-one.html?k=slowgif: connected at +2 s, load done at +7 s, 16 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the
    WAIT ok 13-text note = [slow: second frame]
    WAIT ok 17-line: [jihad-bs] copyImage q=1: on the clipboard
    CHECK ok 18-clipboard: the system clipboard holds [http://192.168.1.245:8079/img/slow.gif]
    CHECK ok 20-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 22-line: [jihad-bs] hold at 232,403 editable=1 wasFocused=1
    WAIT ok 24-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    WAIT ok 25-text pastepx = [px=40,80,220 64x48]
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)

### enyo / image-menu-copy — pass

    enyo card on http://192.168.1.245:8077/jihad-image-one.html?k=plain: connected at +2 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the jo
    WAIT ok 14-text state = [loaded]
    WAIT ok 20-line: [jihad-bs] copyImage q=1: on the clipboard
    CHECK ok 21-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-plain-ok.png]
    CHECK ok 25-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 27-line: [jihad-bs] hold at 232,403 editable=1 wasFocused=1
    WAIT ok 30-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    WAIT ok 31-text paste = [paste files=1 type=image/png]
    WAIT ok 32-text richstate = [rich imgs=1 text=0 plain=0]
    CHECK ok 37-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 39-line: [jihad-bs] hold at 234,509 editable=1 wasFocused=1
    WAIT ok 41-text richstate = [rich imgs=1 text=0 plain=44]
    CHECK ok 46-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 48-line: [jihad-bs] hold at 232,403 editable=1 wasFocused=1
    WAIT ok 50-text richtext = [text[later-words]]
    CHECK ok 52-text-lacks: paste = [paste files=1 type=image/png] lacks [files=2]
    CHECK ok 54-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)

### enyo / image-menu-daemon — pass

    enyo card on http://192.168.1.245:8077/jihad-image-menu.html?v=2: connected at +2 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 18-text state = [loaded]
    WAIT ok 21-line: [jihad-bs] inject imageinfo 120 175 -> image 2x2 image/png data=0 srclen=44 base=1 title=1 alt=1
    WAIT ok 23-line: [jihad-bs] inject imageinfo 340 175 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=1
    WAIT ok 25-line: [jihad-bs] inject imageinfo 120 375 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=1
    WAIT ok 27-line: [jihad-bs] inject imageinfo 340 375 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=0
    WAIT ok 29-line: [jihad-bs] inject imageinfo 120 575 -> image 8x8 image/png data=1 srclen=418 base=1 title=0 alt=1
    WAIT ok 31-line: [jihad-bs] inject imageinfo 340 575 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=0
    WAIT ok 33-line: [jihad-bs] inject imageinfo 600 900 -> none 0x0  data=0 srclen=0 base=0 title=0 alt=0
    WAIT ok 35-line: [jihad-bs] saveImage q=-1: saved (73 bytes) in the folder asked, shown, a name of 18 characters
    WAIT ok 37-line: [jihad-bs] saveImage q=-1: saved (296 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 39-line: [jihad-bs] saveImage q=-1: saved (215 bytes) in the folder asked, shown, a name of 14 characters
    WAIT ok 41-line: [jihad-bs] saveImage q=-1: not begun (a folder not the card's to name)
    WAIT ok 43-line: [jihad-bs] saveImage q=-1: not begun (no image there)
    WAIT ok 45-line: [jihad-bs] copyImage q=-1: on the clipboard
    CHECK ok 47-probe-has: the probe's answer holds [focused true]
    WAIT ok 49-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    WAIT ok 50-text paste = [paste files=1 type=image/png]
    WAIT ok 51-text richstate = [rich imgs=1 text=0 plain=0]
    CHECK ok 53-probe-has: the probe's answer holds [focused true]
    WAIT ok 55-text richstate = [rich imgs=1 text=0 plain=44]

### enyo / keyboard-fields — pass

    enyo card on http://192.168.1.245:8077/jihad-input-echo.html: connected at +2 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 301 landed on document y 279)
    CHECK ok 9-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 10-visible: area on the screen at 9,160-484,200 (the reach ends at 600, keyboard 1)
    CHECK ok 12-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 13-launch: load done
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 113 landed on document y 31)
    CHECK ok 16-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 17-visible: field on the screen at 16,284-522,319 (the reach ends at 600, keyboard 1)

### enyo / long-press-menu — pass

    enyo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +2 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 113 landed on document y 31)
    WAIT ok 10-differs 0,300,756,900
    WAIT ok 12-still 0,300,756,900
    WAIT ok 14-load
    CHECK ok 15-url: load done uri=http://192.168.1.245:8077/jihad-long-static.html

### enyo / long-press-text-field — pass

    enyo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +2 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 113 landed on document y 31)
    WAIT ok 10-differs 0,100,756,600
    WAIT ok 13-still 0,100,756,600
    WAIT ok 15-line: [jihad-bs] hold at 270,219 editable=1 wasFocused=0
    WAIT ok 18-still 0,100,400,240
    WAIT ok 20-load
    CHECK ok 21-url: load done uri=http://192.168.1.245:8077/jihad-long-static.html

### enyo / settings-typing — pass

    enyo card on about:settings: connected at +3 s, load done at +8 s, 7 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITOR)
    WAIT ok 7-rect page-title
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 117 landed on document y 35)
    WAIT ok 10-rect sel:button.pane-tab.on[data-pane='content']
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 15-pref browser.display.background_color = [#FFFFFFx]
    CHECK ok 17-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)

### enyo / typing-caret — pass

    enyo card on http://192.168.1.245:8077/jihad-input-echo.html: connected at +2 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 301 landed on document y 279)
    CHECK ok 9-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 11-text echo = [plain n=6 c=0 last=[abcdef] value=[abcdef] area n=0 c=0 last=[] value=[] ctl n=0 c=0 last=[] state=[] value=[] num n=0 c=0 last=[] value=[] focus=plain keydowns=0]
    WAIT ok 13-text echo = [plain n=12 c=0 last=[] value=[] area n=0 c=0 last=[] value=[] ctl n=0 c=0 last=[] state=[] value=[] num n=0 c=0 last=[] value=[] focus=plain keydowns=0]
    CHECK ok 15-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)

### mochi / find-hold-menu — fail

    mochi card on http://192.168.1.245:8077/jihad-find.html: connected at +3 s, load done at +9 s, 4 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 129 landed on document y 51)
    WAIT ok 12-line: [jihad-bs] notify: page-hold: {"editable":false,"readOnly":false,"selected":false} (pushed)
    CHECK FAIL 13-wait-differs: 0,100,500,500 still shows the sample before-hold after the bound
    WAIT ok 14-still 0,100,500,500
    CHECK FAIL 16-keyboard: the keyboard is not up within 8 s (its last reading: focused 1 wanted, 0 read)
    CHECK FAIL 18-wait-line: no line find .5 bytes. -> 1 within the bound
    CHECK FAIL 19-wait-line: no line find-result: {'index':1,'total':6 within the bound
    CHECK FAIL 22-wait-line: no line find: cleared within the bound
    CHECK ok 23-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)

### mochi / flash-clipboard-out — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=text&clip=1: connected at +2 s, load done at +9 s, 5 content frames at +9 s; the GPU path, frames off the main thread (the express 
    WAIT ok 16-text ready = [ready text ver=WEB 10,3,185,65 stage=400x300]
    WAIT ok 19-text clip = [clip set]
    CHECK ok 20-clipboard: the system clipboard holds [jihad-prime-41]
    CHECK ok 22-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 24-line: [jihad-bs] hold at 224,385 editable=1 wasFocused=1
    WAIT ok 27-text pfv = [pf jihad-prime-41]
    CHECK ok 29-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 31-text file = [file browse false]
    WAIT ok 33-text file = [file download false]
    CHECK ok 34-quiet: no line jihad-dl\|dialog  for 4 s

### mochi / frame-field-hold — pass

    mochi card on http://192.168.1.245:8077/jihad-frame-field.html: connected at +1 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 9-rect f
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 147 landed on document y 88)
    WAIT ok 12-line: [jihad-bs] hold at 77,336 editable=0 wasFocused=0
    WAIT ok 13-line: [jihad-bs] js-console (no source):0:0 page: hold: editable=false readOnly=false selected=true
    WAIT ok 15-still f
    WAIT ok 18-line: [jihad-bs] hold at 117,396 editable=1 wasFocused=0
    WAIT ok 19-line: [jihad-bs] js-console (no source):0:0 page: hold: editable=true readOnly=false selected=false
    WAIT ok 22-line: [jihad-bs] notify: page-hold: {"editable":true,"readOnly":false,"selected":false} (pushed)
    WAIT ok 23-differs f
    CHECK ok 24-region-changed: region 13,319-756,524: colours 218 hash c90db968 rows 205 uniform 0 light none blue none against the sample's hash 22936c02
    CHECK ok 25-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 30-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 32-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 34-line: [jihad-bs] hold at 117,396 editable=1 wasFocused=1
    WAIT ok 35-line: [jihad-bs] js-console (no source):0:0 page: hold: editable=true readOnly=false selected=false

### mochi / image-menu-copy-frame — pass

    mochi card on http://192.168.1.245:8079/jihad-image-one.html?k=slowgif: connected at +2 s, load done at +7 s, 10 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (th
    WAIT ok 13-text note = [slow: second frame]
    WAIT ok 17-line: [jihad-bs] copyImage q=1: on the clipboard
    CHECK ok 18-clipboard: the system clipboard holds [http://192.168.1.245:8079/img/slow.gif]
    CHECK ok 20-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 22-line: [jihad-bs] hold at 232,407 editable=1 wasFocused=1
    WAIT ok 24-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    WAIT ok 25-text pastepx = [px=40,80,220 64x48]
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)

### mochi / image-menu-copy — pass

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=plain: connected at +1 s, load done at +7 s, 15 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the 
    WAIT ok 14-text state = [loaded]
    WAIT ok 20-line: [jihad-bs] copyImage q=1: on the clipboard
    CHECK ok 21-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-plain-ok.png]
    CHECK ok 25-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 27-line: [jihad-bs] hold at 232,407 editable=1 wasFocused=1
    WAIT ok 30-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    WAIT ok 31-text paste = [paste files=1 type=image/png]
    WAIT ok 32-text richstate = [rich imgs=1 text=0 plain=0]
    CHECK ok 37-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 39-line: [jihad-bs] hold at 234,513 editable=1 wasFocused=1
    WAIT ok 41-text richstate = [rich imgs=1 text=0 plain=44]
    CHECK ok 46-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 48-line: [jihad-bs] hold at 232,506 editable=1 wasFocused=1
    WAIT ok 50-text richtext = [text[later-words]]
    CHECK ok 52-text-lacks: paste = [paste files=1 type=image/png] lacks [files=2]
    CHECK ok 54-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)

### mochi / image-menu-daemon — pass

    mochi card on http://192.168.1.245:8077/jihad-image-menu.html?v=2: connected at +1 s, load done at +7 s, 11 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job
    WAIT ok 18-text state = [loaded]
    WAIT ok 21-line: [jihad-bs] inject imageinfo 120 175 -> image 2x2 image/png data=0 srclen=44 base=1 title=1 alt=1
    WAIT ok 23-line: [jihad-bs] inject imageinfo 340 175 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=1
    WAIT ok 25-line: [jihad-bs] inject imageinfo 120 375 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=1
    WAIT ok 27-line: [jihad-bs] inject imageinfo 340 375 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=0
    WAIT ok 29-line: [jihad-bs] inject imageinfo 120 575 -> image 8x8 image/png data=1 srclen=418 base=1 title=0 alt=1
    WAIT ok 31-line: [jihad-bs] inject imageinfo 340 575 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=0
    WAIT ok 33-line: [jihad-bs] inject imageinfo 600 900 -> none 0x0  data=0 srclen=0 base=0 title=0 alt=0
    WAIT ok 35-line: [jihad-bs] saveImage q=-1: saved (73 bytes) in the folder asked, shown, a name of 18 characters
    WAIT ok 37-line: [jihad-bs] saveImage q=-1: saved (296 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 39-line: [jihad-bs] saveImage q=-1: saved (215 bytes) in the folder asked, shown, a name of 14 characters
    WAIT ok 41-line: [jihad-bs] saveImage q=-1: not begun (a folder not the card's to name)
    WAIT ok 43-line: [jihad-bs] saveImage q=-1: not begun (no image there)
    WAIT ok 45-line: [jihad-bs] copyImage q=-1: on the clipboard
    CHECK ok 47-probe-has: the probe's answer holds [focused true]
    WAIT ok 49-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    WAIT ok 50-text paste = [paste files=1 type=image/png]
    WAIT ok 51-text richstate = [rich imgs=1 text=0 plain=0]
    CHECK ok 53-probe-has: the probe's answer holds [focused true]
    WAIT ok 55-text richstate = [rich imgs=1 text=0 plain=44]

### mochi / keyboard-fields — pass

    mochi card on http://192.168.1.245:8077/jihad-input-echo.html: connected at +1 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 297 landed on document y 279)
    CHECK ok 9-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 10-visible: area on the screen at 9,156-484,196 (the reach ends at 600, keyboard 1)
    CHECK ok 12-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 13-launch: load done
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 109 landed on document y 31)
    CHECK ok 16-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 17-visible: field on the screen at 16,280-522,315 (the reach ends at 600, keyboard 1)

### mochi / long-press-menu — pass

    mochi card on http://192.168.1.245:8077/jihad-card-events.html: connected at +2 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's J
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 109 landed on document y 31)
    WAIT ok 10-differs 0,300,756,900
    WAIT ok 12-still 0,300,756,900
    WAIT ok 14-load
    CHECK ok 15-url: load done uri=http://192.168.1.245:8077/jihad-long-static.html

### mochi / long-press-text-field — pass

    mochi card on http://192.168.1.245:8077/jihad-card-events.html: connected at +1 s, load done at +7 s, 10 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's 
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 109 landed on document y 31)
    WAIT ok 10-differs 0,100,756,600
    WAIT ok 13-still 0,100,756,600
    WAIT ok 15-line: [jihad-bs] hold at 270,219 editable=1 wasFocused=0
    WAIT ok 18-still 0,100,400,240
    WAIT ok 20-load
    CHECK ok 21-url: load done uri=http://192.168.1.245:8077/jihad-long-static.html

### mochi / settings-typing — pass

    mochi card on about:settings: connected at +1 s, load done at +6 s, 3 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITOR)
    WAIT ok 7-rect page-title
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 113 landed on document y 35)
    WAIT ok 10-rect sel:button.pane-tab.on[data-pane='content']
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 15-pref browser.display.background_color = [#FFFFFFx]
    CHECK ok 17-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)

### mochi / typing-caret — pass

    mochi card on http://192.168.1.245:8077/jihad-input-echo.html: connected at +2 s, load done at +8 s, 10 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 297 landed on document y 279)
    CHECK ok 9-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 11-text echo = [plain n=6 c=0 last=[abcdef] value=[abcdef] area n=0 c=0 last=[] value=[] ctl n=0 c=0 last=[] state=[] value=[] num n=0 c=0 last=[] value=[] focus=plain keydowns=0]
    WAIT ok 13-text echo = [plain n=12 c=0 last=[] value=[] area n=0 c=0 last=[] value=[] ctl n=0 c=0 last=[] state=[] value=[] num n=0 c=0 last=[] value=[] focus=plain keydowns=0]
    CHECK ok 15-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)

### mojo / find-hold-menu — pass

    mojo card on http://192.168.1.245:8077/jihad-find.html: connected at +2 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 124 landed on document y 51)
    WAIT ok 12-line: [jihad-bs] notify: page-hold: {"editable":false,"readOnly":false,"selected":false} (pushed)
    WAIT ok 13-differs 0,100,500,500
    WAIT ok 14-still 0,100,500,500
    CHECK ok 16-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 18-line: [jihad-bs] find (5 bytes) -> 1
    WAIT ok 19-line: [jihad-bs] notify: find-result: {"index":1,"total":6,"more":false,"wrapped":false} (pushed)
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 page: find: cleared
    CHECK ok 23-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)

### mojo / flash-clipboard-out — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=text&clip=1: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express l
    WAIT ok 16-text ready = [ready text ver=WEB 10,3,185,65 stage=400x300]
    WAIT ok 19-text clip = [clip set]
    CHECK ok 20-clipboard: the system clipboard holds [jihad-prime-41]
    CHECK ok 22-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 24-line: [jihad-bs] hold at 224,385 editable=1 wasFocused=1
    WAIT ok 27-text pfv = [pf jihad-prime-41]
    CHECK ok 29-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 31-text file = [file browse false]
    WAIT ok 33-text file = [file download false]
    CHECK ok 34-quiet: no line jihad-dl\|dialog  for 4 s

### mojo / frame-field-hold — pass

    mojo card on http://192.168.1.245:8077/jihad-frame-field.html: connected at +1 s, load done at +6 s, 7 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 9-rect f
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 142 landed on document y 88)
    WAIT ok 12-line: [jihad-bs] hold at 77,336 editable=0 wasFocused=0
    WAIT ok 13-line: [jihad-bs] js-console (no source):0:0 page: hold: editable=false readOnly=false selected=true
    WAIT ok 15-still f
    WAIT ok 18-line: [jihad-bs] hold at 117,396 editable=1 wasFocused=0
    WAIT ok 19-line: [jihad-bs] js-console (no source):0:0 page: hold: editable=true readOnly=false selected=false
    WAIT ok 22-line: [jihad-bs] notify: page-hold: {"editable":true,"readOnly":false,"selected":false} (pushed)
    WAIT ok 23-differs f
    CHECK ok 24-region-changed: region 13,314-756,519: colours 628 hash 6ae57101 rows 205 uniform 0 light 326-444 blue none against the sample's hash f960ff65
    CHECK ok 25-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 30-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 32-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 34-line: [jihad-bs] hold at 117,396 editable=1 wasFocused=1
    WAIT ok 35-line: [jihad-bs] js-console (no source):0:0 page: hold: editable=true readOnly=false selected=false

### mojo / image-menu-copy-frame — pass

    mojo card on http://192.168.1.245:8079/jihad-image-one.html?k=slowgif: connected at +2 s, load done at +7 s, 20 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the
    WAIT ok 13-text note = [slow: second frame]
    WAIT ok 17-line: [jihad-bs] copyImage q=3: on the clipboard
    CHECK ok 18-clipboard: the system clipboard holds [http://192.168.1.245:8079/img/slow.gif]
    CHECK ok 20-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 22-line: [jihad-bs] hold at 232,457 editable=1 wasFocused=1
    WAIT ok 24-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    WAIT ok 25-text pastepx = [px=40,80,220 64x48]
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)

### mojo / image-menu-copy — pass

    mojo card on http://192.168.1.245:8077/jihad-image-one.html?k=plain: connected at +2 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the jo
    WAIT ok 14-text state = [loaded]
    WAIT ok 20-line: [jihad-bs] copyImage q=3: on the clipboard
    CHECK ok 21-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-plain-ok.png]
    CHECK ok 25-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 27-line: [jihad-bs] hold at 232,457 editable=1 wasFocused=1
    WAIT ok 30-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    WAIT ok 31-text paste = [paste files=1 type=image/png]
    WAIT ok 32-text richstate = [rich imgs=1 text=0 plain=0]
    CHECK ok 37-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 39-line: [jihad-bs] hold at 234,563 editable=1 wasFocused=1
    WAIT ok 41-text richstate = [rich imgs=1 text=0 plain=44]
    CHECK ok 46-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 48-line: [jihad-bs] hold at 232,457 editable=1 wasFocused=1
    WAIT ok 50-text richtext = [text[later-words]]
    CHECK ok 52-text-lacks: paste = [paste files=1 type=image/png] lacks [files=2]
    CHECK ok 54-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)

### mojo / image-menu-daemon — pass

    mojo card on http://192.168.1.245:8077/jihad-image-menu.html?v=2: connected at +1 s, load done at +7 s, 11 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 18-text state = [loaded]
    WAIT ok 21-line: [jihad-bs] inject imageinfo 120 175 -> image 2x2 image/png data=0 srclen=44 base=1 title=1 alt=1
    WAIT ok 23-line: [jihad-bs] inject imageinfo 340 175 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=1
    WAIT ok 25-line: [jihad-bs] inject imageinfo 120 375 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=1
    WAIT ok 27-line: [jihad-bs] inject imageinfo 340 375 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=0
    WAIT ok 29-line: [jihad-bs] inject imageinfo 120 575 -> image 8x8 image/png data=1 srclen=418 base=1 title=0 alt=1
    WAIT ok 31-line: [jihad-bs] inject imageinfo 340 575 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=0
    WAIT ok 33-line: [jihad-bs] inject imageinfo 600 900 -> none 0x0  data=0 srclen=0 base=0 title=0 alt=0
    WAIT ok 35-line: [jihad-bs] saveImage q=-1: saved (73 bytes) in the folder asked, shown, a name of 18 characters
    WAIT ok 37-line: [jihad-bs] saveImage q=-1: saved (296 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 39-line: [jihad-bs] saveImage q=-1: saved (215 bytes) in the folder asked, shown, a name of 14 characters
    WAIT ok 41-line: [jihad-bs] saveImage q=-1: not begun (a folder not the card's to name)
    WAIT ok 43-line: [jihad-bs] saveImage q=-1: not begun (no image there)
    WAIT ok 45-line: [jihad-bs] copyImage q=-1: on the clipboard
    CHECK ok 47-probe-has: the probe's answer holds [focused true]
    WAIT ok 49-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    WAIT ok 50-text paste = [paste files=1 type=image/png]
    WAIT ok 51-text richstate = [rich imgs=1 text=0 plain=0]
    CHECK ok 53-probe-has: the probe's answer holds [focused true]
    WAIT ok 55-text richstate = [rich imgs=1 text=0 plain=44]

### mojo / keyboard-fields — pass

    mojo card on http://192.168.1.245:8077/jihad-input-echo.html: connected at +1 s, load done at +6 s, 9 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 292 landed on document y 279)
    CHECK ok 9-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 10-visible: area on the screen at 9,151-484,191 (the reach ends at 600, keyboard 1)
    CHECK ok 12-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 13-launch: load done
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 104 landed on document y 31)
    CHECK ok 16-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 17-visible: field on the screen at 16,275-522,310 (the reach ends at 600, keyboard 1)

### mojo / long-press-menu — pass

    mojo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +1 s, load done at +6 s, 6 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 104 landed on document y 31)
    WAIT ok 10-differs 0,300,756,900
    WAIT ok 12-still 0,300,756,900
    WAIT ok 14-load
    CHECK ok 15-url: load done uri=http://192.168.1.245:8077/jihad-long-static.html

### mojo / long-press-text-field — pass

    mojo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 104 landed on document y 31)
    WAIT ok 10-differs 0,100,756,600
    WAIT ok 13-still 0,100,756,600
    WAIT ok 15-line: [jihad-bs] hold at 270,219 editable=1 wasFocused=0
    WAIT ok 18-still 0,100,400,240
    WAIT ok 20-load
    CHECK ok 21-url: load done uri=http://192.168.1.245:8077/jihad-long-static.html

### mojo / settings-typing — pass

    mojo card on about:settings: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITOR)
    WAIT ok 7-rect page-title
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 108 landed on document y 35)
    WAIT ok 10-rect sel:button.pane-tab.on[data-pane='content']
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 15-pref browser.display.background_color = [#FFFFFFx]
    CHECK ok 17-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)

### mojo / typing-caret — pass

    mojo card on http://192.168.1.245:8077/jihad-input-echo.html: connected at +1 s, load done at +7 s, 12 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 292 landed on document y 279)
    CHECK ok 9-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 11-text echo = [plain n=6 c=0 last=[abcdef] value=[abcdef] area n=0 c=0 last=[] value=[] ctl n=0 c=0 last=[] state=[] value=[] num n=0 c=0 last=[] value=[] focus=plain keydowns=0]
    WAIT ok 13-text echo = [plain n=12 c=0 last=[] value=[] area n=0 c=0 last=[] value=[] ctl n=0 c=0 last=[] state=[] value=[] num n=0 c=0 last=[] value=[] focus=plain keydowns=0]
    CHECK ok 15-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)

