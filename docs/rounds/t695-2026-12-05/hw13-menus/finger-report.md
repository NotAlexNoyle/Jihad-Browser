# Finger suite report — 2026-12-06T12:32:36

Shells: enyo, mochi, mojo. Scripts: 4. 941 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | image-menu-copy | **pass** | 17 ok, 0 failed | CHECK ok 55-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused); frames: kept/enyo-image-menu-copy-menu_-screen.jpg, kept/enyo-image-menu-copy-word_-screen.jpg, kept/enyo-image-menu-copy-rich-menu_-screen.jpg, kept/enyo-image-menu-copy-pasted_-screen.jpg | cavekit-image-menu.md R2 |
| enyo | image-menu-linked | **pass** | 7 ok, 0 failed | CHECK ok 26-quiet: no line imageInfo q=\/saveImage q=\/copyImage q= for 3 s; frames: kept/enyo-image-menu-linked-linked-menu_-screen.jpg, kept/enyo-image-menu-linked-words-menu_-screen.jpg | cavekit-image-menu.md R1 |
| enyo | image-menu-page-hold | **pass** | 18 ok, 0 failed | CHECK ok 49-clipboard: the system clipboard holds [before-the-script]; frames: kept/enyo-image-menu-page-hold-handled_-screen.jpg, kept/enyo-image-menu-page-hold-heard-menu_-screen.jpg, kept/enyo-image-menu-page-hold-synth_-screen.jpg | cavekit-image-menu.md R1 |
| enyo | image-menu-persona | **pass** | 10 ok, 0 failed | persona file: put; frames: kept/enyo-image-menu-persona-menu-persona_-screen.jpg, kept/enyo-image-menu-persona-word-persona_-screen.jpg | cavekit-image-menu.md R1 |
| mochi | image-menu-copy | **pass** | 17 ok, 0 failed | CHECK ok 55-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused); frames: kept/mochi-image-menu-copy-menu_-screen.jpg, kept/mochi-image-menu-copy-word_-screen.jpg, kept/mochi-image-menu-copy-rich-menu_-screen.jpg, kept/mochi-image-menu-copy-pasted_-screen.jpg | cavekit-image-menu.md R2 |
| mochi | image-menu-linked | **pass** | 7 ok, 0 failed | CHECK ok 26-quiet: no line imageInfo q=\/saveImage q=\/copyImage q= for 3 s; frames: kept/mochi-image-menu-linked-linked-menu_-screen.jpg, kept/mochi-image-menu-linked-words-menu_-screen.jpg | cavekit-image-menu.md R1 |
| mochi | image-menu-page-hold | **pass** | 18 ok, 0 failed | CHECK ok 49-clipboard: the system clipboard holds [before-the-script]; frames: kept/mochi-image-menu-page-hold-handled_-screen.jpg, kept/mochi-image-menu-page-hold-heard-menu_-screen.jpg, kept/mochi-image-menu-page-hold-synth_-screen.jpg | cavekit-image-menu.md R1 |
| mochi | image-menu-persona | **pass** | 10 ok, 0 failed | persona file: put; frames: kept/mochi-image-menu-persona-menu-persona_-screen.jpg, kept/mochi-image-menu-persona-word-persona_-screen.jpg | cavekit-image-menu.md R1 |
| mojo | image-menu-copy | **pass** | 17 ok, 0 failed | CHECK ok 55-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused); frames: kept/mojo-image-menu-copy-menu_-screen.jpg, kept/mojo-image-menu-copy-word_-screen.jpg, kept/mojo-image-menu-copy-rich-menu_-screen.jpg, kept/mojo-image-menu-copy-pasted_-screen.jpg | cavekit-image-menu.md R2 |
| mojo | image-menu-linked | **pass** | 7 ok, 0 failed | CHECK ok 26-quiet: no line imageInfo q=\/saveImage q=\/copyImage q= for 3 s; frames: kept/mojo-image-menu-linked-linked-menu_-screen.jpg, kept/mojo-image-menu-linked-words-menu_-screen.jpg | cavekit-image-menu.md R1 |
| mojo | image-menu-page-hold | **pass** | 18 ok, 0 failed | CHECK ok 49-clipboard: the system clipboard holds [before-the-script]; frames: kept/mojo-image-menu-page-hold-handled_-screen.jpg, kept/mojo-image-menu-page-hold-heard-menu_-screen.jpg, kept/mojo-image-menu-page-hold-synth_-screen.jpg | cavekit-image-menu.md R1 |
| mojo | image-menu-persona | **pass** | 10 ok, 0 failed | persona file: put; frames: kept/mojo-image-menu-persona-menu-persona_-screen.jpg, kept/mojo-image-menu-persona-word-persona_-screen.jpg | cavekit-image-menu.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (609048/257288690) jihad (start) running, process 1753
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (609053/343645726) jihad-mochi (start) running, process 18089
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (609059/8109576) jihad-mojo (start) running, process 1863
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

