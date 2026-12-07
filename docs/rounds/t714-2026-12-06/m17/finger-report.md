# Finger suite report — 2026-12-07T12:11:20

Shells: mojo. Scripts: 5. 717 s.

| shell | test | verdict | checks | evidence | kit |
|---|---|---|---|---|---|
| mojo | links-menu-events | **pass** | 63 ok, 0 failed | app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localStorage, read as the card store; bookmarks not read: Mojo keeps its bookmarks in the card's localStorage, read as the card store; thumbnails rea; frames: kept/mojo-links-menu-events-listen-mail-menu_-screen.jpg, kept/mojo-links-menu-events-listen-tel-menu_-screen.jpg, kept/mojo-links-menu-events-listen-sms-menu_-screen.jpg | cavekit-email-phone-links.md R7 |
| mojo | links-menu-image | **pass** | 25 ok, 0 failed | WAIT ok 83-word: the card said [Image address copied]; frames: kept/mojo-links-menu-image-mail-image-menu_-screen.jpg, kept/mojo-links-menu-image-tel-image-menu_-screen.jpg, kept/mojo-links-menu-image-sms-image-menu_-screen.jpg | cavekit-email-phone-links.md R7 |
| mojo | links-menu-long | **pass** | 45 ok, 0 failed | app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localStorage, read as the card store; bookmarks not read: Mojo keeps its bookmarks in the card's localStorage, read as the card store; thumbnails rea; frames: kept/mojo-links-menu-long-long-mail-menu_-screen.jpg, kept/mojo-links-menu-long-long-mail-word_-screen.jpg, kept/mojo-links-menu-long-long-mail-tap-app_-screen.jpg | cavekit-email-phone-links.md R1 |
| mojo | links-menu-open | **pass** | 45 ok, 0 failed | app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localStorage, read as the card store; bookmarks not read: Mojo keeps its bookmarks in the card's localStorage, read as the card store; thumbnails rea; frames: kept/mojo-links-menu-open-menu-mail_-screen.jpg, kept/mojo-links-menu-open-menu-mail-app_-screen.jpg, kept/mojo-links-menu-open-menu-tel_-screen.jpg, kept/mojo-links-menu-open-menu-tel-app_-screen.jpg, kept/mojo-links-menu-open-menu-sms_-screen.jpg, kept/mojo-links-menu-open-menu-sms-app_-screen.jpg | cavekit-email-phone-links.md R1 |
| mojo | links-way-tap-phone | **pass** | 35 ok, 0 failed | app watch (mojo): email drafts read ok: 0 at the start; message drafts read ok: 0 at the start; history not read: Mojo keeps its history in the card's localStorage, read as the card store; bookmarks not read: Mojo keeps its bookmarks in the card's localStorage, read as the card store; thumbnails rea; frames: kept/mojo-links-way-tap-phone-tap-tel_-screen.jpg, kept/mojo-links-way-tap-phone-tap-sms_-screen.jpg | cavekit-email-phone-links.md R6 |

## The device at the end

