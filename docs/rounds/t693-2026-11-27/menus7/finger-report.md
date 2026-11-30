# Finger suite report — 2026-11-30T08:39:25

Shells: enyo, mochi, mojo. Scripts: 18. 4432 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | flash-clipboard-out | **pass** | 10 ok, 0 failed | CHECK ok 34-quiet: no line jihad-dl\/dialog  for 4 s; frames: kept/enyo-flash-clipboard-out-menu_.jpg | cavekit-flash.md R7 |
| enyo | frame-field-hold | **pass** | 14 ok, 0 failed | WAIT ok 35-line: [jihad-bs] js-console (no source):0:0 page: hold: editable=true readOnly=false selected=false; frames: kept/enyo-frame-field-hold-field-menu_.jpg | cavekit-ui-shell.md R7 |
| enyo | image-menu-address | **pass** | 12 ok, 0 failed | CHECK ok 39-clipboard: the system clipboard holds [before-the-long-one]; frames: kept/enyo-image-menu-address-menu_-screen.jpg, kept/enyo-image-menu-address-word_-screen.jpg, kept/enyo-image-menu-address-too-long_-screen.jpg | cavekit-image-menu.md R3 |
| enyo | image-menu-copy-frame | **pass** | 8 ok, 0 failed | CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused) | cavekit-image-menu.md R2 |
| enyo | image-menu-copy | **pass** | 16 ok, 0 failed | CHECK ok 54-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused); frames: kept/enyo-image-menu-copy-menu_-screen.jpg, kept/enyo-image-menu-copy-word_-screen.jpg, kept/enyo-image-menu-copy-rich-menu_-screen.jpg, kept/enyo-image-menu-copy-pasted_-screen.jpg | cavekit-image-menu.md R2 |
| enyo | image-menu-daemon | **pass** | 20 ok, 0 failed | WAIT ok 55-text richstate = [rich imgs=1 text=0 plain=44]; frames: kept/enyo-image-menu-daemon-page_.jpg | cavekit-image-menu.md R4 |
| enyo | image-menu-fail | **pass** | 19 ok, 0 failed | image mounts: 4 of 4 mounted, full0 has 0 KB free wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/ photos: 0 of the scripts' own pictures at the top of the media storage before the run; the system's file watcher ; frames: kept/enyo-image-menu-fail-gone-word_-screen.jpg, kept/enyo-image-menu-fail-refused-word_-screen.jpg | cavekit-image-menu.md R4 |
| enyo | image-menu-kinds | **pass** | 23 ok, 0 failed | WAIT ok 66-line: [jihad-bs] inject imageinfo 120 175 -> image 64x48 image/png data=0 srclen=39 base=1 title=0 alt=1; frames: kept/enyo-image-menu-kinds-page_.jpg | cavekit-image-menu.md R4 |
| enyo | image-menu-linked | **pass** | 7 ok, 0 failed | CHECK ok 26-quiet: no line imageInfo q=\/saveImage q=\/copyImage q= for 3 s; frames: kept/enyo-image-menu-linked-linked-menu_-screen.jpg, kept/enyo-image-menu-linked-words-menu_-screen.jpg | cavekit-image-menu.md R1 |
| enyo | image-menu-page-hold | **pass** | 18 ok, 0 failed | CHECK ok 47-clipboard: the system clipboard holds [before-the-script]; frames: kept/enyo-image-menu-page-hold-handled_-screen.jpg, kept/enyo-image-menu-page-hold-heard-menu_-screen.jpg, kept/enyo-image-menu-page-hold-synth_-screen.jpg | cavekit-image-menu.md R1 |
| enyo | image-menu-photos | **pass** | 7 ok, 0 failed | photos: 0 of the scripts' own pictures at the top of the media storage before the run; the system's file watcher is working; frames: kept/enyo-image-menu-photos-menu_-screen.jpg, kept/enyo-image-menu-photos-word_-screen.jpg | cavekit-image-menu.md R4 |
| enyo | image-menu-wallpaper-gif | **pass** | 6 ok, 0 failed | wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/; frames: kept/enyo-image-menu-wallpaper-gif-menu_-screen.jpg, kept/enyo-image-menu-wallpaper-gif-word_-screen.jpg | cavekit-image-menu.md R5 |
| enyo | image-menu-wallpaper-stays | **pass** | 5 ok, 0 failed | wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/; frames: kept/enyo-image-menu-wallpaper-stays-after-restart_-screen.jpg | cavekit-image-menu.md R5 |
| enyo | image-menu-wallpaper | **pass** | 6 ok, 0 failed | wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/; frames: kept/enyo-image-menu-wallpaper-menu_-screen.jpg, kept/enyo-image-menu-wallpaper-word_-screen.jpg, kept/enyo-image-menu-wallpaper-cardview_-screen.jpg, kept/enyo-image-menu-wallpaper-back_-screen.jpg | cavekit-image-menu.md R5 |
| enyo | keyboard-fields | **pass** | 6 ok, 0 failed | CHECK ok 17-visible: field on the screen at 16,284-522,319 (the reach ends at 600, keyboard 1) | cavekit-input-bridging.md R2 |
| enyo | long-press-text-field | **pass** | 6 ok, 0 failed | CHECK ok 21-url: load done uri=http://192.168.1.245:8077/jihad-long-static.html; frames: kept/enyo-long-press-text-field-hold-text_.jpg, kept/enyo-long-press-text-field-hold-field_.jpg | cavekit-ui-shell.md R7 |
| enyo | typing-caret | **pass** | 4 ok, 0 failed | CHECK ok 15-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused) | cavekit-input-bridging.md R2 |
| mochi | flash-clipboard-out | **pass** | 10 ok, 0 failed | CHECK ok 34-quiet: no line jihad-dl\/dialog  for 4 s; frames: kept/mochi-flash-clipboard-out-menu_.jpg | cavekit-flash.md R7 |
| mochi | frame-field-hold | **pass** | 14 ok, 0 failed | WAIT ok 35-line: [jihad-bs] js-console (no source):0:0 page: hold: editable=true readOnly=false selected=false; frames: kept/mochi-frame-field-hold-field-menu_.jpg | cavekit-ui-shell.md R7 |
| mochi | image-menu-address | **pass** | 12 ok, 0 failed | CHECK ok 39-clipboard: the system clipboard holds [before-the-long-one]; frames: kept/mochi-image-menu-address-menu_-screen.jpg, kept/mochi-image-menu-address-word_-screen.jpg, kept/mochi-image-menu-address-too-long_-screen.jpg | cavekit-image-menu.md R3 |
| mochi | image-menu-copy-frame | **pass** | 8 ok, 0 failed | CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused) | cavekit-image-menu.md R2 |
| mochi | image-menu-copy | **pass** | 16 ok, 0 failed | CHECK ok 54-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused); frames: kept/mochi-image-menu-copy-menu_-screen.jpg, kept/mochi-image-menu-copy-word_-screen.jpg, kept/mochi-image-menu-copy-rich-menu_-screen.jpg, kept/mochi-image-menu-copy-pasted_-screen.jpg | cavekit-image-menu.md R2 |
| mochi | image-menu-daemon | **pass** | 20 ok, 0 failed | WAIT ok 55-text richstate = [rich imgs=1 text=0 plain=44]; frames: kept/mochi-image-menu-daemon-page_.jpg | cavekit-image-menu.md R4 |
| mochi | image-menu-fail | **pass** | 19 ok, 0 failed | image mounts: 4 of 4 mounted, full0 has 0 KB free wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/ photos: 0 of the scripts' own pictures at the top of the media storage before the run; the system's file watcher ; frames: kept/mochi-image-menu-fail-gone-word_-screen.jpg, kept/mochi-image-menu-fail-refused-word_-screen.jpg | cavekit-image-menu.md R4 |
| mochi | image-menu-kinds | **pass** | 23 ok, 0 failed | WAIT ok 66-line: [jihad-bs] inject imageinfo 120 175 -> image 64x48 image/png data=0 srclen=39 base=1 title=0 alt=1; frames: kept/mochi-image-menu-kinds-page_.jpg | cavekit-image-menu.md R4 |
| mochi | image-menu-linked | **pass** | 7 ok, 0 failed | CHECK ok 26-quiet: no line imageInfo q=\/saveImage q=\/copyImage q= for 3 s; frames: kept/mochi-image-menu-linked-linked-menu_-screen.jpg, kept/mochi-image-menu-linked-words-menu_-screen.jpg | cavekit-image-menu.md R1 |
| mochi | image-menu-page-hold | **pass** | 18 ok, 0 failed | CHECK ok 47-clipboard: the system clipboard holds [before-the-script]; frames: kept/mochi-image-menu-page-hold-handled_-screen.jpg, kept/mochi-image-menu-page-hold-heard-menu_-screen.jpg, kept/mochi-image-menu-page-hold-synth_-screen.jpg | cavekit-image-menu.md R1 |
| mochi | image-menu-photos | **pass** | 7 ok, 0 failed | photos: 0 of the scripts' own pictures at the top of the media storage before the run; the system's file watcher is working; frames: kept/mochi-image-menu-photos-menu_-screen.jpg, kept/mochi-image-menu-photos-word_-screen.jpg | cavekit-image-menu.md R4 |
| mochi | image-menu-wallpaper-gif | **pass** | 6 ok, 0 failed | wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/; frames: kept/mochi-image-menu-wallpaper-gif-menu_-screen.jpg, kept/mochi-image-menu-wallpaper-gif-word_-screen.jpg | cavekit-image-menu.md R5 |
| mochi | image-menu-wallpaper-stays | **pass** | 5 ok, 0 failed | wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/; frames: kept/mochi-image-menu-wallpaper-stays-after-restart_-screen.jpg | cavekit-image-menu.md R5 |
| mochi | image-menu-wallpaper | **pass** | 6 ok, 0 failed | wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/; frames: kept/mochi-image-menu-wallpaper-menu_-screen.jpg, kept/mochi-image-menu-wallpaper-word_-screen.jpg, kept/mochi-image-menu-wallpaper-cardview_-screen.jpg, kept/mochi-image-menu-wallpaper-back_-screen.jpg | cavekit-image-menu.md R5 |
| mochi | keyboard-fields | **pass** | 6 ok, 0 failed | CHECK ok 17-visible: field on the screen at 16,280-522,315 (the reach ends at 600, keyboard 1) | cavekit-input-bridging.md R2 |
| mochi | long-press-text-field | **pass** | 6 ok, 0 failed | CHECK ok 21-url: load done uri=http://192.168.1.245:8077/jihad-long-static.html; frames: kept/mochi-long-press-text-field-hold-text_.jpg, kept/mochi-long-press-text-field-hold-field_.jpg | cavekit-ui-shell.md R7 |
| mochi | mochi-paste | **pass** | 6 ok, 0 failed | CHECK ok 20-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused); frames: kept/mochi-mochi-paste-mochi-field-sheet_.jpg | cavekit-mochi-ui.md R2 |
| mochi | typing-caret | **pass** | 4 ok, 0 failed | CHECK ok 15-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused) | cavekit-input-bridging.md R2 |
| mojo | flash-clipboard-out | **pass** | 10 ok, 0 failed | CHECK ok 34-quiet: no line jihad-dl\/dialog  for 4 s; frames: kept/mojo-flash-clipboard-out-menu_.jpg | cavekit-flash.md R7 |
| mojo | frame-field-hold | **pass** | 14 ok, 0 failed | WAIT ok 35-line: [jihad-bs] js-console (no source):0:0 page: hold: editable=true readOnly=false selected=false; frames: kept/mojo-frame-field-hold-field-menu_.jpg | cavekit-ui-shell.md R7 |
| mojo | image-menu-address | **fail** | 9 ok, 3 failed | CHECK FAIL 12-wait-text: state never read loaded within the bound / CHECK FAIL 18-wait-line: no line imageInfo q=[0-9]*: an image (200x150 image/svg.xml) within the bound / CHECK FAIL 19-clipboard: the system clipboard holds [before-the-copy], wanted [http://192.168.1.245:8077/jihad-im-bee.svg]; frames: kept/mojo-image-menu-address-12-wait-text_.jpg, kept/mojo-image-menu-address-menu_-screen.jpg, kept/mojo-image-menu-address-18-wait-line_.jpg, kept/mojo-image-menu-address-19-clipboard_.jpg, kept/mojo-image-menu-address-word_-screen.jpg, kept/mojo-image-menu-address-too-long_-screen.jpg | cavekit-image-menu.md R3 |
| mojo | image-menu-copy-frame | **pass** | 8 ok, 0 failed | CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused) | cavekit-image-menu.md R2 |
| mojo | image-menu-copy | **pass** | 16 ok, 0 failed | CHECK ok 54-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused); frames: kept/mojo-image-menu-copy-menu_-screen.jpg, kept/mojo-image-menu-copy-word_-screen.jpg, kept/mojo-image-menu-copy-rich-menu_-screen.jpg, kept/mojo-image-menu-copy-pasted_-screen.jpg | cavekit-image-menu.md R2 |
| mojo | image-menu-daemon | **pass** | 20 ok, 0 failed | WAIT ok 55-text richstate = [rich imgs=1 text=0 plain=44]; frames: kept/mojo-image-menu-daemon-page_.jpg | cavekit-image-menu.md R4 |
| mojo | image-menu-fail | **pass** | 19 ok, 0 failed | image mounts: 4 of 4 mounted, full0 has 0 KB free wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/ photos: 0 of the scripts' own pictures at the top of the media storage before the run; the system's file watcher ; frames: kept/mojo-image-menu-fail-gone-word_-screen.jpg, kept/mojo-image-menu-fail-refused-word_-screen.jpg | cavekit-image-menu.md R4 |
| mojo | image-menu-kinds | **pass** | 23 ok, 0 failed | WAIT ok 66-line: [jihad-bs] inject imageinfo 120 175 -> image 64x48 image/png data=0 srclen=39 base=1 title=0 alt=1; frames: kept/mojo-image-menu-kinds-page_.jpg | cavekit-image-menu.md R4 |
| mojo | image-menu-linked | **pass** | 7 ok, 0 failed | CHECK ok 26-quiet: no line imageInfo q=\/saveImage q=\/copyImage q= for 3 s; frames: kept/mojo-image-menu-linked-linked-menu_-screen.jpg, kept/mojo-image-menu-linked-words-menu_-screen.jpg | cavekit-image-menu.md R1 |
| mojo | image-menu-page-hold | **fail** | 16 ok, 2 failed | CHECK FAIL 22-wait-line: no line hold: the page handled the contextmenu event itself, no menu within the bound / CHECK FAIL 23-wait-text: note never read handled contextmenu=1 within the bound; frames: kept/mojo-image-menu-page-hold-22-wait-line_.jpg, kept/mojo-image-menu-page-hold-23-wait-text_.jpg, kept/mojo-image-menu-page-hold-handled_-screen.jpg, kept/mojo-image-menu-page-hold-heard-menu_-screen.jpg, kept/mojo-image-menu-page-hold-synth_-screen.jpg | cavekit-image-menu.md R1 |
| mojo | image-menu-photos | **pass** | 7 ok, 0 failed | photos: 0 of the scripts' own pictures at the top of the media storage before the run; the system's file watcher is working; frames: kept/mojo-image-menu-photos-menu_-screen.jpg, kept/mojo-image-menu-photos-word_-screen.jpg | cavekit-image-menu.md R4 |
| mojo | image-menu-wallpaper-gif | **pass** | 6 ok, 0 failed | wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/; frames: kept/mojo-image-menu-wallpaper-gif-menu_-screen.jpg, kept/mojo-image-menu-wallpaper-gif-word_-screen.jpg | cavekit-image-menu.md R5 |
| mojo | image-menu-wallpaper-stays | **pass** | 5 ok, 0 failed | wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/; frames: kept/mojo-image-menu-wallpaper-stays-after-restart_-screen.jpg | cavekit-image-menu.md R5 |
| mojo | image-menu-wallpaper | **pass** | 6 ok, 0 failed | wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/; frames: kept/mojo-image-menu-wallpaper-menu_-screen.jpg, kept/mojo-image-menu-wallpaper-word_-screen.jpg, kept/mojo-image-menu-wallpaper-cardview_-screen.jpg, kept/mojo-image-menu-wallpaper-back_-screen.jpg | cavekit-image-menu.md R5 |
| mojo | keyboard-fields | **pass** | 6 ok, 0 failed | CHECK ok 17-visible: field on the screen at 16,275-522,310 (the reach ends at 600, keyboard 1) | cavekit-input-bridging.md R2 |
| mojo | long-press-text-field | **pass** | 6 ok, 0 failed | CHECK ok 21-url: load done uri=http://192.168.1.245:8077/jihad-long-static.html; frames: kept/mojo-long-press-text-field-hold-text_.jpg, kept/mojo-long-press-text-field-hold-field_.jpg | cavekit-ui-shell.md R7 |
| mojo | typing-caret | **pass** | 4 ok, 0 failed | CHECK ok 15-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused) | cavekit-input-bridging.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (80150/904392922) jihad (start) running, process 28554
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (80156/286724328) jihad-mochi (start) running, process 2378
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (80164/600673216) jihad-mojo (start) running, process 9063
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
DEVICE ok overall: 1% of /tmp used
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

