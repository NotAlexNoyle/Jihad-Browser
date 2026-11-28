# Finger suite report — 2026-11-28T07:49:29

Shells: enyo, mochi, mojo. Scripts: 6. 2130 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | site-forms-offer-close | **fail** | 30 ok, 1 failed | site data: up (enyo):; frames: kept/enyo-site-forms-offer-close-53-wait-line_.jpg, kept/enyo-site-forms-offer-close-over-link_.jpg | cavekit-site-data.md R5 |
| enyo | site-forms-offer-geometry | **pass** | 24 ok, 0 failed | site data: up (enyo):; frames: kept/enyo-site-forms-offer-geometry-over_.jpg, kept/enyo-site-forms-offer-geometry-scrolled_.jpg, kept/enyo-site-forms-offer-geometry-zoomed_.jpg | cavekit-site-data.md R5 |
| enyo | site-forms-offer | **pass** | 21 ok, 0 failed | site data: up (enyo):; frames: kept/enyo-site-forms-offer-offered_.jpg | cavekit-site-data.md R5 |
| enyo | site-logins-late | **pass** | 12 ok, 0 failed | site data: up (enyo): | cavekit-login-autofill.md R2 |
| enyo | site-logins-pwonly | **pass** | 15 ok, 0 failed | site data: up (enyo):; frames: kept/enyo-site-logins-pwonly-offered_.jpg | cavekit-login-autofill.md R2 |
| enyo | site-logins-several | **fail** | 22 ok, 1 failed | site data: up (enyo):; frames: kept/enyo-site-logins-several-offered_.jpg, kept/enyo-site-logins-several-43-wait-text_.jpg | cavekit-login-autofill.md R2 |
| mochi | site-forms-offer-close | **fail** | 30 ok, 1 failed | site data: up (mochi):; frames: kept/mochi-site-forms-offer-close-53-wait-line_.jpg, kept/mochi-site-forms-offer-close-over-link_.jpg | cavekit-site-data.md R5 |
| mochi | site-forms-offer-geometry | **pass** | 24 ok, 0 failed | site data: up (mochi):; frames: kept/mochi-site-forms-offer-geometry-over_.jpg, kept/mochi-site-forms-offer-geometry-scrolled_.jpg, kept/mochi-site-forms-offer-geometry-zoomed_.jpg | cavekit-site-data.md R5 |
| mochi | site-forms-offer | **pass** | 21 ok, 0 failed | site data: up (mochi):; frames: kept/mochi-site-forms-offer-offered_.jpg | cavekit-site-data.md R5 |
| mochi | site-logins-late | **pass** | 12 ok, 0 failed | site data: up (mochi): | cavekit-login-autofill.md R2 |
| mochi | site-logins-pwonly | **pass** | 15 ok, 0 failed | site data: up (mochi):; frames: kept/mochi-site-logins-pwonly-offered_.jpg | cavekit-login-autofill.md R2 |
| mochi | site-logins-several | **fail** | 22 ok, 1 failed | site data: up (mochi):; frames: kept/mochi-site-logins-several-offered_.jpg, kept/mochi-site-logins-several-43-wait-text_.jpg | cavekit-login-autofill.md R2 |
| mojo | site-forms-offer-close | **fail** | 30 ok, 1 failed | site data: up (mojo):; frames: kept/mojo-site-forms-offer-close-53-wait-line_.jpg, kept/mojo-site-forms-offer-close-over-link_.jpg | cavekit-site-data.md R5 |
| mojo | site-forms-offer-geometry | **pass** | 24 ok, 0 failed | site data: up (mojo):; frames: kept/mojo-site-forms-offer-geometry-over_.jpg, kept/mojo-site-forms-offer-geometry-scrolled_.jpg, kept/mojo-site-forms-offer-geometry-zoomed_.jpg | cavekit-site-data.md R5 |
| mojo | site-forms-offer | **pass** | 21 ok, 0 failed | site data: up (mojo):; frames: kept/mojo-site-forms-offer-offered_.jpg | cavekit-site-data.md R5 |
| mojo | site-logins-late | **pass** | 12 ok, 0 failed | site data: up (mojo): | cavekit-login-autofill.md R2 |
| mojo | site-logins-pwonly | **pass** | 15 ok, 0 failed | site data: up (mojo):; frames: kept/mojo-site-logins-pwonly-offered_.jpg | cavekit-login-autofill.md R2 |
| mojo | site-logins-several | **fail** | 22 ok, 1 failed | site data: up (mojo):; frames: kept/mojo-site-logins-several-offered_.jpg, kept/mojo-site-logins-several-43-wait-text_.jpg | cavekit-login-autofill.md R2 |

