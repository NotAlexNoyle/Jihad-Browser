# Finger suite report — 2026-11-29T00:15:39

Shells: mochi. Scripts: 1. 357 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | site-logins-look | **fail** | 17 ok, 6 failed | site data: up (mochi): persona file: put tls login: up on :8443 (pid 8940) (mochi); frames: kept/mochi-site-logins-look-sheet-persona_.jpg, kept/mochi-site-logins-look-key-persona_.jpg, kept/mochi-site-logins-look-37-dialog_.jpg, kept/mochi-site-logins-look-38-wait-rect_.jpg, kept/mochi-site-logins-look-40-tap_.jpg, kept/mochi-site-logins-look-41-wait-text_.jpg, kept/mochi-site-logins-look-42-wait-line_.jpg, kept/mochi-site-logins-look-sheet-padlock_.jpg, kept/mochi-site-logins-look-46-wait-line_.jpg, kept/mochi-site-logins-look-key-padlock_.jpg | cavekit-login-autofill.md R4 |

## The device at the end

```
DEVICE ok job-enyo: (16510/752200064) jihad (start) running, process 26477
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (16514/997488803) jihad-mochi (start) running, process 9994
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (16518/756853246) jihad-mojo (start) running, process 4109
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

### mochi / site-logins-look — fail

    mochi card on about:personas: connected at +2 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GPU_COMPOSITOR)
    WAIT ok 14-rect sel:#mine .card
    WAIT ok 16-rect sel:#files button
    CHECK ok 18-dialog: the dialog's reply pipe stands: /var/palm/jihad/mochi/dialog-1.fifo
    CHECK ok 20-dialog: [jihad-bs] dialog confirm -> ACCEPT (answer=1)
    WAIT ok 21-pref lightweightThemes.isThemeSelected = [true]
    WAIT ok 22-launch: load done
    WAIT ok 23-rect user
    WAIT ok 26-text sent = [sent looktester]
    WAIT ok 27-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 28-settled: the card's scroll 0 0
    WAIT ok 31-line: [jihad-bs] login offer: the card answered later
    WAIT ok 32-settled: the card's scroll 0 0
    CHECK ok 35-dialog: the dialog's reply pipe stands: /var/palm/jihad/mochi/dialog-2.fifo
    CHECK FAIL 37-dialog: no 'dialog .* -> ' in the daemon log within 8 s
    CHECK FAIL 38-wait-rect: no element user with a size within the bound
    CHECK FAIL 40-tap: the tap on go reached no clickAt
    CHECK FAIL 41-wait-text: sent never read sent tlstester within the bound
    CHECK FAIL 42-wait-line: no line login offer: the card is told 'save' within the bound
    WAIT ok 43-settled: the card's scroll 0 0
    CHECK FAIL 46-wait-line: no line login offer: the card answered later within the bound
    WAIT ok 47-settled: the card's scroll 0 0
    WAIT ok 49-launch: load done
    WAIT ok 50-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

