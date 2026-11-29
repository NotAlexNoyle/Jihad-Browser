# Finger suite report — 2026-11-28T21:55:57

Shells: mochi. Scripts: 1. 113 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | site-logins-refuse-update | **pass** | 28 ok, 0 failed | site data: up (mochi):; frames: kept/mochi-site-logins-refuse-update-update-sheet_.jpg | cavekit-site-data.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (07881/985211512) jihad (start) running, process 19336
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (07887/888560696) jihad-mochi (start) running, process 22781
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (07891/831309140) jihad-mojo (start) running, process 3742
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

### mochi / site-logins-refuse-update — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +3 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 13-rect user
    CHECK ok 16-dialog: no dialog within 4 s
    WAIT ok 17-text sent = [sent jihad-refused]
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 20-line: [jihad-bs] login offer: the card answered later
    WAIT ok 21-launch: load done
    WAIT ok 22-text state = [user=(empty) pass=(empty) events=0]
    CHECK ok 25-dialog: no dialog within 4 s
    WAIT ok 26-text sent = [sent jihad-tester]
    WAIT ok 27-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 29-line: [jihad-bs] login offer: the card answered save
    WAIT ok 30-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 31-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 32-launch: load done
    WAIT ok 33-text state = [user=jihad-tester pass=old-pass-1 events=4]
    CHECK ok 36-dialog: no dialog within 4 s
    WAIT ok 37-text sent = [sent jihad-tester]
    WAIT ok 38-line: [jihad-bs] login offer: the card is told "update"
    WAIT ok 39-settled: the card's scroll 0 0
    WAIT ok 42-line: [jihad-bs] login offer: the card answered save
    WAIT ok 43-line: [jihad-bs] js-console (no source):0:0 logins: updated for http://192.168.1.245:8077
    WAIT ok 44-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 45-launch: load done
    WAIT ok 46-text state = [user=jihad-tester pass=new-pass-2 events=4]
    WAIT ok 47-launch: load done
    WAIT ok 48-text logins = [Logins192.168.1.245:8077jihad-tester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    CHECK ok 49-text-lacks: logins = [Logins192.168.1.245:8077jihad-tester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove] lacks [jihad-refused]
    WAIT ok 52-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

