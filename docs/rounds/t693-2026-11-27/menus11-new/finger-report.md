# Finger suite report — 2026-11-30T12:48:14

Shells: enyo, mochi, mojo. Scripts: 2. 736 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | image-menu-data-long | **fail** | 12 ok, 1 failed | CHECK FAIL 20-wait-word: the card never said address is too long to copy; use Copy Image instead within the bound; frames: kept/enyo-image-menu-data-long-menu_-screen.jpg, kept/enyo-image-menu-data-long-20-wait-word_.jpg, kept/enyo-image-menu-data-long-too-long_-screen.jpg, kept/enyo-image-menu-data-long-copied_-screen.jpg, kept/enyo-image-menu-data-long-pasted_-screen.jpg | cavekit-image-menu.md R3 |
| enyo | image-menu-touch-kinds | **pass** | 29 ok, 0 failed | CHECK ok 67-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused); frames: kept/enyo-image-menu-touch-kinds-frame-menu_-screen.jpg, kept/enyo-image-menu-touch-kinds-frame-word_-screen.jpg, kept/enyo-image-menu-touch-kinds-xframe-menu_-screen.jpg, kept/enyo-image-menu-touch-kinds-svg-menu_-screen.jpg, kept/enyo-image-menu-touch-kinds-button-menu_-screen.jpg, kept/enyo-image-menu-touch-kinds-srcset-menu_-screen.jpg | cavekit-image-menu.md R1 |
| mochi | image-menu-data-long | **fail** | 12 ok, 1 failed | CHECK FAIL 20-wait-word: the card never said address is too long to copy; use Copy Image instead within the bound; frames: kept/mochi-image-menu-data-long-menu_-screen.jpg, kept/mochi-image-menu-data-long-20-wait-word_.jpg, kept/mochi-image-menu-data-long-too-long_-screen.jpg, kept/mochi-image-menu-data-long-copied_-screen.jpg, kept/mochi-image-menu-data-long-pasted_-screen.jpg | cavekit-image-menu.md R3 |
| mochi | image-menu-touch-kinds | **pass** | 29 ok, 0 failed | CHECK ok 67-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused); frames: kept/mochi-image-menu-touch-kinds-frame-menu_-screen.jpg, kept/mochi-image-menu-touch-kinds-frame-word_-screen.jpg, kept/mochi-image-menu-touch-kinds-xframe-menu_-screen.jpg, kept/mochi-image-menu-touch-kinds-svg-menu_-screen.jpg, kept/mochi-image-menu-touch-kinds-button-menu_-screen.jpg, kept/mochi-image-menu-touch-kinds-srcset-menu_-screen.jpg | cavekit-image-menu.md R1 |
| mojo | image-menu-data-long | **fail** | 12 ok, 1 failed | CHECK FAIL 20-wait-word: the card never said address is too long to copy; use Copy Image instead within the bound; frames: kept/mojo-image-menu-data-long-menu_-screen.jpg, kept/mojo-image-menu-data-long-20-wait-word_.jpg, kept/mojo-image-menu-data-long-too-long_-screen.jpg, kept/mojo-image-menu-data-long-copied_-screen.jpg, kept/mojo-image-menu-data-long-pasted_-screen.jpg | cavekit-image-menu.md R3 |
| mojo | image-menu-touch-kinds | **pass** | 29 ok, 0 failed | CHECK ok 67-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused); frames: kept/mojo-image-menu-touch-kinds-frame-menu_-screen.jpg, kept/mojo-image-menu-touch-kinds-frame-word_-screen.jpg, kept/mojo-image-menu-touch-kinds-xframe-menu_-screen.jpg, kept/mojo-image-menu-touch-kinds-svg-menu_-screen.jpg, kept/mojo-image-menu-touch-kinds-button-menu_-screen.jpg, kept/mojo-image-menu-touch-kinds-srcset-menu_-screen.jpg | cavekit-image-menu.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (91379/510249415) jihad (start) running, process 30213
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (91390/273110598) jihad-mochi (start) running, process 7142
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (91396/932876225) jihad-mojo (start) running, process 16301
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

