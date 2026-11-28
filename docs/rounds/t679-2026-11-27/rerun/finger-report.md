# Finger suite report — 2026-11-28T05:12:07

Shells: enyo, mochi, mojo. Scripts: 3. 673 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | site-forms-offer-zoomed-in | **pass** | 10 ok, 0 failed | site data: up (enyo):; frames: kept/enyo-site-forms-offer-zoomed-in-zoomed_.jpg, kept/enyo-site-forms-offer-zoomed-in-list_.jpg | cavekit-site-data.md R5 |
| enyo | site-logins-master | **pass** | 17 ok, 0 failed | site data: up (enyo): key store: up (enyo): | cavekit-site-data.md R2 |
| enyo | site-logins-save | **pass** | 11 ok, 0 failed | site data: up (enyo): | cavekit-site-data.md R1 |
| mochi | site-forms-offer-zoomed-in | **pass** | 10 ok, 0 failed | site data: up (mochi):; frames: kept/mochi-site-forms-offer-zoomed-in-zoomed_.jpg, kept/mochi-site-forms-offer-zoomed-in-list_.jpg | cavekit-site-data.md R5 |
| mochi | site-logins-master | **pass** | 17 ok, 0 failed | site data: up (mochi): key store: up (mochi): | cavekit-site-data.md R2 |
| mochi | site-logins-save | **pass** | 11 ok, 0 failed | site data: up (mochi): | cavekit-site-data.md R1 |
| mojo | site-forms-offer-zoomed-in | **pass** | 10 ok, 0 failed | site data: up (mojo):; frames: kept/mojo-site-forms-offer-zoomed-in-zoomed_.jpg, kept/mojo-site-forms-offer-zoomed-in-list_.jpg | cavekit-site-data.md R5 |
| mojo | site-logins-master | **pass** | 17 ok, 0 failed | site data: up (mojo): key store: up (mojo): | cavekit-site-data.md R2 |
| mojo | site-logins-save | **pass** | 11 ok, 0 failed | site data: up (mojo): | cavekit-site-data.md R1 |

## The device at the end

```
DEVICE ok job-enyo: (199217/767083189) jihad (start) running, process 5616
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (199222/32998745) jihad-mochi (start) running, process 17724
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (199226/653137410) jihad-mojo (start) running, process 30288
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
DEVICE FAIL tmp-dumps: /tmp/fl-restart.png 
DEVICE ok volume-subscribers: none without its daemon
DEVICE ok media-scratch: none
DEVICE FAIL overall: 47% of /tmp used
novacom: unexpected EOF from server
```

## Every test's lines

### enyo / site-forms-offer-zoomed-in — pass

    enyo card on http://192.168.1.245:8077/jihad-form-offer.html?v=5&r=30: connected at +2 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the 
    WAIT ok 17-rect city
    WAIT ok 20-text sent = [sent Lisbon]
    WAIT ok 23-text sent = [sent Lima]
    WAIT ok 26-text sent = [sent Lille]
    WAIT ok 27-launch: load done
    WAIT ok 28-rect city
    WAIT ok 30-zoom
    CHECK ok 31-zoom-min: zoom 1.5668 (at least 1.5)
    CHECK ok 34-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 36-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 3 under a field (over it: more room there)

