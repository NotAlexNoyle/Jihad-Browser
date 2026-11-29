# Finger suite report — 2026-11-28T19:35:14

Shells: mochi. Scripts: 1. 151 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | site-logins-switches | **pass** | 23 ok, 0 failed | site data: up (mochi): | cavekit-site-data.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (42896/532102359) jihad (start) running, process 13952
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (42900/659833617) jihad-mochi (start) running, process 23647
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (42904/741465469) jihad-mojo (start) running, process 10871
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

### mochi / site-logins-switches — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +2 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect user
    WAIT ok 15-text sent = [sent jihad-off]
    CHECK ok 16-dialog: no dialog within 5 s
    CHECK ok 17-quiet: no line login offer: the card is told 'save' for 5 s
    WAIT ok 19-launch: load done
    CHECK ok 22-dialog: no dialog within 4 s
    WAIT ok 23-text sent = [sent jihad-tester]
    WAIT ok 24-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 26-line: [jihad-bs] login offer: the card answered save
    WAIT ok 27-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 29-launch: load done
    WAIT ok 30-text state = [user=(empty) pass=(empty) events=0]
    WAIT ok 32-launch: load done
    WAIT ok 33-rect sel:.never-add
    WAIT ok 37-text never = [Never save logins for192.168.1.245:8077RemoveAdd]
    WAIT ok 38-launch: load done
    WAIT ok 41-text sent = [sent jihad-other]
    CHECK ok 42-dialog: no dialog within 5 s
    CHECK ok 43-quiet: no line login offer: the card is told 'save' for 5 s
    WAIT ok 44-launch: load done
    WAIT ok 45-text never = [Never save logins for192.168.1.245:8077RemoveAdd]
    WAIT ok 47-text never = [Never save logins forNo site. A site added here is never asked about.Add]
    WAIT ok 50-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

