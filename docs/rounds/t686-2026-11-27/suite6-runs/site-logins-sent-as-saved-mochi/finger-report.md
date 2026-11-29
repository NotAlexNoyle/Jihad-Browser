# Finger suite report — 2026-11-28T22:10:20

Shells: mochi. Scripts: 1. 126 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | site-logins-sent-as-saved | **pass** | 23 ok, 0 failed | site data: up (mochi): | cavekit-login-autofill.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (08760/509027934) jihad (start) running, process 19336
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (08765/204576231) jihad-mochi (start) running, process 20506
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (08768/817738897) jihad-mojo (start) running, process 3742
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

### mochi / site-logins-sent-as-saved — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job
    WAIT ok 13-rect user
    CHECK ok 15-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 20-text sent = [sent twicetester]
    WAIT ok 21-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 23-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 24-line: [jihad-bs] login offer: the card is told "none"
    CHECK ok 25-quiet: no line login offer: the card is told 'save' for 8 s
    WAIT ok 26-launch: load done
    WAIT ok 27-text state = [user=twicetester pass=tw1cepass events=4]
    WAIT ok 30-text sent = [sent betauser]
    WAIT ok 31-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 33-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 34-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 35-launch: load done
    WAIT ok 36-text state = [user=betauser pass=beta2pass events=4]
    WAIT ok 39-text sent = [sent twicetester]
    WAIT ok 40-line: [jihad-bs] js-console (no source):0:0 logins: a saved login sent as saved on http://192.168.1.245:8077: its use noted
    CHECK ok 41-quiet: no line login offer: the card is told 'save' for 6 s
    WAIT ok 42-launch: load done
    WAIT ok 43-text state = [user=twicetester pass=tw1cepass events=4]
    WAIT ok 44-launch: load done
    WAIT ok 45-text logins = [Logins192.168.1.245:8077betauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove192.168.1.245:8077twicetester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 48-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

