# Finger suite report — 2026-11-28T15:17:12

Shells: enyo, mochi, mojo. Scripts: 24. 6216 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | site-logins-change | **pass** | 21 ok, 0 failed | site data: up (enyo): an aside from an earlier run kept; the profile's copies were that run's | cavekit-site-data.md R1 |
| enyo | site-logins-frame | **pass** | 24 ok, 0 failed | site data: up (enyo): second origin: :8079 already serves the test pages (another server, left running) (enyo) | cavekit-site-data.md R1 |
| enyo | site-logins-late | **pass** | 12 ok, 0 failed | site data: up (enyo): | cavekit-login-autofill.md R2 |
| enyo | site-logins-master | **pass** | 19 ok, 0 failed | site data: up (enyo): key store: up (enyo): | cavekit-site-data.md R2 |
| enyo | site-logins-offer-later | **pass** | 11 ok, 0 failed | site data: up (enyo):; frames: kept/enyo-site-logins-offer-later-sheet-again_.jpg | cavekit-login-autofill.md R1 |
| enyo | site-logins-offer-never | **pass** | 13 ok, 0 failed | site data: up (enyo): | cavekit-login-autofill.md R1 |
| enyo | site-logins-offer-nopage | **pass** | 4 ok, 0 failed | site data: up (enyo): | cavekit-login-autofill.md R1 |
| enyo | site-logins-offer-refused | **pass** | 9 ok, 0 failed | site data: up (enyo): | cavekit-login-autofill.md R1 |
| enyo | site-logins-offer-save | **pass** | 12 ok, 0 failed | site data: up (enyo):; frames: kept/enyo-site-logins-offer-save-sheet_.jpg | cavekit-login-autofill.md R1 |
| enyo | site-logins-page | **pass** | 44 ok, 0 failed | site data: up (enyo): | cavekit-site-data.md R2 |
| enyo | site-logins-persist | **pass** | 14 ok, 0 failed | site data: up (enyo): | cavekit-site-data.md R1 |
| enyo | site-logins-pwonly | **pass** | 15 ok, 0 failed | site data: up (enyo):; frames: kept/enyo-site-logins-pwonly-offered_.jpg | cavekit-login-autofill.md R2 |
| enyo | site-logins-refuse-update | **pass** | 27 ok, 0 failed | site data: up (enyo): | cavekit-site-data.md R1 |
| enyo | site-logins-sandbox | **pass** | 13 ok, 0 failed | site data: up (enyo): | cavekit-site-data.md R1 |
| enyo | site-logins-save | **pass** | 13 ok, 0 failed | site data: up (enyo): | cavekit-site-data.md R1 |
| enyo | site-logins-script-again | **pass** | 5 ok, 0 failed | site data: up (enyo): | cavekit-login-autofill.md R3 |
| enyo | site-logins-script-deleted | **pass** | 5 ok, 0 failed | site data: up (enyo): | cavekit-login-autofill.md R3 |
| enyo | site-logins-script-history | **pass** | 7 ok, 0 failed | site data: up (enyo): | cavekit-login-autofill.md R3 |
| enyo | site-logins-script-left | **pass** | 6 ok, 0 failed | site data: up (enyo): | cavekit-login-autofill.md R3 |
| enyo | site-logins-script-nav | **pass** | 11 ok, 0 failed | site data: up (enyo): | cavekit-login-autofill.md R3 |
| enyo | site-logins-script-refused | **pass** | 5 ok, 0 failed | site data: up (enyo): | cavekit-login-autofill.md R3 |
| enyo | site-logins-script-remove | **pass** | 5 ok, 0 failed | site data: up (enyo): | cavekit-login-autofill.md R3 |
| enyo | site-logins-several | **pass** | 23 ok, 0 failed | site data: up (enyo):; frames: kept/enyo-site-logins-several-offered_.jpg | cavekit-login-autofill.md R2 |
| enyo | site-logins-switches | **pass** | 23 ok, 0 failed | site data: up (enyo): | cavekit-site-data.md R1 |
| mochi | site-logins-change | **pass** | 21 ok, 0 failed | site data: up (mochi): | cavekit-site-data.md R1 |
| mochi | site-logins-frame | **pass** | 24 ok, 0 failed | site data: up (mochi): second origin: :8079 already serves the test pages (another server, left running) (mochi) | cavekit-site-data.md R1 |
| mochi | site-logins-late | **pass** | 12 ok, 0 failed | site data: up (mochi): | cavekit-login-autofill.md R2 |
| mochi | site-logins-master | **pass** | 19 ok, 0 failed | site data: up (mochi): key store: up (mochi): | cavekit-site-data.md R2 |
| mochi | site-logins-offer-later | **pass** | 11 ok, 0 failed | site data: up (mochi):; frames: kept/mochi-site-logins-offer-later-sheet-again_.jpg | cavekit-login-autofill.md R1 |
| mochi | site-logins-offer-never | **pass** | 13 ok, 0 failed | site data: up (mochi): | cavekit-login-autofill.md R1 |
| mochi | site-logins-offer-nopage | **pass** | 4 ok, 0 failed | site data: up (mochi): | cavekit-login-autofill.md R1 |
| mochi | site-logins-offer-refused | **pass** | 9 ok, 0 failed | site data: up (mochi): | cavekit-login-autofill.md R1 |
| mochi | site-logins-offer-save | **pass** | 12 ok, 0 failed | site data: up (mochi):; frames: kept/mochi-site-logins-offer-save-sheet_.jpg | cavekit-login-autofill.md R1 |
| mochi | site-logins-page | **pass** | 44 ok, 0 failed | site data: up (mochi): | cavekit-site-data.md R2 |
| mochi | site-logins-persist | **pass** | 14 ok, 0 failed | site data: up (mochi): | cavekit-site-data.md R1 |
| mochi | site-logins-pwonly | **pass** | 15 ok, 0 failed | site data: up (mochi):; frames: kept/mochi-site-logins-pwonly-offered_.jpg | cavekit-login-autofill.md R2 |
| mochi | site-logins-refuse-update | **pass** | 27 ok, 0 failed | site data: up (mochi): | cavekit-site-data.md R1 |
| mochi | site-logins-sandbox | **pass** | 13 ok, 0 failed | site data: up (mochi): | cavekit-site-data.md R1 |
| mochi | site-logins-save | **pass** | 13 ok, 0 failed | site data: up (mochi): | cavekit-site-data.md R1 |
| mochi | site-logins-script-again | **pass** | 5 ok, 0 failed | site data: up (mochi): | cavekit-login-autofill.md R3 |
| mochi | site-logins-script-deleted | **pass** | 5 ok, 0 failed | site data: up (mochi): | cavekit-login-autofill.md R3 |
| mochi | site-logins-script-history | **pass** | 7 ok, 0 failed | site data: up (mochi): | cavekit-login-autofill.md R3 |
| mochi | site-logins-script-left | **pass** | 6 ok, 0 failed | site data: up (mochi): | cavekit-login-autofill.md R3 |
| mochi | site-logins-script-nav | **pass** | 11 ok, 0 failed | site data: up (mochi): | cavekit-login-autofill.md R3 |
| mochi | site-logins-script-refused | **pass** | 5 ok, 0 failed | site data: up (mochi): | cavekit-login-autofill.md R3 |
| mochi | site-logins-script-remove | **pass** | 5 ok, 0 failed | site data: up (mochi): | cavekit-login-autofill.md R3 |
| mochi | site-logins-several | **pass** | 23 ok, 0 failed | site data: up (mochi):; frames: kept/mochi-site-logins-several-offered_.jpg | cavekit-login-autofill.md R2 |
| mochi | site-logins-switches | **pass** | 23 ok, 0 failed | site data: up (mochi): | cavekit-site-data.md R1 |
| mojo | site-logins-change | **pass** | 21 ok, 0 failed | site data: up (mojo): | cavekit-site-data.md R1 |
| mojo | site-logins-frame | **pass** | 24 ok, 0 failed | site data: up (mojo): second origin: :8079 already serves the test pages (another server, left running) (mojo) | cavekit-site-data.md R1 |
| mojo | site-logins-late | **pass** | 12 ok, 0 failed | site data: up (mojo): | cavekit-login-autofill.md R2 |
| mojo | site-logins-master | **pass** | 19 ok, 0 failed | site data: up (mojo): key store: up (mojo): | cavekit-site-data.md R2 |
| mojo | site-logins-offer-later | **pass** | 11 ok, 0 failed | site data: up (mojo):; frames: kept/mojo-site-logins-offer-later-sheet-again_.jpg | cavekit-login-autofill.md R1 |
| mojo | site-logins-offer-never | **pass** | 13 ok, 0 failed | site data: up (mojo): | cavekit-login-autofill.md R1 |
| mojo | site-logins-offer-nopage | **pass** | 4 ok, 0 failed | site data: up (mojo): | cavekit-login-autofill.md R1 |
| mojo | site-logins-offer-refused | **pass** | 9 ok, 0 failed | site data: up (mojo): | cavekit-login-autofill.md R1 |
| mojo | site-logins-offer-save | **pass** | 12 ok, 0 failed | site data: up (mojo):; frames: kept/mojo-site-logins-offer-save-sheet_.jpg | cavekit-login-autofill.md R1 |
| mojo | site-logins-page | **pass** | 44 ok, 0 failed | site data: up (mojo): | cavekit-site-data.md R2 |
| mojo | site-logins-persist | **pass** | 14 ok, 0 failed | site data: up (mojo): | cavekit-site-data.md R1 |
| mojo | site-logins-pwonly | **pass** | 15 ok, 0 failed | site data: up (mojo):; frames: kept/mojo-site-logins-pwonly-offered_.jpg | cavekit-login-autofill.md R2 |
| mojo | site-logins-refuse-update | **pass** | 27 ok, 0 failed | site data: up (mojo): | cavekit-site-data.md R1 |
| mojo | site-logins-sandbox | **pass** | 13 ok, 0 failed | site data: up (mojo): | cavekit-site-data.md R1 |
| mojo | site-logins-save | **pass** | 13 ok, 0 failed | site data: up (mojo): | cavekit-site-data.md R1 |
| mojo | site-logins-script-again | **pass** | 5 ok, 0 failed | site data: up (mojo): | cavekit-login-autofill.md R3 |
| mojo | site-logins-script-deleted | **pass** | 5 ok, 0 failed | site data: up (mojo): | cavekit-login-autofill.md R3 |
| mojo | site-logins-script-history | **pass** | 7 ok, 0 failed | site data: up (mojo): | cavekit-login-autofill.md R3 |
| mojo | site-logins-script-left | **pass** | 6 ok, 0 failed | site data: up (mojo): | cavekit-login-autofill.md R3 |
| mojo | site-logins-script-nav | **pass** | 11 ok, 0 failed | site data: up (mojo): | cavekit-login-autofill.md R3 |
| mojo | site-logins-script-refused | **pass** | 5 ok, 0 failed | site data: up (mojo): | cavekit-login-autofill.md R3 |
| mojo | site-logins-script-remove | **pass** | 5 ok, 0 failed | site data: up (mojo): | cavekit-login-autofill.md R3 |
| mojo | site-logins-several | **pass** | 23 ok, 0 failed | site data: up (mojo):; frames: kept/mojo-site-logins-several-offered_.jpg | cavekit-login-autofill.md R2 |
| mojo | site-logins-switches | **pass** | 23 ok, 0 failed | site data: up (mojo): | cavekit-site-data.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (33476/639896480) jihad (start) running, process 4141
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (33481/935958405) jihad-mochi (start) running, process 12390
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (33487/623178699) jihad-mojo (start) running, process 22664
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