### enyo / flash-clipboard-out — pass

    enyo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=text&clip=1: connected at +2 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express l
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

    enyo card on http://192.168.1.245:8077/jihad-frame-field.html: connected at +3 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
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

### enyo / image-menu-address — pass

    enyo card on http://192.168.1.245:8077/jihad-image-one.html?k=pic: connected at +2 s, load done at +7 s, 11 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job
    WAIT ok 12-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] imageInfo q=1: an image (200x150 image/svg+xml)
    CHECK ok 19-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-im-bee.svg]
    WAIT ok 21-launch: load done
    WAIT ok 22-text state = [loaded]
    WAIT ok 27-line: [jihad-bs] imageInfo q=3: an image (200x150 image/svg+xml)
    CHECK ok 28-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-im-bee.svg]
    WAIT ok 29-launch: load done
    WAIT ok 30-text state = [loaded]
    WAIT ok 35-line: [jihad-bs] imageInfo q=5: an image (200x150 image/svg+xml)
    CHECK ok 37-clipboard: the system clipboard holds [before-the-long-one]
    CHECK ok 39-clipboard: the system clipboard holds [before-the-long-one]

### enyo / image-menu-copy-frame — pass

    enyo card on http://192.168.1.245:8079/jihad-image-one.html?k=slowgif: connected at +3 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the 
    WAIT ok 13-text note = [slow: second frame]
    WAIT ok 17-line: [jihad-bs] copyImage q=1: on the clipboard
    CHECK ok 18-clipboard: the system clipboard holds [http://192.168.1.245:8079/img/slow.gif]
    CHECK ok 20-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 22-line: [jihad-bs] hold at 232,403 editable=1 wasFocused=1
    WAIT ok 24-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    WAIT ok 25-text pastepx = [px=40,80,220 64x48]
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)