## The device at the end

```
DEVICE ok job-enyo: (02521/133995959) jihad (start) running, process 6996
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (02529/234322920) jihad-mochi (start) running, process 7073
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (02537/163938177) jihad-mojo (start) running, process 6843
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
DEVICE ok overall: 2% of /tmp used
```

## Every test's lines

### enyo / site-forms-offer-close — fail

    enyo card on http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=3: connected at +2 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 14-rect q
    WAIT ok 17-text sent = [sent xa]
    WAIT ok 20-text sent = [sent xb]
    WAIT ok 22-launch: load done
    WAIT ok 23-rect solo
    CHECK ok 25-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 27-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field (over it: more room there)
    WAIT ok 29-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (enter)
    CHECK ok 30-url: load done uri=http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=6
    WAIT ok 31-launch: load done
    WAIT ok 32-rect q
    CHECK ok 35-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 37-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 39-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (a press elsewhere)
    CHECK ok 42-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 44-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 46-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (blur)
    CHECK ok 49-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 51-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    CHECK FAIL 53-wait-line: no line form data offered: the list closed within the bound
    WAIT ok 56-launch: load done
    WAIT ok 57-rect q
    CHECK ok 59-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 61-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 66-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 67-text state = [city=(empty) q=webos card=(empty) solo=(empty) inputs=1 changes=1 ptr=0 grew=0]
    CHECK ok 68-text: sent = [-]
    CHECK ok 69-url: load done uri=http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=5
    WAIT ok 72-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 75-text state = [city=(empty) q=we card=(empty) solo=(empty) inputs=0 changes=0 ptr=0 grew=0]
    CHECK ok 76-url: load done uri=http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=5

### enyo / site-forms-offer-geometry — pass

    enyo card on http://192.168.1.245:8077/jihad-form-offer.html?v=5&r=20: connected at +2 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the 
    WAIT ok 14-rect city
    WAIT ok 17-text sent = [sent Lisbon]
    WAIT ok 20-text sent = [sent Lima]
    WAIT ok 23-text sent = [sent Lille]
    WAIT ok 26-launch: load done
    WAIT ok 27-rect city
    CHECK ok 29-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 31-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 3 under a field (over it: more room there)
    WAIT ok 36-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 37-text state = [city=Lisbon q=(empty) card=(empty) solo=(empty) inputs=3 changes=1 ptr=0 grew=0]
    CHECK ok 38-text-has: state = [city=Lisbon q=(empty) card=(empty) solo=(empty) inputs=3 changes=1 ptr=0 grew=0] holds [grew=0]
    WAIT ok 40-launch: load done
    WAIT ok 41-rect city
    CHECK ok 43-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 45-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 3 under a field
    WAIT ok 50-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 51-text state = [city=Lima q=(empty) card=(empty) solo=(empty) inputs=3 changes=1 ptr=0 grew=0]
    CHECK ok 52-text-has: state = [city=Lima q=(empty) card=(empty) solo=(empty) inputs=3 changes=1 ptr=0 grew=0] holds [grew=0]
    WAIT ok 54-launch: load done
    WAIT ok 55-rect city
    CHECK ok 57-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 59-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 3 under a field
    WAIT ok 64-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 65-text state = [city=Lima q=(empty) card=(empty) solo=(empty) inputs=3 changes=1 ptr=0 grew=0]