### enyo / site-logins-change — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +2 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect user
    CHECK ok 15-dialog: no dialog within 4 s
    WAIT ok 16-text sent = [sent jihad-tester]
    WAIT ok 17-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 19-line: [jihad-bs] login offer: the card answered save
    WAIT ok 20-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 21-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 22-launch: load done
    WAIT ok 23-rect old
    CHECK ok 26-dialog: no dialog within 4 s
    WAIT ok 27-text sent = [sent change]
    WAIT ok 28-line: [jihad-bs] login offer: the card is told "update"
    WAIT ok 30-line: [jihad-bs] login offer: the card answered save
    WAIT ok 31-line: [jihad-bs] js-console (no source):0:0 logins: updated for http://192.168.1.245:8077
    WAIT ok 32-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 33-launch: load done
    WAIT ok 34-text state = [user=jihad-tester pass=new-pass-2 events=4]
    WAIT ok 35-launch: load done
    WAIT ok 36-text logins = [Logins192.168.1.245:8077jihad-tester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    CHECK ok 37-text-lacks: logins = [Logins192.168.1.245:8077jihad-tester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove] lacks [old-pass-1]
    WAIT ok 40-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### enyo / site-logins-frame — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +2 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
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

### enyo / site-logins-late — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +2 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 11-rect user
    WAIT ok 14-text sent = [sent lateuser]
    WAIT ok 15-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 17-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 19-launch: load done
    WAIT ok 20-text state = [ready late]
    WAIT ok 22-text state = [form added]
    WAIT ok 23-text fill = [user=lateuser pass=set]
    WAIT ok 24-launch: load done
    WAIT ok 25-text logins = [Logins192.168.1.245:8077lateuser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 28-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### enyo / site-logins-master — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +2 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 14-rect user
    CHECK ok 17-dialog: no dialog within 4 s
    WAIT ok 18-text sent = [sent jihad-lock]
    WAIT ok 19-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 22-line: [jihad-bs] login offer: the card answered save
    WAIT ok 23-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 24-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 26-line: [jihad-bs] js-console (no source):0:0 logins: test: master password set, the store locked: true
    WAIT ok 27-launch: load done
    WAIT ok 28-text page-sub = [Locked by the master password]
    CHECK ok 29-text-lacks: content = [Master passwordUnlockThe saved logins are encrypted with the master password set for this browser. Enter it to see them.] lacks [jihad-lock]
    WAIT ok 33-text status = [That is not the master password]
    CHECK ok 34-text-lacks: content = [Master passwordUnlockThe saved logins are encrypted with the master password set for this browser. Enter it to see them.] lacks [jihad-lock]
    WAIT ok 38-text logins = [Logins192.168.1.245:8077jihad-lock••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 40-text logins = [Logins192.168.1.245:8077jihad-locklock-pass-3Last used 2026-11-28HideCopy usernameCopy passwordEditRemove]
    WAIT ok 42-line: [jihad-bs] js-console (no source):0:0 logins: test: master password taken off: true
    WAIT ok 43-launch: load done
    WAIT ok 44-text logins = [Logins192.168.1.245:8077jihad-lock••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 47-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### enyo / site-logins-offer-later — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +2 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 12-rect user
    WAIT ok 15-text sent = [sent offer-tester]
    WAIT ok 16-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 18-line: [jihad-bs] login offer: the card answered later
    WAIT ok 20-text sent = [page 2]
    CHECK ok 21-quiet: no line login offer: the card is told 'none' for 4 s
    WAIT ok 23-settled: the card's scroll 0 0
    WAIT ok 26-line: [jihad-bs] login offer: the card answered later
    WAIT ok 27-launch: load done
    WAIT ok 28-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 29-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### enyo / site-logins-offer-never — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 12-rect user
    WAIT ok 15-text sent = [sent offer-tester]
    WAIT ok 16-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 18-line: [jihad-bs] js-console (no source):0:0 logins: never-save list: http://192.168.1.245:8077 added
    WAIT ok 19-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 20-launch: load done
    WAIT ok 21-rect user
    WAIT ok 24-text sent = [sent offer-tester]
    WAIT ok 25-line: [jihad-bs] js-console (no source):0:0 logins: never-save list: http://192.168.1.245:8077
    CHECK ok 26-quiet: no line login offer: the card is told for 5 s
    WAIT ok 27-launch: load done
    WAIT ok 28-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]
    WAIT ok 29-text never = [Never save logins for192.168.1.245:8077RemoveAdd]

### enyo / site-logins-offer-nopage — pass

    enyo card on http://192.168.1.245:8077/jihad-login-script.html?v=1&mode=nopage: connected at +2 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express la
    WAIT ok 11-text state = [ready nopage]
    CHECK ok 13-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 20-line: [jihad-bs] js-console (no source):0:0 logins: the card's offer: not now (it stands)

### enyo / site-logins-offer-refused — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html?v=2: connected at +2 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 12-rect user
    WAIT ok 15-text sent = [sent offer-tester]
    WAIT ok 16-line: [jihad-bs] js-console (no source):0:0 logins: the card's offer dropped (the same form again: a refused login)
    CHECK ok 17-quiet: no line login offer: the card is told for 6 s
    WAIT ok 18-launch: load done
    WAIT ok 19-rect user
    WAIT ok 21-text sent = [sent offer-tester]
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 logins: a form no person sent, its password typed by none: not offered for http://192.168.1.245:8077
    CHECK ok 23-quiet: no line login offer: the card is told for 6 s

### enyo / site-logins-offer-save — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +2 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 13-rect user
    CHECK ok 16-dialog: no dialog within 4 s
    WAIT ok 17-text sent = [sent offer-tester]
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 21-line: [jihad-bs] login offer: the card answered save
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 23-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 24-launch: load done
    WAIT ok 25-text state = [user=offer-tester pass=s3cret-77 events=4]
    WAIT ok 26-launch: load done
    WAIT ok 27-text logins = [Logins192.168.1.245:8077offer-tester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 30-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### enyo / site-logins-page — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +2 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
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

### enyo / site-logins-persist — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +2 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect user
    CHECK ok 15-dialog: no dialog within 4 s
    WAIT ok 16-text sent = [sent jihad-keep]
    WAIT ok 17-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 19-line: [jihad-bs] login offer: the card answered save
    WAIT ok 20-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 21-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 23-text state = [user=jihad-keep pass=keep-pass-9 events=4]
    CHECK ok 24-file: /media/cryptofs/apps/usr/palm/applications/net.riverstonerelay.jihad-browser/profile/logins.json (582 bytes) holds [encryptedPassword]
    CHECK ok 25-file-lacks: /media/cryptofs/apps/usr/palm/applications/net.riverstonerelay.jihad-browser/profile/logins.json (582 bytes) lacks [keep-pass-9]
    CHECK ok 26-file-lacks: /media/cryptofs/apps/usr/palm/applications/net.riverstonerelay.jihad-browser/profile/logins.json (582 bytes) lacks [jihad-keep]
    WAIT ok 27-launch: load done
    WAIT ok 28-text logins = [Logins192.168.1.245:8077jihad-keep••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 31-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### enyo / site-logins-pwonly — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +2 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 11-rect user
    WAIT ok 14-text sent = [sent pwuser]
    WAIT ok 15-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 17-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 19-launch: load done
    WAIT ok 20-text state = [ready pwonly]
    WAIT ok 22-text fill = [user=(none) pass=(empty)]
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 25-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 1 under a field, 1 of them saved logins
    WAIT ok 29-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: a saved login taken
    WAIT ok 30-text fill = [user=(none) pass=set]
    WAIT ok 31-launch: load done
    WAIT ok 32-text logins = [Logins192.168.1.245:8077pwuser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 35-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### enyo / site-logins-refuse-update — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +2 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect user
    CHECK ok 15-dialog: no dialog within 4 s
    WAIT ok 16-text sent = [sent jihad-refused]
    WAIT ok 17-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 19-line: [jihad-bs] login offer: the card answered later
    WAIT ok 20-launch: load done
    WAIT ok 21-text state = [user=(empty) pass=(empty) events=0]
    CHECK ok 24-dialog: no dialog within 4 s
    WAIT ok 25-text sent = [sent jihad-tester]
    WAIT ok 26-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 28-line: [jihad-bs] login offer: the card answered save
    WAIT ok 29-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 30-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 31-launch: load done
    WAIT ok 32-text state = [user=jihad-tester pass=old-pass-1 events=4]
    CHECK ok 35-dialog: no dialog within 4 s
    WAIT ok 36-text sent = [sent jihad-tester]
    WAIT ok 37-line: [jihad-bs] login offer: the card is told "update"
    WAIT ok 39-line: [jihad-bs] login offer: the card answered save
    WAIT ok 40-line: [jihad-bs] js-console (no source):0:0 logins: updated for http://192.168.1.245:8077
    WAIT ok 41-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 42-launch: load done
    WAIT ok 43-text state = [user=jihad-tester pass=new-pass-2 events=4]
    WAIT ok 44-launch: load done
    WAIT ok 45-text logins = [Logins192.168.1.245:8077jihad-tester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    CHECK ok 46-text-lacks: logins = [Logins192.168.1.245:8077jihad-tester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove] lacks [jihad-refused]
    WAIT ok 49-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### enyo / site-logins-sandbox — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +2 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect user
    CHECK ok 15-dialog: no dialog within 4 s
    WAIT ok 16-text sent = [sent jihad-tester]
    WAIT ok 17-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 19-line: [jihad-bs] login offer: the card answered save
    WAIT ok 20-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 21-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 24-launch: load done
    WAIT ok 25-text framestate = [192.168.1.245:8077 user=(empty) pass=(empty) events=0]
    CHECK ok 26-quiet: no line logins: filled for for 3 s
    WAIT ok 27-launch: load done
    WAIT ok 28-text logins = [Logins192.168.1.245:8077jihad-tester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 31-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### enyo / site-logins-save — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +2 s, load done at +7 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 13-rect user
    CHECK ok 16-dialog: no dialog within 4 s
    WAIT ok 17-text sent = [sent jihad-tester]
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 20-line: [jihad-bs] login offer: the card answered save
    WAIT ok 21-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 22-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 23-launch: load done
    WAIT ok 24-text state = [user=jihad-tester pass=s3cret-41 events=4]
    CHECK ok 25-text-lacks: state = [user=jihad-tester pass=s3cret-41 events=4] lacks [events=0]
    WAIT ok 26-launch: load done
    WAIT ok 27-text logins = [Logins192.168.1.245:8077jihad-tester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 30-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### enyo / site-logins-script-again — pass

    enyo card on http://192.168.1.245:8077/jihad-login-script.html?v=1&mode=again: connected at +3 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lan
    WAIT ok 10-text state = [ready again]
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 17-text state = [Wrong password]
    WAIT ok 18-line: [jihad-bs] js-console (no source):0:0 logins: a password field there again: a refused login, nothing offered
    CHECK ok 19-quiet: no line login offer: the card is told 'save' for 4 s

### enyo / site-logins-script-deleted — pass

    enyo card on http://192.168.1.245:8077/jihad-login-script.html?v=1&mode=nav: connected at +2 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane)
    WAIT ok 10-text state = [ready nav]
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 17-text fill = [user=deletetester pass=(empty)]
    WAIT ok 19-text sent = [sent deletetester]
    CHECK ok 20-quiet: no line login offer: the card is told 'save' for 8 s

### enyo / site-logins-script-history — pass

    enyo card on http://192.168.1.245:8077/jihad-login-script.html?v=1&mode=history: connected at +2 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express l
    WAIT ok 11-text state = [ready history]
    CHECK ok 13-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 18-text state = [signed in historytester]
    WAIT ok 19-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 21-line: [jihad-bs] js-console (no source):0:0 logins: the card's offer: not now (it stands)
    WAIT ok 22-launch: load done
    WAIT ok 23-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### enyo / site-logins-script-left — pass

    enyo card on http://192.168.1.245:8077/jihad-login-script.html?v=1&mode=nav: connected at +2 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane)
    WAIT ok 10-text state = [ready nav]
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 16-text fill = [user=lefttester pass=set]
    WAIT ok 17-launch: load done
    WAIT ok 18-text sent = [page 2]
    CHECK ok 19-quiet: no line login offer: the card is told 'save' for 8 s

### enyo / site-logins-script-nav — pass

    enyo card on http://192.168.1.245:8077/jihad-login-script.html?v=1&mode=nav: connected at +3 s, load done at +7 s, 9 content frames at +8 s; the GPU path, frames off the main thread (the express lane)
    WAIT ok 12-text state = [ready nav]
    CHECK ok 14-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 19-text sent = [sent scripttester]
    WAIT ok 20-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 23-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 24-launch: load done
    WAIT ok 25-text state = [user=scripttester pass=s3cret88 events=4]
    WAIT ok 26-launch: load done
    WAIT ok 27-text logins = [Logins192.168.1.245:8077scripttester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 30-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### enyo / site-logins-script-refused — pass

    enyo card on http://192.168.1.245:8077/jihad-login-script.html?v=1&mode=refuse: connected at +2 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express la
    WAIT ok 11-text state = [ready refuse]
    CHECK ok 13-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 18-text state = [Wrong password]
    WAIT ok 19-line: [jihad-bs] js-console (no source):0:0 logins: a password still in its field 5 s after the press: nothing offered
    CHECK ok 20-quiet: no line login offer: the card is told 'save' for 4 s

### enyo / site-logins-script-remove — pass

    enyo card on http://192.168.1.245:8077/jihad-login-script.html?v=1&mode=remove: connected at +2 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express la
    WAIT ok 10-text state = [ready remove]
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 17-text state = [removed]
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 20-line: [jihad-bs] js-console (no source):0:0 logins: the card's offer: not now (it stands)

### enyo / site-logins-several — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +2 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 14-rect user
    WAIT ok 17-text sent = [sent alphauser]
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 20-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 21-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 22-launch: load done
    WAIT ok 23-rect user
    WAIT ok 26-text sent = [sent betauser]
    WAIT ok 27-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 29-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 30-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 31-launch: load done
    WAIT ok 32-text state = [user=betauser pass=beta2pass events=4]
    CHECK ok 34-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 35-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field, 2 of them saved logins
    WAIT ok 40-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: a saved login taken
    WAIT ok 41-text state = [user=alphauser pass=alpha1pass events=8]
    WAIT ok 42-launch: load done
    WAIT ok 43-text state = [user=alphauser pass=alpha1pass events=4]
    WAIT ok 44-launch: load done
    WAIT ok 45-text logins = [Logins192.168.1.245:8077alphauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove192.168.1.245:8077betauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 48-text logins = [Logins192.168.1.245:8077betauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 51-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### enyo / site-logins-switches — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +2 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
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

### mochi / site-logins-change — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +3 s, load done at +9 s, 5 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect user
    CHECK ok 15-dialog: no dialog within 4 s
    WAIT ok 16-text sent = [sent jihad-tester]
    WAIT ok 17-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 19-line: [jihad-bs] login offer: the card answered save
    WAIT ok 20-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 21-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 22-launch: load done
    WAIT ok 23-rect old
    CHECK ok 26-dialog: no dialog within 4 s
    WAIT ok 27-text sent = [sent change]
    WAIT ok 28-line: [jihad-bs] login offer: the card is told "update"
    WAIT ok 30-line: [jihad-bs] login offer: the card answered save
    WAIT ok 31-line:  logins: updated for http://192.168.1.245:8077
    WAIT ok 32-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 33-launch: load done
    WAIT ok 34-text state = [user=jihad-tester pass=new-pass-2 events=4]
    WAIT ok 35-launch: load done
    WAIT ok 36-text logins = [Logins192.168.1.245:8077jihad-tester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    CHECK ok 37-text-lacks: logins = [Logins192.168.1.245:8077jihad-tester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove] lacks [old-pass-1]
    WAIT ok 40-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mochi / site-logins-frame — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +2 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's J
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

### mochi / site-logins-late — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +6 s, 6 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job
    WAIT ok 11-rect user
    WAIT ok 14-text sent = [sent lateuser]
    WAIT ok 15-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 17-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 19-launch: load done
    WAIT ok 20-text state = [ready late]
    WAIT ok 22-text state = [form added]
    WAIT ok 23-text fill = [user=lateuser pass=set]
    WAIT ok 24-launch: load done
    WAIT ok 25-text logins = [Logins192.168.1.245:8077lateuser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 28-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mochi / site-logins-master — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +2 s, load done at +7 s, 9 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 14-rect user
    CHECK ok 17-dialog: no dialog within 4 s
    WAIT ok 18-text sent = [sent jihad-lock]
    WAIT ok 19-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 22-line: [jihad-bs] login offer: the card answered save
    WAIT ok 23-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 24-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 26-line: [jihad-bs] js-console (no source):0:0 logins: test: master password set, the store locked: true
    WAIT ok 27-launch: load done
    WAIT ok 28-text page-sub = [Locked by the master password]
    CHECK ok 29-text-lacks: content = [Master passwordUnlockThe saved logins are encrypted with the master password set for this browser. Enter it to see them.] lacks [jihad-lock]
    WAIT ok 33-text status = [That is not the master password]
    CHECK ok 34-text-lacks: content = [Master passwordUnlockThe saved logins are encrypted with the master password set for this browser. Enter it to see them.] lacks [jihad-lock]
    WAIT ok 38-text logins = [Logins192.168.1.245:8077jihad-lock••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 40-text logins = [Logins192.168.1.245:8077jihad-locklock-pass-3Last used 2026-11-28HideCopy usernameCopy passwordEditRemove]
    WAIT ok 42-line: [jihad-bs] js-console (no source):0:0 logins: test: master password taken off: true
    WAIT ok 43-launch: load done
    WAIT ok 44-text logins = [Logins192.168.1.245:8077jihad-lock••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 47-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mochi / site-logins-offer-later — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +6 s, 7 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job
    WAIT ok 12-rect user
    WAIT ok 15-text sent = [sent offer-tester]
    WAIT ok 16-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 18-line: [jihad-bs] login offer: the card answered later
    WAIT ok 20-text sent = [page 2]
    CHECK ok 21-quiet: no line login offer: the card is told 'none' for 4 s
    WAIT ok 23-settled: the card's scroll 0 0
    WAIT ok 26-line: [jihad-bs] login offer: the card answered later
    WAIT ok 27-launch: load done
    WAIT ok 28-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 29-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mochi / site-logins-offer-never — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +2 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job
    WAIT ok 12-rect user
    WAIT ok 15-text sent = [sent offer-tester]
    WAIT ok 16-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 18-line: [jihad-bs] js-console (no source):0:0 logins: never-save list: http://192.168.1.245:8077 added
    WAIT ok 19-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 20-launch: load done
    WAIT ok 21-rect user
    WAIT ok 24-text sent = [sent offer-tester]
    WAIT ok 25-line: [jihad-bs] js-console (no source):0:0 logins: never-save list: http://192.168.1.245:8077
    CHECK ok 26-quiet: no line login offer: the card is told for 5 s
    WAIT ok 27-launch: load done
    WAIT ok 28-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]
    WAIT ok 29-text never = [Never save logins for192.168.1.245:8077RemoveAdd]

### mochi / site-logins-offer-nopage — pass

    mochi card on http://192.168.1.245:8077/jihad-login-script.html?v=1&mode=nopage: connected at +1 s, load done at +6 s, 7 content frames at +6 s; the GPU path, frames off the main thread (the express l
    WAIT ok 11-text state = [ready nopage]
    CHECK ok 13-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 20-line: [jihad-bs] js-console (no source):0:0 logins: the card's offer: not now (it stands)

### mochi / site-logins-offer-refused — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?v=2: connected at +1 s, load done at +6 s, 7 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 12-rect user
    WAIT ok 15-text sent = [sent offer-tester]
    WAIT ok 16-line: [jihad-bs] js-console (no source):0:0 logins: the card's offer dropped (the same form again: a refused login)
    CHECK ok 17-quiet: no line login offer: the card is told for 6 s
    WAIT ok 18-launch: load done
    WAIT ok 19-rect user
    WAIT ok 21-text sent = [sent offer-tester]
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 logins: a form no person sent, its password typed by none: not offered for http://192.168.1.245:8077
    CHECK ok 23-quiet: no line login offer: the card is told for 6 s

### mochi / site-logins-offer-save — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +6 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job
    WAIT ok 13-rect user
    CHECK ok 16-dialog: no dialog within 4 s
    WAIT ok 17-text sent = [sent offer-tester]
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 21-line: [jihad-bs] login offer: the card answered save
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 23-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 24-launch: load done
    WAIT ok 25-text state = [user=offer-tester pass=s3cret-77 events=4]
    WAIT ok 26-launch: load done
    WAIT ok 27-text logins = [Logins192.168.1.245:8077offer-tester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 30-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mochi / site-logins-page — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +1 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's J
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

### mochi / site-logins-persist — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +2 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect user
    CHECK ok 15-dialog: no dialog within 4 s
    WAIT ok 16-text sent = [sent jihad-keep]
    WAIT ok 17-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 19-line: [jihad-bs] login offer: the card answered save
    WAIT ok 20-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 21-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 23-text state = [user=jihad-keep pass=keep-pass-9 events=4]
    CHECK ok 24-file: /media/cryptofs/apps/usr/palm/applications/net.riverstonerelay.jihad-browser-mochi/profile/logins.json (582 bytes) holds [encryptedPassword]
    CHECK ok 25-file-lacks: /media/cryptofs/apps/usr/palm/applications/net.riverstonerelay.jihad-browser-mochi/profile/logins.json (582 bytes) lacks [keep-pass-9]
    CHECK ok 26-file-lacks: /media/cryptofs/apps/usr/palm/applications/net.riverstonerelay.jihad-browser-mochi/profile/logins.json (582 bytes) lacks [jihad-keep]
    WAIT ok 27-launch: load done
    WAIT ok 28-text logins = [Logins192.168.1.245:8077jihad-keep••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 31-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mochi / site-logins-pwonly — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job
    WAIT ok 11-rect user
    WAIT ok 14-text sent = [sent pwuser]
    WAIT ok 15-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 17-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 19-launch: load done
    WAIT ok 20-text state = [ready pwonly]
    WAIT ok 22-text fill = [user=(none) pass=(empty)]
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 25-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 1 under a field, 1 of them saved logins
    WAIT ok 29-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: a saved login taken
    WAIT ok 30-text fill = [user=(none) pass=set]
    WAIT ok 31-launch: load done
    WAIT ok 32-text logins = [Logins192.168.1.245:8077pwuser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 35-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mochi / site-logins-refuse-update — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +2 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect user
    CHECK ok 15-dialog: no dialog within 4 s
    WAIT ok 16-text sent = [sent jihad-refused]
    WAIT ok 17-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 19-line: [jihad-bs] login offer: the card answered later
    WAIT ok 20-launch: load done
    WAIT ok 21-text state = [user=(empty) pass=(empty) events=0]
    CHECK ok 24-dialog: no dialog within 4 s
    WAIT ok 25-text sent = [sent jihad-tester]
    WAIT ok 26-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 28-line: [jihad-bs] login offer: the card answered save
    WAIT ok 29-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 30-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 31-launch: load done
    WAIT ok 32-text state = [user=jihad-tester pass=old-pass-1 events=4]
    CHECK ok 35-dialog: no dialog within 4 s
    WAIT ok 36-text sent = [sent jihad-tester]
    WAIT ok 37-line: [jihad-bs] login offer: the card is told "update"
    WAIT ok 39-line: [jihad-bs] login offer: the card answered save
    WAIT ok 40-line: [jihad-bs] js-console (no source):0:0 logins: updated for http://192.168.1.245:8077
    WAIT ok 41-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 42-launch: load done
    WAIT ok 43-text state = [user=jihad-tester pass=new-pass-2 events=4]
    WAIT ok 44-launch: load done
    WAIT ok 45-text logins = [Logins192.168.1.245:8077jihad-tester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    CHECK ok 46-text-lacks: logins = [Logins192.168.1.245:8077jihad-tester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove] lacks [jihad-refused]
    WAIT ok 49-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mochi / site-logins-sandbox — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +1 s, load done at +6 s, 8 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 12-rect user
    CHECK ok 15-dialog: no dialog within 4 s
    WAIT ok 16-text sent = [sent jihad-tester]
    WAIT ok 17-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 19-line: [jihad-bs] login offer: the card answered save
    WAIT ok 20-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 21-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 24-launch: load done
    WAIT ok 25-text framestate = [192.168.1.245:8077 user=(empty) pass=(empty) events=0]
    CHECK ok 26-quiet: no line logins: filled for for 3 s
    WAIT ok 27-launch: load done
    WAIT ok 28-text logins = [Logins192.168.1.245:8077jihad-tester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 31-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mochi / site-logins-save — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +1 s, load done at +6 s, 8 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 13-rect user
    CHECK ok 16-dialog: no dialog within 4 s
    WAIT ok 17-text sent = [sent jihad-tester]
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 20-line: [jihad-bs] login offer: the card answered save
    WAIT ok 21-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 22-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 23-launch: load done
    WAIT ok 24-text state = [user=jihad-tester pass=s3cret-41 events=4]
    CHECK ok 25-text-lacks: state = [user=jihad-tester pass=s3cret-41 events=4] lacks [events=0]
    WAIT ok 26-launch: load done
    WAIT ok 27-text logins = [Logins192.168.1.245:8077jihad-tester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 30-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mochi / site-logins-script-again — pass

    mochi card on http://192.168.1.245:8077/jihad-login-script.html?v=1&mode=again: connected at +2 s, load done at +7 s, 10 content frames at +7 s; the GPU path, frames off the main thread (the express l
    WAIT ok 10-text state = [ready again]
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 17-text state = [Wrong password]
    WAIT ok 18-line: [jihad-bs] js-console (no source):0:0 logins: a password field there again: a refused login, nothing offered
    CHECK ok 19-quiet: no line login offer: the card is told 'save' for 4 s

### mochi / site-logins-script-deleted — pass

    mochi card on http://192.168.1.245:8077/jihad-login-script.html?v=1&mode=nav: connected at +2 s, load done at +7 s, 10 content frames at +7 s; the GPU path, frames off the main thread (the express lan
    WAIT ok 10-text state = [ready nav]
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 17-text fill = [user=deletetester pass=(empty)]
    WAIT ok 19-text sent = [sent deletetester]
    CHECK ok 20-quiet: no line login offer: the card is told 'save' for 8 s

### mochi / site-logins-script-history — pass

    mochi card on http://192.168.1.245:8077/jihad-login-script.html?v=1&mode=history: connected at +1 s, load done at +6 s, 10 content frames at +6 s; the GPU path, frames off the main thread (the express
    WAIT ok 11-text state = [ready history]
    CHECK ok 13-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 18-text state = [signed in historytester]
    WAIT ok 19-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 21-line: [jihad-bs] js-console (no source):0:0 logins: the card's offer: not now (it stands)
    WAIT ok 22-launch: load done
    WAIT ok 23-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mochi / site-logins-script-left — pass

    mochi card on http://192.168.1.245:8077/jihad-login-script.html?v=1&mode=nav: connected at +2 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane
    WAIT ok 10-text state = [ready nav]
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 16-text fill = [user=lefttester pass=set]
    WAIT ok 17-launch: load done
    WAIT ok 18-text sent = [page 2]
    CHECK ok 19-quiet: no line login offer: the card is told 'save' for 8 s

### mochi / site-logins-script-nav — pass

    mochi card on http://192.168.1.245:8077/jihad-login-script.html?v=1&mode=nav: connected at +1 s, load done at +6 s, 10 content frames at +6 s; the GPU path, frames off the main thread (the express lan
    WAIT ok 12-text state = [ready nav]
    CHECK ok 14-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 19-text sent = [sent scripttester]
    WAIT ok 20-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 23-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 24-launch: load done
    WAIT ok 25-text state = [user=scripttester pass=s3cret88 events=4]
    WAIT ok 26-launch: load done
    WAIT ok 27-text logins = [Logins192.168.1.245:8077scripttester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 30-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mochi / site-logins-script-refused — pass

    mochi card on http://192.168.1.245:8077/jihad-login-script.html?v=1&mode=refuse: connected at +2 s, load done at +6 s, 9 content frames at +6 s; the GPU path, frames off the main thread (the express l
    WAIT ok 11-text state = [ready refuse]
    CHECK ok 13-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 18-text state = [Wrong password]
    WAIT ok 19-line: [jihad-bs] js-console (no source):0:0 logins: a password still in its field 5 s after the press: nothing offered
    CHECK ok 20-quiet: no line login offer: the card is told 'save' for 4 s

### mochi / site-logins-script-remove — pass

    mochi card on http://192.168.1.245:8077/jihad-login-script.html?v=1&mode=remove: connected at +2 s, load done at +7 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express l
    WAIT ok 10-text state = [ready remove]
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 17-text state = [removed]
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 20-line: [jihad-bs] js-console (no source):0:0 logins: the card's offer: not now (it stands)

### mochi / site-logins-several — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job
    WAIT ok 14-rect user
    WAIT ok 17-text sent = [sent alphauser]
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 20-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 21-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 22-launch: load done
    WAIT ok 23-rect user
    WAIT ok 26-text sent = [sent betauser]
    WAIT ok 27-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 29-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 30-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 31-launch: load done
    WAIT ok 32-text state = [user=betauser pass=beta2pass events=4]
    CHECK ok 34-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 35-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field, 2 of them saved logins
    WAIT ok 40-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: a saved login taken
    WAIT ok 41-text state = [user=alphauser pass=alpha1pass events=8]
    WAIT ok 42-launch: load done
    WAIT ok 43-text state = [user=alphauser pass=alpha1pass events=4]
    WAIT ok 44-launch: load done
    WAIT ok 45-text logins = [Logins192.168.1.245:8077alphauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove192.168.1.245:8077betauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 48-text logins = [Logins192.168.1.245:8077betauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 51-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mochi / site-logins-switches — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +1 s, load done at +6 s, 7 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's J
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

### mojo / site-logins-change — pass

    mojo card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +1 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect user
    CHECK ok 15-dialog: no dialog within 4 s
    WAIT ok 16-text sent = [sent jihad-tester]
    WAIT ok 17-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 19-line: [jihad-bs] login offer: the card answered save
    WAIT ok 20-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 21-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 22-launch: load done
    WAIT ok 23-rect old
    CHECK ok 26-dialog: no dialog within 4 s
    WAIT ok 27-text sent = [sent change]
    WAIT ok 28-line: [jihad-bs] login offer: the card is told "update"
    WAIT ok 30-line: [jihad-bs] login offer: the card answered save
    WAIT ok 31-line: [jihad-bs] js-console (no source):0:0 logins: updated for http://192.168.1.245:8077
    WAIT ok 32-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 33-launch: load done
    WAIT ok 34-text state = [user=jihad-tester pass=new-pass-2 events=4]
    WAIT ok 35-launch: load done
    WAIT ok 36-text logins = [Logins192.168.1.245:8077jihad-tester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    CHECK ok 37-text-lacks: logins = [Logins192.168.1.245:8077jihad-tester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove] lacks [old-pass-1]
    WAIT ok 40-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mojo / site-logins-frame — pass

    mojo card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +1 s, load done at +6 s, 3 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JI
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

### mojo / site-logins-late — pass

    mojo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 11-rect user
    WAIT ok 14-text sent = [sent lateuser]
    WAIT ok 15-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 17-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 19-launch: load done
    WAIT ok 20-text state = [ready late]
    WAIT ok 22-text state = [form added]
    WAIT ok 23-text fill = [user=lateuser pass=set]
    WAIT ok 24-launch: load done
    WAIT ok 25-text logins = [Logins192.168.1.245:8077lateuser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 28-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mojo / site-logins-master — pass

    mojo card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +1 s, load done at +6 s, 3 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 14-rect user
    CHECK ok 17-dialog: no dialog within 4 s
    WAIT ok 18-text sent = [sent jihad-lock]
    WAIT ok 19-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 22-line: [jihad-bs] login offer: the card answered save
    WAIT ok 23-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 24-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 26-line: [jihad-bs] js-console (no source):0:0 logins: test: master password set, the store locked: true
    WAIT ok 27-launch: load done
    WAIT ok 28-text page-sub = [Locked by the master password]
    CHECK ok 29-text-lacks: content = [Master passwordUnlockThe saved logins are encrypted with the master password set for this browser. Enter it to see them.] lacks [jihad-lock]
    WAIT ok 33-text status = [That is not the master password]
    CHECK ok 34-text-lacks: content = [Master passwordUnlockThe saved logins are encrypted with the master password set for this browser. Enter it to see them.] lacks [jihad-lock]
    WAIT ok 38-text logins = [Logins192.168.1.245:8077jihad-lock••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 40-text logins = [Logins192.168.1.245:8077jihad-locklock-pass-3Last used 2026-11-28HideCopy usernameCopy passwordEditRemove]
    WAIT ok 42-line: [jihad-bs] js-console (no source):0:0 logins: test: master password taken off: true
    WAIT ok 43-launch: load done
    WAIT ok 44-text logins = [Logins192.168.1.245:8077jihad-lock••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 47-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mojo / site-logins-offer-later — pass

    mojo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +6 s, 3 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 12-rect user
    WAIT ok 15-text sent = [sent offer-tester]
    WAIT ok 16-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 18-line: [jihad-bs] login offer: the card answered later
    WAIT ok 20-text sent = [page 2]
    CHECK ok 21-quiet: no line login offer: the card is told 'none' for 4 s
    WAIT ok 23-settled: the card's scroll 0 0
    WAIT ok 26-line: [jihad-bs] login offer: the card answered later
    WAIT ok 27-launch: load done
    WAIT ok 28-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 29-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mojo / site-logins-offer-never — pass

    mojo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 12-rect user
    WAIT ok 15-text sent = [sent offer-tester]
    WAIT ok 16-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 18-line: [jihad-bs] js-console (no source):0:0 logins: never-save list: http://192.168.1.245:8077 added
    WAIT ok 19-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 20-launch: load done
    WAIT ok 21-rect user
    WAIT ok 24-text sent = [sent offer-tester]
    WAIT ok 25-line: [jihad-bs] js-console (no source):0:0 logins: never-save list: http://192.168.1.245:8077
    CHECK ok 26-quiet: no line login offer: the card is told for 5 s
    WAIT ok 27-launch: load done
    WAIT ok 28-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]
    WAIT ok 29-text never = [Never save logins for192.168.1.245:8077RemoveAdd]

### mojo / site-logins-offer-nopage — pass

    mojo card on http://192.168.1.245:8077/jihad-login-script.html?v=1&mode=nopage: connected at +2 s, load done at +6 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express la
    WAIT ok 11-text state = [ready nopage]
    CHECK ok 13-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 20-line: [jihad-bs] js-console (no source):0:0 logins: the card's offer: not now (it stands)

### mojo / site-logins-offer-refused — pass

    mojo card on http://192.168.1.245:8077/jihad-login.html?v=2: connected at +1 s, load done at +6 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
    WAIT ok 12-rect user
    WAIT ok 15-text sent = [sent offer-tester]
    WAIT ok 16-line: [jihad-bs] js-console (no source):0:0 logins: the card's offer dropped (the same form again: a refused login)
    CHECK ok 17-quiet: no line login offer: the card is told for 6 s
    WAIT ok 18-launch: load done
    WAIT ok 19-rect user
    WAIT ok 21-text sent = [sent offer-tester]
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 logins: a form no person sent, its password typed by none: not offered for http://192.168.1.245:8077
    CHECK ok 23-quiet: no line login offer: the card is told for 6 s

### mojo / site-logins-offer-save — pass

    mojo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +6 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 13-rect user
    CHECK ok 16-dialog: no dialog within 4 s
    WAIT ok 17-text sent = [sent offer-tester]
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 21-line: [jihad-bs] login offer: the card answered save
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 23-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 24-launch: load done
    WAIT ok 25-text state = [user=offer-tester pass=s3cret-77 events=4]
    WAIT ok 26-launch: load done
    WAIT ok 27-text logins = [Logins192.168.1.245:8077offer-tester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 30-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mojo / site-logins-page — pass

    mojo card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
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

### mojo / site-logins-persist — pass

    mojo card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect user
    CHECK ok 15-dialog: no dialog within 4 s
    WAIT ok 16-text sent = [sent jihad-keep]
    WAIT ok 17-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 19-line: [jihad-bs] login offer: the card answered save
    WAIT ok 20-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 21-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 23-text state = [user=jihad-keep pass=keep-pass-9 events=4]
    CHECK ok 24-file: /media/cryptofs/apps/usr/palm/applications/net.riverstonerelay.jihad-browser-mojo/profile/logins.json (582 bytes) holds [encryptedPassword]
    CHECK ok 25-file-lacks: /media/cryptofs/apps/usr/palm/applications/net.riverstonerelay.jihad-browser-mojo/profile/logins.json (582 bytes) lacks [keep-pass-9]
    CHECK ok 26-file-lacks: /media/cryptofs/apps/usr/palm/applications/net.riverstonerelay.jihad-browser-mojo/profile/logins.json (582 bytes) lacks [jihad-keep]
    WAIT ok 27-launch: load done
    WAIT ok 28-text logins = [Logins192.168.1.245:8077jihad-keep••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 31-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mojo / site-logins-pwonly — pass

    mojo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +6 s, 3 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 11-rect user
    WAIT ok 14-text sent = [sent pwuser]
    WAIT ok 15-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 17-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 19-launch: load done
    WAIT ok 20-text state = [ready pwonly]
    WAIT ok 22-text fill = [user=(none) pass=(empty)]
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 25-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 1 under a field, 1 of them saved logins
    WAIT ok 29-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: a saved login taken
    WAIT ok 30-text fill = [user=(none) pass=set]
    WAIT ok 31-launch: load done
    WAIT ok 32-text logins = [Logins192.168.1.245:8077pwuser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 35-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mojo / site-logins-refuse-update — pass

    mojo card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +1 s, load done at +6 s, 3 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect user
    CHECK ok 15-dialog: no dialog within 4 s
    WAIT ok 16-text sent = [sent jihad-refused]
    WAIT ok 17-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 19-line: [jihad-bs] login offer: the card answered later
    WAIT ok 20-launch: load done
    WAIT ok 21-text state = [user=(empty) pass=(empty) events=0]
    CHECK ok 24-dialog: no dialog within 4 s
    WAIT ok 25-text sent = [sent jihad-tester]
    WAIT ok 26-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 28-line: [jihad-bs] login offer: the card answered save
    WAIT ok 29-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 30-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 31-launch: load done
    WAIT ok 32-text state = [user=jihad-tester pass=old-pass-1 events=4]
    CHECK ok 35-dialog: no dialog within 4 s
    WAIT ok 36-text sent = [sent jihad-tester]
    WAIT ok 37-line: [jihad-bs] login offer: the card is told "update"
    WAIT ok 39-line: [jihad-bs] login offer: the card answered save
    WAIT ok 40-line: [jihad-bs] js-console (no source):0:0 logins: updated for http://192.168.1.245:8077
    WAIT ok 41-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 42-launch: load done
    WAIT ok 43-text state = [user=jihad-tester pass=new-pass-2 events=4]
    WAIT ok 44-launch: load done
    WAIT ok 45-text logins = [Logins192.168.1.245:8077jihad-tester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    CHECK ok 46-text-lacks: logins = [Logins192.168.1.245:8077jihad-tester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove] lacks [jihad-refused]
    WAIT ok 49-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mojo / site-logins-sandbox — pass

    mojo card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +1 s, load done at +6 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 12-rect user
    CHECK ok 15-dialog: no dialog within 4 s
    WAIT ok 16-text sent = [sent jihad-tester]
    WAIT ok 17-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 19-line: [jihad-bs] login offer: the card answered save
    WAIT ok 20-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 21-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 24-launch: load done
    WAIT ok 25-text framestate = [192.168.1.245:8077 user=(empty) pass=(empty) events=0]
    CHECK ok 26-quiet: no line logins: filled for for 3 s
    WAIT ok 27-launch: load done
    WAIT ok 28-text logins = [Logins192.168.1.245:8077jihad-tester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 31-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mojo / site-logins-save — pass

    mojo card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +1 s, load done at +6 s, 3 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 13-rect user
    CHECK ok 16-dialog: no dialog within 4 s
    WAIT ok 17-text sent = [sent jihad-tester]
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 20-line: [jihad-bs] login offer: the card answered save
    WAIT ok 21-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 22-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 23-launch: load done
    WAIT ok 24-text state = [user=jihad-tester pass=s3cret-41 events=4]
    CHECK ok 25-text-lacks: state = [user=jihad-tester pass=s3cret-41 events=4] lacks [events=0]
    WAIT ok 26-launch: load done
    WAIT ok 27-text logins = [Logins192.168.1.245:8077jihad-tester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 30-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mojo / site-logins-script-again — pass

    mojo card on http://192.168.1.245:8077/jihad-login-script.html?v=1&mode=again: connected at +1 s, load done at +6 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lan
    WAIT ok 10-text state = [ready again]
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 17-text state = [Wrong password]
    WAIT ok 18-line: [jihad-bs] js-console (no source):0:0 logins: a password field there again: a refused login, nothing offered
    CHECK ok 19-quiet: no line login offer: the card is told 'save' for 4 s

### mojo / site-logins-script-deleted — pass

    mojo card on http://192.168.1.245:8077/jihad-login-script.html?v=1&mode=nav: connected at +2 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane)
    WAIT ok 10-text state = [ready nav]
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 17-text fill = [user=deletetester pass=(empty)]
    WAIT ok 19-text sent = [sent deletetester]
    CHECK ok 20-quiet: no line login offer: the card is told 'save' for 8 s

### mojo / site-logins-script-history — pass

    mojo card on http://192.168.1.245:8077/jihad-login-script.html?v=1&mode=history: connected at +1 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express l
    WAIT ok 11-text state = [ready history]
    CHECK ok 13-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 18-text state = [signed in historytester]
    WAIT ok 19-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 21-line: [jihad-bs] js-console (no source):0:0 logins: the card's offer: not now (it stands)
    WAIT ok 22-launch: load done
    WAIT ok 23-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mojo / site-logins-script-left — pass

    mojo card on http://192.168.1.245:8077/jihad-login-script.html?v=1&mode=nav: connected at +1 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane)
    WAIT ok 10-text state = [ready nav]
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 16-text fill = [user=lefttester pass=set]
    WAIT ok 17-launch: load done
    WAIT ok 18-text sent = [page 2]
    CHECK ok 19-quiet: no line login offer: the card is told 'save' for 8 s

### mojo / site-logins-script-nav — pass

    mojo card on http://192.168.1.245:8077/jihad-login-script.html?v=1&mode=nav: connected at +1 s, load done at +6 s, 7 content frames at +6 s; the GPU path, frames off the main thread (the express lane)
    WAIT ok 12-text state = [ready nav]
    CHECK ok 14-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 19-text sent = [sent scripttester]
    WAIT ok 20-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 23-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 24-launch: load done
    WAIT ok 25-text state = [user=scripttester pass=s3cret88 events=4]
    WAIT ok 26-launch: load done
    WAIT ok 27-text logins = [Logins192.168.1.245:8077scripttester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 30-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mojo / site-logins-script-refused — pass

    mojo card on http://192.168.1.245:8077/jihad-login-script.html?v=1&mode=refuse: connected at +1 s, load done at +6 s, 3 content frames at +6 s; the GPU path, frames off the main thread (the express la
    WAIT ok 11-text state = [ready refuse]
    CHECK ok 13-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 18-text state = [Wrong password]
    WAIT ok 19-line: [jihad-bs] js-console (no source):0:0 logins: a password still in its field 5 s after the press: nothing offered
    CHECK ok 20-quiet: no line login offer: the card is told 'save' for 4 s

### mojo / site-logins-script-remove — pass

    mojo card on http://192.168.1.245:8077/jihad-login-script.html?v=1&mode=remove: connected at +2 s, load done at +6 s, 8 content frames at +7 s; the GPU path, frames off the main thread (the express la
    WAIT ok 10-text state = [ready remove]
    CHECK ok 12-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 17-text state = [removed]
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 20-line: [jihad-bs] js-console (no source):0:0 logins: the card's offer: not now (it stands)

### mojo / site-logins-several — pass

    mojo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job'
    WAIT ok 14-rect user
    WAIT ok 17-text sent = [sent alphauser]
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 20-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 21-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 22-launch: load done
    WAIT ok 23-rect user
    WAIT ok 26-text sent = [sent betauser]
    WAIT ok 27-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 29-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 30-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 31-launch: load done
    WAIT ok 32-text state = [user=betauser pass=beta2pass events=4]
    CHECK ok 34-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 35-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field, 2 of them saved logins
    WAIT ok 40-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: a saved login taken
    WAIT ok 41-text state = [user=alphauser pass=alpha1pass events=8]
    WAIT ok 42-launch: load done
    WAIT ok 43-text state = [user=alphauser pass=alpha1pass events=4]
    WAIT ok 44-launch: load done
    WAIT ok 45-text logins = [Logins192.168.1.245:8077alphauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove192.168.1.245:8077betauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 48-text logins = [Logins192.168.1.245:8077betauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 51-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mojo / site-logins-switches — pass

    mojo card on http://192.168.1.245:8077/jihad-login.html?to=ok: connected at +1 s, load done at +6 s, 6 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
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