### enyo / image-menu-copy — pass

    enyo card on http://192.168.1.245:8077/jihad-image-one.html?k=plain: connected at +2 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the jo
    WAIT ok 14-text state = [loaded]
    WAIT ok 20-line: [jihad-bs] copyImage q=1: on the clipboard
    CHECK ok 21-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-plain-ok.png]
    WAIT ok 22-word: the card said [Image copied]
    CHECK ok 26-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 28-line: [jihad-bs] hold at 232,403 editable=1 wasFocused=1
    WAIT ok 31-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    WAIT ok 32-text paste = [paste files=1 type=image/png]
    WAIT ok 33-text richstate = [rich imgs=1 text=0 plain=0]
    CHECK ok 38-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 40-line: [jihad-bs] hold at 234,509 editable=1 wasFocused=1
    WAIT ok 42-text richstate = [rich imgs=1 text=0 plain=44]
    CHECK ok 47-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 49-line: [jihad-bs] hold at 232,403 editable=1 wasFocused=1
    WAIT ok 51-text richtext = [text[later-words]]
    CHECK ok 53-text-lacks: paste = [paste files=1 type=image/png] lacks [files=2]
    CHECK ok 55-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)

### enyo / image-menu-linked — pass

    enyo card on http://192.168.1.245:8077/jihad-image-one.html?k=link: connected at +3 s, load done at +9 s, 8 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job
    WAIT ok 12-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] imageInfo q=1: an image (1024x1024 image/jpeg)
    CHECK ok 19-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-wallpaper-earth.jpg]
    WAIT ok 20-launch: load done
    WAIT ok 21-text state = [loaded]
    WAIT ok 23-line: [jihad-bs] hold at 121,175 editable=0 wasFocused=0
    CHECK ok 26-quiet: no line imageInfo q=\|saveImage q=\|copyImage q= for 3 s

### enyo / image-menu-page-hold — pass

    enyo card on http://192.168.1.245:8077/jihad-image-one.html?k=handled: connected at +2 s, load done at +7 s, 9 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the 
    WAIT ok 16-text state = [loaded]
    WAIT ok 19-still 230,100,756,600
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 page: hold: the page handled the contextmenu event itself, no menu
    WAIT ok 23-text note = [handled contextmenu=1]
    CHECK ok 27-region-equal: region 230,100-756,600: colours 1 hash 8ccbf15d rows 500 uniform 500 light 100-599 blue none = the sample's hash
    WAIT ok 28-launch: load done
    WAIT ok 29-text state = [loaded]
    WAIT ok 32-line: [jihad-bs] js-console (no source):0:0 page: hold: the page left its contextmenu event alone, the card's menu for the link or image
    WAIT ok 33-text note = [heard contextmenu=1]
    WAIT ok 38-line: [jihad-bs] imageInfo q=2: an image (1024x1024 image/jpeg)
    CHECK ok 39-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-wallpaper-earth.jpg]
    WAIT ok 40-launch: load done
    WAIT ok 41-text state = [loaded]
    WAIT ok 43-still 230,100,756,600
    WAIT ok 45-text note = [synth running]
    CHECK ok 46-quiet: no line imageInfo q=\|saveImage q=\|copyImage q=\|page-hold\|hold at  for 6 s
    CHECK ok 47-region-equal: region 230,100-756,600: colours 1 hash 8ccbf15d rows 500 uniform 500 light 100-599 blue none = the sample's hash
    CHECK ok 49-clipboard: the system clipboard holds [before-the-script]

