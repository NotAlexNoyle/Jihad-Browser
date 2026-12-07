# Finger suite report — 2026-12-07T09:32:57

Shells: enyo. Scripts: 1. 278 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | links-guard-view | **fail** | 90 ok, 1 failed | redirect server: up on :8087 (pid 15362) (enyo) app watch (enyo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history read ok: 0 mailto:, tel: or sms: entries at the start; call state read ok, no call (1 readings); closed at the start: none; still running: none; frames: kept/enyo-links-guard-view-view1-before_.jpg, kept/enyo-links-guard-view-view-scrolled-mailto_-screen.jpg, kept/enyo-links-guard-view-view1-after_.jpg, kept/enyo-links-guard-view-68-tap_.jpg, kept/enyo-links-guard-view-view-zoomed-sms_-screen.jpg, kept/enyo-links-guard-view-view-movie-back_.jpg | cavekit-email-phone-links.md R7 |

## The device at the end

```
DEVICE ok job-enyo: (24220/68081978) jihad (start) running, process 13338
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (24226/658457383) jihad-mochi (start) running, process 1784
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (24232/927186271) jihad-mojo (start) running, process 14548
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

### enyo / links-guard-view — fail

    enyo card on http://192.168.1.245:8077/jihad-links-guard.html?k=view: connected at +2 s, load done at +9 s, 3 content frames at +16 s; the GPU path, frames off the main thread (the express lane) (the 
    WAIT ok 33-text state = [ready]
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 158 landed on document y 76)
    CHECK ok 35-zoom: zoom 1.0000 (want 1.0 within 0.05)
    CHECK ok 37-card-scroll: the card's scroll y 1200 (want 1200 within 10); the engine's 1200
    WAIT ok 38-still 0,140,756,930
    WAIT ok 42-line: [jihad-bs] a server's redirect of the page to a mailto: address: handed off, its load ended with no document
    WAIT ok 43-line: [jihad-bs] the load ended in a handoff (a redirect to an app's address): no document, the page stays
    WAIT ok 44-line: [jihad-bs] the load ended in a handoff: the page's view put back as it stood
    WAIT ok 45-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 46-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 47-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    CHECK ok 52-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 53-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 54-text state = [ready]
    WAIT ok 55-still 0,140,756,930
    CHECK ok 56-card-scroll: the card's scroll y 1200 (want 1200 within 10); the engine's 1200
    CHECK ok 57-zoom: zoom 1.0000 (want 1.0 within 0.05)
    CHECK ok 61-region-near: the picture against the sample view1: difference 0.0 (2 or less)
    WAIT ok 64-settled: the card's scroll 0 1500
    WAIT ok 65-still 0,140,756,930
    CHECK ok 66-card-scroll-min: the card's scroll y 1500 (at least 1300)
    CHECK FAIL 68-tap: the tap on view-tel reached no clickAt
    WAIT ok 69-line: [jihad-bs] a server's redirect of the page to a tel: address: handed off, its load ended with no document
    WAIT ok 70-line: [jihad-bs] the load ended in a handoff: the page's view put back as it stood
    WAIT ok 71-line: [jihad-bs] url handed off: tel to com.palm.app.phone
    CHECK ok 72-no-file: no file /tmp/jihad-fl-apps/com.palm.app.phone.shut
    CHECK ok 73-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 1$]
    CHECK ok 76-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 77-file: /tmp/jihad-fl-apps/com.palm.app.phone.shut (5 bytes) holds [shut]
    WAIT ok 78-text state = [ready]
    WAIT ok 79-still 0,140,756,930
    CHECK ok 80-card-scroll-min: the card's scroll y 1500 (at least 1300)
    CHECK ok 81-zoom: zoom 1.0000 (want 1.0 within 0.05)
    CHECK ok 82-region-equal: region 0,140-756,930: colours 541 hash b88f29e4 rows 790 uniform 564 light none blue 582-681 = the sample's hash
    WAIT ok 84-still 0,140,756,930
    WAIT ok 88-zoom
    WAIT ok 89-settled: the card's scroll 185 1413
    CHECK ok 90-zoom-min: zoom 1.5658 (at least 1.3)
    CHECK ok 91-visible: view-sms on the screen at 368,625-650,719 (the reach ends at 1024, keyboard 0)
    WAIT ok 92-still 0,140,756,930
    WAIT ok 95-line: [jihad-bs] a server's redirect of the page to a sms: address: handed off, its load ended with no document
    WAIT ok 96-line: [jihad-bs] the load ended in a handoff: the page's view put back as it stood
    WAIT ok 97-line: [jihad-bs] url handed off: sms to com.palm.app.messaging
    CHECK ok 98-no-file: no file /tmp/jihad-fl-apps/com.palm.app.messaging.shut
    CHECK ok 99-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 1$]
    CHECK ok 104-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 105-file: /tmp/jihad-fl-apps/com.palm.app.messaging.shut (5 bytes) holds [shut]
    WAIT ok 106-text state = [ready]
    WAIT ok 107-still 0,140,756,930
    CHECK ok 108-zoom-min: zoom 1.5658 (at least 1.3)
    CHECK ok 109-region-near: the picture against the sample view3: difference 0.2 (2 or less)
    WAIT ok 110-launch: load done
    WAIT ok 111-text state = [ready]
    WAIT ok 112-still 0,140,756,930
    CHECK ok 113-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 114-rect movie
    WAIT ok 116-content movie
    WAIT ok 117-still movie
    CHECK ok 118-flash-drawn: drawn: region 420,363-740,601: colours 25 hash e39c80a8 rows 238 uniform 0 light none blue none
    WAIT ok 120-still 0,140,400,930
    WAIT ok 123-line: [jihad-bs] a server's redirect of the page to a mailto: address: handed off, its load ended with no document
    WAIT ok 124-line: [jihad-bs] the load ended in a handoff: the page's view put back as it stood
    WAIT ok 125-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 126-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 127-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 2$]
    CHECK ok 130-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 131-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 132-text state = [ready]
    WAIT ok 133-content movie
    WAIT ok 134-still movie
    CHECK ok 135-card-scroll: the card's scroll y 1200 (want 1200 within 10); the engine's 1200
    CHECK ok 136-zoom: zoom 1.0000 (want 1.0 within 0.05)
    CHECK ok 137-flash-drawn: drawn: region 420,363-740,601: colours 25 hash e39c80a8 rows 238 uniform 0 light none blue none
    CHECK ok 138-region-near: the picture against the sample movie4: difference 0.0 (2 or less)
    CHECK ok 139-region-equal: region 0,140-400,930: colours 138 hash 2a3f1583 rows 790 uniform 666 light none blue 140-929 = the sample's hash
    CHECK ok 141-file: /tmp/jihad-fl-apps/reads.state (176 bytes) holds [email drafts read ok]
    CHECK ok 142-file: /tmp/jihad-fl-apps/reads.state (176 bytes) holds [message drafts read ok]
    CHECK ok 143-file: /tmp/jihad-fl-apps/reads.state (176 bytes) holds [history read ok]
    CHECK ok 145-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 146-file: /tmp/jihad-fl-apps/calls.state (41 bytes) holds [call state read ok]
    CHECK ok 147-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 148-url: load done uri=http://192.168.1.245:8077/jihad-links-guard.html?<14 bytes>
    WAIT ok 150-line: [jihad-bs] inject title=[jihad-links-guard]
    CHECK ok 151-file-lacks: /var/palm/jihad/enyo/daemon-gpu.log (197227 bytes) lacks [loaderr failed=1]
    CHECK ok 154-file-lacks: /var/palm/jihad/enyo/daemon-gpu.log (197227 bytes) lacks [createPage -> card]
    CHECK ok 157-file-lacks: /var/palm/jihad/enyo/daemon-gpu.log (197399 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 160-file-lacks: /var/palm/jihad/enyo/daemon-gpu.log (198153 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 163-file-lacks: /var/palm/jihad/enyo/daemon-gpu.log (198153 bytes) lacks [not handed off\|no window to ask for\|no page has the window\|its view left as it is]
    CHECK ok 166-file-lacks: /var/palm/jihad/enyo/daemon-gpu.log (198153 bytes) lacks [zandavel]
    CHECK ok 169-file-lacks: /var/palm/jihad/enyo/daemon-gpu.log (198153 bytes) lacks [312-555-01]
    CHECK ok 172-file-lacks: /var/log/messages (1067588 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 173-file-lacks: /var/log/messages (1067588 bytes) lacks [jihad-browser[a-z-]*: .*312-555-01]

