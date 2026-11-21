# Finger suite report — 2026-11-21T11:38:50

First run 2026-11-21T11:02:00; runs marked (rerun) were run again by `--merge`, and the device-check below is the last run's.

Shells: enyo, mochi, mojo. Scripts: 3. 3189 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | site-forms-offer-close | **pass** | 31 ok, 0 failed | site data: up (enyo):; frames: kept/enyo-site-forms-offer-close-over-link_.jpg | cavekit-site-data.md R5 |
| enyo | site-forms-offer-geometry (rerun) | **pass** | 24 ok, 0 failed | site data: up (enyo):; frames: kept/enyo-site-forms-offer-geometry-over_.jpg, kept/enyo-site-forms-offer-geometry-scrolled_.jpg, kept/enyo-site-forms-offer-geometry-zoomed_.jpg | cavekit-site-data.md R5 |
| enyo | site-forms-offer-never (rerun) | **pass** | 42 ok, 0 failed | site data: up (enyo): second origin: up on :8079 (pid 13198) (enyo); frames: kept/enyo-site-forms-offer-never-framed_.jpg | cavekit-site-data.md R5 |
| enyo | site-forms-offer-remove | **pass** | 17 ok, 0 failed | site data: up (enyo):; frames: kept/enyo-site-forms-offer-remove-one-left_.jpg | cavekit-site-data.md R5 |
| enyo | site-forms-offer | **pass** | 21 ok, 0 failed | site data: up (enyo):; frames: kept/enyo-site-forms-offer-offered_.jpg | cavekit-site-data.md R5 |
| mochi | site-forms-offer-close | **pass** | 31 ok, 0 failed | site data: up (mochi):; frames: kept/mochi-site-forms-offer-close-over-link_.jpg | cavekit-site-data.md R5 |
| mochi | site-forms-offer-geometry (rerun) | **pass** | 24 ok, 0 failed | site data: up (mochi):; frames: kept/mochi-site-forms-offer-geometry-over_.jpg, kept/mochi-site-forms-offer-geometry-scrolled_.jpg, kept/mochi-site-forms-offer-geometry-zoomed_.jpg | cavekit-site-data.md R5 |
| mochi | site-forms-offer-never (rerun) | **pass** | 42 ok, 0 failed | site data: up (mochi): second origin: up on :8079 (pid 28891) (mochi); frames: kept/mochi-site-forms-offer-never-framed_.jpg | cavekit-site-data.md R5 |
| mochi | site-forms-offer-remove | **pass** | 17 ok, 0 failed | site data: up (mochi):; frames: kept/mochi-site-forms-offer-remove-one-left_.jpg | cavekit-site-data.md R5 |
| mochi | site-forms-offer | **pass** | 21 ok, 0 failed | site data: up (mochi):; frames: kept/mochi-site-forms-offer-offered_.jpg | cavekit-site-data.md R5 |
| mojo | site-forms-offer-close | **pass** | 31 ok, 0 failed | site data: up (mojo):; frames: kept/mojo-site-forms-offer-close-over-link_.jpg | cavekit-site-data.md R5 |
| mojo | site-forms-offer-geometry (rerun) | **pass** | 24 ok, 0 failed | site data: up (mojo):; frames: kept/mojo-site-forms-offer-geometry-over_.jpg, kept/mojo-site-forms-offer-geometry-scrolled_.jpg, kept/mojo-site-forms-offer-geometry-zoomed_.jpg | cavekit-site-data.md R5 |
| mojo | site-forms-offer-never (rerun) | **pass** | 42 ok, 0 failed | site data: up (mojo): second origin: up on :8079 (pid 15948) (mojo); frames: kept/mojo-site-forms-offer-never-framed_.jpg | cavekit-site-data.md R5 |
| mojo | site-forms-offer-remove | **pass** | 17 ok, 0 failed | site data: up (mojo):; frames: kept/mojo-site-forms-offer-remove-one-left_.jpg | cavekit-site-data.md R5 |
| mojo | site-forms-offer | **pass** | 21 ok, 0 failed | site data: up (mojo):; frames: kept/mojo-site-forms-offer-offered_.jpg | cavekit-site-data.md R5 |
| enyo | site-forms-offer-kept (rerun) | **pass** | 13 ok, 0 failed | site data: up (enyo): | cavekit-site-data.md R5 |
| mochi | site-forms-offer-kept (rerun) | **pass** | 13 ok, 0 failed | site data: up (mochi): | cavekit-site-data.md R5 |
| mojo | site-forms-offer-kept (rerun) | **pass** | 13 ok, 0 failed | site data: up (mojo): | cavekit-site-data.md R5 |