### enyo / image-menu-persona — pass

    enyo card on about:personas: connected at +2 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITOR)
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

### mochi / image-menu-copy — pass

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=plain: connected at +3 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 14-text state = [loaded]
    WAIT ok 20-line: [jihad-bs] copyImage q=1: on the clipboard
    CHECK ok 21-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-plain-ok.png]
    WAIT ok 22-word: the card said [Image copied]
    CHECK ok 26-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 28-line: [jihad-bs] hold at 232,407 editable=1 wasFocused=1
    WAIT ok 31-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    WAIT ok 32-text paste = [paste files=1 type=image/png]
    WAIT ok 33-text richstate = [rich imgs=1 text=0 plain=0]
    CHECK ok 38-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 40-line: [jihad-bs] hold at 234,513 editable=1 wasFocused=1
    WAIT ok 42-text richstate = [rich imgs=1 text=0 plain=44]
    CHECK ok 47-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 49-line: [jihad-bs] hold at 232,506 editable=1 wasFocused=1
    WAIT ok 51-text richtext = [text[later-words]]
    CHECK ok 53-text-lacks: paste = [paste files=1 type=image/png] lacks [files=2]
    CHECK ok 55-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)

### mochi / image-menu-linked — pass

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=link: connected at +2 s, load done at +7 s, 11 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 12-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] imageInfo q=1: an image (1024x1024 image/jpeg)
    CHECK ok 19-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-wallpaper-earth.jpg]
    WAIT ok 20-launch: load done
    WAIT ok 21-text state = [loaded]
    WAIT ok 23-line: [jihad-bs] hold at 121,175 editable=0 wasFocused=0
    CHECK ok 26-quiet: no line imageInfo q=\|saveImage q=\|copyImage q= for 3 s

### mochi / image-menu-page-hold — pass

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=handled: connected at +1 s, load done at +8 s, 13 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (th
    WAIT ok 16-text state = [loaded]
    WAIT ok 19-still 230,100,756,600
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 page: hold: the page handled the contextmenu event itself, no menu
    WAIT ok 23-text note = [handled contextmenu=1]
    CHECK ok 27-region-equal: region 230,100-756,600: colours 1 hash 8ccbf15d rows 500 uniform 500 light 100-599 blue none = the sample's hash
    WAIT ok 28-launch: load done
    WAIT ok 29-text state = [loaded]
    WAIT ok 32-line: [jihad-bs] js-console (no source):0:0 page: hold: the page left its contextmenu event alone, the card's menu for the link or image
    WAIT ok 33-text note = [heard contextmenu=1]
    WAIT ok 38-line: [jihad-bs] imageInfo q=2: an image (1024x1024 image/jpeg)
    CHECK ok 39-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-wallpaper-earth.jpg]
    WAIT ok 40-launch: load done
    WAIT ok 41-text state = [loaded]
    WAIT ok 43-still 230,100,756,600
    WAIT ok 45-text note = [synth running]
    CHECK ok 46-quiet: no line imageInfo q=\|saveImage q=\|copyImage q=\|page-hold\|hold at  for 6 s
    CHECK ok 47-region-equal: region 230,100-756,600: colours 1 hash 8ccbf15d rows 500 uniform 500 light 100-599 blue none = the sample's hash
    CHECK ok 49-clipboard: the system clipboard holds [before-the-script]

