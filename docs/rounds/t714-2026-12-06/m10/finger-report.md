# Finger suite report — 2026-12-07T08:07:35

Shells: mochi. Scripts: 1. 145 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mochi | links-guard-long | **pass** | 37 ok, 0 failed | app watch (mochi): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history read ok: 0 mailto:, tel: or sms: entries at the start; call state read ok, no call (1 readings); closed at the start: none; still running: none; frames: kept/mochi-links-guard-long-long-tap-word_-screen.jpg | cavekit-email-phone-links.md R7 |

## The device at the end

```
DEVICE ok job-enyo: (18968/859542106) jihad (start) running, process 24446
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (18973/729485067) jihad-mochi (start) running, process 12558
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (18979/483144771) jihad-mojo (start) running, process 3782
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

### mochi / links-guard-long — pass

    mochi card on http://192.168.1.245:8077/jihad-links-guard.html: connected at +2 s, load done at +7 s, 3 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's J
    WAIT ok 31-text state = [ready]
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 154 landed on document y 76)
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
    CHECK ok 56-file: /tmp/jihad-fl-apps/reads.state (138 bytes) holds [email drafts read ok]
    CHECK ok 57-file: /tmp/jihad-fl-apps/reads.state (138 bytes) holds [message drafts read ok]
    CHECK ok 59-file: /tmp/jihad-fl-apps/reads.state (138 bytes) holds [history read ok]
    CHECK ok 60-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 61-file: /tmp/jihad-fl-apps/calls.state (41 bytes) holds [call state read ok]
    CHECK ok 62-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 63-url: load done uri=http://192.168.1.245:8077/jihad-links-guard.html
    WAIT ok 65-line: [jihad-bs] inject title=[jihad-links-guard]
    CHECK ok 67-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (130233 bytes) lacks [loaderr failed=1]
    CHECK ok 70-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (130233 bytes) lacks [createPage -> card]
    CHECK ok 73-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (130233 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 76-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (130233 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 79-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (130233 bytes) lacks [not handed off\|no window to ask for\|no page has the window]
    CHECK ok 82-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (130233 bytes) lacks [zandavel]
    CHECK ok 84-file-lacks: /var/log/messages (2002903 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]

