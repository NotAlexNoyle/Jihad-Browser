# Finger suite report — 2026-12-07T06:48:48

Shells: mojo. Scripts: 4. 907 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | links-guard-long | **pass** | 36 ok, 0 failed | app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localStorage, not read here; call state read ok, no call (1 readings); closed at the start: none; still running: none; frames: kept/mojo-links-guard-long-long-tap-word_-screen.jpg | cavekit-email-phone-links.md R7 |
| mojo | links-guard-rate | **fail** | 63 ok, 1 failed | app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localStorage, not read here; call state read ok, no call (1 readings); closed at the start: none; still running: none; frames: kept/mojo-links-guard-rate-68-wait-line_.jpg, kept/mojo-links-guard-rate-window-tap-tel_-screen.jpg | cavekit-email-phone-links.md R7 |
| mojo | links-guard-sandbox | **pass** | 42 ok, 0 failed | app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localStorage, not read here; call state read ok, no call (1 readings); closed at the start: none; still running: none; frames: kept/mojo-links-guard-sandbox-sandbox-popups-mailto_-screen.jpg | cavekit-email-phone-links.md R7 |
| mojo | links-guard-view | **fail** | 71 ok, 17 failed | redirect server: up on :8087 (pid 17542) (mojo) app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localStorage, not read here; call state read ok, no call (1 readings); closed at the start: none; sti; frames: kept/mojo-links-guard-view-43-wait-line_.jpg, kept/mojo-links-guard-view-view-scrolled-mailto_-screen.jpg, kept/mojo-links-guard-view-55-card-scroll_.jpg, kept/mojo-links-guard-view-57-region-equal_.jpg, kept/mojo-links-guard-view-60-card-scroll-min_.jpg, kept/mojo-links-guard-view-64-wait-line_.jpg, kept/mojo-links-guard-view-74-card-scroll-min_.jpg, kept/mojo-links-guard-view-76-region-equal_.jpg, kept/mojo-links-guard-view-88-wait-line_.jpg, kept/mojo-links-guard-view-view-zoomed-sms_-screen.jpg, kept/mojo-links-guard-view-101-region-near_.jpg, kept/mojo-links-guard-view-116-wait-line_.jpg, kept/mojo-links-guard-view-125-wait-content_.jpg, kept/mojo-links-guard-view-126-wait-still_.jpg, kept/mojo-links-guard-view-127-card-scroll_.jpg, kept/mojo-links-guard-view-129-flash-drawn_.jpg, kept/mojo-links-guard-view-130-region-near_.jpg, kept/mojo-links-guard-view-131-region-equal_.jpg, kept/mojo-links-guard-view-view-movie-back_.jpg, kept/mojo-links-guard-view-157-file-lacks_.jpg | cavekit-email-phone-links.md R7 |

## The device at the end