### mochi / image-menu-persona — pass

    mochi card on about:personas: connected at +2 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITOR)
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

### mojo / image-menu-copy — pass

    mojo card on http://192.168.1.245:8077/jihad-image-one.html?k=plain: connected at +2 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the jo
    WAIT ok 14-text state = [loaded]
    WAIT ok 20-line: [jihad-bs] copyImage q=3: on the clipboard
    CHECK ok 21-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-plain-ok.png]
    WAIT ok 22-word: the card said [Image copied]
    CHECK ok 26-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 28-line: [jihad-bs] hold at 232,457 editable=1 wasFocused=1
    WAIT ok 31-line: [jihad-bs] paste: the copied picture into a rich editor (pasted)
    WAIT ok 32-text paste = [paste files=1 type=image/png]
    WAIT ok 33-text richstate = [rich imgs=1 text=0 plain=0]
    CHECK ok 38-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 40-line: [jihad-bs] hold at 234,563 editable=1 wasFocused=1
    WAIT ok 42-text richstate = [rich imgs=1 text=0 plain=44]
    CHECK ok 47-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 49-line: [jihad-bs] hold at 232,457 editable=1 wasFocused=1
    WAIT ok 51-text richtext = [text[later-words]]
    CHECK ok 53-text-lacks: paste = [paste files=1 type=image/png] lacks [files=2]
    CHECK ok 55-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)

### mojo / image-menu-linked — pass

    mojo card on http://192.168.1.245:8077/jihad-image-one.html?k=link: connected at +1 s, load done at +6 s, 18 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the jo
    WAIT ok 12-text state = [loaded]
    WAIT ok 18-line: [jihad-bs] imageInfo q=3: an image (1024x1024 image/jpeg)
    CHECK ok 19-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-wallpaper-earth.jpg]
    WAIT ok 20-launch: load done
    WAIT ok 21-text state = [loaded]
    WAIT ok 23-line: [jihad-bs] hold at 121,175 editable=0 wasFocused=0
    CHECK ok 26-quiet: no line imageInfo q=\|saveImage q=\|copyImage q= for 3 s

### mojo / image-menu-page-hold — pass

    mojo card on http://192.168.1.245:8077/jihad-image-one.html?k=handled: connected at +1 s, load done at +7 s, 14 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the
    WAIT ok 16-text state = [loaded]
    WAIT ok 19-still 230,100,756,600
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 page: hold: the page handled the contextmenu event itself, no menu
    WAIT ok 23-text note = [handled contextmenu=1]
    CHECK ok 27-region-equal: region 230,100-756,600: colours 1 hash 8ccbf15d rows 500 uniform 500 light 100-599 blue none = the sample's hash
    WAIT ok 28-launch: load done
    WAIT ok 29-text state = [loaded]
    WAIT ok 32-line: [jihad-bs] js-console (no source):0:0 page: hold: the page left its contextmenu event alone, the card's menu for the link or image
    WAIT ok 33-text note = [heard contextmenu=1]
    WAIT ok 38-line: [jihad-bs] imageInfo q=6: an image (1024x1024 image/jpeg)
    CHECK ok 39-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-wallpaper-earth.jpg]
    WAIT ok 40-launch: load done
    WAIT ok 41-text state = [loaded]
    WAIT ok 43-still 230,100,756,600
    WAIT ok 45-text note = [synth running]
    CHECK ok 46-quiet: no line imageInfo q=\|saveImage q=\|copyImage q=\|page-hold\|hold at  for 6 s
    CHECK ok 47-region-equal: region 230,100-756,600: colours 1 hash 8ccbf15d rows 500 uniform 500 light 100-599 blue none = the sample's hash
    CHECK ok 49-clipboard: the system clipboard holds [before-the-script]

### mojo / image-menu-persona — pass

    mojo card on about:personas: connected at +1 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITOR)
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

