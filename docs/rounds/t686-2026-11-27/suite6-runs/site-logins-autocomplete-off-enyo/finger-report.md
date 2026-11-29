# Finger suite report — 2026-11-28T20:03:12

Shells: enyo. Scripts: 1. 203 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | site-logins-autocomplete-off | **fail** | 20 ok, 4 failed | site data: up (enyo):; frames: kept/enyo-site-logins-autocomplete-off-32-tap_.jpg, kept/enyo-site-logins-autocomplete-off-33-keyboard_.jpg, kept/enyo-site-logins-autocomplete-off-34-wait-line_.jpg, kept/enyo-site-logins-autocomplete-off-listed-ac-off_.jpg, kept/enyo-site-logins-autocomplete-off-42-wait-line_.jpg, kept/enyo-site-logins-autocomplete-off-listed-ac-on_.jpg | cavekit-login-autofill.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (01206/925985991) jihad (start) running, process 12205
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (01211/343602138) jihad-mochi (start) running, process 3733
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (01216/417328804) jihad-mojo (start) running, process 3742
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

### enyo / site-logins-autocomplete-off — fail

    enyo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +2 s, load done at +8 s, 3 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 13-rect user
    WAIT ok 16-text sent = [sent alphauser]
    WAIT ok 17-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 19-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 20-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 21-launch: load done
    WAIT ok 22-rect user
    WAIT ok 25-text sent = [sent zeta-visitor]
    WAIT ok 26-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 28-line: [jihad-bs] js-console (no source):0:0 logins: the card's offer: not now (it stands)
    WAIT ok 29-launch: load done
    WAIT ok 30-text state = [user=alphauser pass=alpha1pass events=4]
    CHECK FAIL 32-tap: the tap on user reached no clickAt
    CHECK FAIL 33-keyboard: the keyboard is not up within 8 s (its last reading: focused 1 wanted, 0 read)
    CHECK FAIL 34-wait-line: no line form data offered: 1 under a field, 1 of them saved logins within the bound
    WAIT ok 35-settled: the card's scroll 0 0
    WAIT ok 37-launch: load done
    WAIT ok 38-text state = [user=alphauser pass=alpha1pass events=4]
    CHECK ok 41-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    CHECK FAIL 42-wait-line: no line form data offered: 2 under a field, 1 of them saved logins within the bound
    WAIT ok 43-settled: the card's scroll 0 0
    WAIT ok 45-launch: load done
    WAIT ok 46-text logins = [Logins192.168.1.245:8077alphauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 49-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

