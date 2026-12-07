# Finger suite report — 2026-12-07T14:07:35

Shells: enyo, mochi. Scripts: 1. 284 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| enyo | links-noapp | **pass** | 61 ok, 0 failed | app watch (enyo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history read ok: 0 mailto:, tel: or sms: entries at the start; bookmarks read ok: 0 mailto:, tel: or sms: bookmarks at the start; thumbnails read ok: 0 at the start; card store read ok: none of the pages'; frames: kept/enyo-links-noapp-noapp-mailto_-screen.jpg, kept/enyo-links-noapp-noapp-tel_-screen.jpg, kept/enyo-links-noapp-noapp-sms_-screen.jpg, kept/enyo-links-noapp-open-mailto_-screen.jpg | cavekit-email-phone-links.md R7 |
| mochi | links-noapp | **pass** | 61 ok, 0 failed | app watch (mochi): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history read ok: 0 mailto:, tel: or sms: entries at the start; bookmarks read ok: 0 mailto:, tel: or sms: bookmarks at the start; thumbnails read ok: 3 at the start; card store read ok: none of the pages; frames: kept/mochi-links-noapp-noapp-mailto_-screen.jpg, kept/mochi-links-noapp-noapp-tel_-screen.jpg, kept/mochi-links-noapp-noapp-sms_-screen.jpg, kept/mochi-links-noapp-open-mailto_-screen.jpg | cavekit-email-phone-links.md R7 |

## The device at the end

```
DEVICE ok job-enyo: (40704/50785748) jihad (start) running, process 25462
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (40712/326801894) jihad-mochi (start) running, process 31791
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (40717/525851671) jihad-mojo (start) running, process 12991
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

### enyo / links-noapp — pass

    enyo card on http://192.168.1.245:8077/jihad-links-ways.html: connected at +3 s, load done at +9 s, 4 content frames at +9 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 25-text state = [ready]
    calibrated (enyo): the page's top on the screen 82 (the table said 82, the tap at y 158 landed on document y 76)
    CHECK ok 27-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 28-still 0,140,756,930
    WAIT ok 31-line: [jihad-bs] notify: test-hook: handoff-refuse (pushed)
    WAIT ok 32-card: the card said [\[test-hook\] armed]
    WAIT ok 34-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    WAIT ok 35-word: the card said [No app on this device opens this link\.]
    CHECK ok 37-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    CHECK ok 39-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    CHECK ok 40-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 0$]
    CHECK ok 41-no-file: no file /tmp/jihad-fl-apps/reads.owed
    WAIT ok 42-still 0,140,756,930
    CHECK ok 43-region-equal: region 0,140-756,930: colours 575 hash 6d49b98e rows 790 uniform 248 light 140-929 blue none = the sample's hash
    WAIT ok 45-line: [jihad-bs] notify: test-hook: handoff-refuse (pushed)
    WAIT ok 46-card: the card said [\[test-hook\] armed]
    WAIT ok 48-line: [jihad-bs] url handed off: tel to com.palm.app.phone
    WAIT ok 49-word: the card said [No app on this device opens this link\.]
    CHECK ok 51-file: /tmp/jihad-fl-apps/com.palm.app.phone.shut (5 bytes) holds [shut]
    CHECK ok 53-file: /tmp/jihad-fl-apps/com.palm.app.phone.shut (5 bytes) holds [shut]
    CHECK ok 54-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 0$]
    CHECK ok 55-no-file: no file /tmp/jihad-fl-apps/reads.owed
    WAIT ok 56-still 0,140,756,930
    CHECK ok 57-region-equal: region 0,140-756,930: colours 575 hash 6d49b98e rows 790 uniform 248 light 140-929 blue none = the sample's hash
    WAIT ok 59-line: [jihad-bs] notify: test-hook: handoff-refuse (pushed)
    WAIT ok 60-card: the card said [\[test-hook\] armed]
    WAIT ok 62-line: [jihad-bs] url handed off: sms to com.palm.app.messaging
    WAIT ok 63-word: the card said [No app on this device opens this link\.]
    CHECK ok 65-file: /tmp/jihad-fl-apps/com.palm.app.messaging.shut (5 bytes) holds [shut]
    CHECK ok 67-file: /tmp/jihad-fl-apps/com.palm.app.messaging.shut (5 bytes) holds [shut]
    CHECK ok 68-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 0$]
    CHECK ok 69-no-file: no file /tmp/jihad-fl-apps/reads.owed
    WAIT ok 70-still 0,140,756,930
    CHECK ok 71-region-equal: region 0,140-756,930: colours 575 hash 6d49b98e rows 790 uniform 248 light 140-929 blue none = the sample's hash
    WAIT ok 73-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 74-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 75-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    CHECK ok 76-quiet-word: no card said No app on this device opens this link\. (since the mark, 3 s more)
    CHECK ok 81-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 82-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 83-text state = [ready]
    WAIT ok 84-still 0,140,756,930
    CHECK ok 85-region-equal: region 0,140-756,930: colours 575 hash 6d49b98e rows 790 uniform 248 light 140-929 blue none = the sample's hash
    CHECK ok 86-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 0$]
    CHECK ok 87-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 0$]
    CHECK ok 88-file: /tmp/jihad-fl-apps/reads.state (350 bytes) holds [email drafts read ok]
    CHECK ok 89-file: /tmp/jihad-fl-apps/reads.state (350 bytes) holds [message drafts read ok]
    CHECK ok 90-file: /tmp/jihad-fl-apps/reads.state (350 bytes) holds [history read ok]
    CHECK ok 92-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 93-file: /tmp/jihad-fl-apps/calls.state (41 bytes) holds [call state read ok]
    CHECK ok 94-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 95-url: load done uri=http://192.168.1.245:8077/jihad-links-ways.html
    WAIT ok 97-line: [jihad-bs] inject title=[jihad-links-ways]
    CHECK ok 98-file-lacks: /var/palm/jihad/enyo/daemon-gpu.log (79874 bytes) lacks [loaderr failed=1]
    CHECK ok 101-file-lacks: /var/palm/jihad/enyo/daemon-gpu.log (79874 bytes) lacks [createPage -> card]
    CHECK ok 104-file-lacks: /var/palm/jihad/enyo/daemon-gpu.log (79874 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 107-file-lacks: /var/palm/jihad/enyo/daemon-gpu.log (79874 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 110-file-lacks: /var/palm/jihad/enyo/daemon-gpu.log (79874 bytes) lacks [not handed off\|no window to ask for\|no page has the window]
    CHECK ok 113-file-lacks: /var/palm/jihad/enyo/daemon-gpu.log (79874 bytes) lacks [zandavel]
    CHECK ok 116-file-lacks: /var/palm/jihad/enyo/daemon-gpu.log (79874 bytes) lacks [312-555-01]
    CHECK ok 119-file-lacks: /var/log/messages (1146391 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 120-file-lacks: /var/log/messages (1146391 bytes) lacks [jihad-browser[a-z-]*: .*312-555-01]

### mochi / links-noapp — pass

    mochi card on http://192.168.1.245:8077/jihad-links-ways.html: connected at +1 s, load done at +7 s, 5 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JI
    WAIT ok 25-text state = [ready]
    calibrated (mochi): the page's top on the screen 78 (the table said 78, the tap at y 154 landed on document y 76)
    CHECK ok 27-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 28-still 0,140,756,930
    WAIT ok 31-line: [jihad-bs] notify: test-hook: handoff-refuse (pushed)
    WAIT ok 32-card: the card said [\[test-hook\] armed]
    WAIT ok 34-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    WAIT ok 35-word: the card said [No app on this device opens this link\.]
    CHECK ok 37-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    CHECK ok 39-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    CHECK ok 40-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 0$]
    CHECK ok 41-no-file: no file /tmp/jihad-fl-apps/reads.owed
    WAIT ok 42-still 0,140,756,930
    CHECK ok 43-region-equal: region 0,140-756,930: colours 516 hash 800a9dd9 rows 790 uniform 252 light 140-929 blue none = the sample's hash
    WAIT ok 45-line: [jihad-bs] notify: test-hook: handoff-refuse (pushed)
    WAIT ok 46-card: the card said [\[test-hook\] armed]
    WAIT ok 48-line: [jihad-bs] url handed off: tel to com.palm.app.phone
    WAIT ok 49-word: the card said [No app on this device opens this link\.]
    CHECK ok 51-file: /tmp/jihad-fl-apps/com.palm.app.phone.shut (5 bytes) holds [shut]
    CHECK ok 53-file: /tmp/jihad-fl-apps/com.palm.app.phone.shut (5 bytes) holds [shut]
    CHECK ok 54-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 0$]
    CHECK ok 55-no-file: no file /tmp/jihad-fl-apps/reads.owed
    WAIT ok 56-still 0,140,756,930
    CHECK ok 57-region-equal: region 0,140-756,930: colours 516 hash 800a9dd9 rows 790 uniform 252 light 140-929 blue none = the sample's hash
    WAIT ok 59-line: [jihad-bs] notify: test-hook: handoff-refuse (pushed)
    WAIT ok 60-card: the card said [\[test-hook\] armed]
    WAIT ok 62-line: [jihad-bs] url handed off: sms to com.palm.app.messaging
    WAIT ok 63-word: the card said [No app on this device opens this link\.]
    CHECK ok 65-file: /tmp/jihad-fl-apps/com.palm.app.messaging.shut (5 bytes) holds [shut]
    CHECK ok 67-file: /tmp/jihad-fl-apps/com.palm.app.messaging.shut (5 bytes) holds [shut]
    CHECK ok 68-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 0$]
    CHECK ok 69-no-file: no file /tmp/jihad-fl-apps/reads.owed
    WAIT ok 70-still 0,140,756,930
    CHECK ok 71-region-equal: region 0,140-756,930: colours 516 hash 800a9dd9 rows 790 uniform 252 light 140-929 blue none = the sample's hash
    WAIT ok 73-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 74-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 75-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    CHECK ok 76-quiet-word: no card said No app on this device opens this link\. (since the mark, 3 s more)
    CHECK ok 81-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 82-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 83-text state = [ready]
    WAIT ok 84-still 0,140,756,930
    CHECK ok 85-region-equal: region 0,140-756,930: colours 516 hash 800a9dd9 rows 790 uniform 252 light 140-929 blue none = the sample's hash
    CHECK ok 86-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 0$]
    CHECK ok 87-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 0$]
    CHECK ok 88-file: /tmp/jihad-fl-apps/reads.state (350 bytes) holds [email drafts read ok]
    CHECK ok 89-file: /tmp/jihad-fl-apps/reads.state (350 bytes) holds [message drafts read ok]
    CHECK ok 91-file: /tmp/jihad-fl-apps/reads.state (350 bytes) holds [history read ok]
    CHECK ok 92-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 93-file: /tmp/jihad-fl-apps/calls.state (41 bytes) holds [call state read ok]
    CHECK ok 94-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 95-url: load done uri=http://192.168.1.245:8077/jihad-links-ways.html
    WAIT ok 97-line: [jihad-bs] inject title=[jihad-links-ways]
    CHECK ok 99-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (76546 bytes) lacks [loaderr failed=1]
    CHECK ok 102-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (76546 bytes) lacks [createPage -> card]
    CHECK ok 105-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (76546 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 108-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (76546 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 111-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (76546 bytes) lacks [not handed off\|no window to ask for\|no page has the window]
    CHECK ok 114-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (76546 bytes) lacks [zandavel]
    CHECK ok 117-file-lacks: /var/palm/jihad/mochi/daemon-gpu.log (76546 bytes) lacks [312-555-01]
    CHECK ok 119-file-lacks: /var/log/messages (1225443 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 120-file-lacks: /var/log/messages (1225443 bytes) lacks [jihad-browser[a-z-]*: .*312-555-01]

