# Finger suite report — 2026-11-28T18:34:52

Shells: enyo. Scripts: 1. 126 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | site-logins-page | **pass** | 44 ok, 0 failed | site data: up (enyo): | cavekit-site-data.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (39250/113779510) jihad (start) running, process 26198
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (39253/833094323) jihad-mochi (start) running, process 9913
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (39257/924901730) jihad-mojo (start) running, process 10871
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

### enyo / site-logins-page — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +2 s, load done at +7 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 14-rect user
    CHECK ok 17-dialog: no dialog within 4 s
    WAIT ok 18-text sent = [sent jihad-alpha]
    WAIT ok 19-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 21-line: [jihad-bs] login offer: the card answered save
    WAIT ok 22-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 23-launch: load done
    CHECK ok 27-dialog: no dialog within 4 s
    WAIT ok 28-text sent = [sent jihad-beta]
    WAIT ok 29-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 31-line: [jihad-bs] login offer: the card answered save
    WAIT ok 32-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 33-launch: load done
    WAIT ok 34-text logins = [Logins192.168.1.245:8077jihad-alpha••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove192.168.1.245:8077jihad-beta••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    CHECK ok 35-text-has: logins = [Logins192.168.1.245:8077jihad-alpha••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove192.168.1.245:8077jihad-beta••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove] holds [jihad-beta]
    CHECK ok 36-text-lacks: logins = [Logins192.168.1.245:8077jihad-alpha••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove192.168.1.245:8077jihad-beta••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove] lacks [alpha-pass-5]
    CHECK ok 37-text-has: logins = [Logins192.168.1.245:8077jihad-alpha••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove192.168.1.245:8077jihad-beta••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove] holds [Last used]
    WAIT ok 40-text logins = [Logins192.168.1.245:8077jihad-beta••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    CHECK ok 41-text-lacks: logins = [Logins192.168.1.245:8077jihad-beta••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove] lacks [jihad-alpha]
    WAIT ok 42-launch: load done
    WAIT ok 43-text logins = [Logins192.168.1.245:8077jihad-beta••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    CHECK ok 44-text-lacks: logins = [Logins192.168.1.245:8077jihad-beta••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove] lacks [jihad-alpha]
    WAIT ok 46-text logins = [Logins192.168.1.245:8077jihad-betabeta-pass-6Last used 2026-11-28HideCopy usernameCopy passwordEditRemove]
    WAIT ok 48-text logins = [Logins192.168.1.245:8077jihad-beta••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    CHECK ok 49-text-lacks: logins = [Logins192.168.1.245:8077jihad-beta••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove] lacks [beta-pass-6]
    WAIT ok 51-text status = [The password copied]
    CHECK ok 52-clipboard: the system clipboard holds [beta-pass-6]
    WAIT ok 54-text status = [The username copied]
    CHECK ok 55-clipboard: the system clipboard holds [jihad-beta]
    WAIT ok 57-rect sel:.edit-pass
    WAIT ok 63-text status = [The login for 192.168.1.245:8077 saved]
    WAIT ok 65-text logins = [Logins192.168.1.245:8077jihad-beta-twoedited-pass-7Last used 2026-11-28HideCopy usernameCopy passwordEditRemove]
    WAIT ok 67-url: http://192.168.1.245:8077/
    WAIT ok 68-launch: load done
    WAIT ok 69-text logins = [Logins192.168.1.245:8077jihad-alpha••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove192.168.1.245:8077jihad-beta-two••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 71-text logins = [Logins192.168.1.245:8077jihad-alpha••••••••Last used 2026-11-28Remove this login?ShowCopy usernameCopy passwordEditRemove it192.168.1.245:8077jihad-beta-two••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 73-text status = [The login for 192.168.1.245:8077 removed]
    CHECK ok 74-text-lacks: logins = [Logins192.168.1.245:8077jihad-beta-two••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove] lacks [jihad-alpha]
    WAIT ok 75-launch: load done
    WAIT ok 76-text state = [user=jihad-beta-two pass=edited-pass-7 events=4]
    WAIT ok 77-launch: load done
    WAIT ok 78-text logins = [Logins192.168.1.245:8077jihad-beta-two••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 80-text remove-all-row = [Remove all saved loginsRemove all 1 logins? This cannot be undone.Remove them]
    WAIT ok 82-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

