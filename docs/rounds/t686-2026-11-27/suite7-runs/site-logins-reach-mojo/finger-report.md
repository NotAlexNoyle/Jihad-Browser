# Finger suite report — 2026-11-29T00:36:57

Shells: mojo. Scripts: 1. 139 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | site-logins-reach | **fail** | 17 ok, 1 failed | site data: up (mojo):; frames: kept/mojo-site-logins-reach-sheet-keyboard_-screen.jpg, kept/mojo-site-logins-reach-25-wait-line_.jpg, kept/mojo-site-logins-reach-sheet-landscape_-screen.jpg | cavekit-login-autofill.md R4 |

## The device at the end

```
DEVICE ok job-enyo: (17567/192647415) jihad (start) running, process 26477
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (17571/484993488) jihad-mochi (start) running, process 26659
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (17576/155425931) jihad-mojo (start) running, process 12835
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

### mojo / site-logins-reach — fail

    mojo card on http://192.168.1.245:8077/jihad-login.html?v=17&to=ok: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job
    WAIT ok 14-rect user
    WAIT ok 17-text sent = [sent reachtester]
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 19-settled: the card's scroll 0 0
    CHECK ok 21-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 22-settled: the card's scroll 0 0
    CHECK FAIL 25-wait-line: no line login offer: the card answered later within the bound
    CHECK ok 27-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 28-launch: load done
    WAIT ok 29-rect user
    WAIT ok 31-line: [jihad-bs] emitGeometry contentSize=1024x740 win=1024x740 mZoom=1.0000
    WAIT ok 34-text sent = [sent reachtester]
    WAIT ok 35-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 36-settled: the card's scroll 0 0
    WAIT ok 39-line: [jihad-bs] js-console (no source):0:0 logins: the card's offer: not now (it stands)
    WAIT ok 41-settled: the card's scroll 0 0
    WAIT ok 42-launch: load done
    WAIT ok 43-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