## The device at the end

```
DEVICE ok job-enyo: (21152/953101239) jihad (start) running, process 4597
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (21158/25295459) jihad-mochi (start) running, process 21194
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (21162/804287162) jihad-mojo (start) running, process 6197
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

### enyo / site-forms-offer-close — pass

    enyo card on http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=3: connected at +2 s, load done at +7 s, 4 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the j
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
    WAIT ok 53-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (resize)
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

    enyo card on http://192.168.1.245:8077/jihad-form-offer.html?v=5&r=20: connected at +2 s, load done at +8 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the 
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

### enyo / site-forms-offer-never — pass

    enyo card on http://192.168.1.245:8077/jihad-form-offer.html?v=3&post&r=9: connected at +2 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (
    WAIT ok 15-rect city
    CHECK ok 17-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 logins: a form submitted on http://192.168.1.245:8077/jihad-form-offer.html
    WAIT ok 23-launch: load done
    WAIT ok 24-rect city
    CHECK ok 26-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 28-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 1 under a field
    WAIT ok 31-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    CHECK ok 32-file-lacks: /var/palm/jihad/enyo/daemon-gpu.log (141512 bytes) lacks [anzibar]
    CHECK ok 35-file-lacks: /var/log/messages (999791 bytes) lacks [anzibar]
    WAIT ok 36-text state = [city=zanzibar q=(empty) card=(empty) solo=(empty) inputs=3 changes=1 ptr=0 grew=0]
    WAIT ok 38-launch: load done
    WAIT ok 39-rect city
    CHECK ok 41-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 43-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 1 under a field
    WAIT ok 45-launch: load done
    WAIT ok 46-rect city
    CHECK ok 49-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 51-text state = [city=za q=(empty) card=(empty) solo=(empty) inputs=2 changes=0 ptr=0 grew=0]
    WAIT ok 54-text state = [city=za q=(empty) card=(empty) solo=(empty) inputs=2 changes=1 ptr=0 grew=0]
    WAIT ok 56-launch: load done
    WAIT ok 57-rect city
    CHECK ok 60-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 62-text state = [city=za q=(empty) card=(empty) solo=(empty) inputs=2 changes=0 ptr=0 grew=0]
    WAIT ok 65-text state = [city=za q=(empty) card=(empty) solo=(empty) inputs=2 changes=1 ptr=0 grew=0]
    WAIT ok 67-launch: load done
    WAIT ok 68-text framestate = [192.168.1.245:8077 city=(empty) q=(empty) card=(empty) solo=(empty) inputs=0 changes=0 ptr=0 grew=0]
    CHECK ok 70-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 72-text framestate = [192.168.1.245:8077 city=za q=(empty) card=(empty) solo=(empty) inputs=2 changes=0 ptr=3 grew=0]
    WAIT ok 75-text framestate = [192.168.1.245:8077 city=za q=(empty) card=(empty) solo=(empty) inputs=2 changes=0 ptr=6 grew=0]
    WAIT ok 78-launch: load done
    WAIT ok 79-text framestate = [192.168.1.245:8079 city=(empty) q=(empty) card=(empty) solo=(empty) inputs=0 changes=0 ptr=0 grew=0]
    CHECK ok 81-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 83-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 1 under a field
    WAIT ok 87-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 88-text framestate = [192.168.1.245:8079 city=zanzibar q=(empty) card=(empty) solo=(empty) inputs=3 changes=1 ptr=3 grew=0]
    WAIT ok 90-launch: load done
    WAIT ok 91-rect city
    WAIT ok 93-pref browser.formfill.enable = [false]
    CHECK ok 95-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 97-text state = [city=za q=(empty) card=(empty) solo=(empty) inputs=2 changes=0 ptr=0 grew=0]
    WAIT ok 100-text state = [city=za q=(empty) card=(empty) solo=(empty) inputs=2 changes=1 ptr=0 grew=0]

### enyo / site-forms-offer-remove — pass

    enyo card on http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=7: connected at +2 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 11-rect city
    WAIT ok 14-text sent = [sent Madrid]
    WAIT ok 17-text sent = [sent Malmo]
    WAIT ok 20-text sent = [sent Madrid]
    WAIT ok 21-launch: load done
    WAIT ok 22-rect city
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 26-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 30-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one removed
    WAIT ok 31-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 1 under a field
    WAIT ok 32-text state = [city=ma q=(empty) card=(empty) solo=(empty) inputs=2 changes=0 ptr=0 grew=0]
    CHECK ok 33-text-has: state = [city=ma q=(empty) card=(empty) solo=(empty) inputs=2 changes=0 ptr=0 grew=0] holds [changes=0]
    WAIT ok 38-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 39-text state = [city=Malmo q=(empty) card=(empty) solo=(empty) inputs=3 changes=1 ptr=0 grew=0]
    WAIT ok 40-launch: load done
    WAIT ok 41-text forms = [Form data (1)Malmocity · used 1 timeRemoveRemove all form dataRemove all]
    CHECK ok 42-text-lacks: forms = [Form data (1)Malmocity · used 1 timeRemoveRemove all form dataRemove all] lacks [Madrid]

### enyo / site-forms-offer — pass

    enyo card on http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=1: connected at +2 s, load done at +6 s, 2 content frames at +36 s; the GPU path, frames off the main thread (the express lane) (the 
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

### mochi / site-forms-offer-close — pass

    mochi card on http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=3: connected at +2 s, load done at +8 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the 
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
    WAIT ok 53-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (resize)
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

    mochi card on http://192.168.1.245:8077/jihad-form-offer.html?v=5&r=20: connected at +3 s, load done at +8 s, 6 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the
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

### mochi / site-forms-offer-never — pass

    mochi card on http://192.168.1.245:8077/jihad-form-offer.html?v=3&post&r=9: connected at +2 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) 
    WAIT ok 15-rect city
    CHECK ok 17-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 logins: a form submitted on http://192.168.1.245:8077/jihad-form-offer.html
    WAIT ok 23-launch: load done
    WAIT ok 24-rect city
    CHECK ok 26-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 28-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 1 under a field
    WAIT ok 31-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    CHECK ok 33-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (146925 bytes) lacks [anzibar]
    CHECK ok 35-file-lacks: /var/log/messages (1248132 bytes) lacks [anzibar]
    WAIT ok 36-text state = [city=zanzibar q=(empty) card=(empty) solo=(empty) inputs=3 changes=1 ptr=0 grew=0]
    WAIT ok 38-launch: load done
    WAIT ok 39-rect city
    CHECK ok 41-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 43-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 1 under a field
    WAIT ok 45-launch: load done
    WAIT ok 46-rect city
    CHECK ok 49-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 51-text state = [city=za q=(empty) card=(empty) solo=(empty) inputs=2 changes=0 ptr=0 grew=0]
    WAIT ok 54-text state = [city=za q=(empty) card=(empty) solo=(empty) inputs=2 changes=1 ptr=0 grew=0]
    WAIT ok 56-launch: load done
    WAIT ok 57-rect city
    CHECK ok 60-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 62-text state = [city=za q=(empty) card=(empty) solo=(empty) inputs=2 changes=0 ptr=0 grew=0]
    WAIT ok 65-text state = [city=za q=(empty) card=(empty) solo=(empty) inputs=2 changes=1 ptr=0 grew=0]
    WAIT ok 67-launch: load done
    WAIT ok 68-text framestate = [192.168.1.245:8077 city=(empty) q=(empty) card=(empty) solo=(empty) inputs=0 changes=0 ptr=0 grew=0]
    CHECK ok 70-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 72-text framestate = [192.168.1.245:8077 city=za q=(empty) card=(empty) solo=(empty) inputs=2 changes=0 ptr=3 grew=0]
    WAIT ok 75-text framestate = [192.168.1.245:8077 city=za q=(empty) card=(empty) solo=(empty) inputs=2 changes=0 ptr=6 grew=0]
    WAIT ok 78-launch: load done
    WAIT ok 79-text framestate = [192.168.1.245:8079 city=(empty) q=(empty) card=(empty) solo=(empty) inputs=0 changes=0 ptr=0 grew=0]
    CHECK ok 81-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 83-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 1 under a field
    WAIT ok 87-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 88-text framestate = [192.168.1.245:8079 city=zanzibar q=(empty) card=(empty) solo=(empty) inputs=3 changes=1 ptr=3 grew=0]
    WAIT ok 90-launch: load done
    WAIT ok 91-rect city
    WAIT ok 93-pref browser.formfill.enable = [false]
    CHECK ok 95-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 97-text state = [city=za q=(empty) card=(empty) solo=(empty) inputs=2 changes=0 ptr=0 grew=0]
    WAIT ok 100-text state = [city=za q=(empty) card=(empty) solo=(empty) inputs=2 changes=1 ptr=0 grew=0]

### mochi / site-forms-offer-remove — pass

    mochi card on http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=7: connected at +2 s, load done at +7 s, 6 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the 
    WAIT ok 11-rect city
    WAIT ok 14-text sent = [sent Madrid]
    WAIT ok 17-text sent = [sent Malmo]
    WAIT ok 20-text sent = [sent Madrid]
    WAIT ok 21-launch: load done
    WAIT ok 22-rect city
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 26-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 30-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one removed
    WAIT ok 31-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 1 under a field
    WAIT ok 32-text state = [city=ma q=(empty) card=(empty) solo=(empty) inputs=2 changes=0 ptr=0 grew=0]
    CHECK ok 33-text-has: state = [city=ma q=(empty) card=(empty) solo=(empty) inputs=2 changes=0 ptr=0 grew=0] holds [changes=0]
    WAIT ok 38-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 39-text state = [city=Malmo q=(empty) card=(empty) solo=(empty) inputs=3 changes=1 ptr=0 grew=0]
    WAIT ok 40-launch: load done
    WAIT ok 41-text forms = [Form data (1)Malmocity · used 1 timeRemoveRemove all form dataRemove all]
    CHECK ok 42-text-lacks: forms = [Form data (1)Malmocity · used 1 timeRemoveRemove all form dataRemove all] lacks [Madrid]

### mochi / site-forms-offer — pass

    mochi card on http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=1: connected at +2 s, load done at +7 s, 6 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the 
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

### mojo / site-forms-offer-close — pass

    mojo card on http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=3: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the j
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
    WAIT ok 53-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (resize)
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

    mojo card on http://192.168.1.245:8077/jihad-form-offer.html?v=5&r=20: connected at +2 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the 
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

### mojo / site-forms-offer-never — pass

    mojo card on http://192.168.1.245:8077/jihad-form-offer.html?v=3&post&r=9: connected at +1 s, load done at +6 s, 7 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (
    WAIT ok 15-rect city
    CHECK ok 17-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 22-line: [jihad-bs] js-console (no source):0:0 logins: a form submitted on http://192.168.1.245:8077/jihad-form-offer.html
    WAIT ok 23-launch: load done
    WAIT ok 24-rect city
    CHECK ok 26-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 28-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 1 under a field
    WAIT ok 31-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    CHECK ok 34-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (146153 bytes) lacks [anzibar]
    CHECK ok 35-file-lacks: /var/log/messages (1488648 bytes) lacks [anzibar]
    WAIT ok 36-text state = [city=zanzibar q=(empty) card=(empty) solo=(empty) inputs=3 changes=1 ptr=0 grew=0]
    WAIT ok 38-launch: load done
    WAIT ok 39-rect city
    CHECK ok 41-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 43-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 1 under a field
    WAIT ok 45-launch: load done
    WAIT ok 46-rect city
    CHECK ok 49-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 51-text state = [city=za q=(empty) card=(empty) solo=(empty) inputs=2 changes=0 ptr=0 grew=0]
    WAIT ok 54-text state = [city=za q=(empty) card=(empty) solo=(empty) inputs=2 changes=1 ptr=0 grew=0]
    WAIT ok 56-launch: load done
    WAIT ok 57-rect city
    CHECK ok 60-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 62-text state = [city=za q=(empty) card=(empty) solo=(empty) inputs=2 changes=0 ptr=0 grew=0]
    WAIT ok 65-text state = [city=za q=(empty) card=(empty) solo=(empty) inputs=2 changes=1 ptr=0 grew=0]
    WAIT ok 67-launch: load done
    WAIT ok 68-text framestate = [192.168.1.245:8077 city=(empty) q=(empty) card=(empty) solo=(empty) inputs=0 changes=0 ptr=0 grew=0]
    CHECK ok 70-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 72-text framestate = [192.168.1.245:8077 city=za q=(empty) card=(empty) solo=(empty) inputs=2 changes=0 ptr=3 grew=0]
    WAIT ok 75-text framestate = [192.168.1.245:8077 city=za q=(empty) card=(empty) solo=(empty) inputs=2 changes=0 ptr=6 grew=0]
    WAIT ok 78-launch: load done
    WAIT ok 79-text framestate = [192.168.1.245:8079 city=(empty) q=(empty) card=(empty) solo=(empty) inputs=0 changes=0 ptr=0 grew=0]
    CHECK ok 81-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 83-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 1 under a field
    WAIT ok 87-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 88-text framestate = [192.168.1.245:8079 city=zanzibar q=(empty) card=(empty) solo=(empty) inputs=3 changes=1 ptr=3 grew=0]
    WAIT ok 90-launch: load done
    WAIT ok 91-rect city
    WAIT ok 93-pref browser.formfill.enable = [false]
    CHECK ok 95-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 97-text state = [city=za q=(empty) card=(empty) solo=(empty) inputs=2 changes=0 ptr=0 grew=0]
    WAIT ok 100-text state = [city=za q=(empty) card=(empty) solo=(empty) inputs=2 changes=1 ptr=0 grew=0]

### mojo / site-forms-offer-remove — pass

    mojo card on http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=7: connected at +1 s, load done at +6 s, 3 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 11-rect city
    WAIT ok 14-text sent = [sent Madrid]
    WAIT ok 17-text sent = [sent Malmo]
    WAIT ok 20-text sent = [sent Madrid]
    WAIT ok 21-launch: load done
    WAIT ok 22-rect city
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 26-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 2 under a field
    WAIT ok 30-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one removed
    WAIT ok 31-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: 1 under a field
    WAIT ok 32-text state = [city=ma q=(empty) card=(empty) solo=(empty) inputs=2 changes=0 ptr=0 grew=0]
    CHECK ok 33-text-has: state = [city=ma q=(empty) card=(empty) solo=(empty) inputs=2 changes=0 ptr=0 grew=0] holds [changes=0]
    WAIT ok 38-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: one taken
    WAIT ok 39-text state = [city=Malmo q=(empty) card=(empty) solo=(empty) inputs=3 changes=1 ptr=0 grew=0]
    WAIT ok 40-launch: load done
    WAIT ok 41-text forms = [Form data (1)Malmocity · used 1 timeRemoveRemove all form dataRemove all]
    CHECK ok 42-text-lacks: forms = [Form data (1)Malmocity · used 1 timeRemoveRemove all form dataRemove all] lacks [Madrid]

### mojo / site-forms-offer — pass

    mojo card on http://192.168.1.245:8077/jihad-form-offer.html?v=3&r=1: connected at +1 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the j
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
    WAIT ok 60-line: [jihad-bs] js-console (no source):0:0 logins: form data offered: the list closed (nothing to offer)
    WAIT ok 61-text state = [city=Bern q=(empty) card=(empty) solo=(empty) inputs=14 changes=2 ptr=0 grew=0]
    CHECK ok 62-text-has: state = [city=Bern q=(empty) card=(empty) solo=(empty) inputs=14 changes=2 ptr=0 grew=0] holds [grew=0]

### enyo / site-forms-offer-kept — pass

    enyo card on http://192.168.1.245:8077/jihad-form-offer.html?v=4&preset=1&r=30: connected at +2 s, load done at +7 s, 4 content frames at +8 s; the GPU path, frames off the main thread (the express la
    WAIT ok 13-rect city
    WAIT ok 15-text sent = [sent Presetville]
    CHECK ok 18-file-lacks: /var/log/messages (930242 bytes) lacks [Presetville]
    WAIT ok 19-launch: load done
    WAIT ok 20-text forms = [Form data (0)Nothing typed into a page's fields is kept.]
    WAIT ok 21-launch: load done
    WAIT ok 22-rect city
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser, or the daemon's editorFocused)
    WAIT ok 26-text state = [city=xPresetville q=Lockedtown card=(empty) solo=(empty) inputs=1 changes=0 ptr=0 grew=0]
    WAIT ok 28-text sent = [sent xPresetville]
    WAIT ok 29-launch: load done
    WAIT ok 30-text forms = [Form data (1)xPresetvillecity · used 1 timeRemoveRemove all form dataRemove all]
    CHECK ok 31-text-lacks: forms = [Form data (1)xPresetvillecity · used 1 timeRemoveRemove all form dataRemove all] lacks [Lockedtown]

### mochi / site-forms-offer-kept — pass

    mochi card on http://192.168.1.245:8077/jihad-form-offer.html?v=4&preset=1&r=30: connected at +2 s, load done at +7 s, 5 content frames at +8 s; the GPU path, frames off the main thread (the express l
    WAIT ok 13-rect city
    WAIT ok 15-text sent = [sent Presetville]
    CHECK ok 18-file-lacks: /var/log/messages (1201301 bytes) lacks [Presetville]
    WAIT ok 19-launch: load done
    WAIT ok 20-text forms = [Form data (0)Nothing typed into a page's fields is kept.]
    WAIT ok 21-launch: load done
    WAIT ok 22-rect city
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mochi, or the daemon's editorFocused)
    WAIT ok 26-text state = [city=xPresetville q=Lockedtown card=(empty) solo=(empty) inputs=1 changes=0 ptr=0 grew=0]
    WAIT ok 28-text sent = [sent xPresetville]
    WAIT ok 29-launch: load done
    WAIT ok 30-text forms = [Form data (1)xPresetvillecity · used 1 timeRemoveRemove all form dataRemove all]
    CHECK ok 31-text-lacks: forms = [Form data (1)xPresetvillecity · used 1 timeRemoveRemove all form dataRemove all] lacks [Lockedtown]

### mojo / site-forms-offer-kept — pass

    mojo card on http://192.168.1.245:8077/jihad-form-offer.html?v=4&preset=1&r=30: connected at +1 s, load done at +6 s, 5 content frames at +6 s; the GPU path, frames off the main thread (the express la
    WAIT ok 13-rect city
    WAIT ok 15-text sent = [sent Presetville]
    CHECK ok 18-file-lacks: /var/log/messages (1441442 bytes) lacks [Presetville]
    WAIT ok 19-launch: load done
    WAIT ok 20-text forms = [Form data (0)Nothing typed into a page's fields is kept.]
    WAIT ok 21-launch: load done
    WAIT ok 22-rect city
    CHECK ok 24-keyboard: the keyboard is up (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 26-text state = [city=xPresetville q=Lockedtown card=(empty) solo=(empty) inputs=1 changes=0 ptr=0 grew=0]
    WAIT ok 28-text sent = [sent xPresetville]
    WAIT ok 29-launch: load done
    WAIT ok 30-text forms = [Form data (1)xPresetvillecity · used 1 timeRemoveRemove all form dataRemove all]
    CHECK ok 31-text-lacks: forms = [Form data (1)xPresetvillecity · used 1 timeRemoveRemove all form dataRemove all] lacks [Lockedtown]

