# Finger suite report — 2026-11-28T10:03:06

Shells: enyo, mochi, mojo. Scripts: 4. 928 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | site-logins-offer-later | **pass** | 11 ok, 0 failed | site data: up (enyo):; frames: kept/enyo-site-logins-offer-later-sheet-again_.jpg | cavekit-login-autofill.md R1 |
| enyo | site-logins-offer-never | **pass** | 13 ok, 0 failed | site data: up (enyo): | cavekit-login-autofill.md R1 |
| enyo | site-logins-offer-refused | **pass** | 9 ok, 0 failed | site data: up (enyo): | cavekit-login-autofill.md R1 |
| enyo | site-logins-offer-save | **pass** | 12 ok, 0 failed | site data: up (enyo):; frames: kept/enyo-site-logins-offer-save-sheet_.jpg | cavekit-login-autofill.md R1 |
| mochi | site-logins-offer-later | **pass** | 11 ok, 0 failed | site data: up (mochi):; frames: kept/mochi-site-logins-offer-later-sheet-again_.jpg | cavekit-login-autofill.md R1 |
| mochi | site-logins-offer-never | **pass** | 13 ok, 0 failed | site data: up (mochi): | cavekit-login-autofill.md R1 |
| mochi | site-logins-offer-refused | **pass** | 9 ok, 0 failed | site data: up (mochi): | cavekit-login-autofill.md R1 |
| mochi | site-logins-offer-save | **pass** | 12 ok, 0 failed | site data: up (mochi):; frames: kept/mochi-site-logins-offer-save-sheet_.jpg | cavekit-login-autofill.md R1 |
| mojo | site-logins-offer-later | **pass** | 11 ok, 0 failed | site data: up (mojo):; frames: kept/mojo-site-logins-offer-later-sheet-again_.jpg | cavekit-login-autofill.md R1 |
| mojo | site-logins-offer-never | **pass** | 13 ok, 0 failed | site data: up (mojo): | cavekit-login-autofill.md R1 |
| mojo | site-logins-offer-refused | **pass** | 9 ok, 0 failed | site data: up (mojo): | cavekit-login-autofill.md R1 |
| mojo | site-logins-offer-save | **pass** | 12 ok, 0 failed | site data: up (mojo):; frames: kept/mojo-site-logins-offer-save-sheet_.jpg | cavekit-login-autofill.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (09345/793176415) jihad (start) running, process 14015
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (09349/567786487) jihad-mochi (start) running, process 29987
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (09354/549793005) jihad-mojo (start) running, process 13467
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
DEVICE ok device-scripts: none left in /tmp
DEVICE ok test-pads-enyo: none
DEVICE ok dialog-pipes-enyo: none
DEVICE ok test-pads-mochi: none
DEVICE ok dialog-pipes-mochi: none
DEVICE ok test-pads-mojo: none
DEVICE ok dialog-pipes-mojo: none
DEVICE ok tmp-dumps: none
DEVICE ok volume-subscribers: none without its daemon
DEVICE ok media-scratch: none
DEVICE ok overall: 3% of /tmp used
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### enyo / site-logins-offer-later — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +2 s, load done at +6 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job'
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

    enyo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +2 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job'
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

### enyo / site-logins-offer-refused — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html?v=2: connected at +3 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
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

    enyo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +3 s, load done at +8 s, 3 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job'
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

### mochi / site-logins-offer-later — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +3 s, load done at +7 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job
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

    mochi card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job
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

### mochi / site-logins-offer-refused — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?v=2: connected at +1 s, load done at +6 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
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

    mochi card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job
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

### mojo / site-logins-offer-later — pass

    mojo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job'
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

    mojo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job'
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

### mojo / site-logins-offer-refused — pass

    mojo card on http://192.168.1.245:8077/jihad-login.html?v=2: connected at +1 s, load done at +6 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHA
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

    mojo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +5 s, 3 content frames at +5 s; the GPU path, frames off the main thread (the express lane) (the job'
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

