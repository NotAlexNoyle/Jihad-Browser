# Finger suite report — 2026-11-30T05:01:18

Shells: mochi. Scripts: 4. 472 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | image-menu-copy-frame | **fail** | 6 ok, 2 failed | CHECK FAIL 24-wait-line: no line paste: the copied picture into a rich editor (pasted) within the bound / CHECK FAIL 25-wait-text: pastepx never read px=40,80,220 64x48 within the bound; frames: kept/mochi-image-menu-copy-frame-24-wait-line_.jpg, kept/mochi-image-menu-copy-frame-25-wait-text_.jpg | cavekit-image-menu.md R2 |
| mochi | image-menu-copy | **fail** | 11 ok, 5 failed | CHECK FAIL 30-wait-line: no line paste: the copied picture into a rich editor (pasted) within the bound / CHECK FAIL 31-wait-text: paste never read paste files=1 type=image/png within the bound / CHECK FAIL 32-wait-text: richstate never read rich imgs=1 text=0 plain=0 within the bound / CHECK FAIL 4; frames: kept/mochi-image-menu-copy-menu_-screen.jpg, kept/mochi-image-menu-copy-word_-screen.jpg, kept/mochi-image-menu-copy-rich-menu_-screen.jpg, kept/mochi-image-menu-copy-30-wait-line_.jpg, kept/mochi-image-menu-copy-31-wait-text_.jpg, kept/mochi-image-menu-copy-32-wait-text_.jpg, kept/mochi-image-menu-copy-pasted_-screen.jpg, kept/mochi-image-menu-copy-41-wait-text_.jpg, kept/mochi-image-menu-copy-50-wait-text_.jpg | cavekit-image-menu.md R2 |
| mochi | image-menu-page-hold | **pass** | 18 ok, 0 failed | CHECK ok 47-clipboard: the system clipboard holds [before-the-script]; frames: kept/mochi-image-menu-page-hold-handled_-screen.jpg, kept/mochi-image-menu-page-hold-heard-menu_-screen.jpg, kept/mochi-image-menu-page-hold-synth_-screen.jpg | cavekit-image-menu.md R1 |
| mochi | mochi-paste | **fail** | 3 ok, 1 failed | CHECK FAIL 12-wait-differs: 100,100,668,420 still shows the sample page after the bound; frames: kept/mochi-mochi-paste-12-wait-differs_.jpg, kept/mochi-mochi-paste-mochi-field-sheet_.jpg | cavekit-mochi-ui.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (63110/577614889) jihad (start) running, process 9950
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (63115/607779333) jihad-mochi (start) running, process 1053
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (63121/234800813) jihad-mojo (start) running, process 11798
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

### mochi / image-menu-copy-frame — fail

    mochi card on http://192.168.1.245:8079/jihad-image-one.html?k=slowgif: connected at +2 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the
    WAIT ok 13-text note = [slow: second frame]
    WAIT ok 17-line: [jihad-bs] copyImage q=1: on the clipboard
    CHECK ok 18-clipboard: the system clipboard holds [http://192.168.1.245:8079/img/slow.gif]
    CHECK ok 20-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 22-line: [jihad-bs] hold at 232,407 editable=1 wasFocused=1
    CHECK FAIL 24-wait-line: no line paste: the copied picture into a rich editor (pasted) within the bound
    CHECK FAIL 25-wait-text: pastepx never read px=40,80,220 64x48 within the bound
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)

### mochi / image-menu-copy — fail

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=plain: connected at +1 s, load done at +7 s, 11 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the 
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

### mochi / image-menu-page-hold — pass

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=handled: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the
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

### mochi / mochi-paste — fail

    mochi card on http://192.168.1.245:8077/jihad-input-echo.html: connected at +2 s, load done at +8 s, 10 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 297 landed on document y 279)
    CHECK ok 9-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK FAIL 12-wait-differs: 100,100,668,420 still shows the sample page after the bound
    WAIT ok 15-still 100,100,668,420
    CHECK ok 17-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)