```
DEVICE ok job-enyo: (15002/688040800) jihad (start) running, process 27367
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (15008/896550872) jihad-mochi (start) running, process 6702
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (15014/571375613) jihad-mojo (start) running, process 21619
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
DEVICE ok overall: 3% of /tmp used
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### mojo / links-guard-long — pass

    mojo card on http://192.168.1.245:8077/jihad-links-guard.html: connected at +2 s, load done at +8 s, 1 content frames at +38 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 31-text state = [ready]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 33-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 34-launch: load done
    WAIT ok 35-line: [jihad-bs] url handoff: a mailto: address too long to hand off (past 8 KiB without its body), not told (no tap on this page)
    WAIT ok 36-line: [jihad-bs] navigation to a mailto: address: refused (too long), not loaded
    CHECK ok 37-quiet-word: no card said This link is too long to open\. (since the mark, 5 s more)
    WAIT ok 38-text note = [long: fired]
    WAIT ok 39-launch: load done
    WAIT ok 40-text state = [ready]
    WAIT ok 42-line: [jihad-bs] url handoff: a mailto: address too long to hand off (past 8 KiB without its body), the card told
    WAIT ok 43-word: the card said [This link is too long to open\.]
    CHECK ok 45-quiet: no line handed off for 4 s
    CHECK ok 46-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 0$]
    WAIT ok 47-launch: load done
    WAIT ok 48-text note = [long: armed]
    WAIT ok 49-card-second: load done
    WAIT ok 50-text state = [ready]
    WAIT ok 51-line: [jihad-bs] url handoff: a mailto: address too long to hand off (past 8 KiB without its body), not told (no tap on this page)
    CHECK ok 52-quiet-word: no card said This link is too long to open\. (since the mark, 5 s more)
    CHECK ok 53-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 0$]
    CHECK ok 54-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 0$]
    CHECK ok 55-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 0$]
    CHECK ok 56-file: /tmp/jihad-fl-apps/reads.state (159 bytes) holds [email drafts read ok]
    CHECK ok 57-file: /tmp/jihad-fl-apps/reads.state (159 bytes) holds [message drafts read ok]
    CHECK ok 60-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 61-file: /tmp/jihad-fl-apps/calls.state (41 bytes) holds [call state read ok]
    CHECK ok 62-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 63-url: load done uri=http://192.168.1.245:8077/jihad-links-guard.html
    WAIT ok 65-line: [jihad-bs] inject title=[jihad-links-guard]
    CHECK ok 68-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (133077 bytes) lacks [loaderr failed=1]
    CHECK ok 71-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (133077 bytes) lacks [createPage -> card]
    CHECK ok 74-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (133077 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 77-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (133077 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 80-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (133077 bytes) lacks [not handed off\|no window to ask for\|no page has the window]
    CHECK ok 83-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (133077 bytes) lacks [zandavel]
    CHECK ok 84-file-lacks: /var/log/messages (272311 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]

### mojo / links-guard-rate — fail

    mojo card on http://192.168.1.245:8077/jihad-links-guard.html: connected at +1 s, load done at +7 s, 2 content frames at +37 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 33-text state = [ready]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 35-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 36-launch: load done
    WAIT ok 37-line: [jihad-bs] url handed off: sms to com.palm.app.messaging
    CHECK ok 38-no-file: no file /tmp/jihad-fl-apps/com.palm.app.messaging.shut
    CHECK ok 39-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 1$]
    WAIT ok 40-line: [jihad-bs] url handoff: a tel: address dropped (a page's launches without a tap, one in 3 s)
    WAIT ok 41-line: [jihad-bs] url handoff: a mailto: address dropped (a page's launches without a tap, one in 3 s)
    WAIT ok 42-text note = [burst: 5 of 5]
    CHECK ok 43-quiet: no line handed off for 4 s
    CHECK ok 44-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 0$]
    CHECK ok 45-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 0$]
    CHECK ok 48-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 49-file: /tmp/jihad-fl-apps/com.palm.app.messaging.shut (5 bytes) holds [shut]
    WAIT ok 50-launch: load done
    WAIT ok 51-line: [jihad-bs] url handed off: tel to com.palm.app.phone
    CHECK ok 52-no-file: no file /tmp/jihad-fl-apps/com.palm.app.phone.shut
    CHECK ok 53-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 1$]
    WAIT ok 54-line: [jihad-bs] url handoff: a mailto: address dropped (a page's launches without a tap, one in 3 s)
    WAIT ok 55-line: [jihad-bs] url handoff: a sms: address dropped (a page's launches without a tap, one in 3 s)
    WAIT ok 56-text note = [frames: 20]
    CHECK ok 57-quiet: no line handed off for 4 s
    CHECK ok 58-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 0$]
    CHECK ok 59-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 1$]
    CHECK ok 62-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 63-file: /tmp/jihad-fl-apps/com.palm.app.phone.shut (5 bytes) holds [shut]
    WAIT ok 64-launch: load done
    WAIT ok 65-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 66-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 67-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    CHECK FAIL 68-wait-line: no line url handoff: a tel: address dropped (a page.s launches without a tap, one in 3 s) within the bound
    WAIT ok 69-text note = [refresh: 4 (the last)]
    CHECK ok 70-quiet: no line handed off for 4 s
    CHECK ok 71-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 1$]
    CHECK ok 72-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 1$]
    CHECK ok 75-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 76-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 77-launch: load done
    WAIT ok 78-line: [jihad-bs] url handoff: a mailto: address too long to hand off (past 8 KiB without its body), not told (no tap on this page)
    WAIT ok 79-line: [jihad-bs] url handoff: a sms: address dropped (a page's launches without a tap, one in 3 s)
    WAIT ok 81-line: [jihad-bs] url handed off: tel to com.palm.app.phone
    CHECK ok 82-no-file: no file /tmp/jihad-fl-apps/com.palm.app.phone.shut
    CHECK ok 83-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 2$]
    CHECK ok 88-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 89-file: /tmp/jihad-fl-apps/com.palm.app.phone.shut (5 bytes) holds [shut]
    CHECK ok 90-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    CHECK ok 91-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 1$]
    WAIT ok 92-text state = [ready]
    CHECK ok 93-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [email drafts read ok]
    CHECK ok 94-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [message drafts read ok]
    CHECK ok 97-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 98-file: /tmp/jihad-fl-apps/calls.state (42 bytes) holds [call state read ok]
    CHECK ok 99-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 100-url: load done uri=http://192.168.1.245:8077/jihad-links-guard.html?<8 bytes>
    WAIT ok 102-line: [jihad-bs] inject title=[jihad-links-guard]
    CHECK ok 105-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (194749 bytes) lacks [loaderr failed=1]
    CHECK ok 108-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (194749 bytes) lacks [createPage -> card]
    CHECK ok 111-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (194749 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 114-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (194749 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 117-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (194749 bytes) lacks [not handed off\|no window to ask for\|no page has the window]
    CHECK ok 120-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (194749 bytes) lacks [zandavel]
    CHECK ok 123-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (194749 bytes) lacks [312-555-01]
    CHECK ok 124-file-lacks: /var/log/messages (418051 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 125-file-lacks: /var/log/messages (418051 bytes) lacks [jihad-browser[a-z-]*: .*312-555-01]

### mojo / links-guard-sandbox — pass

    mojo card on http://192.168.1.245:8077/jihad-links-guard.html: connected at +1 s, load done at +6 s, 3 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 30-text state = [ready]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 32-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 33-launch: load done
    WAIT ok 34-line: [jihad-bs] navigation to a sms: address: refused (a sandboxed frame)
    WAIT ok 35-line: [jihad-bs] navigation to a tel: address: refused (a sandboxed frame)
    WAIT ok 36-line: [jihad-bs] window.open of a mailto: address, stopped as a popup: refused (a sandboxed frame), no card
    CHECK ok 37-quiet: no line handed off for 4 s
    CHECK ok 38-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 0$]
    CHECK ok 39-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 0$]
    CHECK ok 40-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 0$]
    WAIT ok 41-still 0,140,756,930
    WAIT ok 44-line: [jihad-bs] navigation to a mailto: address: refused (a sandboxed frame)
    CHECK ok 46-quiet: no line handed off\|window.open:  for 4 s
    CHECK ok 47-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 0$]
    WAIT ok 48-still 0,140,756,930
    CHECK ok 49-region-equal: region 0,140-756,930: colours 223 hash 0215bb8e rows 790 uniform 397 light 140-929 blue none = the sample's hash
    WAIT ok 51-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 52-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 53-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    CHECK ok 58-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 59-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 60-text state = [ready]
    WAIT ok 61-still 0,140,756,930
    CHECK ok 62-region-equal: region 0,140-756,930: colours 223 hash 0215bb8e rows 790 uniform 397 light 140-929 blue none = the sample's hash
    CHECK ok 63-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 0$]
    CHECK ok 64-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 0$]
    CHECK ok 65-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [email drafts read ok]
    CHECK ok 66-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [message drafts read ok]
    CHECK ok 69-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 70-file: /tmp/jihad-fl-apps/calls.state (41 bytes) holds [call state read ok]
    CHECK ok 71-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 72-url: load done uri=http://192.168.1.245:8077/jihad-links-guard.html?<9 bytes>
    WAIT ok 74-line: [jihad-bs] inject title=[jihad-links-guard]
    CHECK ok 77-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (107156 bytes) lacks [loaderr failed=1]
    CHECK ok 80-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (107156 bytes) lacks [createPage -> card]
    CHECK ok 83-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (107156 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 86-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (107156 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 89-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (107156 bytes) lacks [not handed off\|no window to ask for\|no page has the window]
    CHECK ok 92-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (107156 bytes) lacks [zandavel]
    CHECK ok 95-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (107156 bytes) lacks [312-555-01]
    CHECK ok 96-file-lacks: /var/log/messages (479361 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 97-file-lacks: /var/log/messages (479361 bytes) lacks [jihad-browser[a-z-]*: .*312-555-01]

### mojo / links-guard-view — fail

    mojo card on http://192.168.1.245:8077/jihad-links-guard.html?k=view: connected at +1 s, load done at +8 s, 7 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 33-text state = [ready]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 35-zoom: zoom 1.0000 (want 1.0 within 0.05)
    CHECK ok 37-card-scroll: the card's scroll y 1200 (want 1200 within 10); the engine's 1200
    WAIT ok 38-still 0,140,756,930
    WAIT ok 41-line: [jihad-bs] a server's redirect of the page to a mailto: address: handed off, its load ended with no document
    WAIT ok 42-line: [jihad-bs] the load ended in a handoff (a redirect to an app's address): no document, the page stays
    CHECK FAIL 43-wait-line: no line the load ended in a handoff: the page.s view put back as it stood within the bound
    WAIT ok 44-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 45-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 46-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    CHECK ok 51-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 52-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 53-text state = [ready]
    WAIT ok 54-still 0,140,756,930
    CHECK FAIL 55-card-scroll: the card's scroll y 0 (want 1200 within 10); the engine's 0
    CHECK ok 56-zoom: zoom 1.0000 (want 1.0 within 0.05)
    CHECK FAIL 57-region-equal: region 0,140-756,930: colours 359 hash 82ddd3f2 rows 790 uniform 658 light 140-272 blue 473-672, the sample's hash a3f474a8
    WAIT ok 59-still 0,140,756,930
    CHECK FAIL 60-card-scroll-min: the card's scroll y 250 (want at least 1300)
    WAIT ok 63-line: [jihad-bs] a server's redirect of the page to a tel: address: handed off, its load ended with no document
    CHECK FAIL 64-wait-line: no line the load ended in a handoff: the page.s view put back as it stood within the bound
    WAIT ok 65-line: [jihad-bs] url handed off: tel to com.palm.app.phone
    CHECK ok 66-no-file: no file /tmp/jihad-fl-apps/com.palm.app.phone.shut
    CHECK ok 67-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 1$]
    CHECK ok 70-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 71-file: /tmp/jihad-fl-apps/com.palm.app.phone.shut (5 bytes) holds [shut]
    WAIT ok 72-text state = [ready]
    WAIT ok 73-still 0,140,756,930
    CHECK FAIL 74-card-scroll-min: the card's scroll y 0 (want at least 1300)
    CHECK ok 75-zoom: zoom 1.0000 (want 1.0 within 0.05)
    CHECK FAIL 76-region-equal: region 0,140-756,930: colours 359 hash 82ddd3f2 rows 790 uniform 658 light 140-272 blue 473-672, the sample's hash 9618ad6c
    WAIT ok 78-still 0,140,756,930
    WAIT ok 80-zoom
    WAIT ok 81-settled: the card's scroll 140 1394
    CHECK ok 82-zoom-min: zoom 1.5726 (at least 1.3)
    CHECK ok 83-visible: view-sms on the screen at 440,604-723,698 (the reach ends at 1024, keyboard 0)
    WAIT ok 84-still 0,140,756,930
    WAIT ok 87-line: [jihad-bs] a server's redirect of the page to a sms: address: handed off, its load ended with no document
    CHECK FAIL 88-wait-line: no line the load ended in a handoff: the page.s view put back as it stood within the bound
    WAIT ok 89-line: [jihad-bs] url handed off: sms to com.palm.app.messaging
    CHECK ok 90-no-file: no file /tmp/jihad-fl-apps/com.palm.app.messaging.shut
    CHECK ok 91-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 1$]
    CHECK ok 96-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 97-file: /tmp/jihad-fl-apps/com.palm.app.messaging.shut (5 bytes) holds [shut]
    WAIT ok 98-text state = [ready]
    WAIT ok 99-still 0,140,756,930
    CHECK ok 100-zoom-min: zoom 1.5726 (at least 1.3)
    CHECK FAIL 101-region-near: the picture against the sample view3: difference 25.1 (wanted 2 or less)
    WAIT ok 102-launch: load done
    WAIT ok 103-text state = [ready]
    WAIT ok 104-still 0,140,756,930
    CHECK ok 105-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 106-rect movie
    WAIT ok 108-content movie
    WAIT ok 109-still movie
    CHECK ok 110-flash-drawn: drawn: region 420,309-740,547: colours 25 hash e39c80a8 rows 238 uniform 0 light none blue none
    WAIT ok 112-still 0,140,400,930
    WAIT ok 115-line: [jihad-bs] a server's redirect of the page to a mailto: address: handed off, its load ended with no document
    CHECK FAIL 116-wait-line: no line the load ended in a handoff: the page.s view put back as it stood within the bound
    WAIT ok 117-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 118-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 119-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 2$]
    CHECK ok 122-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 123-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 124-text state = [ready]
    CHECK FAIL 125-wait-content: no content in movie within the bound
    CHECK FAIL 126-wait-still: the region movie never held still
    CHECK FAIL 127-card-scroll: the card's scroll y 0 (want 1200 within 10); the engine's 0
    CHECK ok 128-zoom: zoom 1.0000 (want 1.0 within 0.05)
    CHECK FAIL 129-flash-drawn: not drawn: 
    CHECK FAIL 130-region-near: the picture against the sample movie4: difference (none read) (wanted 2 or less)
    CHECK FAIL 131-region-equal: region 0,140-400,930: colours 8 hash df2651e5 rows 790 uniform 790 light 140-272 blue 473-672, the sample's hash bb491983
    CHECK ok 133-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [email drafts read ok]
    CHECK ok 134-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [message drafts read ok]
    CHECK ok 137-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 138-file: /tmp/jihad-fl-apps/calls.state (42 bytes) holds [call state read ok]
    CHECK ok 139-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 140-url: load done uri=http://192.168.1.245:8077/jihad-links-guard.html?<14 bytes>
    WAIT ok 142-line: [jihad-bs] inject title=[jihad-links-guard]
    CHECK ok 145-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (371065 bytes) lacks [loaderr failed=1]
    CHECK ok 148-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (371335 bytes) lacks [createPage -> card]
    CHECK ok 151-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (372136 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 154-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (372457 bytes) lacks [openUrl https\|load done uri=https]
    CHECK FAIL 157-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log holds [not handed off\|no window to ask for\|no page has the window\|its view left as it is]
    CHECK ok 160-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (373442 bytes) lacks [zandavel]
    CHECK ok 163-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (373712 bytes) lacks [312-555-01]
    CHECK ok 164-file-lacks: /var/log/messages (665481 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 165-file-lacks: /var/log/messages (666249 bytes) lacks [jihad-browser[a-z-]*: .*312-555-01]