### enyo / image-menu-copy — pass

    enyo card on http://192.168.1.245:8077/jihad-image-one.html?k=plain: connected at +2 s, load done at +7 s, 11 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the j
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

    enyo card on http://192.168.1.245:8077/jihad-image-menu.html?v=2: connected at +1 s, load done at +8 s, 14 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job'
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

### enyo / image-menu-fail — pass

    enyo card on http://192.168.1.245:8077/jihad-image-one.html?k=earth: connected at +2 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 16-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] saveImage q=-1: failed, nothing left (the storage is full)
    CHECK ok 19-no-file: no file /media/internal/jihad-fl-mounts/full/*
    WAIT ok 21-line: [jihad-bs] saveImage q=-1: failed, nothing left (the storage is full)
    CHECK ok 22-no-file: no file /media/internal/jihad-fl-mounts/tail/*
    WAIT ok 24-line: [jihad-bs] saveImage q=-1: not begun (the storage is full)
    WAIT ok 26-line: [jihad-bs] saveImage q=-1: not begun (the storage is not available)
    WAIT ok 28-line: [jihad-bs] saveImage q=-1: not begun (the storage is not available)
    WAIT ok 29-launch: load done
    WAIT ok 30-text note = [gone: the blob's address revoked]
    WAIT ok 34-line: [jihad-bs] saveImage q=1: not begun (the image is no longer available)
    CHECK ok 36-no-file: no file /media/internal/image*.png
    WAIT ok 37-launch: load done
    WAIT ok 38-text state = [loaded]
    WAIT ok 42-line: [jihad-bs] saveImage q=3: saved (215 bytes) in the folder asked, shown, a name of 23 characters, for the wallpaper
    WAIT ok 43-line: [jihad-bs] saveImage q=4: the wallpaper's scratch file removed
    CHECK ok 45-wallpaper-kept: the wallpaper is still 19.jpg
    CHECK ok 46-no-file: no file /media/internal/.jihad-scratch/*
    WAIT ok 48-line: [jihad-bs] inject imageinfo 120 175 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=1

### enyo / image-menu-kinds — pass

    enyo card on http://192.168.1.245:8079/?v=1: connected at +2 s, load done at +7 s, 15 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITO
    WAIT ok 18-text state = [loaded]
    WAIT ok 21-line: [jihad-bs] inject imageinfo 120 175 -> image 64x48 image/png data=0 srclen=39 base=1 title=0 alt=1
    WAIT ok 23-line: [jihad-bs] inject imageinfo 340 175 -> image 32x24 image/png data=0 srclen=67 base=1 title=0 alt=1
    WAIT ok 25-line: [jihad-bs] inject imageinfo 120 375 -> image 64x48 image/png data=0 srclen=39 base=1 title=0 alt=1
    WAIT ok 27-line: [jihad-bs] inject imageinfo 340 375 -> image 64x48 image/gif data=0 srclen=38 base=1 title=0 alt=1
    WAIT ok 29-line: [jihad-bs] inject imageinfo 120 575 -> image 6000x4000 image/png data=0 srclen=39 base=1 title=0 alt=1
    WAIT ok 31-line: [jihad-bs] inject imageinfo 340 575 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=0
    WAIT ok 33-line: [jihad-bs] inject imageinfo 120 775 -> image 64x48 image/png data=0 srclen=41 base=1 title=0 alt=1
    WAIT ok 35-line: [jihad-bs] inject imageinfo 340 775 -> image 64x48 image/png data=0 srclen=51 base=1 title=0 alt=1
    WAIT ok 37-line: [jihad-bs] saveImage q=-1: saved (174 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 39-line: [jihad-bs] saveImage q=-1: saved (174 bytes) in the folder asked, shown, a name of 11 characters
    WAIT ok 41-line: [jihad-bs] saveImage q=-1: saved (106 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 43-line: [jihad-bs] saveImage q=-1: saved (313 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 45-line: [jihad-bs] saveImage q=-1: saved (561 bytes) in the folder asked, shown, a name of 8 characters
    WAIT ok 47-line: [jihad-bs] saveImage q=-1: saved (79895 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 49-line: [jihad-bs] saveImage q=-1: saved (215 bytes) in the folder asked, shown, a name of 14 characters
    WAIT ok 51-line: [jihad-bs] saveImage q=-1: saved (364 bytes) in the folder asked, shown, a name of 11 characters
    WAIT ok 53-line: [jihad-bs] saveImage q=-1: saved (364 bytes) in the folder asked, shown, a name of 19 characters
    WAIT ok 58-line: [jihad-bs] copyImage q=-1: on the clipboard
    WAIT ok 60-line: [jihad-bs] copyImage q=-1: on the clipboard
    WAIT ok 62-line: [jihad-bs] copyImage q=-1: on the clipboard
    WAIT ok 64-line: [jihad-bs] copyImage q=-1: the image is too large to copy
    WAIT ok 66-line: [jihad-bs] inject imageinfo 120 175 -> image 64x48 image/png data=0 srclen=39 base=1 title=0 alt=1

### enyo / image-menu-linked — pass

    enyo card on http://192.168.1.245:8077/jihad-image-one.html?k=link: connected at +2 s, load done at +7 s, 9 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job
    WAIT ok 12-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] imageInfo q=1: an image (1024x1024 image/jpeg)
    CHECK ok 19-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-wallpaper-earth.jpg]
    WAIT ok 20-launch: load done
    WAIT ok 21-text state = [loaded]
    WAIT ok 23-line: [jihad-bs] hold at 121,175 editable=0 wasFocused=0
    CHECK ok 26-quiet: no line imageInfo q=\|saveImage q=\|copyImage q= for 3 s

### enyo / image-menu-page-hold — pass

    enyo card on http://192.168.1.245:8077/jihad-image-one.html?k=handled: connected at +2 s, load done at +8 s, 12 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the
    WAIT ok 16-text state = [loaded]
    WAIT ok 19-still 230,100,756,600
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 page: hold: the page handled the contextmenu event itself, no menu
    WAIT ok 23-text note = [handled contextmenu=1]
    CHECK ok 25-region-equal: region 230,100-756,600: colours 1 hash 8ccbf15d rows 500 uniform 500 light 100-599 blue none = the sample's hash
    WAIT ok 26-launch: load done
    WAIT ok 27-text state = [loaded]
    WAIT ok 30-line: [jihad-bs] js-console (no source):0:0 page: hold: the page left its contextmenu event alone, the card's menu for the link or image
    WAIT ok 31-text note = [heard contextmenu=1]
    WAIT ok 36-line: [jihad-bs] imageInfo q=2: an image (1024x1024 image/jpeg)
    CHECK ok 37-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-wallpaper-earth.jpg]
    WAIT ok 38-launch: load done
    WAIT ok 39-text state = [loaded]
    WAIT ok 41-still 230,100,756,600
    WAIT ok 43-text note = [synth running]
    CHECK ok 44-quiet: no line imageInfo q=\|saveImage q=\|copyImage q=\|page-hold\|hold at  for 6 s
    CHECK ok 45-region-equal: region 230,100-756,600: colours 1 hash 8ccbf15d rows 500 uniform 500 light 100-599 blue none = the sample's hash
    CHECK ok 47-clipboard: the system clipboard holds [before-the-script]

### enyo / image-menu-photos — pass

    enyo card on http://192.168.1.245:8077/jihad-image-one.html?k=earth: connected at +2 s, load done at +8 s, 13 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 13-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] saveImage q=1: saved (172847 bytes) in the folder asked, shown, a name of 25 characters
    CHECK ok 20-file-sum: /media/internal/jihad-wallpaper-earth.jpg (172847 bytes) has the md5 adac5265f677cd5e32125e2caed376c8
    CHECK ok 21-photos: the media index lists /media/internal/jihad-wallpaper-earth.jpg in the album Miscellaneous
    WAIT ok 25-line: [jihad-bs] saveImage q=3: saved (172847 bytes) in the folder asked, shown, a name of 27 characters
    CHECK ok 26-file-sum: /media/internal/jihad-wallpaper-earth-2.jpg (172847 bytes) has the md5 adac5265f677cd5e32125e2caed376c8
    CHECK ok 27-photos: the media index lists /media/internal/jihad-wallpaper-earth-2.jpg in the album Miscellaneous

### enyo / image-menu-wallpaper-gif — pass

    enyo card on http://192.168.1.245:8079/?v=3: connected at +2 s, load done at +8 s, 20 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITO
    WAIT ok 13-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] saveImage q=1: saved (172 bytes) in the folder asked, shown, a name of 15 characters, for the wallpaper
    CHECK ok 19-wallpaper: the wallpaper is anim-bc9059.png
    WAIT ok 20-line: [jihad-bs] saveImage q=2: the wallpaper's scratch file removed
    CHECK ok 22-file: /media/internal/.wallpapers/anim-bc9059.png (172 bytes) holds [PNG]
    CHECK ok 23-no-file: no file /media/internal/.jihad-scratch/*

### enyo / image-menu-wallpaper-stays — pass

    enyo card on http://192.168.1.245:8077/jihad-wallpaper.html?v=1: connected at +2 s, load done at +7 s, 9 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 13-text state = [loaded]
    WAIT ok 17-line: [jihad-bs] saveImage q=1: saved (172847 bytes) in the folder asked, shown, a name of 32 characters, for the wallpaper
    CHECK ok 18-wallpaper: the wallpaper is jihad-wallpaper-earth-bd8698.jpg
    WAIT ok 19-line: [jihad-bs] saveImage q=2: the wallpaper's scratch file removed
    CHECK ok 21-wallpaper: the wallpaper is jihad-wallpaper-earth-bd8698.jpg

### enyo / image-menu-wallpaper — pass

    enyo card on http://192.168.1.245:8077/jihad-wallpaper.html?v=1: connected at +2 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 15-text state = [loaded]
    WAIT ok 20-line: [jihad-bs] saveImage q=1: saved (172847 bytes) in the folder asked, shown, a name of 32 characters, for the wallpaper
    CHECK ok 21-wallpaper: the wallpaper is jihad-wallpaper-earth-bf55b2.jpg
    WAIT ok 23-line: [jihad-bs] saveImage q=2: the wallpaper's scratch file removed
    CHECK ok 25-no-file: no file /media/internal/.jihad-scratch/*
    CHECK ok 26-wallpaper-kept: the wallpaper before (19.jpg) is still in the system's folder (272905 bytes)

### enyo / keyboard-fields — pass

    enyo card on http://192.168.1.245:8077/jihad-input-echo.html: connected at +2 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 301 landed on document y 279)
    CHECK ok 9-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 10-visible: area on the screen at 9,160-484,200 (the reach ends at 600, keyboard 1)
    CHECK ok 12-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 13-launch: load done
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 113 landed on document y 31)
    CHECK ok 16-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 17-visible: field on the screen at 16,284-522,319 (the reach ends at 600, keyboard 1)

### enyo / long-press-text-field — pass

    enyo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +1 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 113 landed on document y 31)
    WAIT ok 10-differs 0,100,756,600
    WAIT ok 13-still 0,100,756,600
    WAIT ok 15-line: [jihad-bs] hold at 270,219 editable=1 wasFocused=0
    WAIT ok 18-still 0,100,400,240
    WAIT ok 20-load
    CHECK ok 21-url: load done uri=http://192.168.1.245:8077/jihad-long-static.html

### enyo / typing-caret — pass

    enyo card on http://192.168.1.245:8077/jihad-input-echo.html: connected at +3 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 301 landed on document y 279)
    CHECK ok 9-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 11-text echo = [plain n=6 c=0 last=[abcdef] value=[abcdef] area n=0 c=0 last=[] value=[] ctl n=0 c=0 last=[] state=[] value=[] num n=0 c=0 last=[] value=[] focus=plain keydowns=0]
    WAIT ok 13-text echo = [plain n=12 c=0 last=[] value=[] area n=0 c=0 last=[] value=[] ctl n=0 c=0 last=[] state=[] value=[] num n=0 c=0 last=[] value=[] focus=plain keydowns=0]
    CHECK ok 15-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)

### mochi / flash-clipboard-out — pass

    mochi card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=text&clip=1: connected at +2 s, load done at +10 s, 11 content frames at +10 s; the GPU path, frames off the main thread (the expre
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

    mochi card on http://192.168.1.245:8077/jihad-frame-field.html: connected at +1 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's J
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

### mochi / image-menu-address — pass

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=pic: connected at +4 s, load done at +10 s, 14 content frames at +10 s; the GPU path, frames off the main thread (the express lane) (the 
    WAIT ok 12-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] imageInfo q=1: an image (200x150 image/svg+xml)
    CHECK ok 19-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-im-bee.svg]
    WAIT ok 21-launch: load done
    WAIT ok 22-text state = [loaded]
    WAIT ok 27-line: [jihad-bs] imageInfo q=3: an image (200x150 image/svg+xml)
    CHECK ok 28-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-im-bee.svg]
    WAIT ok 29-launch: load done
    WAIT ok 30-text state = [loaded]
    WAIT ok 35-line: [jihad-bs] imageInfo q=5: an image (200x150 image/svg+xml)
    CHECK ok 37-clipboard: the system clipboard holds [before-the-long-one]
    CHECK ok 39-clipboard: the system clipboard holds [before-the-long-one]

### mochi / image-menu-copy-frame — pass

    mochi card on http://192.168.1.245:8079/jihad-image-one.html?k=slowgif: connected at +2 s, load done at +7 s, 16 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (th
    WAIT ok 13-text note = [slow: second frame]
    WAIT ok 17-line: [jihad-bs] copyImage q=1: on the clipboard
    CHECK ok 18-clipboard: the system clipboard holds [http://192.168.1.245:8079/img/slow.gif]
    CHECK ok 20-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 22-line: [jihad-bs] hold at 232,407 editable=1 wasFocused=1
    WAIT ok 24-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    WAIT ok 25-text pastepx = [px=40,80,220 64x48]
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)

### mochi / image-menu-copy — pass

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=plain: connected at +1 s, load done at +7 s, 13 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the 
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

    mochi card on http://192.168.1.245:8077/jihad-image-menu.html?v=2: connected at +2 s, load done at +8 s, 15 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job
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

### mochi / image-menu-fail — pass

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=earth: connected at +1 s, load done at +7 s, 17 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the 
    WAIT ok 16-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] saveImage q=-1: failed, nothing left (the storage is full)
    CHECK ok 19-no-file: no file /media/internal/jihad-fl-mounts/full/*
    WAIT ok 21-line: [jihad-bs] saveImage q=-1: failed, nothing left (the storage is full)
    CHECK ok 22-no-file: no file /media/internal/jihad-fl-mounts/tail/*
    WAIT ok 24-line: [jihad-bs] saveImage q=-1: not begun (the storage is full)
    WAIT ok 26-line: [jihad-bs] saveImage q=-1: not begun (the storage is not available)
    WAIT ok 28-line: [jihad-bs] saveImage q=-1: not begun (the storage is not available)
    WAIT ok 29-launch: load done
    WAIT ok 30-text note = [gone: the blob's address revoked]
    WAIT ok 34-line: [jihad-bs] saveImage q=1: not begun (the image is no longer available)
    CHECK ok 36-no-file: no file /media/internal/image*.png
    WAIT ok 37-launch: load done
    WAIT ok 38-text state = [loaded]
    WAIT ok 42-line: [jihad-bs] saveImage q=3: saved (215 bytes) in the folder asked, shown, a name of 23 characters, for the wallpaper
    WAIT ok 43-line: [jihad-bs] saveImage q=4: the wallpaper's scratch file removed
    CHECK ok 45-wallpaper-kept: the wallpaper is still 19.jpg
    CHECK ok 46-no-file: no file /media/internal/.jihad-scratch/*
    WAIT ok 48-line: [jihad-bs] inject imageinfo 120 175 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=1

### mochi / image-menu-kinds — pass

    mochi card on http://192.168.1.245:8079/?v=1: connected at +1 s, load done at +7 s, 13 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSIT
    WAIT ok 18-text state = [loaded]
    WAIT ok 21-line: [jihad-bs] inject imageinfo 120 175 -> image 64x48 image/png data=0 srclen=39 base=1 title=0 alt=1
    WAIT ok 23-line: [jihad-bs] inject imageinfo 340 175 -> image 32x24 image/png data=0 srclen=67 base=1 title=0 alt=1
    WAIT ok 25-line: [jihad-bs] inject imageinfo 120 375 -> image 64x48 image/png data=0 srclen=39 base=1 title=0 alt=1
    WAIT ok 27-line: [jihad-bs] inject imageinfo 340 375 -> image 64x48 image/gif data=0 srclen=38 base=1 title=0 alt=1
    WAIT ok 29-line: [jihad-bs] inject imageinfo 120 575 -> image 6000x4000 image/png data=0 srclen=39 base=1 title=0 alt=1
    WAIT ok 31-line: [jihad-bs] inject imageinfo 340 575 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=0
    WAIT ok 33-line: [jihad-bs] inject imageinfo 120 775 -> image 64x48 image/png data=0 srclen=41 base=1 title=0 alt=1
    WAIT ok 35-line: [jihad-bs] inject imageinfo 340 775 -> image 64x48 image/png data=0 srclen=51 base=1 title=0 alt=1
    WAIT ok 37-line: [jihad-bs] saveImage q=-1: saved (174 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 39-line: [jihad-bs] saveImage q=-1: saved (174 bytes) in the folder asked, shown, a name of 11 characters
    WAIT ok 41-line: [jihad-bs] saveImage q=-1: saved (106 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 43-line: [jihad-bs] saveImage q=-1: saved (313 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 45-line: [jihad-bs] saveImage q=-1: saved (561 bytes) in the folder asked, shown, a name of 8 characters
    WAIT ok 47-line: [jihad-bs] saveImage q=-1: saved (79895 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 49-line: [jihad-bs] saveImage q=-1: saved (215 bytes) in the folder asked, shown, a name of 14 characters
    WAIT ok 51-line: [jihad-bs] saveImage q=-1: saved (364 bytes) in the folder asked, shown, a name of 11 characters
    WAIT ok 53-line: [jihad-bs] saveImage q=-1: saved (364 bytes) in the folder asked, shown, a name of 19 characters
    WAIT ok 58-line: [jihad-bs] copyImage q=-1: on the clipboard
    WAIT ok 60-line: [jihad-bs] copyImage q=-1: on the clipboard
    WAIT ok 62-line: [jihad-bs] copyImage q=-1: on the clipboard
    WAIT ok 64-line: [jihad-bs] copyImage q=-1: the image is too large to copy
    WAIT ok 66-line: [jihad-bs] inject imageinfo 120 175 -> image 64x48 image/png data=0 srclen=39 base=1 title=0 alt=1

### mochi / image-menu-linked — pass

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=link: connected at +1 s, load done at +6 s, 10 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 12-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] imageInfo q=1: an image (1024x1024 image/jpeg)
    CHECK ok 19-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-wallpaper-earth.jpg]
    WAIT ok 20-launch: load done
    WAIT ok 21-text state = [loaded]
    WAIT ok 23-line: [jihad-bs] hold at 121,175 editable=0 wasFocused=0
    CHECK ok 26-quiet: no line imageInfo q=\|saveImage q=\|copyImage q= for 3 s

### mochi / image-menu-page-hold — pass

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=handled: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the
    WAIT ok 16-text state = [loaded]
    WAIT ok 19-still 230,100,756,600
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 page: hold: the page handled the contextmenu event itself, no menu
    WAIT ok 23-text note = [handled contextmenu=1]
    CHECK ok 25-region-equal: region 230,100-756,600: colours 1 hash 8ccbf15d rows 500 uniform 500 light 100-599 blue none = the sample's hash
    WAIT ok 26-launch: load done
    WAIT ok 27-text state = [loaded]
    WAIT ok 30-line: [jihad-bs] js-console (no source):0:0 page: hold: the page left its contextmenu event alone, the card's menu for the link or image
    WAIT ok 31-text note = [heard contextmenu=1]
    WAIT ok 36-line: [jihad-bs] imageInfo q=2: an image (1024x1024 image/jpeg)
    CHECK ok 37-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-wallpaper-earth.jpg]
    WAIT ok 38-launch: load done
    WAIT ok 39-text state = [loaded]
    WAIT ok 41-still 230,100,756,600
    WAIT ok 43-text note = [synth running]
    CHECK ok 44-quiet: no line imageInfo q=\|saveImage q=\|copyImage q=\|page-hold\|hold at  for 6 s
    CHECK ok 45-region-equal: region 230,100-756,600: colours 1 hash 8ccbf15d rows 500 uniform 500 light 100-599 blue none = the sample's hash
    CHECK ok 47-clipboard: the system clipboard holds [before-the-script]

### mochi / image-menu-photos — pass

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=earth: connected at +1 s, load done at +6 s, 3 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 13-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] saveImage q=1: saved (172847 bytes) in the folder asked, shown, a name of 25 characters
    CHECK ok 20-file-sum: /media/internal/jihad-wallpaper-earth.jpg (172847 bytes) has the md5 adac5265f677cd5e32125e2caed376c8
    CHECK ok 21-photos: the media index lists /media/internal/jihad-wallpaper-earth.jpg in the album Miscellaneous
    WAIT ok 25-line: [jihad-bs] saveImage q=3: saved (172847 bytes) in the folder asked, shown, a name of 27 characters
    CHECK ok 26-file-sum: /media/internal/jihad-wallpaper-earth-2.jpg (172847 bytes) has the md5 adac5265f677cd5e32125e2caed376c8
    CHECK ok 27-photos: the media index lists /media/internal/jihad-wallpaper-earth-2.jpg in the album Miscellaneous

### mochi / image-menu-wallpaper-gif — pass

    mochi card on http://192.168.1.245:8079/?v=3: connected at +1 s, load done at +7 s, 16 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSIT
    WAIT ok 13-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] saveImage q=1: saved (172 bytes) in the folder asked, shown, a name of 15 characters, for the wallpaper
    CHECK ok 19-wallpaper: the wallpaper is anim-d22580.png
    WAIT ok 20-line: [jihad-bs] saveImage q=2: the wallpaper's scratch file removed
    CHECK ok 22-file: /media/internal/.wallpapers/anim-d22580.png (172 bytes) holds [PNG]
    CHECK ok 23-no-file: no file /media/internal/.jihad-scratch/*

### mochi / image-menu-wallpaper-stays — pass

    mochi card on http://192.168.1.245:8077/jihad-wallpaper.html?v=1: connected at +2 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 13-text state = [loaded]
    WAIT ok 17-line: [jihad-bs] saveImage q=1: saved (172847 bytes) in the folder asked, shown, a name of 32 characters, for the wallpaper
    CHECK ok 18-wallpaper: the wallpaper is jihad-wallpaper-earth-d3234c.jpg
    WAIT ok 19-line: [jihad-bs] saveImage q=2: the wallpaper's scratch file removed
    CHECK ok 21-wallpaper: the wallpaper is jihad-wallpaper-earth-d3234c.jpg

### mochi / image-menu-wallpaper — pass

    mochi card on http://192.168.1.245:8077/jihad-wallpaper.html?v=1: connected at +3 s, load done at +8 s, 10 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 15-text state = [loaded]
    WAIT ok 20-line: [jihad-bs] saveImage q=1: saved (172847 bytes) in the folder asked, shown, a name of 32 characters, for the wallpaper
    CHECK ok 21-wallpaper: the wallpaper is jihad-wallpaper-earth-d4dfa1.jpg
    WAIT ok 23-line: [jihad-bs] saveImage q=2: the wallpaper's scratch file removed
    CHECK ok 25-no-file: no file /media/internal/.jihad-scratch/*
    CHECK ok 26-wallpaper-kept: the wallpaper before (19.jpg) is still in the system's folder (272905 bytes)

### mochi / keyboard-fields — pass

    mochi card on http://192.168.1.245:8077/jihad-input-echo.html: connected at +2 s, load done at +8 s, 10 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 297 landed on document y 279)
    CHECK ok 9-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 10-visible: area on the screen at 9,156-484,196 (the reach ends at 600, keyboard 1)
    CHECK ok 12-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 13-launch: load done
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 109 landed on document y 31)
    CHECK ok 16-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 17-visible: field on the screen at 16,280-522,315 (the reach ends at 600, keyboard 1)

### mochi / long-press-text-field — pass

    mochi card on http://192.168.1.245:8077/jihad-card-events.html: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's J
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 109 landed on document y 31)
    WAIT ok 10-differs 0,100,756,600
    WAIT ok 13-still 0,100,756,600
    WAIT ok 15-line: [jihad-bs] hold at 270,219 editable=1 wasFocused=0
    WAIT ok 18-still 0,100,400,240
    WAIT ok 20-load
    CHECK ok 21-url: load done uri=http://192.168.1.245:8077/jihad-long-static.html

### mochi / mochi-paste — pass

    mochi card on http://192.168.1.245:8077/jihad-input-echo.html: connected at +1 s, load done at +7 s, 11 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's J
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 297 landed on document y 279)
    CHECK ok 10-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 13-differs 100,100,668,420
    WAIT ok 16-line: [jihad-bs] insert: the field the hold was on, focused again
    WAIT ok 17-still 100,100,668,420
    CHECK ok 18-text-has: echo = [plain n=1 c=0 last=[mochi-paste-words] value=[mochi-paste-words] area n=0 c=0 last=[] value=[] ctl n=0 c=0 last=[] state=[] value=[] num n=0 c=0 last=[] value=[] focus=plain keydowns=0] holds [value=[mochi-paste-words]]
    CHECK ok 20-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)

### mochi / typing-caret — pass

    mochi card on http://192.168.1.245:8077/jihad-input-echo.html: connected at +3 s, load done at +9 s, 10 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's J
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 297 landed on document y 279)
    CHECK ok 9-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 11-text echo = [plain n=6 c=0 last=[abcdef] value=[abcdef] area n=0 c=0 last=[] value=[] ctl n=0 c=0 last=[] state=[] value=[] num n=0 c=0 last=[] value=[] focus=plain keydowns=0]
    WAIT ok 13-text echo = [plain n=12 c=0 last=[] value=[] area n=0 c=0 last=[] value=[] ctl n=0 c=0 last=[] state=[] value=[] num n=0 c=0 last=[] value=[] focus=plain keydowns=0]
    CHECK ok 15-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)

### mojo / flash-clipboard-out — pass

    mojo card on http://192.168.1.245:8077/jihad-flash-instr.html?movie=text&clip=1: connected at +2 s, load done at +10 s, 12 content frames at +10 s; the GPU path, frames off the main thread (the expres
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

    mojo card on http://192.168.1.245:8077/jihad-frame-field.html: connected at +1 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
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

### mojo / image-menu-address — fail

    mojo card on http://192.168.1.245:8077/jihad-image-one.html?k=pic: connected at +1 s, load done at +7 s, 4 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job'
    CHECK FAIL 12-wait-text: state never read loaded within the bound
    CHECK FAIL 18-wait-line: no line imageInfo q=[0-9]*: an image (200x150 image/svg.xml) within the bound
    CHECK FAIL 19-clipboard: the system clipboard holds [before-the-copy], wanted [http://192.168.1.245:8077/jihad-im-bee.svg]
    WAIT ok 21-launch: load done
    WAIT ok 22-text state = [loaded]
    WAIT ok 27-line: [jihad-bs] imageInfo q=3: an image (200x150 image/svg+xml)
    CHECK ok 28-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-im-bee.svg]
    WAIT ok 29-launch: load done
    WAIT ok 30-text state = [loaded]
    WAIT ok 35-line: [jihad-bs] imageInfo q=7: an image (200x150 image/svg+xml)
    CHECK ok 37-clipboard: the system clipboard holds [before-the-long-one]
    CHECK ok 39-clipboard: the system clipboard holds [before-the-long-one]

### mojo / image-menu-copy-frame — pass

    mojo card on http://192.168.1.245:8079/jihad-image-one.html?k=slowgif: connected at +1 s, load done at +6 s, 9 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the 
    WAIT ok 13-text note = [slow: second frame]
    WAIT ok 17-line: [jihad-bs] copyImage q=3: on the clipboard
    CHECK ok 18-clipboard: the system clipboard holds [http://192.168.1.245:8079/img/slow.gif]
    CHECK ok 20-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 22-line: [jihad-bs] hold at 232,457 editable=1 wasFocused=1
    WAIT ok 24-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    WAIT ok 25-text pastepx = [px=40,80,220 64x48]
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)

### mojo / image-menu-copy — pass

    mojo card on http://192.168.1.245:8077/jihad-image-one.html?k=plain: connected at +2 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the jo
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

    mojo card on http://192.168.1.245:8077/jihad-image-menu.html?v=2: connected at +1 s, load done at +7 s, 12 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job'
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

### mojo / image-menu-fail — pass

    mojo card on http://192.168.1.245:8077/jihad-image-one.html?k=earth: connected at +1 s, load done at +7 s, 17 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 16-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] saveImage q=-1: failed, nothing left (the storage is full)
    CHECK ok 19-no-file: no file /media/internal/jihad-fl-mounts/full/*
    WAIT ok 21-line: [jihad-bs] saveImage q=-1: failed, nothing left (the storage is full)
    CHECK ok 22-no-file: no file /media/internal/jihad-fl-mounts/tail/*
    WAIT ok 24-line: [jihad-bs] saveImage q=-1: not begun (the storage is full)
    WAIT ok 26-line: [jihad-bs] saveImage q=-1: not begun (the storage is not available)
    WAIT ok 28-line: [jihad-bs] saveImage q=-1: not begun (the storage is not available)
    WAIT ok 29-launch: load done
    WAIT ok 30-text note = [gone: the blob's address revoked]
    WAIT ok 34-line: [jihad-bs] saveImage q=3: not begun (the image is no longer available)
    CHECK ok 36-no-file: no file /media/internal/image*.png
    WAIT ok 37-launch: load done
    WAIT ok 38-text state = [loaded]
    WAIT ok 42-line: [jihad-bs] saveImage q=7: saved (215 bytes) in the folder asked, shown, a name of 23 characters, for the wallpaper
    WAIT ok 43-line: [jihad-bs] saveImage q=8: the wallpaper's scratch file removed
    CHECK ok 45-wallpaper-kept: the wallpaper is still 19.jpg
    CHECK ok 46-no-file: no file /media/internal/.jihad-scratch/*
    WAIT ok 48-line: [jihad-bs] inject imageinfo 120 175 -> image 200x150 image/svg+xml data=0 srclen=42 base=1 title=0 alt=1

### mojo / image-menu-kinds — pass

    mojo card on http://192.168.1.245:8079/?v=1: connected at +1 s, load done at +6 s, 6 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITOR
    WAIT ok 18-text state = [loaded]
    WAIT ok 21-line: [jihad-bs] inject imageinfo 120 175 -> image 64x48 image/png data=0 srclen=39 base=1 title=0 alt=1
    WAIT ok 23-line: [jihad-bs] inject imageinfo 340 175 -> image 32x24 image/png data=0 srclen=67 base=1 title=0 alt=1
    WAIT ok 25-line: [jihad-bs] inject imageinfo 120 375 -> image 64x48 image/png data=0 srclen=39 base=1 title=0 alt=1
    WAIT ok 27-line: [jihad-bs] inject imageinfo 340 375 -> image 64x48 image/gif data=0 srclen=38 base=1 title=0 alt=1
    WAIT ok 29-line: [jihad-bs] inject imageinfo 120 575 -> image 6000x4000 image/png data=0 srclen=39 base=1 title=0 alt=1
    WAIT ok 31-line: [jihad-bs] inject imageinfo 340 575 -> image 200x150 image/svg+xml data=0 srclen=40 base=1 title=0 alt=0
    WAIT ok 33-line: [jihad-bs] inject imageinfo 120 775 -> image 64x48 image/png data=0 srclen=41 base=1 title=0 alt=1
    WAIT ok 35-line: [jihad-bs] inject imageinfo 340 775 -> image 64x48 image/png data=0 srclen=51 base=1 title=0 alt=1
    WAIT ok 37-line: [jihad-bs] saveImage q=-1: saved (174 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 39-line: [jihad-bs] saveImage q=-1: saved (174 bytes) in the folder asked, shown, a name of 11 characters
    WAIT ok 41-line: [jihad-bs] saveImage q=-1: saved (106 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 43-line: [jihad-bs] saveImage q=-1: saved (313 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 45-line: [jihad-bs] saveImage q=-1: saved (561 bytes) in the folder asked, shown, a name of 8 characters
    WAIT ok 47-line: [jihad-bs] saveImage q=-1: saved (79895 bytes) in the folder asked, shown, a name of 9 characters
    WAIT ok 49-line: [jihad-bs] saveImage q=-1: saved (215 bytes) in the folder asked, shown, a name of 14 characters
    WAIT ok 51-line: [jihad-bs] saveImage q=-1: saved (364 bytes) in the folder asked, shown, a name of 11 characters
    WAIT ok 53-line: [jihad-bs] saveImage q=-1: saved (364 bytes) in the folder asked, shown, a name of 19 characters
    WAIT ok 58-line: [jihad-bs] copyImage q=-1: on the clipboard
    WAIT ok 60-line: [jihad-bs] copyImage q=-1: on the clipboard
    WAIT ok 62-line: [jihad-bs] copyImage q=-1: on the clipboard
    WAIT ok 64-line: [jihad-bs] copyImage q=-1: the image is too large to copy
    WAIT ok 66-line: [jihad-bs] inject imageinfo 120 175 -> image 64x48 image/png data=0 srclen=39 base=1 title=0 alt=1

### mojo / image-menu-linked — pass

    mojo card on http://192.168.1.245:8077/jihad-image-one.html?k=link: connected at +1 s, load done at +7 s, 12 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the jo
    WAIT ok 12-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] imageInfo q=3: an image (1024x1024 image/jpeg)
    CHECK ok 19-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-wallpaper-earth.jpg]
    WAIT ok 20-launch: load done
    WAIT ok 21-text state = [loaded]
    WAIT ok 23-line: [jihad-bs] hold at 121,175 editable=0 wasFocused=0
    CHECK ok 26-quiet: no line imageInfo q=\|saveImage q=\|copyImage q= for 3 s

### mojo / image-menu-page-hold — fail

    mojo card on http://192.168.1.245:8077/jihad-image-one.html?k=handled: connected at +1 s, load done at +7 s, 13 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the
    WAIT ok 16-text state = [loaded]
    WAIT ok 19-still 230,100,756,600
    CHECK FAIL 22-wait-line: no line hold: the page handled the contextmenu event itself, no menu within the bound
    CHECK FAIL 23-wait-text: note never read handled contextmenu=1 within the bound
    CHECK ok 25-region-equal: region 230,100-756,600: colours 1 hash 8ccbf15d rows 500 uniform 500 light 100-599 blue none = the sample's hash
    WAIT ok 26-launch: load done
    WAIT ok 27-text state = [loaded]
    WAIT ok 30-line: [jihad-bs] js-console (no source):0:0 page: hold: the page left its contextmenu event alone, the card's menu for the link or image
    WAIT ok 31-text note = [heard contextmenu=1]
    WAIT ok 36-line: [jihad-bs] imageInfo q=4: an image (1024x1024 image/jpeg)
    CHECK ok 37-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-wallpaper-earth.jpg]
    WAIT ok 38-launch: load done
    WAIT ok 39-text state = [loaded]
    WAIT ok 41-still 230,100,756,600
    WAIT ok 43-text note = [synth running]
    CHECK ok 44-quiet: no line imageInfo q=\|saveImage q=\|copyImage q=\|page-hold\|hold at  for 6 s
    CHECK ok 45-region-equal: region 230,100-756,600: colours 1 hash 8ccbf15d rows 500 uniform 500 light 100-599 blue none = the sample's hash
    CHECK ok 47-clipboard: the system clipboard holds [before-the-script]

### mojo / image-menu-photos — pass

    mojo card on http://192.168.1.245:8077/jihad-image-one.html?k=earth: connected at +1 s, load done at +7 s, 11 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 13-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] saveImage q=3: saved (172847 bytes) in the folder asked, shown, a name of 25 characters
    CHECK ok 20-file-sum: /media/internal/jihad-wallpaper-earth.jpg (172847 bytes) has the md5 adac5265f677cd5e32125e2caed376c8
    CHECK ok 21-photos: the media index lists /media/internal/jihad-wallpaper-earth.jpg in the album Miscellaneous
    WAIT ok 25-line: [jihad-bs] saveImage q=7: saved (172847 bytes) in the folder asked, shown, a name of 27 characters
    CHECK ok 26-file-sum: /media/internal/jihad-wallpaper-earth-2.jpg (172847 bytes) has the md5 adac5265f677cd5e32125e2caed376c8
    CHECK ok 27-photos: the media index lists /media/internal/jihad-wallpaper-earth-2.jpg in the album Miscellaneous

### mojo / image-menu-wallpaper-gif — pass

    mojo card on http://192.168.1.245:8079/?v=3: connected at +1 s, load done at +7 s, 24 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITO
    WAIT ok 13-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] saveImage q=3: saved (172 bytes) in the folder asked, shown, a name of 15 characters, for the wallpaper
    CHECK ok 19-wallpaper: the wallpaper is anim-eae1d8.png
    WAIT ok 20-line: [jihad-bs] saveImage q=4: the wallpaper's scratch file removed
    CHECK ok 22-file: /media/internal/.wallpapers/anim-eae1d8.png (172 bytes) holds [PNG]
    CHECK ok 23-no-file: no file /media/internal/.jihad-scratch/*

### mojo / image-menu-wallpaper-stays — pass

    mojo card on http://192.168.1.245:8077/jihad-wallpaper.html?v=1: connected at +1 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 13-text state = [loaded]
    WAIT ok 17-line: [jihad-bs] saveImage q=3: saved (172847 bytes) in the folder asked, shown, a name of 32 characters, for the wallpaper
    CHECK ok 18-wallpaper: the wallpaper is jihad-wallpaper-earth-ebcf5d.jpg
    WAIT ok 19-line: [jihad-bs] saveImage q=4: the wallpaper's scratch file removed
    CHECK ok 21-wallpaper: the wallpaper is jihad-wallpaper-earth-ebcf5d.jpg

### mojo / image-menu-wallpaper — pass

    mojo card on http://192.168.1.245:8077/jihad-wallpaper.html?v=1: connected at +2 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 15-text state = [loaded]
    WAIT ok 20-line: [jihad-bs] saveImage q=3: saved (172847 bytes) in the folder asked, shown, a name of 32 characters, for the wallpaper
    CHECK ok 21-wallpaper: the wallpaper is jihad-wallpaper-earth-ed9fbd.jpg
    WAIT ok 23-line: [jihad-bs] saveImage q=4: the wallpaper's scratch file removed
    CHECK ok 25-no-file: no file /media/internal/.jihad-scratch/*
    CHECK ok 26-wallpaper-kept: the wallpaper before (19.jpg) is still in the system's folder (272905 bytes)

### mojo / keyboard-fields — pass

    mojo card on http://192.168.1.245:8077/jihad-input-echo.html: connected at +2 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 292 landed on document y 279)
    CHECK ok 9-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 10-visible: area on the screen at 9,151-484,191 (the reach ends at 600, keyboard 1)
    CHECK ok 12-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 13-launch: load done
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 104 landed on document y 31)
    CHECK ok 16-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 17-visible: field on the screen at 16,275-522,310 (the reach ends at 600, keyboard 1)

### mojo / long-press-text-field — pass

    mojo card on http://192.168.1.245:8077/jihad-card-events.html: connected at +1 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 104 landed on document y 31)
    WAIT ok 10-differs 0,100,756,600
    WAIT ok 13-still 0,100,756,600
    WAIT ok 15-line: [jihad-bs] hold at 270,219 editable=1 wasFocused=0
    WAIT ok 18-still 0,100,400,240
    WAIT ok 20-load
    CHECK ok 21-url: load done uri=http://192.168.1.245:8077/jihad-long-static.html

### mojo / typing-caret — pass

    mojo card on http://192.168.1.245:8077/jihad-input-echo.html: connected at +1 s, load done at +6 s, 7 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 292 landed on document y 279)
    CHECK ok 9-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 11-text echo = [plain n=6 c=0 last=[abcdef] value=[abcdef] area n=0 c=0 last=[] value=[] ctl n=0 c=0 last=[] state=[] value=[] num n=0 c=0 last=[] value=[] focus=plain keydowns=0]
    WAIT ok 13-text echo = [plain n=12 c=0 last=[] value=[] area n=0 c=0 last=[] value=[] ctl n=0 c=0 last=[] state=[] value=[] num n=0 c=0 last=[] value=[] focus=plain keydowns=0]
    CHECK ok 15-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)