### enyo / site-logins-master — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html: connected at +2 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 14-rect user
    CHECK ok 17-dialog: the dialog's reply pipe stands: /var/palm/jihad/enyo/dialog-1.fifo
    CHECK ok 20-dialog: [jihad-bs] dialog confirm -> ACCEPT (answer=1)
    WAIT ok 21-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 22-text sent = [sent jihad-lock]
    WAIT ok 24-line: [jihad-bs] js-console (no source):0:0 logins: test: master password set, the store locked: true
    WAIT ok 25-launch: load done
    WAIT ok 26-text page-sub = [Locked by the master password]
    CHECK ok 27-text-lacks: content = [Master passwordUnlockThe saved logins are encrypted with the master password set for this browser. Enter it to see them.] lacks [jihad-lock]
    WAIT ok 31-text status = [That is not the master password]
    CHECK ok 32-text-lacks: content = [Master passwordUnlockThe saved logins are encrypted with the master password set for this browser. Enter it to see them.] lacks [jihad-lock]
    WAIT ok 36-text logins = [Logins192.168.1.245:8077jihad-lock••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 38-text logins = [Logins192.168.1.245:8077jihad-locklock-pass-3Last used 2026-11-28HideCopy usernameCopy passwordEditRemove]
    WAIT ok 40-line: [jihad-bs] js-console (no source):0:0 logins: test: master password taken off: true
    WAIT ok 41-launch: load done
    WAIT ok 42-text logins = [Logins192.168.1.245:8077jihad-lock••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 45-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### enyo / site-logins-save — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html: connected at +2 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 12-rect user
    CHECK ok 15-dialog: the dialog's reply pipe stands: /var/palm/jihad/enyo/dialog-1.fifo
    CHECK ok 17-dialog: [jihad-bs] dialog confirm -> ACCEPT (answer=1)
    WAIT ok 18-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 19-text sent = [sent jihad-tester]
    WAIT ok 20-launch: load done
    WAIT ok 21-text state = [user=jihad-tester pass=s3cret-41 events=4]
    CHECK ok 22-text-lacks: state = [user=jihad-tester pass=s3cret-41 events=4] lacks [events=0]
    WAIT ok 23-launch: load done
    WAIT ok 24-text logins = [Logins192.168.1.245:8077jihad-tester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 27-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mochi / site-forms-offer-zoomed-in — pass

    mochi card on http://192.168.1.245:8077/jihad-form-offer.html?v=5&r=30: connected at +4 s, load done at +9 s, 5 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the
    WAIT ok 17-rect city
    WAIT ok 20-text sent = [sent Lisbon]
    WAIT ok 23-text sent = [sent Lima]
    WAIT ok 26-text sent = [sent Lille]
    WAIT ok 27-launch: load done
    WAIT ok 28-rect city
    WAIT ok 30-zoom
    CHECK ok 31-zoom-min: zoom 1.5668 (at least 1.5)
    CHECK ok 34-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 36-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 3 under a field (over it: more room there)

### mochi / site-logins-master — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_G
    WAIT ok 14-rect user
    CHECK ok 17-dialog: the dialog's reply pipe stands: /var/palm/jihad/mochi/dialog-1.fifo
    CHECK ok 20-dialog: [jihad-bs] dialog confirm -> ACCEPT (answer=1)
    WAIT ok 21-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 22-text sent = [sent jihad-lock]
    WAIT ok 24-line: [jihad-bs] js-console (no source):0:0 logins: test: master password set, the store locked: true
    WAIT ok 25-launch: load done
    WAIT ok 26-text page-sub = [Locked by the master password]
    CHECK ok 27-text-lacks: content = [Master passwordUnlockThe saved logins are encrypted with the master password set for this browser. Enter it to see them.] lacks [jihad-lock]
    WAIT ok 31-text status = [That is not the master password]
    CHECK ok 32-text-lacks: content = [Master passwordUnlockThe saved logins are encrypted with the master password set for this browser. Enter it to see them.] lacks [jihad-lock]
    WAIT ok 36-text logins = [Logins192.168.1.245:8077jihad-lock••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 38-text logins = [Logins192.168.1.245:8077jihad-locklock-pass-3Last used 2026-11-28HideCopy usernameCopy passwordEditRemove]
    WAIT ok 40-line: [jihad-bs] js-console (no source):0:0 logins: test: master password taken off: true
    WAIT ok 41-launch: load done
    WAIT ok 42-text logins = [Logins192.168.1.245:8077jihad-lock••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 45-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mochi / site-logins-save — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html: connected at +1 s, load done at +6 s, 6 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_G
    WAIT ok 12-rect user
    CHECK ok 15-dialog: the dialog's reply pipe stands: /var/palm/jihad/mochi/dialog-1.fifo
    CHECK ok 17-dialog: [jihad-bs] dialog confirm -> ACCEPT (answer=1)
    WAIT ok 18-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 19-text sent = [sent jihad-tester]
    WAIT ok 20-launch: load done
    WAIT ok 21-text state = [user=jihad-tester pass=s3cret-41 events=4]
    CHECK ok 22-text-lacks: state = [user=jihad-tester pass=s3cret-41 events=4] lacks [events=0]
    WAIT ok 23-launch: load done
    WAIT ok 24-text logins = [Logins192.168.1.245:8077jihad-tester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 27-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mojo / site-forms-offer-zoomed-in — pass

    mojo card on http://192.168.1.245:8077/jihad-form-offer.html?v=5&r=30: connected at +2 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the 
    WAIT ok 17-rect city
    WAIT ok 20-text sent = [sent Lisbon]
    WAIT ok 23-text sent = [sent Lima]
    WAIT ok 26-text sent = [sent Lille]
    WAIT ok 27-launch: load done
    WAIT ok 28-rect city
    WAIT ok 30-zoom
    CHECK ok 31-zoom-min: zoom 1.5513 (at least 1.5)
    CHECK ok 34-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 36-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 3 under a field (over it: more room there)

### mojo / site-logins-master — pass

    mojo card on http://192.168.1.245:8077/jihad-login.html: connected at +2 s, load done at +8 s, 3 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 14-rect user
    CHECK ok 17-dialog: the dialog's reply pipe stands: /var/palm/jihad/mojo/dialog-1.fifo
    CHECK ok 20-dialog: [jihad-bs] dialog confirm -> ACCEPT (answer=1)
    WAIT ok 21-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 22-text sent = [sent jihad-lock]
    WAIT ok 24-line: [jihad-bs] js-console (no source):0:0 logins: test: master password set, the store locked: true
    WAIT ok 25-launch: load done
    WAIT ok 26-text page-sub = [Locked by the master password]
    CHECK ok 27-text-lacks: content = [Master passwordUnlockThe saved logins are encrypted with the master password set for this browser. Enter it to see them.] lacks [jihad-lock]
    WAIT ok 31-text status = [That is not the master password]
    CHECK ok 32-text-lacks: content = [Master passwordUnlockThe saved logins are encrypted with the master password set for this browser. Enter it to see them.] lacks [jihad-lock]
    WAIT ok 36-text logins = [Logins192.168.1.245:8077jihad-lock••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 38-text logins = [Logins192.168.1.245:8077jihad-locklock-pass-3Last used 2026-11-28HideCopy usernameCopy passwordEditRemove]
    WAIT ok 40-line: [jihad-bs] js-console (no source):0:0 logins: test: master password taken off: true
    WAIT ok 41-launch: load done
    WAIT ok 42-text logins = [Logins192.168.1.245:8077jihad-lock••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 45-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mojo / site-logins-save — pass

    mojo card on http://192.168.1.245:8077/jihad-login.html: connected at +1 s, load done at +7 s, 7 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_GP
    WAIT ok 12-rect user
    CHECK ok 15-dialog: the dialog's reply pipe stands: /var/palm/jihad/mojo/dialog-1.fifo
    CHECK ok 17-dialog: [jihad-bs] dialog confirm -> ACCEPT (answer=1)
    WAIT ok 18-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 19-text sent = [sent jihad-tester]
    WAIT ok 20-launch: load done
    WAIT ok 21-text state = [user=jihad-tester pass=s3cret-41 events=4]
    CHECK ok 22-text-lacks: state = [user=jihad-tester pass=s3cret-41 events=4] lacks [events=0]
    WAIT ok 23-launch: load done
    WAIT ok 24-text logins = [Logins192.168.1.245:8077jihad-tester••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 27-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