### enyo / site-forms-offer — pass

    enyo card on http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=1: connected at +2 s, load done at +6 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 15-rect city
    WAIT ok 18-text sent = [sent Berlin]
    WAIT ok 21-text sent = [sent Bern]
    WAIT ok 24-text sent = [sent Bergen]
    WAIT ok 27-text sent = [sent Boston]
    WAIT ok 30-text sent = [sent Berlin]
    WAIT ok 31-launch: load done
    WAIT ok 32-rect city
    CHECK ok 34-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 36-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 3 under a field
    CHECK ok 39-text-lacks: sel:html = [ if (!/[?&]wide=1/.test(location.search)) document.write('<meta name="viewport" content="width=device-width">'); jihad-form-offer body{font:20px sans-serif;margin:20px;background:#fff;color:#000} input,button{font-size:22px;height:48px;box-sizing:border-box;margin:6px 0;display:block;width:600px} #gap{height:0} #under{display:block;width:600px;height:240px;background:#dfe8ff;margin:6px 0} /* a fix] lacks [Bergen]
    WAIT ok 44-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 45-text state = [city=Berlin q=(empty) card=(empty) solo=(empty) inputs=1 changes=1 ptr=0 grew=0]
    CHECK ok 46-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 50-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 3 under a field
    WAIT ok 53-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 54-text state = [city=Bergen q=(empty) card=(empty) solo=(empty) inputs=6 changes=2 ptr=0 grew=0]
    WAIT ok 57-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 4 under a field
    WAIT ok 60-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (nothing to offer)
    WAIT ok 61-text state = [city=Bern q=(empty) card=(empty) solo=(empty) inputs=14 changes=2 ptr=0 grew=0]
    CHECK ok 62-text-has: state = [city=Bern q=(empty) card=(empty) solo=(empty) inputs=14 changes=2 ptr=0 grew=0] holds [grew=0]

### enyo / site-logins-late — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +2 s, load done at +8 s, 4 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job'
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

### enyo / site-logins-pwonly — pass

    enyo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +2 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job'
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

### enyo / site-logins-several — fail

    enyo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job'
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
    CHECK FAIL 43-wait-text: state never read user=alphauser pass=alpha1pass within the bound
    WAIT ok 44-launch: load done
    WAIT ok 45-text logins = [Logins192.168.1.245:8077alphauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove192.168.1.245:8077betauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 48-text logins = [Logins192.168.1.245:8077betauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 51-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mochi / site-forms-offer-close — fail

    mochi card on http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=3: connected at +2 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the 
    WAIT ok 14-rect q
    WAIT ok 17-text sent = [sent xa]
    WAIT ok 20-text sent = [sent xb]
    WAIT ok 22-launch: load done
    WAIT ok 23-rect solo
    CHECK ok 25-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 27-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field (over it: more room there)
    WAIT ok 29-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (enter)
    CHECK ok 30-url: load done uri=http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=6
    WAIT ok 31-launch: load done
    WAIT ok 32-rect q
    CHECK ok 35-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 37-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 39-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (a press elsewhere)
    CHECK ok 42-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 44-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 46-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (blur)
    CHECK ok 49-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 51-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    CHECK FAIL 53-wait-line: no line form data offered: the list closed within the bound
    WAIT ok 56-launch: load done
    WAIT ok 57-rect q
    CHECK ok 59-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 61-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 66-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 67-text state = [city=(empty) q=webos card=(empty) solo=(empty) inputs=1 changes=1 ptr=0 grew=0]
    CHECK ok 68-text: sent = [-]
    CHECK ok 69-url: load done uri=http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=5
    WAIT ok 72-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 75-text state = [city=(empty) q=we card=(empty) solo=(empty) inputs=0 changes=0 ptr=0 grew=0]
    CHECK ok 76-url: load done uri=http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=5

### mochi / site-forms-offer-geometry — pass

    mochi card on http://192.168.1.245:8077/jihad-form-offer.html?v=5&r=20: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the
    WAIT ok 14-rect city
    WAIT ok 17-text sent = [sent Lisbon]
    WAIT ok 20-text sent = [sent Lima]
    WAIT ok 23-text sent = [sent Lille]
    WAIT ok 26-launch: load done
    WAIT ok 27-rect city
    CHECK ok 29-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 31-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 3 under a field (over it: more room there)
    WAIT ok 36-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 37-text state = [city=Lisbon q=(empty) card=(empty) solo=(empty) inputs=3 changes=1 ptr=0 grew=0]
    CHECK ok 38-text-has: state = [city=Lisbon q=(empty) card=(empty) solo=(empty) inputs=3 changes=1 ptr=0 grew=0] holds [grew=0]
    WAIT ok 40-launch: load done
    WAIT ok 41-rect city
    CHECK ok 43-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 45-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 3 under a field
    WAIT ok 50-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 51-text state = [city=Lima q=(empty) card=(empty) solo=(empty) inputs=3 changes=1 ptr=0 grew=0]
    CHECK ok 52-text-has: state = [city=Lima q=(empty) card=(empty) solo=(empty) inputs=3 changes=1 ptr=0 grew=0] holds [grew=0]
    WAIT ok 54-launch: load done
    WAIT ok 55-rect city
    CHECK ok 57-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 59-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 3 under a field
    WAIT ok 64-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 65-text state = [city=Lima q=(empty) card=(empty) solo=(empty) inputs=3 changes=1 ptr=0 grew=0]

### mochi / site-forms-offer — pass

    mochi card on http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=1: connected at +2 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the 
    WAIT ok 15-rect city
    WAIT ok 18-text sent = [sent Berlin]
    WAIT ok 21-text sent = [sent Bern]
    WAIT ok 24-text sent = [sent Bergen]
    WAIT ok 27-text sent = [sent Boston]
    WAIT ok 30-text sent = [sent Berlin]
    WAIT ok 31-launch: load done
    WAIT ok 32-rect city
    CHECK ok 34-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 36-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 3 under a field
    CHECK ok 39-text-lacks: sel:html = [ if (!/[?&]wide=1/.test(location.search)) document.write('<meta name="viewport" content="width=device-width">'); jihad-form-offer body{font:20px sans-serif;margin:20px;background:#fff;color:#000} input,button{font-size:22px;height:48px;box-sizing:border-box;margin:6px 0;display:block;width:600px} #gap{height:0} #under{display:block;width:600px;height:240px;background:#dfe8ff;margin:6px 0} /* a fix] lacks [Bergen]
    WAIT ok 44-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 45-text state = [city=Berlin q=(empty) card=(empty) solo=(empty) inputs=1 changes=1 ptr=0 grew=0]
    CHECK ok 46-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 50-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 3 under a field
    WAIT ok 53-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 54-text state = [city=Bergen q=(empty) card=(empty) solo=(empty) inputs=6 changes=2 ptr=0 grew=0]
    WAIT ok 57-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 4 under a field
    WAIT ok 60-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (nothing to offer)
    WAIT ok 61-text state = [city=Bern q=(empty) card=(empty) solo=(empty) inputs=14 changes=2 ptr=0 grew=0]
    CHECK ok 62-text-has: state = [city=Bern q=(empty) card=(empty) solo=(empty) inputs=14 changes=2 ptr=0 grew=0] holds [grew=0]

### mochi / site-logins-late — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +2 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job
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

### mochi / site-logins-pwonly — pass

    mochi card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +6 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job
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

### mochi / site-logins-several — fail

    mochi card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +2 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job
    WAIT ok 14-rect user
    WAIT ok 17-text sent = [sent alphauser]
    WAIT ok 18-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 20-line: [jihad-bs] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 21-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 22-launch: load done
    WAIT ok 23-rect user
    WAIT ok 26-text sent = [sent betauser]
    WAIT ok 27-line: [jihad-bs] login offer: the card is told "save"
    WAIT ok 29-line: ] js-console (no source):0:0 logins: remembered for http://192.168.1.245:8077
    WAIT ok 30-line: [jihad-bs] login offer: the card is told "none"
    WAIT ok 31-launch: load done
    WAIT ok 32-text state = [user=betauser pass=beta2pass events=4]
    CHECK ok 34-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 35-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field, 2 of them saved logins
    WAIT ok 40-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: a saved login taken
    WAIT ok 41-text state = [user=alphauser pass=alpha1pass events=8]
    WAIT ok 42-launch: load done
    CHECK FAIL 43-wait-text: state never read user=alphauser pass=alpha1pass within the bound
    WAIT ok 44-launch: load done
    WAIT ok 45-text logins = [Logins192.168.1.245:8077alphauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove192.168.1.245:8077betauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 48-text logins = [Logins192.168.1.245:8077betauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 51-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

### mojo / site-forms-offer-close — fail

    mojo card on http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=3: connected at +3 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 14-rect q
    WAIT ok 17-text sent = [sent xa]
    WAIT ok 20-text sent = [sent xb]
    WAIT ok 22-launch: load done
    WAIT ok 23-rect solo
    CHECK ok 25-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 27-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field (over it: more room there)
    WAIT ok 29-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (enter)
    CHECK ok 30-url: load done uri=http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=6
    WAIT ok 31-launch: load done
    WAIT ok 32-rect q
    CHECK ok 35-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 37-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 39-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (a press elsewhere)
    CHECK ok 42-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 44-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 46-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (blur)
    CHECK ok 49-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 51-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    CHECK FAIL 53-wait-line: no line form data offered: the list closed within the bound
    WAIT ok 56-launch: load done
    WAIT ok 57-rect q
    CHECK ok 59-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 61-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 66-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 67-text state = [city=(empty) q=webos card=(empty) solo=(empty) inputs=1 changes=1 ptr=0 grew=0]
    CHECK ok 68-text: sent = [-]
    CHECK ok 69-url: load done uri=http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=5
    WAIT ok 72-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 75-text state = [city=(empty) q=we card=(empty) solo=(empty) inputs=0 changes=0 ptr=0 grew=0]
    CHECK ok 76-url: load done uri=http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=5

### mojo / site-forms-offer-geometry — pass

    mojo card on http://192.168.1.245:8077/jihad-form-offer.html?v=5&r=20: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the 
    WAIT ok 14-rect city
    WAIT ok 17-text sent = [sent Lisbon]
    WAIT ok 20-text sent = [sent Lima]
    WAIT ok 23-text sent = [sent Lille]
    WAIT ok 26-launch: load done
    WAIT ok 27-rect city
    CHECK ok 29-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 31-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 3 under a field (over it: more room there)
    WAIT ok 36-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 37-text state = [city=Lisbon q=(empty) card=(empty) solo=(empty) inputs=3 changes=1 ptr=0 grew=0]
    CHECK ok 38-text-has: state = [city=Lisbon q=(empty) card=(empty) solo=(empty) inputs=3 changes=1 ptr=0 grew=0] holds [grew=0]
    WAIT ok 40-launch: load done
    WAIT ok 41-rect city
    CHECK ok 43-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 45-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 3 under a field
    WAIT ok 50-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 51-text state = [city=Lima q=(empty) card=(empty) solo=(empty) inputs=3 changes=1 ptr=0 grew=0]
    CHECK ok 52-text-has: state = [city=Lima q=(empty) card=(empty) solo=(empty) inputs=3 changes=1 ptr=0 grew=0] holds [grew=0]
    WAIT ok 54-launch: load done
    WAIT ok 55-rect city
    CHECK ok 57-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 59-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 3 under a field
    WAIT ok 64-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 65-text state = [city=Lima q=(empty) card=(empty) solo=(empty) inputs=3 changes=1 ptr=0 grew=0]

### mojo / site-forms-offer — pass

    mojo card on http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=1: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 15-rect city
    WAIT ok 18-text sent = [sent Berlin]
    WAIT ok 21-text sent = [sent Bern]
    WAIT ok 24-text sent = [sent Bergen]
    WAIT ok 27-text sent = [sent Boston]
    WAIT ok 30-text sent = [sent Berlin]
    WAIT ok 31-launch: load done
    WAIT ok 32-rect city
    CHECK ok 34-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 36-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 3 under a field
    CHECK ok 39-text-lacks: sel:html = [ if (!/[?&]wide=1/.test(location.search)) document.write('<meta name="viewport" content="width=device-width">'); jihad-form-offer body{font:20px sans-serif;margin:20px;background:#fff;color:#000} input,button{font-size:22px;height:48px;box-sizing:border-box;margin:6px 0;display:block;width:600px} #gap{height:0} #under{display:block;width:600px;height:240px;background:#dfe8ff;margin:6px 0} /* a fix] lacks [Bergen]
    WAIT ok 44-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 45-text state = [city=Berlin q=(empty) card=(empty) solo=(empty) inputs=1 changes=1 ptr=0 grew=0]
    CHECK ok 46-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 50-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 3 under a field
    WAIT ok 53-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 54-text state = [city=Bergen q=(empty) card=(empty) solo=(empty) inputs=6 changes=2 ptr=0 grew=0]
    WAIT ok 57-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 4 under a field
    WAIT ok 60-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (a value taken)
    WAIT ok 61-text state = [city=Bern q=(empty) card=(empty) solo=(empty) inputs=14 changes=2 ptr=0 grew=0]
    CHECK ok 62-text-has: state = [city=Bern q=(empty) card=(empty) solo=(empty) inputs=14 changes=2 ptr=0 grew=0] holds [grew=0]

### mojo / site-logins-late — pass

    mojo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +6 s, 6 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job'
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

### mojo / site-logins-pwonly — pass

    mojo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job'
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

### mojo / site-logins-several — fail

    mojo card on http://192.168.1.245:8077/jihad-login.html?v=2&to=ok: connected at +1 s, load done at +6 s, 7 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job'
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
    CHECK FAIL 43-wait-text: state never read user=alphauser pass=alpha1pass within the bound
    WAIT ok 44-launch: load done
    WAIT ok 45-text logins = [Logins192.168.1.245:8077alphauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove192.168.1.245:8077betauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 48-text logins = [Logins192.168.1.245:8077betauser••••••••Last used 2026-11-28ShowCopy usernameCopy passwordEditRemove]
    WAIT ok 51-text logins = [LoginsNo logins are saved. When you sign in to a site, the browser asks whether to remember the login (Settings → Security → Passwords).]

