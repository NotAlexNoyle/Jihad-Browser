# Finger suite report — 2026-12-07T07:24:20

Shells: enyo. Scripts: 1. 203 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | links-guard-rate | **fail** | 64 ok, 1 failed | app watch (enyo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history read ok: 0 mailto:, tel: or sms: entries at the start; call state read ok, no call (1 readings); closed at the start: none; still running: none; frames: kept/enyo-links-guard-rate-68-wait-line_.jpg, kept/enyo-links-guard-rate-window-tap-tel_-screen.jpg | cavekit-email-phone-links.md R7 |

## The device at the end

```
DEVICE ok job-enyo: (16431/604690153) jihad (start) running, process 9484
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (16437/42263485) jihad-mochi (start) running, process 26415
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (16443/132298892) jihad-mojo (start) running, process 27478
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
DEVICE ok wallpaper: as the run found it
```

## Every test's lines

### enyo / links-guard-rate — fail

    enyo card on http://192.168.1.245:8077/jihad-links-guard.html: connected at +2 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 33-text state = [ready]
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 158 landed on document y 76)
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
    CHECK ok 93-file: /tmp/jihad-fl-apps/reads.state (176 bytes) holds [email drafts read ok]
    CHECK ok 94-file: /tmp/jihad-fl-apps/reads.state (176 bytes) holds [message drafts read ok]
    CHECK ok 95-file: /tmp/jihad-fl-apps/reads.state (176 bytes) holds [history read ok]
    CHECK ok 97-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 98-file: /tmp/jihad-fl-apps/calls.state (42 bytes) holds [call state read ok]
    CHECK ok 99-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 100-url: load done uri=http://192.168.1.245:8077/jihad-links-guard.html?<8 bytes>
    WAIT ok 102-line: [jihad-bs] inject title=[jihad-links-guard]
    CHECK ok 103-file-lacks: /var/palm/jihad/enyo/daemon-gpu.log (170147 bytes) lacks [loaderr failed=1]
    CHECK ok 106-file-lacks: /var/palm/jihad/enyo/daemon-gpu.log (170147 bytes) lacks [createPage -> card]
    CHECK ok 109-file-lacks: /var/palm/jihad/enyo/daemon-gpu.log (170147 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 112-file-lacks: /var/palm/jihad/enyo/daemon-gpu.log (170147 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 115-file-lacks: /var/palm/jihad/enyo/daemon-gpu.log (170147 bytes) lacks [not handed off\|no window to ask for\|no page has the window]
    CHECK ok 118-file-lacks: /var/palm/jihad/enyo/daemon-gpu.log (170147 bytes) lacks [zandavel]
    CHECK ok 121-file-lacks: /var/palm/jihad/enyo/daemon-gpu.log (170147 bytes) lacks [312-555-01]
    CHECK ok 124-file-lacks: /var/log/messages (1862392 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 125-file-lacks: /var/log/messages (1862392 bytes) lacks [jihad-browser[a-z-]*: .*312-555-01]

