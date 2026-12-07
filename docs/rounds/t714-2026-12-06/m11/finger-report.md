# Finger suite report — 2026-12-07T08:26:49

Shells: mojo. Scripts: 2. 415 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | links-guard-rate | **pass** | 63 ok, 0 failed | app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localStorage, not read here; call state read ok, no call (1 readings); closed at the start: none; still running: none; frames: kept/mojo-links-guard-rate-window-tap-tel_-screen.jpg | cavekit-email-phone-links.md R7 |
| mojo | links-guard-view | **fail** | 87 ok, 1 failed | redirect server: up on :8087 (pid 31977) (mojo) app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localStorage, not read here; call state read ok, no call (1 readings); closed at the start: none; sti; frames: kept/mojo-links-guard-view-view1-before_.jpg, kept/mojo-links-guard-view-view-scrolled-mailto_-screen.jpg, kept/mojo-links-guard-view-view1-after_.jpg, kept/mojo-links-guard-view-59-region-equal_.jpg, kept/mojo-links-guard-view-view-zoomed-sms_-screen.jpg, kept/mojo-links-guard-view-view-movie-back_.jpg | cavekit-email-phone-links.md R7 |

## The device at the end

```
DEVICE ok job-enyo: (20392/180772349) jihad (start) running, process 6266
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (20397/601296051) jihad-mochi (start) running, process 26323
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (20403/918060346) jihad-mojo (start) running, process 13462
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

### mojo / links-guard-rate — pass

    mojo card on http://192.168.1.245:8077/jihad-links-guard.html: connected at +1 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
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
    WAIT ok 72-text note = [refresh: 4 (the last)]
    CHECK ok 73-quiet: no line handed off for 4 s
    CHECK ok 74-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 1$]
    CHECK ok 75-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 1$]
    CHECK ok 78-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 79-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 80-launch: load done
    WAIT ok 81-line: [jihad-bs] url handoff: a mailto: address too long to hand off (past 8 KiB without its body), not told (no tap on this page)
    WAIT ok 82-line: [jihad-bs] url handoff: a sms: address dropped (a page's launches without a tap, one in 3 s)
    WAIT ok 84-line: [jihad-bs] url handed off: tel to com.palm.app.phone
    CHECK ok 85-no-file: no file /tmp/jihad-fl-apps/com.palm.app.phone.shut
    CHECK ok 86-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 2$]
    CHECK ok 91-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 92-file: /tmp/jihad-fl-apps/com.palm.app.phone.shut (5 bytes) holds [shut]
    CHECK ok 93-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    CHECK ok 94-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 1$]
    WAIT ok 95-text state = [ready]
    CHECK ok 96-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [email drafts read ok]
    CHECK ok 97-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [message drafts read ok]
    CHECK ok 100-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 101-file: /tmp/jihad-fl-apps/calls.state (41 bytes) holds [call state read ok]
    CHECK ok 102-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 103-url: load done uri=http://192.168.1.245:8077/jihad-links-guard.html?<8 bytes>
    WAIT ok 105-line: [jihad-bs] inject title=[jihad-links-guard]
    CHECK ok 108-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (173459 bytes) lacks [loaderr failed=1]
    CHECK ok 111-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (173459 bytes) lacks [createPage -> card]
    CHECK ok 114-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (173459 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 117-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (173459 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 120-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (173459 bytes) lacks [not handed off\|no window to ask for\|no page has the window]
    CHECK ok 123-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (173459 bytes) lacks [zandavel]
    CHECK ok 126-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (173459 bytes) lacks [312-555-01]
    CHECK ok 127-file-lacks: /var/log/messages (814174 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 128-file-lacks: /var/log/messages (815314 bytes) lacks [jihad-browser[a-z-]*: .*312-555-01]

### mojo / links-guard-view — fail

    mojo card on http://192.168.1.245:8077/jihad-links-guard.html?k=view: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the j
    WAIT ok 33-text state = [ready]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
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
    CHECK FAIL 59-region-equal: region 0,140-756,930: colours 569 hash 7f79cf7b rows 790 uniform 555 light none blue 828-927, the sample's hash a3f474a8
    WAIT ok 61-still 0,140,756,930
    CHECK ok 62-card-scroll-min: the card's scroll y 1495 (at least 1300)
    WAIT ok 65-line: [jihad-bs] a server's redirect of the page to a tel: address: handed off, its load ended with no document
    WAIT ok 66-line: [jihad-bs] the load ended in a handoff: the page's view put back as it stood
    WAIT ok 67-line: [jihad-bs] url handed off: tel to com.palm.app.phone
    CHECK ok 68-no-file: no file /tmp/jihad-fl-apps/com.palm.app.phone.shut
    CHECK ok 69-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 1$]
    CHECK ok 72-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 73-file: /tmp/jihad-fl-apps/com.palm.app.phone.shut (5 bytes) holds [shut]
    WAIT ok 74-text state = [ready]
    WAIT ok 75-still 0,140,756,930
    CHECK ok 76-card-scroll-min: the card's scroll y 1495 (at least 1300)
    CHECK ok 77-zoom: zoom 1.0000 (want 1.0 within 0.05)
    CHECK ok 78-region-equal: region 0,140-756,930: colours 542 hash 50402fb4 rows 790 uniform 556 light none blue 533-632 = the sample's hash
    WAIT ok 80-still 0,140,756,930
    WAIT ok 84-zoom
    WAIT ok 85-settled: the card's scroll 185 1433
    CHECK ok 86-zoom-min: zoom 1.5668 (at least 1.3)
    CHECK ok 87-visible: view-sms on the screen at 368,540-650,634 (the reach ends at 1024, keyboard 0)
    WAIT ok 88-still 0,140,756,930
    WAIT ok 91-line: [jihad-bs] a server's redirect of the page to a sms: address: handed off, its load ended with no document
    WAIT ok 92-line: [jihad-bs] the load ended in a handoff: the page's view put back as it stood
    WAIT ok 93-line: [jihad-bs] url handed off: sms to com.palm.app.messaging
    CHECK ok 94-no-file: no file /tmp/jihad-fl-apps/com.palm.app.messaging.shut
    CHECK ok 95-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 1$]
    CHECK ok 100-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 101-file: /tmp/jihad-fl-apps/com.palm.app.messaging.shut (5 bytes) holds [shut]
    WAIT ok 102-text state = [ready]
    WAIT ok 103-still 0,140,756,930
    CHECK ok 104-zoom-min: zoom 1.5668 (at least 1.3)
    CHECK ok 105-region-near: the picture against the sample view3: difference 0.0 (2 or less)
    WAIT ok 106-launch: load done
    WAIT ok 107-text state = [ready]
    WAIT ok 108-still 0,140,756,930
    CHECK ok 109-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 110-rect movie
    WAIT ok 112-content movie
    WAIT ok 113-still movie
    CHECK ok 114-flash-drawn: drawn: region 420,309-740,547: colours 25 hash e39c80a8 rows 238 uniform 0 light none blue none
    WAIT ok 116-still 0,140,400,930
    WAIT ok 119-line: [jihad-bs] a server's redirect of the page to a mailto: address: handed off, its load ended with no document
    WAIT ok 120-line: [jihad-bs] the load ended in a handoff: the page's view put back as it stood
    WAIT ok 121-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 122-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 123-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 2$]
    CHECK ok 126-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 127-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 128-text state = [ready]
    WAIT ok 129-content movie
    WAIT ok 130-still movie
    CHECK ok 131-card-scroll: the card's scroll y 1200 (want 1200 within 10); the engine's 1200
    CHECK ok 132-zoom: zoom 1.0000 (want 1.0 within 0.05)
    CHECK ok 133-flash-drawn: drawn: region 420,309-740,547: colours 25 hash e39c80a8 rows 238 uniform 0 light none blue none
    CHECK ok 134-region-near: the picture against the sample movie4: difference 0.0 (2 or less)
    CHECK ok 135-region-equal: region 0,140-400,930: colours 137 hash bb491983 rows 790 uniform 667 light none blue 828-927 = the sample's hash
    CHECK ok 137-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [email drafts read ok]
    CHECK ok 138-file: /tmp/jihad-fl-apps/reads.state (193 bytes) holds [message drafts read ok]
    CHECK ok 141-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 142-file: /tmp/jihad-fl-apps/calls.state (41 bytes) holds [call state read ok]
    CHECK ok 143-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 144-url: load done uri=http://192.168.1.245:8077/jihad-links-guard.html?<14 bytes>
    WAIT ok 146-line: [jihad-bs] inject title=[jihad-links-guard]
    CHECK ok 149-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (196359 bytes) lacks [loaderr failed=1]
    CHECK ok 152-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (196359 bytes) lacks [createPage -> card]
    CHECK ok 155-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (196359 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 158-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (196359 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 161-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (196359 bytes) lacks [not handed off\|no window to ask for\|no page has the window\|its view left as it is]
    CHECK ok 164-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (196359 bytes) lacks [zandavel]
    CHECK ok 167-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (196495 bytes) lacks [312-555-01]
    CHECK ok 168-file-lacks: /var/log/messages (971942 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 169-file-lacks: /var/log/messages (971942 bytes) lacks [jihad-browser[a-z-]*: .*312-555-01]

