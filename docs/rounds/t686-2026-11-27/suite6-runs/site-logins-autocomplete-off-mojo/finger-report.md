# Finger suite report — 2026-11-28T22:27:50

Shells: mojo. Scripts: 1. 477 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | site-logins-autocomplete-off | **fail** | 14 ok, 13 failed | site data: up (mojo):; frames: kept/mojo-site-logins-autocomplete-off-13-wait-rect_.jpg, kept/mojo-site-logins-autocomplete-off-14-probe_.jpg, kept/mojo-site-logins-autocomplete-off-15-tap_.jpg, kept/mojo-site-logins-autocomplete-off-16-wait-text_.jpg, kept/mojo-site-logins-autocomplete-off-17-wait-line_.jpg, kept/mojo-site-logins-autocomplete-off-19-wait-line_.jpg, kept/mojo-site-logins-autocomplete-off-30-wait-text_.jpg, kept/mojo-site-logins-autocomplete-off-34-wait-line_.jpg, kept/mojo-site-logins-autocomplete-off-listed-ac-off_.jpg, kept/mojo-site-logins-autocomplete-off-38-wait-text_.jpg, kept/mojo-site-logins-autocomplete-off-42-wait-line_.jpg, kept/mojo-site-logins-autocomplete-off-listed-ac-on_.jpg, kept/mojo-site-logins-autocomplete-off-46-wait-text_.jpg, kept/mojo-site-logins-autocomplete-off-47-tap_.jpg, kept/mojo-site-logins-autocomplete-off-48-tap_.jpg | cavekit-login-autofill.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (10161/401916108) jihad (start) running, process 19336
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (10165/79355218) jihad-mochi (start) running, process 7844
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (10170/354115662) jihad-mojo (start) running, process 4094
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

### mojo / site-logins-autocomplete-off — fail

    mojo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +13 s, 4 content frames at +14 s; the GPU path, frames off the main thread (the express lane) (the jo
    CHECK FAIL 13-wait-rect: no element user with a size within the bound
    CHECK FAIL 14-probe: no answer to the probe savealpha within 30 s
    CHECK FAIL 15-tap: the tap on go reached no clickAt
    CHECK FAIL 16-wait-text: sent never read sent alphauser within the bound
    CHECK FAIL 17-wait-line: no line login offer: the card is told 'save' within the bound
    CHECK FAIL 19-wait-line: no line logins: remembered for http://192.168.1.245:8077 within the bound
    WAIT ok 20-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 21-launch: load done
    WAIT ok 22-rect user
    WAIT ok 25-text sent = [sent zeta-visitor]
    WAIT ok 26-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 28-line: [jihad-bs] js-console (no source):0:0 logins: the card's offer: not now (it stands)
    WAIT ok 29-launch: load done
    CHECK FAIL 30-wait-text: state never read user=alphauser pass=alpha1pass within the bound
    CHECK ok 33-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK FAIL 34-wait-line: no line form data offered: 1 under a field, 1 of them saved logins within the bound
    WAIT ok 35-settled: the card's scroll 0 0
    WAIT ok 37-launch: load done
    CHECK FAIL 38-wait-text: state never read user=alphauser pass=alpha1pass within the bound
    CHECK ok 41-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    CHECK FAIL 42-wait-line: no line form data offered: 2 under a field, 1 of them saved logins within the bound
    WAIT ok 43-settled: the card's scroll 0 0
    WAIT ok 45-launch: load done
    CHECK FAIL 46-wait-text: logins never read alphauser within the bound
    CHECK FAIL 47-tap: the tap on sel:#remove-all reached no clickAt
    CHECK FAIL 48-tap: the tap on sel:#remove-all reached no clickAt
    WAIT ok 49-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

