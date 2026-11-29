# Finger suite report — 2026-11-28T18:02:29

Shells: enyo. Scripts: 1. 113 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | site-logins-frame | **pass** | 24 ok, 0 failed | site data: up (enyo): second origin: :8079 already serves the test pages (another server, left running) (enyo) | cavekit-site-data.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (37294/894854259) jihad (start) running, process 23782
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (37299/239902850) jihad-mochi (start) running, process 9913
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (37303/341358405) jihad-mojo (start) running, process 10871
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

### enyo / site-logins-frame — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +2 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 13-rect user
    CHECK ok 16-dialog: no dialog within 4 s
    WAIT ok 17-text sent = [sent jihad-top]
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 20-line: [jihad-bs] login offer: the card answered save
    WAIT ok 21-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 22-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 23-launch: load done
    WAIT ok 24-text framestate = [192.168.1.245:8079 user=(empty) pass=(empty) events=0]
    CHECK ok 25-quiet: no line logins: filled for for 3 s
    WAIT ok 26-launch: load done
    WAIT ok 27-rect user
    CHECK ok 30-dialog: no dialog within 4 s
    WAIT ok 31-text sent = [sent jihad-frame]
    WAIT ok 32-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 34-line: [jihad-bs] login offer: the card answered save
    WAIT ok 35-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8079
    WAIT ok 36-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 37-launch: load done
    WAIT ok 38-text framestate = [192.168.1.245:8079 user=jihad-frame pass=frame-pass-2 events=4]
    CHECK ok 39-text-lacks: framestate = [192.168.1.245:8079 user=jihad-frame pass=frame-pass-2 events=4] lacks [events=0]
    WAIT ok 40-launch: load done
    WAIT ok 41-text logins = [Logins192.168.1.245:8077jihad-top••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove192.168.1.245:8079jihad-frame••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 44-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

