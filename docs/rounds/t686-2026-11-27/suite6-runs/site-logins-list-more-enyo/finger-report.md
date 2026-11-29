# Finger suite report — 2026-11-28T20:12:48

Shells: enyo. Scripts: 1. 195 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | site-logins-list-more | **fail** | 25 ok, 6 failed | site data: up (enyo):; frames: kept/enyo-site-logins-list-more-44-tap_.jpg, kept/enyo-site-logins-list-more-45-keyboard_.jpg, kept/enyo-site-logins-list-more-46-wait-line_.jpg, kept/enyo-site-logins-list-more-listed_.jpg, kept/enyo-site-logins-list-more-55-wait-line_.jpg, kept/enyo-site-logins-list-more-narrowed_.jpg, kept/enyo-site-logins-list-more-59-wait-line_.jpg, kept/enyo-site-logins-list-more-60-wait-text_.jpg | cavekit-login-autofill.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (01774/820740103) jihad (start) running, process 937
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (01780/139845880) jihad-mochi (start) running, process 3733
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (01784/910574768) jihad-mojo (start) running, process 3742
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

### enyo / site-logins-list-more — fail

    enyo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +2 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 16-rect user
    WAIT ok 19-text sent = [sent alphauser]
    WAIT ok 20-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 23-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 24-launch: load done
    WAIT ok 25-rect user
    WAIT ok 28-text sent = [sent betauser]
    WAIT ok 29-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 31-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 32-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 33-launch: load done
    WAIT ok 34-rect user
    WAIT ok 37-text sent = [sent zeta-visitor]
    WAIT ok 38-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 40-line: [jihad-bs] js-console (no source):0:0 logins: the card's offer: not now (it stands)
    WAIT ok 41-launch: load done
    WAIT ok 42-text state = [user=(empty) pass=(empty) events=0]
    CHECK FAIL 44-tap: the tap on user reached no clickAt
    CHECK FAIL 45-keyboard: the keyboard is not up within 8 s (its last reading: focused 1 wanted, 0 read)
    CHECK FAIL 46-wait-line: no line form data offered: 3 under a field, 2 of them saved logins within the bound
    WAIT ok 47-settled: the card's scroll 0 0
    CHECK ok 51-quiet: no line form data offered: .*taken for 4 s
    CHECK ok 53-probe-has: the probe's answer holds [events since 2, elements same, height same, field []]
    CHECK FAIL 55-wait-line: no line form data offered: 1 under a field, 1 of them saved logins within the bound
    WAIT ok 56-settled: the card's scroll 0 0
    CHECK FAIL 59-wait-line: no line form data offered: a saved login taken within the bound
    CHECK FAIL 60-wait-text: state never read user=alphauser pass=alpha1pass within the bound
    WAIT ok 61-launch: load done
    WAIT ok 62-text logins = [Logins192.168.1.245:8077alphauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove192.168.1.245:8077betauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 65-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

