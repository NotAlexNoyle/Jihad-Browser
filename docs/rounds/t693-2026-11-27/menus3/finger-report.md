# Finger suite report — 2026-11-30T03:50:01

Shells: enyo, mochi, mojo. Scripts: 12. 3826 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | image-menu-address | **pass** | 12 ok, 0 failed | CHECK ok 39-clipboard: the system clipboard holds [before-the-long-one]; frames: kept/enyo-image-menu-address-menu_-screen.jpg, kept/enyo-image-menu-address-word_-screen.jpg, kept/enyo-image-menu-address-too-long_-screen.jpg | cavekit-image-menu.md R3 |
| enyo | image-menu-copy-frame | **pass** | 8 ok, 0 failed | CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused) | cavekit-image-menu.md R2 |
| enyo | image-menu-copy | **pass** | 16 ok, 0 failed | CHECK ok 54-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused); frames: kept/enyo-image-menu-copy-menu_-screen.jpg, kept/enyo-image-menu-copy-word_-screen.jpg, kept/enyo-image-menu-copy-rich-menu_-screen.jpg, kept/enyo-image-menu-copy-pasted_-screen.jpg | cavekit-image-menu.md R2 |
| enyo | image-menu-daemon | **pass** | 20 ok, 0 failed | WAIT ok 55-text richstate = [rich imgs=1 text=0 plain=44]; frames: kept/enyo-image-menu-daemon-page_.jpg | cavekit-image-menu.md R4 |
| enyo | image-menu-fail | **pass** | 19 ok, 0 failed | image mounts: 4 of 4 mounted, full0 has 0 KB free wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/ photos: 0 of the scripts' own pictures at the top of the media storage before the run; frames: kept/enyo-image-menu-fail-gone-word_-screen.jpg, kept/enyo-image-menu-fail-refused-word_-screen.jpg | cavekit-image-menu.md R4 |
| enyo | image-menu-kinds | **pass** | 23 ok, 0 failed | WAIT ok 66-line: [jihad-bs] inject imageinfo 120 175 -> image 64x48 image/png data=0 srclen=39 base=1 title=0 alt=1; frames: kept/enyo-image-menu-kinds-page_.jpg | cavekit-image-menu.md R4 |
| enyo | image-menu-linked | **pass** | 7 ok, 0 failed | CHECK ok 26-quiet: no line imageInfo q=\/saveImage q=\/copyImage q= for 3 s; frames: kept/enyo-image-menu-linked-linked-menu_-screen.jpg, kept/enyo-image-menu-linked-words-menu_-screen.jpg | cavekit-image-menu.md R1 |
| enyo | image-menu-page-hold | **pass** | 18 ok, 0 failed | CHECK ok 47-clipboard: the system clipboard holds [before-the-script]; frames: kept/enyo-image-menu-page-hold-handled_-screen.jpg, kept/enyo-image-menu-page-hold-heard-menu_-screen.jpg, kept/enyo-image-menu-page-hold-synth_-screen.jpg | cavekit-image-menu.md R1 |
| enyo | image-menu-photos | **fail** | 5 ok, 2 failed | photos: 0 of the scripts' own pictures at the top of the media storage before the run; frames: kept/enyo-image-menu-photos-menu_-screen.jpg, kept/enyo-image-menu-photos-word_-screen.jpg, kept/enyo-image-menu-photos-21-photos_.jpg, kept/enyo-image-menu-photos-27-photos_.jpg | cavekit-image-menu.md R4 |
| enyo | image-menu-wallpaper-gif | **pass** | 6 ok, 0 failed | wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/; frames: kept/enyo-image-menu-wallpaper-gif-menu_-screen.jpg, kept/enyo-image-menu-wallpaper-gif-word_-screen.jpg | cavekit-image-menu.md R5 |
| enyo | image-menu-wallpaper-stays | **pass** | 5 ok, 0 failed | wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/; frames: kept/enyo-image-menu-wallpaper-stays-after-restart_-screen.jpg | cavekit-image-menu.md R5 |
| enyo | image-menu-wallpaper | **pass** | 6 ok, 0 failed | wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/; frames: kept/enyo-image-menu-wallpaper-menu_-screen.jpg, kept/enyo-image-menu-wallpaper-word_-screen.jpg, kept/enyo-image-menu-wallpaper-cardview_-screen.jpg, kept/enyo-image-menu-wallpaper-back_-screen.jpg | cavekit-image-menu.md R5 |
| mochi | image-menu-address | **pass** | 12 ok, 0 failed | CHECK ok 39-clipboard: the system clipboard holds [before-the-long-one]; frames: kept/mochi-image-menu-address-menu_-screen.jpg, kept/mochi-image-menu-address-word_-screen.jpg, kept/mochi-image-menu-address-too-long_-screen.jpg | cavekit-image-menu.md R3 |
| mochi | image-menu-copy-frame | **fail** | 6 ok, 2 failed | CHECK FAIL 24-wait-line: no line paste: the copied picture into a rich editor (pasted) within the bound / CHECK FAIL 25-wait-text: pastepx never read px=40,80,220 64x48 within the bound; frames: kept/mochi-image-menu-copy-frame-24-wait-line_.jpg, kept/mochi-image-menu-copy-frame-25-wait-text_.jpg | cavekit-image-menu.md R2 |
| mochi | image-menu-copy | **fail** | 11 ok, 5 failed | CHECK FAIL 30-wait-line: no line paste: the copied picture into a rich editor (pasted) within the bound / CHECK FAIL 31-wait-text: paste never read paste files=1 type=image/png within the bound / CHECK FAIL 32-wait-text: richstate never read rich imgs=1 text=0 plain=0 within the bound / CHECK FAIL 4; frames: kept/mochi-image-menu-copy-menu_-screen.jpg, kept/mochi-image-menu-copy-word_-screen.jpg, kept/mochi-image-menu-copy-rich-menu_-screen.jpg, kept/mochi-image-menu-copy-30-wait-line_.jpg, kept/mochi-image-menu-copy-31-wait-text_.jpg, kept/mochi-image-menu-copy-32-wait-text_.jpg, kept/mochi-image-menu-copy-pasted_-screen.jpg, kept/mochi-image-menu-copy-41-wait-text_.jpg, kept/mochi-image-menu-copy-50-wait-text_.jpg | cavekit-image-menu.md R2 |
| mochi | image-menu-daemon | **pass** | 20 ok, 0 failed | WAIT ok 55-text richstate = [rich imgs=1 text=0 plain=44]; frames: kept/mochi-image-menu-daemon-page_.jpg | cavekit-image-menu.md R4 |
| mochi | image-menu-fail | **pass** | 19 ok, 0 failed | image mounts: 4 of 4 mounted, full0 has 0 KB free wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/ photos: 0 of the scripts' own pictures at the top of the media storage before the run; frames: kept/mochi-image-menu-fail-gone-word_-screen.jpg, kept/mochi-image-menu-fail-refused-word_-screen.jpg | cavekit-image-menu.md R4 |
| mochi | image-menu-kinds | **pass** | 23 ok, 0 failed | WAIT ok 66-line: [jihad-bs] inject imageinfo 120 175 -> image 64x48 image/png data=0 srclen=39 base=1 title=0 alt=1; frames: kept/mochi-image-menu-kinds-page_.jpg | cavekit-image-menu.md R4 |
| mochi | image-menu-linked | **pass** | 7 ok, 0 failed | CHECK ok 26-quiet: no line imageInfo q=\/saveImage q=\/copyImage q= for 3 s; frames: kept/mochi-image-menu-linked-linked-menu_-screen.jpg, kept/mochi-image-menu-linked-words-menu_-screen.jpg | cavekit-image-menu.md R1 |
| mochi | image-menu-page-hold | **fail** | 16 ok, 2 failed | CHECK FAIL 36-wait-line: no line imageInfo q=[0-9]*: an image (1024x1024 image/jpeg) within the bound / CHECK FAIL 37-clipboard: the system clipboard holds [before-the-copy], wanted [http://192.168.1.245:8077/jihad-wallpaper-earth.jpg]; frames: kept/mochi-image-menu-page-hold-handled_-screen.jpg, kept/mochi-image-menu-page-hold-heard-menu_-screen.jpg, kept/mochi-image-menu-page-hold-36-wait-line_.jpg, kept/mochi-image-menu-page-hold-37-clipboard_.jpg, kept/mochi-image-menu-page-hold-synth_-screen.jpg | cavekit-image-menu.md R1 |
| mochi | image-menu-photos | **fail** | 5 ok, 2 failed | photos: 0 of the scripts' own pictures at the top of the media storage before the run; frames: kept/mochi-image-menu-photos-menu_-screen.jpg, kept/mochi-image-menu-photos-word_-screen.jpg, kept/mochi-image-menu-photos-21-photos_.jpg, kept/mochi-image-menu-photos-27-photos_.jpg | cavekit-image-menu.md R4 |
| mochi | image-menu-wallpaper-gif | **pass** | 6 ok, 0 failed | wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/; frames: kept/mochi-image-menu-wallpaper-gif-menu_-screen.jpg, kept/mochi-image-menu-wallpaper-gif-word_-screen.jpg | cavekit-image-menu.md R5 |
| mochi | image-menu-wallpaper-stays | **pass** | 5 ok, 0 failed | wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/; frames: kept/mochi-image-menu-wallpaper-stays-after-restart_-screen.jpg | cavekit-image-menu.md R5 |
| mochi | image-menu-wallpaper | **pass** | 6 ok, 0 failed | wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/; frames: kept/mochi-image-menu-wallpaper-menu_-screen.jpg, kept/mochi-image-menu-wallpaper-word_-screen.jpg, kept/mochi-image-menu-wallpaper-cardview_-screen.jpg, kept/mochi-image-menu-wallpaper-back_-screen.jpg | cavekit-image-menu.md R5 |
| mojo | image-menu-address | **pass** | 12 ok, 0 failed | CHECK ok 39-clipboard: the system clipboard holds [before-the-long-one]; frames: kept/mojo-image-menu-address-menu_-screen.jpg, kept/mojo-image-menu-address-word_-screen.jpg, kept/mojo-image-menu-address-too-long_-screen.jpg | cavekit-image-menu.md R3 |
| mojo | image-menu-copy-frame | **pass** | 8 ok, 0 failed | CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused) | cavekit-image-menu.md R2 |
| mojo | image-menu-copy | **pass** | 16 ok, 0 failed | CHECK ok 54-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused); frames: kept/mojo-image-menu-copy-menu_-screen.jpg, kept/mojo-image-menu-copy-word_-screen.jpg, kept/mojo-image-menu-copy-rich-menu_-screen.jpg, kept/mojo-image-menu-copy-pasted_-screen.jpg | cavekit-image-menu.md R2 |
| mojo | image-menu-daemon | **pass** | 20 ok, 0 failed | WAIT ok 55-text richstate = [rich imgs=1 text=0 plain=44]; frames: kept/mojo-image-menu-daemon-page_.jpg | cavekit-image-menu.md R4 |
| mojo | image-menu-fail | **pass** | 19 ok, 0 failed | image mounts: 4 of 4 mounted, full0 has 0 KB free wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/ photos: 0 of the scripts' own pictures at the top of the media storage before the run; frames: kept/mojo-image-menu-fail-gone-word_-screen.jpg, kept/mojo-image-menu-fail-refused-word_-screen.jpg | cavekit-image-menu.md R4 |
| mojo | image-menu-kinds | **pass** | 23 ok, 0 failed | WAIT ok 66-line: [jihad-bs] inject imageinfo 120 175 -> image 64x48 image/png data=0 srclen=39 base=1 title=0 alt=1; frames: kept/mojo-image-menu-kinds-page_.jpg | cavekit-image-menu.md R4 |
| mojo | image-menu-linked | **pass** | 7 ok, 0 failed | CHECK ok 26-quiet: no line imageInfo q=\/saveImage q=\/copyImage q= for 3 s; frames: kept/mojo-image-menu-linked-linked-menu_-screen.jpg, kept/mojo-image-menu-linked-words-menu_-screen.jpg | cavekit-image-menu.md R1 |
| mojo | image-menu-page-hold | **pass** | 18 ok, 0 failed | CHECK ok 47-clipboard: the system clipboard holds [before-the-script]; frames: kept/mojo-image-menu-page-hold-handled_-screen.jpg, kept/mojo-image-menu-page-hold-heard-menu_-screen.jpg, kept/mojo-image-menu-page-hold-synth_-screen.jpg | cavekit-image-menu.md R1 |
| mojo | image-menu-photos | **fail** | 5 ok, 2 failed | photos: 0 of the scripts' own pictures at the top of the media storage before the run; frames: kept/mojo-image-menu-photos-menu_-screen.jpg, kept/mojo-image-menu-photos-word_-screen.jpg, kept/mojo-image-menu-photos-21-photos_.jpg, kept/mojo-image-menu-photos-27-photos_.jpg | cavekit-image-menu.md R4 |
| mojo | image-menu-wallpaper-gif | **pass** | 6 ok, 0 failed | wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/; frames: kept/mojo-image-menu-wallpaper-gif-menu_-screen.jpg, kept/mojo-image-menu-wallpaper-gif-word_-screen.jpg | cavekit-image-menu.md R5 |
| mojo | image-menu-wallpaper-stays | **pass** | 5 ok, 0 failed | wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/; frames: kept/mojo-image-menu-wallpaper-stays-after-restart_-screen.jpg | cavekit-image-menu.md R5 |
| mojo | image-menu-wallpaper | **pass** | 6 ok, 0 failed | wallpaper kept: { "wallpaperName": "19.jpg", "wallpaperFile": "\/media\/internal\/.wallpapers\/19.jpg", "wallpaperThumbFile": "\/media\/; frames: kept/mojo-image-menu-wallpaper-menu_-screen.jpg, kept/mojo-image-menu-wallpaper-word_-screen.jpg, kept/mojo-image-menu-wallpaper-cardview_-screen.jpg, kept/mojo-image-menu-wallpaper-back_-screen.jpg | cavekit-image-menu.md R5 |

## The device at the end

```
DEVICE ok job-enyo: (62186/218454328) jihad (start) running, process 31448
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (62192/226628993) jihad-mochi (start) running, process 20190
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (62196/188742473) jihad-mojo (start) running, process 3708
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

### enyo / image-menu-address — pass

    enyo card on http://192.168.1.245:8077/jihad-image-one.html?k=pic: connected at +1 s, load done at +8 s, 8 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job'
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

    enyo card on http://192.168.1.245:8079/jihad-image-one.html?k=slowgif: connected at +2 s, load done at +7 s, 13 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the
    WAIT ok 13-text note = [slow: second frame]
    WAIT ok 17-line: [jihad-bs] copyImage q=1: on the clipboard
    CHECK ok 18-clipboard: the system clipboard holds [http://192.168.1.245:8079/img/slow.gif]
    CHECK ok 20-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 22-line: [jihad-bs] hold at 232,403 editable=1 wasFocused=1
    WAIT ok 24-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    WAIT ok 25-text pastepx = [px=40,80,220 64x48]
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)

### enyo / image-menu-copy — pass

    enyo card on http://192.168.1.245:8077/jihad-image-one.html?k=plain: connected at +2 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the j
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

    enyo card on http://192.168.1.245:8077/jihad-image-menu.html?v=2: connected at +2 s, load done at +8 s, 11 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job'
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

    enyo card on http://192.168.1.245:8077/jihad-image-one.html?k=earth: connected at +2 s, load done at +8 s, 18 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the j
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

    enyo card on http://192.168.1.245:8079/?v=1: connected at +2 s, load done at +8 s, 17 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITO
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

    enyo card on http://192.168.1.245:8077/jihad-image-one.html?k=handled: connected at +1 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the 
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

### enyo / image-menu-photos — fail

    enyo card on http://192.168.1.245:8077/jihad-image-one.html?k=earth: connected at +3 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the jo
    WAIT ok 13-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] saveImage q=1: saved (172847 bytes) in the folder asked, shown, a name of 25 characters
    CHECK ok 20-file-sum: /media/internal/jihad-wallpaper-earth.jpg (172847 bytes) has the md5 adac5265f677cd5e32125e2caed376c8
    CHECK FAIL 21-photos: the media index does not list /media/internal/jihad-wallpaper-earth.jpg after 90 s (the file watcher's 'already running an activity' lines: 117): {"returnValue":true,"results":[]}
    WAIT ok 25-line: [jihad-bs] saveImage q=3: saved (172847 bytes) in the folder asked, shown, a name of 27 characters
    CHECK ok 26-file-sum: /media/internal/jihad-wallpaper-earth-2.jpg (172847 bytes) has the md5 adac5265f677cd5e32125e2caed376c8
    CHECK FAIL 27-photos: the media index does not list /media/internal/jihad-wallpaper-earth-2.jpg after 90 s (the file watcher's 'already running an activity' lines: 120): {"returnValue":true,"results":[]}

### enyo / image-menu-wallpaper-gif — pass

    enyo card on http://192.168.1.245:8079/?v=3: connected at +2 s, load done at +8 s, 15 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITO
    WAIT ok 13-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] saveImage q=1: saved (172 bytes) in the folder asked, shown, a name of 15 characters, for the wallpaper
    CHECK ok 19-wallpaper: the wallpaper is anim-b5f500.png
    WAIT ok 20-line: [jihad-bs] saveImage q=2: the wallpaper's scratch file removed
    CHECK ok 22-file: /media/internal/.wallpapers/anim-b5f500.png (172 bytes) holds [PNG]
    CHECK ok 23-no-file: no file /media/internal/.jihad-scratch/*

### enyo / image-menu-wallpaper-stays — pass

    enyo card on http://192.168.1.245:8077/jihad-wallpaper.html?v=1: connected at +2 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 13-text state = [loaded]
    WAIT ok 17-line: [jihad-bs] saveImage q=1: saved (172847 bytes) in the folder asked, shown, a name of 32 characters, for the wallpaper
    CHECK ok 18-wallpaper: the wallpaper is jihad-wallpaper-earth-b6f7f5.jpg
    WAIT ok 19-line: [jihad-bs] saveImage q=2: the wallpaper's scratch file removed
    CHECK ok 21-wallpaper: the wallpaper is jihad-wallpaper-earth-b6f7f5.jpg

### enyo / image-menu-wallpaper — pass

    enyo card on http://192.168.1.245:8077/jihad-wallpaper.html?v=1: connected at +2 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 15-text state = [loaded]
    WAIT ok 20-line: [jihad-bs] saveImage q=1: saved (172847 bytes) in the folder asked, shown, a name of 32 characters, for the wallpaper
    CHECK ok 21-wallpaper: the wallpaper is jihad-wallpaper-earth-b8b249.jpg
    WAIT ok 23-line: [jihad-bs] saveImage q=2: the wallpaper's scratch file removed
    CHECK ok 25-no-file: no file /media/internal/.jihad-scratch/*
    CHECK ok 26-wallpaper-kept: the wallpaper before (19.jpg) is still in the system's folder (272905 bytes)

### mochi / image-menu-address — pass

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=pic: connected at +3 s, load done at +9 s, 13 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the jo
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

### mochi / image-menu-copy-frame — fail

    mochi card on http://192.168.1.245:8079/jihad-image-one.html?k=slowgif: connected at +1 s, load done at +6 s, 7 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the
    WAIT ok 13-text note = [slow: second frame]
    WAIT ok 17-line: [jihad-bs] copyImage q=1: on the clipboard
    CHECK ok 18-clipboard: the system clipboard holds [http://192.168.1.245:8079/img/slow.gif]
    CHECK ok 20-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 22-line: [jihad-bs] hold at 232,407 editable=1 wasFocused=1
    CHECK FAIL 24-wait-line: no line paste: the copied picture into a rich editor (pasted) within the bound
    CHECK FAIL 25-wait-text: pastepx never read px=40,80,220 64x48 within the bound
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)

### mochi / image-menu-copy — fail

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=plain: connected at +3 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 14-text state = [loaded]
    WAIT ok 20-line: [jihad-bs] copyImage q=1: on the clipboard
    CHECK ok 21-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-plain-ok.png]
    CHECK ok 25-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 27-line: [jihad-bs] hold at 232,407 editable=1 wasFocused=1
    CHECK FAIL 30-wait-line: no line paste: the copied picture into a rich editor (pasted) within the bound
    CHECK FAIL 31-wait-text: paste never read paste files=1 type=image/png within the bound
    CHECK FAIL 32-wait-text: richstate never read rich imgs=1 text=0 plain=0 within the bound
    CHECK ok 37-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 39-line: [jihad-bs] hold at 234,513 editable=1 wasFocused=1
    CHECK FAIL 41-wait-text: richstate never read rich imgs=1 text=0 plain=44 within the bound
    CHECK ok 46-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 48-line: [jihad-bs] hold at 232,407 editable=1 wasFocused=1
    CHECK FAIL 50-wait-text: richtext never read text[later-words] within the bound
    CHECK ok 52-text-lacks: paste = [-] lacks [files=2]
    CHECK ok 54-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)

### mochi / image-menu-daemon — pass

    mochi card on http://192.168.1.245:8077/jihad-image-menu.html?v=2: connected at +1 s, load done at +8 s, 16 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job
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

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=earth: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the j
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

    mochi card on http://192.168.1.245:8079/?v=1: connected at +1 s, load done at +7 s, 14 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSIT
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

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=link: connected at +1 s, load done at +6 s, 15 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 12-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] imageInfo q=1: an image (1024x1024 image/jpeg)
    CHECK ok 19-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-wallpaper-earth.jpg]
    WAIT ok 20-launch: load done
    WAIT ok 21-text state = [loaded]
    WAIT ok 23-line: [jihad-bs] hold at 121,175 editable=0 wasFocused=0
    CHECK ok 26-quiet: no line imageInfo q=\|saveImage q=\|copyImage q= for 3 s

### mochi / image-menu-page-hold — fail

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=handled: connected at +2 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the
    WAIT ok 16-text state = [loaded]
    WAIT ok 19-still 230,100,756,600
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 page: hold: the page handled the contextmenu event itself, no menu
    WAIT ok 23-text note = [handled contextmenu=1]
    CHECK ok 25-region-equal: region 230,100-756,600: colours 1 hash 8ccbf15d rows 500 uniform 500 light 100-599 blue none = the sample's hash
    WAIT ok 26-launch: load done
    WAIT ok 27-text state = [loaded]
    WAIT ok 30-line: [jihad-bs] js-console (no source):0:0 page: hold: the page left its contextmenu event alone, the card's menu for the link or image
    WAIT ok 31-text note = [heard contextmenu=1]
    CHECK FAIL 36-wait-line: no line imageInfo q=[0-9]*: an image (1024x1024 image/jpeg) within the bound
    CHECK FAIL 37-clipboard: the system clipboard holds [before-the-copy], wanted [http://192.168.1.245:8077/jihad-wallpaper-earth.jpg]
    WAIT ok 38-launch: load done
    WAIT ok 39-text state = [loaded]
    WAIT ok 41-still 230,100,756,600
    WAIT ok 43-text note = [synth running]
    CHECK ok 44-quiet: no line imageInfo q=\|saveImage q=\|copyImage q=\|page-hold\|hold at  for 6 s
    CHECK ok 45-region-equal: region 230,100-756,600: colours 1 hash 8ccbf15d rows 500 uniform 500 light 100-599 blue none = the sample's hash
    CHECK ok 47-clipboard: the system clipboard holds [before-the-script]

### mochi / image-menu-photos — fail

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=earth: connected at +2 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 13-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] saveImage q=1: saved (172847 bytes) in the folder asked, shown, a name of 25 characters
    CHECK ok 20-file-sum: /media/internal/jihad-wallpaper-earth.jpg (172847 bytes) has the md5 adac5265f677cd5e32125e2caed376c8
    CHECK FAIL 21-photos: the media index does not list /media/internal/jihad-wallpaper-earth.jpg after 90 s (the file watcher's 'already running an activity' lines: 142): {"returnValue":true,"results":[]}
    WAIT ok 25-line: [jihad-bs] saveImage q=3: saved (172847 bytes) in the folder asked, shown, a name of 27 characters
    CHECK ok 26-file-sum: /media/internal/jihad-wallpaper-earth-2.jpg (172847 bytes) has the md5 adac5265f677cd5e32125e2caed376c8
    CHECK FAIL 27-photos: the media index does not list /media/internal/jihad-wallpaper-earth-2.jpg after 90 s (the file watcher's 'already running an activity' lines: 146): {"returnValue":true,"results":[]}

### mochi / image-menu-wallpaper-gif — pass

    mochi card on http://192.168.1.245:8079/?v=3: connected at +1 s, load done at +7 s, 12 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSIT
    WAIT ok 13-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] saveImage q=1: saved (172 bytes) in the folder asked, shown, a name of 15 characters, for the wallpaper
    CHECK ok 19-wallpaper: the wallpaper is anim-c99eff.png
    WAIT ok 20-line: [jihad-bs] saveImage q=2: the wallpaper's scratch file removed
    CHECK ok 22-file: /media/internal/.wallpapers/anim-c99eff.png (172 bytes) holds [PNG]
    CHECK ok 23-no-file: no file /media/internal/.jihad-scratch/*

### mochi / image-menu-wallpaper-stays — pass

    mochi card on http://192.168.1.245:8077/jihad-wallpaper.html?v=1: connected at +2 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 13-text state = [loaded]
    WAIT ok 17-line: [jihad-bs] saveImage q=1: saved (172847 bytes) in the folder asked, shown, a name of 32 characters, for the wallpaper
    CHECK ok 18-wallpaper: the wallpaper is jihad-wallpaper-earth-ca927d.jpg
    WAIT ok 19-line: [jihad-bs] saveImage q=2: the wallpaper's scratch file removed
    CHECK ok 21-wallpaper: the wallpaper is jihad-wallpaper-earth-ca927d.jpg

### mochi / image-menu-wallpaper — pass

    mochi card on http://192.168.1.245:8077/jihad-wallpaper.html?v=1: connected at +3 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's
    WAIT ok 15-text state = [loaded]
    WAIT ok 20-line: [jihad-bs] saveImage q=1: saved (172847 bytes) in the folder asked, shown, a name of 32 characters, for the wallpaper
    CHECK ok 21-wallpaper: the wallpaper is jihad-wallpaper-earth-cc64b7.jpg
    WAIT ok 23-line: [jihad-bs] saveImage q=2: the wallpaper's scratch file removed
    CHECK ok 25-no-file: no file /media/internal/.jihad-scratch/*
    CHECK ok 26-wallpaper-kept: the wallpaper before (19.jpg) is still in the system's folder (272905 bytes)

### mojo / image-menu-address — pass

    mojo card on http://192.168.1.245:8077/jihad-image-one.html?k=pic: connected at +2 s, load done at +9 s, 13 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job
    WAIT ok 12-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] imageInfo q=3: an image (200x150 image/svg+xml)
    CHECK ok 19-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-im-bee.svg]
    WAIT ok 21-launch: load done
    WAIT ok 22-text state = [loaded]
    WAIT ok 27-line: [jihad-bs] imageInfo q=7: an image (200x150 image/svg+xml)
    CHECK ok 28-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-im-bee.svg]
    WAIT ok 29-launch: load done
    WAIT ok 30-text state = [loaded]
    WAIT ok 35-line: [jihad-bs] imageInfo q=11: an image (200x150 image/svg+xml)
    CHECK ok 37-clipboard: the system clipboard holds [before-the-long-one]
    CHECK ok 39-clipboard: the system clipboard holds [before-the-long-one]

### mojo / image-menu-copy-frame — pass

    mojo card on http://192.168.1.245:8079/jihad-image-one.html?k=slowgif: connected at +2 s, load done at +7 s, 11 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the
    WAIT ok 13-text note = [slow: second frame]
    WAIT ok 17-line: [jihad-bs] copyImage q=3: on the clipboard
    CHECK ok 18-clipboard: the system clipboard holds [http://192.168.1.245:8079/img/slow.gif]
    CHECK ok 20-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 22-line: [jihad-bs] hold at 232,457 editable=1 wasFocused=1
    WAIT ok 24-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    WAIT ok 25-text pastepx = [px=40,80,220 64x48]
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)

### mojo / image-menu-copy — pass

    mojo card on http://192.168.1.245:8077/jihad-image-one.html?k=plain: connected at +1 s, load done at +6 s, 3 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the jo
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

    mojo card on http://192.168.1.245:8077/jihad-image-menu.html?v=2: connected at +1 s, load done at +6 s, 6 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's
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

    mojo card on http://192.168.1.245:8077/jihad-image-one.html?k=earth: connected at +1 s, load done at +6 s, 3 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the jo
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

    mojo card on http://192.168.1.245:8079/?v=1: connected at +1 s, load done at +7 s, 16 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITO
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

    mojo card on http://192.168.1.245:8077/jihad-image-one.html?k=link: connected at +1 s, load done at +7 s, 13 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the jo
    WAIT ok 12-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] imageInfo q=3: an image (1024x1024 image/jpeg)
    CHECK ok 19-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-wallpaper-earth.jpg]
    WAIT ok 20-launch: load done
    WAIT ok 21-text state = [loaded]
    WAIT ok 23-line: [jihad-bs] hold at 121,175 editable=0 wasFocused=0
    CHECK ok 26-quiet: no line imageInfo q=\|saveImage q=\|copyImage q= for 3 s

### mojo / image-menu-page-hold — pass

    mojo card on http://192.168.1.245:8077/jihad-image-one.html?k=handled: connected at +1 s, load done at +6 s, 13 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the
    WAIT ok 16-text state = [loaded]
    WAIT ok 19-still 230,100,756,600
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 page: hold: the page handled the contextmenu event itself, no menu
    WAIT ok 23-text note = [handled contextmenu=1]
    CHECK ok 25-region-equal: region 230,100-756,600: colours 1 hash 8ccbf15d rows 500 uniform 500 light 100-599 blue none = the sample's hash
    WAIT ok 26-launch: load done
    WAIT ok 27-text state = [loaded]
    WAIT ok 30-line: [jihad-bs] js-console (no source):0:0 page: hold: the page left its contextmenu event alone, the card's menu for the link or image
    WAIT ok 31-text note = [heard contextmenu=1]
    WAIT ok 36-line: [jihad-bs] imageInfo q=6: an image (1024x1024 image/jpeg)
    CHECK ok 37-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-wallpaper-earth.jpg]
    WAIT ok 38-launch: load done
    WAIT ok 39-text state = [loaded]
    WAIT ok 41-still 230,100,756,600
    WAIT ok 43-text note = [synth running]
    CHECK ok 44-quiet: no line imageInfo q=\|saveImage q=\|copyImage q=\|page-hold\|hold at  for 6 s
    CHECK ok 45-region-equal: region 230,100-756,600: colours 1 hash 8ccbf15d rows 500 uniform 500 light 100-599 blue none = the sample's hash
    CHECK ok 47-clipboard: the system clipboard holds [before-the-script]

### mojo / image-menu-photos — fail

    mojo card on http://192.168.1.245:8077/jihad-image-one.html?k=earth: connected at +1 s, load done at +6 s, 17 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 13-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] saveImage q=3: saved (172847 bytes) in the folder asked, shown, a name of 25 characters
    CHECK ok 20-file-sum: /media/internal/jihad-wallpaper-earth.jpg (172847 bytes) has the md5 adac5265f677cd5e32125e2caed376c8
    CHECK FAIL 21-photos: the media index does not list /media/internal/jihad-wallpaper-earth.jpg after 90 s (the file watcher's 'already running an activity' lines: 293): {"returnValue":true,"results":[]}
    WAIT ok 25-line: [jihad-bs] saveImage q=7: saved (172847 bytes) in the folder asked, shown, a name of 27 characters
    CHECK ok 26-file-sum: /media/internal/jihad-wallpaper-earth-2.jpg (172847 bytes) has the md5 adac5265f677cd5e32125e2caed376c8
    CHECK FAIL 27-photos: the media index does not list /media/internal/jihad-wallpaper-earth-2.jpg after 90 s (the file watcher's 'already running an activity' lines: 297): {"returnValue":true,"results":[]}

### mojo / image-menu-wallpaper-gif — pass

    mojo card on http://192.168.1.245:8079/?v=3: connected at +1 s, load done at +7 s, 20 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITO
    WAIT ok 13-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] saveImage q=3: saved (172 bytes) in the folder asked, shown, a name of 15 characters, for the wallpaper
    CHECK ok 19-wallpaper: the wallpaper is anim-dc5cd1.png
    WAIT ok 20-line: [jihad-bs] saveImage q=4: the wallpaper's scratch file removed
    CHECK ok 22-file: /media/internal/.wallpapers/anim-dc5cd1.png (172 bytes) holds [PNG]
    CHECK ok 23-no-file: no file /media/internal/.jihad-scratch/*

### mojo / image-menu-wallpaper-stays — pass

    mojo card on http://192.168.1.245:8077/jihad-wallpaper.html?v=1: connected at +2 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 13-text state = [loaded]
    WAIT ok 17-line: [jihad-bs] saveImage q=3: saved (172847 bytes) in the folder asked, shown, a name of 32 characters, for the wallpaper
    CHECK ok 18-wallpaper: the wallpaper is jihad-wallpaper-earth-dd574d.jpg
    WAIT ok 19-line: [jihad-bs] saveImage q=4: the wallpaper's scratch file removed
    CHECK ok 21-wallpaper: the wallpaper is jihad-wallpaper-earth-dd574d.jpg

### mojo / image-menu-wallpaper — pass

    mojo card on http://192.168.1.245:8077/jihad-wallpaper.html?v=1: connected at +2 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's 
    WAIT ok 15-text state = [loaded]
    WAIT ok 20-line: [jihad-bs] saveImage q=3: saved (172847 bytes) in the folder asked, shown, a name of 32 characters, for the wallpaper
    CHECK ok 21-wallpaper: the wallpaper is jihad-wallpaper-earth-df242c.jpg
    WAIT ok 23-line: [jihad-bs] saveImage q=4: the wallpaper's scratch file removed
    CHECK ok 25-no-file: no file /media/internal/.jihad-scratch/*
    CHECK ok 26-wallpaper-kept: the wallpaper before (19.jpg) is still in the system's folder (272905 bytes)

