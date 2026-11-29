# Finger suite report — 2026-11-28T21:35:14

Shells: mochi. Scripts: 1. 129 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | site-logins-offer-ends | **pass** | 20 ok, 0 failed | site data: up (mochi):; frames: kept/mochi-site-logins-offer-ends-key-standing_.jpg, kept/mochi-site-logins-offer-ends-after-daemon_.jpg, kept/mochi-site-logins-offer-ends-after-card_.jpg | cavekit-login-autofill.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (06655/660560194) jihad (start) running, process 19336
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (06659/892104342) jihad-mochi (start) running, process 10546
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (06664/512382712) jihad-mojo (start) running, process 3742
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

### mochi / site-logins-offer-ends — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?v=7&to=ok: connected at +1 s, load done at +6 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job
    WAIT ok 14-rect user
    WAIT ok 17-text sent = [sent endstester]
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 20-line: [jihad-bs] login offer: the card answered later
    WAIT ok 21-settled: the card's scroll 0 0
    WAIT ok 24-text sent = [page 2]
    CHECK ok 25-quiet: no line login offer: the card is told 'save' for 4 s
    WAIT ok 26-settled: the card's scroll 0 0
    WAIT ok 28-launch: load done
    WAIT ok 29-rect user
    WAIT ok 32-text sent = [sent endstester]
    WAIT ok 33-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 35-line: [jihad-bs] login offer: the card answered later
    WAIT ok 37-line: [jihad-bs] js-console (no source):0:0 logins: the card's offer dropped (its window closed)
    WAIT ok 38-card-open: load done
    WAIT ok 39-text sent = [page 2]
    CHECK ok 40-quiet: no line login offer: the card is told 'save' for 4 s
    WAIT ok 41-settled: the card's scroll 0 0
    WAIT ok 43-launch: load done
    WAIT ok 44-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

