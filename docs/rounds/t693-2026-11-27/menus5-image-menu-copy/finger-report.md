# Finger suite report — 2026-11-30T07:25:28

Shells: mochi. Scripts: 1. 183 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | image-menu-copy | **fail** | 11 ok, 5 failed | CHECK FAIL 30-wait-line: no line paste: the copied picture into a rich editor (pasted) within the bound / CHECK FAIL 31-wait-text: paste never read paste files=1 type=image/png within the bound / CHECK FAIL 32-wait-text: richstate never read rich imgs=1 text=0 plain=0 within the bound / CHECK FAIL 4; frames: kept/mochi-image-menu-copy-menu_-screen.jpg, kept/mochi-image-menu-copy-word_-screen.jpg, kept/mochi-image-menu-copy-rich-menu_-screen.jpg, kept/mochi-image-menu-copy-30-wait-line_.jpg, kept/mochi-image-menu-copy-31-wait-text_.jpg, kept/mochi-image-menu-copy-32-wait-text_.jpg, kept/mochi-image-menu-copy-pasted_-screen.jpg, kept/mochi-image-menu-copy-41-wait-text_.jpg, kept/mochi-image-menu-copy-50-wait-text_.jpg | cavekit-image-menu.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (71469/963520975) jihad (start) running, process 19236
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (71474/676266603) jihad-mochi (start) running, process 22143
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (71480/160825269) jihad-mojo (start) running, process 26845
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

### mochi / image-menu-copy — fail

    mochi card on http://192.168.1.245:8077/jihad-image-one.html?k=plain: connected at +1 s, load done at +6 s, 3 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the j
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