### enyo / image-menu-data-long — fail

    enyo card on http://192.168.1.245:8077/jihad-image-one.html?k=datahuge: connected at +2 s, load done at +9 s, 14 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (th
    WAIT ok 13-text state = [loaded]
    WAIT ok 19-line: [jihad-bs] imageInfo q=1: an image (200x150 image/svg+xml)
    CHECK FAIL 20-wait-word: the card never said address is too long to copy; use Copy Image instead within the bound
    CHECK ok 22-clipboard: the system clipboard holds [before-the-huge-one]
    WAIT ok 26-line: [jihad-bs] copyImage q=3: on the clipboard
    WAIT ok 27-word: the card said [Image copied]
    CHECK ok 29-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK ok 31-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 33-line: [jihad-bs] hold at 232,403 editable=1 wasFocused=1
    WAIT ok 35-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    WAIT ok 36-text paste = [paste files=1 type=image/png]
    WAIT ok 37-text richstate = [rich imgs=1 text=0 plain=0]
    CHECK ok 40-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)

### enyo / image-menu-touch-kinds — pass

    enyo card on http://192.168.1.245:8077/jihad-image-one.html?k=frame: connected at +2 s, load done at +8 s, 15 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 13-text state = [loaded]
    WAIT ok 19-line: [jihad-bs] imageInfo q=1: an image (200x150 image/svg+xml)
    CHECK ok 20-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-im-a.svg]
    WAIT ok 21-word: the card said [Image address copied]
    CHECK ok 22-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 24-launch: load done
    WAIT ok 25-text state = [loaded]
    WAIT ok 31-line: [jihad-bs] imageInfo q=3: an image (200x150 image/svg+xml)
    CHECK ok 32-clipboard: the system clipboard holds [http://192.168.1.245:8079/jihad-im-a.svg]
    WAIT ok 33-word: the card said [Image address copied]
    CHECK ok 34-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 35-launch: load done
    WAIT ok 36-text state = [loaded]
    WAIT ok 42-line: [jihad-bs] imageInfo q=5: an image (2x2 image/png)
    CHECK ok 43-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-plain-ok.png]
    WAIT ok 44-word: the card said [Image address copied]
    CHECK ok 45-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 46-launch: load done
    WAIT ok 47-text state = [loaded]
    WAIT ok 53-line: [jihad-bs] imageInfo q=7: an image (2x2 image/png)
    CHECK ok 54-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-plain-ok.png]
    WAIT ok 55-word: the card said [Image address copied]
    CHECK ok 56-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 57-launch: load done
    WAIT ok 58-text state = [loaded]
    WAIT ok 64-line: [jihad-bs] imageInfo q=9: an image (200x150 image/svg+xml)
    CHECK ok 65-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-im-bee.svg]
    WAIT ok 66-word: the card said [Image address copied]
    CHECK ok 67-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)

### mochi / image-menu-data-long — fail

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=datahuge: connected at +4 s, load done at +11 s, 16 content frames at +11 s; the GPU path, frames off the main thread (the express lane) 
    WAIT ok 13-text state = [loaded]
    WAIT ok 19-line: [jihad-bs] imageInfo q=1: an image (200x150 image/svg+xml)
    CHECK FAIL 20-wait-word: the card never said address is too long to copy; use Copy Image instead within the bound
    CHECK ok 22-clipboard: the system clipboard holds [before-the-huge-one]
    WAIT ok 26-line: [jihad-bs] copyImage q=3: on the clipboard
    WAIT ok 27-word: the card said [Image copied]
    CHECK ok 29-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK ok 31-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 33-line: [jihad-bs] hold at 232,407 editable=1 wasFocused=1
    WAIT ok 35-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    WAIT ok 36-text paste = [paste files=1 type=image/png]
    WAIT ok 37-text richstate = [rich imgs=1 text=0 plain=0]
    CHECK ok 40-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)