```
DEVICE ok job-enyo: (34164/705694125) jihad (start) running, process 26082
DEVICE ok daemons-enyo: one daemon
DEVICE ok hand-daemon-enyo: none
DEVICE ok hooks-enyo: none
DEVICE ok adapter-gates-enyo: none
DEVICE ok proxy-enyo: network.proxy.type unset
DEVICE ok history-enyo: browser.sessionhistory.max_entries the default
DEVICE ok cards-enyo: none
DEVICE ok audio-lib-enyo: the device's own
DEVICE ok look-enyo: {"returnValue":true,"theme":null}
DEVICE ok job-mochi: (34170/429392939) jihad-mochi (start) running, process 28224
DEVICE ok daemons-mochi: one daemon
DEVICE ok hand-daemon-mochi: none
DEVICE ok hooks-mochi: none
DEVICE ok adapter-gates-mochi: none
DEVICE ok proxy-mochi: network.proxy.type unset
DEVICE ok history-mochi: browser.sessionhistory.max_entries the default
DEVICE ok cards-mochi: none
DEVICE ok audio-lib-mochi: the device's own
DEVICE ok look-mochi: {"returnValue":true,"theme":null}
DEVICE ok job-mojo: (34175/594013975) jihad-mojo (start) running, process 29965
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

### mojo / links-menu-events — pass

    mojo card on http://192.168.1.245:8077/jihad-links-menu.html?listen=1: connected at +1 s, load done at +6 s, 1 content frames at +36 s; the GPU path, frames off the main thread (the express lane) (the
    WAIT ok 38-text state = [ready]
    WAIT ok 39-text note = [events 0 | copies 0 of 0 | clipboard api absent]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 41-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 43-line: [jihad-bs] js-console (no source):0:0 page: hold: the page left its contextmenu event alone, the card's menu for the link or image
    CHECK ok 44-quiet: no line clickAt x= for 2 s
    WAIT ok 51-word: the card said [Email address copied]
    CHECK ok 53-probe-has: the probe's answer holds [events same]
    CHECK ok 54-probe-has: the probe's answer holds [copied same]
    CHECK ok 55-clipboard: the system clipboard holds [hold.zandavel@example.com]
    CHECK ok 57-clipboard: the system clipboard holds [hold.zandavel@example.com]
    CHECK ok 58-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 60-line: [jihad-bs] js-console (no source):0:0 page: hold: the page left its contextmenu event alone, the card's menu for the link or image
    CHECK ok 61-quiet: no line clickAt x= for 2 s
    CHECK ok 67-quiet: no line clickAt x= for 3 s
    CHECK ok 68-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 70-probe-has: the probe's answer holds [events same]
    CHECK ok 71-probe-has: the probe's answer holds [copied same]
    CHECK ok 72-clipboard: the system clipboard holds [before-the-mail-open]
    CHECK ok 75-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 76-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    CHECK ok 77-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    WAIT ok 78-text state = [ready]
    WAIT ok 80-line: [jihad-bs] js-console (no source):0:0 page: hold: the page left its contextmenu event alone, the card's menu for the link or image
    CHECK ok 81-quiet: no line clickAt x= for 2 s
    WAIT ok 88-word: the card said [Phone number copied]
    CHECK ok 90-probe-has: the probe's answer holds [events same]
    CHECK ok 91-probe-has: the probe's answer holds [copied same]
    CHECK ok 92-clipboard: the system clipboard holds [+1-312-555-0194]
    CHECK ok 94-clipboard: the system clipboard holds [+1-312-555-0194]
    CHECK ok 95-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 97-line: [jihad-bs] js-console (no source):0:0 page: hold: the page left its contextmenu event alone, the card's menu for the link or image
    CHECK ok 98-quiet: no line clickAt x= for 2 s
    CHECK ok 104-quiet: no line clickAt x= for 3 s
    CHECK ok 105-no-file: no file /tmp/jihad-fl-apps/com.palm.app.phone.shut
    CHECK ok 107-probe-has: the probe's answer holds [events same]
    CHECK ok 108-probe-has: the probe's answer holds [copied same]
    CHECK ok 109-clipboard: the system clipboard holds [before-the-tel-open]
    CHECK ok 112-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 113-file: /tmp/jihad-fl-apps/com.palm.app.phone.shut (5 bytes) holds [shut]
    CHECK ok 114-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 1$]
    WAIT ok 115-text state = [ready]
    WAIT ok 117-line: [jihad-bs] js-console (no source):0:0 page: hold: the page left its contextmenu event alone, the card's menu for the link or image
    CHECK ok 118-quiet: no line clickAt x= for 2 s
    WAIT ok 125-word: the card said [Phone number copied]
    CHECK ok 127-probe-has: the probe's answer holds [events same]
    CHECK ok 128-probe-has: the probe's answer holds [copied same]
    CHECK ok 129-clipboard: the system clipboard holds [+1-312-555-0195]
    CHECK ok 131-clipboard: the system clipboard holds [+1-312-555-0195]
    CHECK ok 132-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 134-line: [jihad-bs] js-console (no source):0:0 page: hold: the page left its contextmenu event alone, the card's menu for the link or image
    CHECK ok 135-quiet: no line clickAt x= for 2 s
    CHECK ok 141-quiet: no line clickAt x= for 3 s
    CHECK ok 142-no-file: no file /tmp/jihad-fl-apps/com.palm.app.messaging.shut
    CHECK ok 144-probe-has: the probe's answer holds [events same]
    CHECK ok 145-probe-has: the probe's answer holds [copied same]
    CHECK ok 146-clipboard: the system clipboard holds [before-the-sms-open]
    CHECK ok 149-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 150-file: /tmp/jihad-fl-apps/com.palm.app.messaging.shut (5 bytes) holds [shut]
    CHECK ok 151-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 1$]
    WAIT ok 152-text state = [ready]
    CHECK ok 153-file: /tmp/jihad-fl-apps/calls.state (41 bytes) holds [call state read ok]
    CHECK ok 154-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 155-no-file: no file /tmp/jihad-fl-apps/new-*

### mojo / links-menu-image — pass

    mojo card on http://192.168.1.245:8077/jihad-links.html: connected at +1 s, load done at +7 s, 11 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIHAD_G
    WAIT ok 19-text state = [loaded]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 21-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 29-word: the card said [Email address copied]
    CHECK ok 30-clipboard: the system clipboard holds [gail.quillon@example.com]
    CHECK ok 31-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 38-line: [jihad-bs] imageInfo q=7: an image (2x2 image/png)
    CHECK ok 39-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-plain-ok.png]
    WAIT ok 40-word: the card said [Image address copied]
    CHECK ok 41-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 49-word: the card said [Phone number copied]
    CHECK ok 50-clipboard: the system clipboard holds [+1-212-555-0150]
    CHECK ok 51-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 58-line: [jihad-bs] imageInfo q=14: an image (200x150 image/svg+xml)
    CHECK ok 59-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-im-a.svg]
    WAIT ok 60-word: the card said [Image address copied]
    CHECK ok 61-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 62-launch: load done
    WAIT ok 63-text state = [loaded]
    WAIT ok 64-rect sms-img
    WAIT ok 72-word: the card said [Phone number copied]
    CHECK ok 73-clipboard: the system clipboard holds [+1-212-555-0152]
    CHECK ok 74-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 81-line: [jihad-bs] imageInfo q=21: an image (2x2 image/png)
    CHECK ok 82-clipboard: the system clipboard holds [http://192.168.1.245:8077/jihad-plain-ok.png]
    WAIT ok 83-word: the card said [Image address copied]

### mojo / links-menu-long — pass

    mojo card on http://192.168.1.245:8077/jihad-links-menu.html: connected at +1 s, load done at +7 s, 3 content frames at +7 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 25-text state = [ready]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 27-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 28-still 0,140,756,930
    WAIT ok 36-word: the card said [This link is too long to open from here; tap the link instead\.]
    CHECK ok 38-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 0$]
    CHECK ok 40-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 0$]
    CHECK ok 41-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    CHECK ok 42-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 48-word: the card said [This link is too long to open from here; tap the link instead\.]
    CHECK ok 49-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 0$]
    CHECK ok 51-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 0$]
    CHECK ok 52-file: /tmp/jihad-fl-apps/com.palm.app.phone.shut (5 bytes) holds [shut]
    CHECK ok 53-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 59-word: the card said [This link is too long to open from here; tap the link instead\.]
    CHECK ok 60-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 0$]
    CHECK ok 62-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 0$]
    CHECK ok 63-file: /tmp/jihad-fl-apps/com.palm.app.messaging.shut (5 bytes) holds [shut]
    CHECK ok 64-keyboard: the keyboard is down (the window server's last IME line for net.riverstonerelay.jihad-browser-mojo, or the daemon's editorFocused)
    WAIT ok 65-still 0,140,756,930
    CHECK ok 66-region-equal: region 0,140-756,930: colours 215 hash 0f623403 rows 790 uniform 400 light 140-929 blue none = the sample's hash
    WAIT ok 68-line: [jihad-bs] url handed off: mailto to com.palm.app.email
    CHECK ok 69-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 70-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    CHECK ok 75-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 76-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    WAIT ok 77-text state = [ready]
    WAIT ok 78-still 0,140,756,930
    CHECK ok 79-region-equal: region 0,140-756,930: colours 215 hash 0f623403 rows 790 uniform 400 light 140-929 blue none = the sample's hash
    CHECK ok 80-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 0$]
    CHECK ok 81-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 0$]
    CHECK ok 82-file: /tmp/jihad-fl-apps/reads.state (402 bytes) holds [email drafts read ok]
    CHECK ok 83-file: /tmp/jihad-fl-apps/reads.state (402 bytes) holds [message drafts read ok]
    CHECK ok 88-file: /tmp/jihad-fl-apps/reads.state (402 bytes) holds [thumbnails read ok]
    CHECK ok 89-file: /tmp/jihad-fl-apps/reads.state (402 bytes) holds [card store read ok]
    CHECK ok 90-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 91-file: /tmp/jihad-fl-apps/calls.state (41 bytes) holds [call state read ok]
    CHECK ok 92-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 93-url: load done uri=http://192.168.1.245:8077/jihad-links-menu.html
    WAIT ok 95-line: [jihad-bs] inject title=[jihad-links-menu]
    CHECK ok 98-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (78597 bytes) lacks [loaderr failed=1]
    CHECK ok 101-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (78597 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 104-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (78597 bytes) lacks [zandavel]
    CHECK ok 107-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (78597 bytes) lacks [312-555-01]
    CHECK ok 108-file-lacks: /var/log/messages (49599 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 109-file-lacks: /var/log/messages (49599 bytes) lacks [jihad-browser[a-z-]*: .*312-555-01]

### mojo / links-menu-open — pass

    mojo card on http://192.168.1.245:8077/jihad-links-menu.html: connected at +1 s, load done at +6 s, 4 content frames at +6 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 31-text state = [ready]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 33-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 34-still 0,140,756,930
    CHECK ok 42-no-file: no file /tmp/jihad-fl-apps/com.palm.app.email.shut
    CHECK ok 47-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 48-file: /tmp/jihad-fl-apps/com.palm.app.email.shut (5 bytes) holds [shut]
    CHECK ok 49-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    WAIT ok 50-text state = [ready]
    WAIT ok 51-still 0,140,756,930
    CHECK ok 52-region-equal: region 0,140-756,930: colours 215 hash 0f623403 rows 790 uniform 400 light 140-929 blue none = the sample's hash
    CHECK ok 59-no-file: no file /tmp/jihad-fl-apps/com.palm.app.phone.shut
    CHECK ok 64-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 65-file: /tmp/jihad-fl-apps/com.palm.app.phone.shut (5 bytes) holds [shut]
    CHECK ok 66-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 1$]
    WAIT ok 67-text state = [ready]
    WAIT ok 68-still 0,140,756,930
    CHECK ok 69-region-equal: region 0,140-756,930: colours 215 hash 0f623403 rows 790 uniform 400 light 140-929 blue none = the sample's hash
    CHECK ok 76-no-file: no file /tmp/jihad-fl-apps/com.palm.app.messaging.shut
    CHECK ok 81-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 82-file: /tmp/jihad-fl-apps/com.palm.app.messaging.shut (5 bytes) holds [shut]
    CHECK ok 83-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 1$]
    WAIT ok 84-text state = [ready]
    WAIT ok 85-still 0,140,756,930
    CHECK ok 86-region-equal: region 0,140-756,930: colours 215 hash 0f623403 rows 790 uniform 400 light 140-929 blue none = the sample's hash
    CHECK ok 88-hit: clickAt 581,76 inside calib at 430,56 300x40
    CHECK ok 89-file: /tmp/jihad-fl-apps/com.palm.app.email.opened (9 bytes) holds [^opened 1$]
    CHECK ok 90-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 1$]
    CHECK ok 91-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 1$]
    CHECK ok 92-file: /tmp/jihad-fl-apps/reads.state (402 bytes) holds [email drafts read ok]
    CHECK ok 93-file: /tmp/jihad-fl-apps/reads.state (402 bytes) holds [message drafts read ok]
    CHECK ok 98-file: /tmp/jihad-fl-apps/reads.state (402 bytes) holds [thumbnails read ok]
    CHECK ok 99-file: /tmp/jihad-fl-apps/reads.state (402 bytes) holds [card store read ok]
    CHECK ok 100-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 101-file: /tmp/jihad-fl-apps/calls.state (41 bytes) holds [call state read ok]
    CHECK ok 102-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 103-url: load done uri=http://192.168.1.245:8077/jihad-links-menu.html
    WAIT ok 105-line: [jihad-bs] inject title=[jihad-links-menu]
    CHECK ok 108-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (90313 bytes) lacks [loaderr failed=1]
    CHECK ok 111-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (90313 bytes) lacks [createPage -> card]
    CHECK ok 114-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (90313 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 117-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (90313 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 120-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (90313 bytes) lacks [zandavel]
    CHECK ok 123-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (90313 bytes) lacks [312-555-01]
    CHECK ok 124-file-lacks: /var/log/messages (170756 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 125-file-lacks: /var/log/messages (170756 bytes) lacks [jihad-browser[a-z-]*: .*312-555-01]

### mojo / links-way-tap-phone — pass

    mojo card on http://192.168.1.245:8077/jihad-links-ways.html: connected at +1 s, load done at +7 s, 3 content frames at +8 s; the GPU path, frames off the main thread (the express lane) (the job's JIH
    WAIT ok 24-text state = [ready]
    calibrated (mojo): the page's top on the screen 73 (the table said 73, the tap at y 149 landed on document y 76)
    CHECK ok 26-zoom: zoom 1.0000 (want 1.0 within 0.05)
    WAIT ok 27-still 0,140,756,930
    WAIT ok 30-line: [jihad-bs] url handed off: tel to com.palm.app.phone
    CHECK ok 31-no-file: no file /tmp/jihad-fl-apps/com.palm.app.phone.shut
    CHECK ok 32-file: /tmp/jihad-fl-apps/com.palm.app.phone.opened (9 bytes) holds [^opened 1$]
    CHECK ok 37-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 38-file: /tmp/jihad-fl-apps/com.palm.app.phone.shut (5 bytes) holds [shut]
    WAIT ok 39-text state = [ready]
    WAIT ok 40-still 0,140,756,930
    CHECK ok 41-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    WAIT ok 43-line: [jihad-bs] url handed off: sms to com.palm.app.messaging
    CHECK ok 44-no-file: no file /tmp/jihad-fl-apps/com.palm.app.messaging.shut
    CHECK ok 45-file: /tmp/jihad-fl-apps/com.palm.app.messaging.opened (9 bytes) holds [^opened 1$]
    CHECK ok 50-no-file: no file /tmp/jihad-fl-apps/reads.owed
    CHECK ok 51-file: /tmp/jihad-fl-apps/com.palm.app.messaging.shut (5 bytes) holds [shut]
    WAIT ok 52-text state = [ready]
    WAIT ok 53-still 0,140,756,930
    CHECK ok 54-region-equal: region 0,140-756,930: colours 534 hash 0ffb1fd7 rows 790 uniform 257 light 140-929 blue none = the sample's hash
    CHECK ok 55-file: /tmp/jihad-fl-apps/reads.state (402 bytes) holds [email drafts read ok]
    CHECK ok 56-file: /tmp/jihad-fl-apps/reads.state (402 bytes) holds [message drafts read ok]
    CHECK ok 59-no-file: no file /tmp/jihad-fl-apps/new-*
    CHECK ok 60-file: /tmp/jihad-fl-apps/calls.state (41 bytes) holds [call state read ok]
    CHECK ok 61-no-file: no file /tmp/jihad-fl-apps/call-active
    CHECK ok 62-url: load done uri=http://192.168.1.245:8077/jihad-links-ways.html
    WAIT ok 64-line: [jihad-bs] inject title=[jihad-links-ways]
    CHECK ok 67-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (85667 bytes) lacks [loaderr failed=1]
    CHECK ok 70-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (85667 bytes) lacks [createPage -> card]
    CHECK ok 73-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (85667 bytes) lacks [uri=\(mailto\|tel\|sms\):]
    CHECK ok 76-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (85667 bytes) lacks [openUrl https\|load done uri=https]
    CHECK ok 79-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (85667 bytes) lacks [not handed off\|no window to ask for\|no page has the window]
    CHECK ok 82-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (85667 bytes) lacks [zandavel]
    CHECK ok 85-file-lacks: /var/palm/jihad/mojo/daemon-gpu.log (85768 bytes) lacks [312-555-01]
    CHECK ok 86-file-lacks: /var/log/messages (247860 bytes) lacks [jihad-browser[a-z-]*: .*zandavel]
    CHECK ok 87-file-lacks: /var/log/messages (247860 bytes) lacks [jihad-browser[a-z-]*: .*312-555-01]

