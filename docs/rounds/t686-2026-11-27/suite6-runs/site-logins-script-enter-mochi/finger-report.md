# Finger suite report — 2026-11-28T22:00:07

Shells: mochi. Scripts: 1. 203 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | site-logins-script-enter | **fail** | 5 ok, 6 failed | site data: up (mochi):; frames: kept/mochi-site-logins-script-enter-19-wait-text_.jpg, kept/mochi-site-logins-script-enter-20-wait-line_.jpg, kept/mochi-site-logins-script-enter-22-wait-line_.jpg, kept/mochi-site-logins-script-enter-25-wait-text_.jpg, kept/mochi-site-logins-script-enter-26-tap_.jpg, kept/mochi-site-logins-script-enter-27-tap_.jpg | cavekit-login-autofill.md R3 |

## The device at the end

```
DEVICE ok job-enyo: (08224/788827002) jihad (start) running, process 19336
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (08229/127418112) jihad-mochi (start) running, process 1922
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (08233/1188482) jihad-mojo (start) running, process 3742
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

### mochi / site-logins-script-enter — fail

    mochi card on http://192.168.1.245:8077/jihad-login-script.html?v=2&mode=nav: connected at +1 s, load done at +6 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane
    WAIT ok 12-text state = [ready nav]
    CHECK ok 14-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    CHECK FAIL 19-wait-text: sent never read sent entertester within the bound
    CHECK FAIL 20-wait-line: no line login offer: the card is told 'save' within the bound
    CHECK FAIL 22-wait-line: no line logins: remembered for http://192.168.1.245:8077 within the bound
    WAIT ok 23-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 24-launch: load done
    CHECK FAIL 25-wait-text: logins never read entertester within the bound
    CHECK FAIL 26-tap: the tap on sel:#remove-all reached no clickAt
    CHECK FAIL 27-tap: the tap on sel:#remove-all reached no clickAt
    WAIT ok 28-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