### mochi / image-menu-touch-kinds — pass

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=frame: connected at +1 s, load done at +7 s, 11 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the 
    WAIT ok 13-text state = [loaded]
    WAIT ok 19-line: [jihad-bs] imageInfo q=1: an image (200x150 image/svg+xml)
    CHECK ok 20-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-im-a.svg]
    WAIT ok 21-word: the card said [Image address copied]
    CHECK ok 22-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 24-launch: load done
    WAIT ok 25-text state = [loaded]
    WAIT ok 31-line: [jihad-bs] imageInfo q=3: an image (200x150 image/svg+xml)
    CHECK ok 32-clipboard: the system clipboard holds [http://192.168.1.245:8079/jihad-im-a.svg]
    WAIT ok 33-word: the card said [Image address copied]
    CHECK ok 34-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 35-launch: load done
    WAIT ok 36-text state = [loaded]
    WAIT ok 42-line: [jihad-bs] imageInfo q=5: an image (2x2 image/png)
    CHECK ok 43-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-plain-ok.png]
    WAIT ok 44-word: the card said [Image address copied]
    CHECK ok 45-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 46-launch: load done
    WAIT ok 47-text state = [loaded]
    WAIT ok 53-line: [jihad-bs] imageInfo q=7: an image (2x2 image/png)
    CHECK ok 54-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-plain-ok.png]
    WAIT ok 55-word: the card said [Image address copied]
    CHECK ok 56-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 57-launch: load done
    WAIT ok 58-text state = [loaded]
    WAIT ok 64-line: [jihad-bs] imageInfo q=9: an image (200x150 image/svg+xml)
    CHECK ok 65-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-im-bee.svg]
    WAIT ok 66-word: the card said [Image address copied]
    CHECK ok 67-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)

### mojo / image-menu-data-long — fail

    mojo card on http://192.168.1.245:8077/jihad-image-one.html?k=datahuge: connected at +1 s, load done at +7 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the
    WAIT ok 13-text state = [loaded]
    WAIT ok 19-line: [jihad-bs] imageInfo q=3: an image (200x150 image/svg+xml)
    CHECK FAIL 20-wait-word: the card never said address is too long to copy; use Copy Image instead within the bound
    CHECK ok 22-clipboard: the system clipboard holds [before-the-huge-one]
    WAIT ok 26-line: [jihad-bs] copyImage q=7: on the clipboard
    WAIT ok 27-word: the card said [Image copied]
    CHECK ok 29-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK ok 31-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 33-line: [jihad-bs] hold at 232,457 editable=1 wasFocused=1
    WAIT ok 35-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    WAIT ok 36-text paste = [paste files=1 type=image/png]
    WAIT ok 37-text richstate = [rich imgs=1 text=0 plain=0]
    CHECK ok 40-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)

### mojo / image-menu-touch-kinds — pass

    mojo card on http://192.168.1.245:8077/jihad-image-one.html?k=frame: connected at +1 s, load done at +8 s, 13 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 13-text state = [loaded]
    WAIT ok 19-line: [jihad-bs] imageInfo q=3: an image (200x150 image/svg+xml)
    CHECK ok 20-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-im-a.svg]
    WAIT ok 21-word: the card said [Image address copied]
    CHECK ok 22-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 24-launch: load done
    WAIT ok 25-text state = [loaded]
    WAIT ok 31-line: [jihad-bs] imageInfo q=7: an image (200x150 image/svg+xml)
    CHECK ok 32-clipboard: the system clipboard holds [http://192.168.1.245:8079/jihad-im-a.svg]
    WAIT ok 33-word: the card said [Image address copied]
    CHECK ok 34-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 35-launch: load done
    WAIT ok 36-text state = [loaded]
    WAIT ok 42-line: [jihad-bs] imageInfo q=11: an image (2x2 image/png)
    CHECK ok 43-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-plain-ok.png]
    WAIT ok 44-word: the card said [Image address copied]
    CHECK ok 45-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 46-launch: load done
    WAIT ok 47-text state = [loaded]
    WAIT ok 53-line: [jihad-bs] imageInfo q=15: an image (2x2 image/png)
    CHECK ok 54-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-plain-ok.png]
    WAIT ok 55-word: the card said [Image address copied]
    CHECK ok 56-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 57-launch: load done
    WAIT ok 58-text state = [loaded]
    WAIT ok 64-line: [jihad-bs] imageInfo q=19: an image (200x150 image/svg+xml)
    CHECK ok 65-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-im-bee.svg]
    WAIT ok 66-word: the card said [Image address copied]
    CHECK ok 67-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)

