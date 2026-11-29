# Finger suite report — 2026-11-28T21:39:40

Shells: mochi. Scripts: 1. 137 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | site-logins-offer-locked | **fail** | 12 ok, 2 failed | site data: up (mochi): key store: up (mochi):; frames: kept/mochi-site-logins-offer-locked-25-wait-line_.jpg, kept/mochi-site-logins-offer-locked-38-wait-text_.jpg | cavekit-login-autofill.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (06930/988991252) jihad (start) running, process 19336
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (06934/540170808) jihad-mochi (start) running, process 20498
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (06938/655811399) jihad-mojo (start) running, process 3742
DEVICE ok daemons-mojo: one daemon
DEVICE ok hand-daemon-mojo: none
DEVICE ok hooks-mojo: none
DEVICE ok adapter-gates-mojo: none
DEVICE ok proxy-mojo: network.proxy.type unset
DEVICE ok history-mojo: browser.sessionhistory.max_entries the default
DEVICE FAIL cards-mojo: 1 card(s) of net.riverstonerelay.jihad-browser-mojo still open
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
DEVICE FAIL overall: 2% of /tmp used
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

novacom: unexpected EOF from server
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### mochi / site-logins-offer-locked — fail

    mochi card on http://192.168.1.245:8077/jihad-login.html?v=6&to=ok: connected at +1 s, load done at +8 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job
    WAIT ok 16-rect user
    WAIT ok 18-line: [jihad-bs] js-console (no source):0:0 logins: test: master password set, the store locked: true
    WAIT ok 21-text sent = [sent lockedtester]
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 logins: the master password was not entered: nothing offered for http://192.168.1.245:8077
    CHECK ok 23-quiet: no line login offer: the card is told 'save' for 5 s
    CHECK FAIL 25-wait-line: no line test: master password taken off: true within the bound
    WAIT ok 26-launch: load done
    WAIT ok 27-text framestate = [192.168.1.245:8077 user=(empty) pass=(empty) events=0]
    CHECK ok 29-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 34-line: [jihad-bs] js-console (no source):0:0 logins: a form submitted on http://192.168.1.245:8077/jihad-login.html
    CHECK ok 35-quiet: no line login offer: the card is told 'save' for 6 s
    CHECK ok 36-quiet: no line logins: a login held for the card for 1 s
    WAIT ok 37-launch: load done
    CHECK FAIL 38-wait-text: logins never read No logins are saved within the bound

